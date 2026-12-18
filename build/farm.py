"""Render lossless frames or encode full-sampling review and master clips on Modal."""
from pathlib import Path
import argparse
import json
import subprocess
import time
import modal


root = Path(__file__).resolve().parents[1]
app = modal.App("embarcadero-walk", include_source=False)
image = (
    modal.Image.from_registry("ubuntu:26.04", add_python="3.12")
    .apt_install("libfftw3-single3", "libgomp1", "libstdc++6", "zlib1g")
    .env({"NVIDIA_DRIVER_CAPABILITIES": "compute,utility,graphics"})
)


def render(job):
    import ctypes
    import os
    from pathlib import Path
    import shutil
    import subprocess
    import tempfile

    start, end, width = job
    gpu = subprocess.check_output(
        ["nvidia-smi", "--query-gpu=name,driver_version,memory.free", "--format=csv,noheader"],
        text=True,
    ).strip()
    print(gpu, flush=True)
    ctypes.CDLL("libcuda.so.1")
    ctypes.CDLL("libnvoptix.so.1")
    samples_per_pixel = 64
    env = dict(os.environ, OMP_NUM_THREADS="4", FPS="60", ADAPT="192", ANGLE="208", STATS="1")
    if width:
        env["RAW"] = "1"
    with tempfile.TemporaryDirectory() as tmp:
        binary = Path(tmp) / "walk"
        shutil.copyfile("/render/walk", binary)
        binary.chmod(0o700)
        result = subprocess.run(
            [str(binary), tmp, str(start), str(end), "1920", str(samples_per_pixel)],
            cwd="/render", env=env, stdout=subprocess.PIPE, stderr=subprocess.STDOUT, text=True,
        )
        if result.returncode or "Finished in " not in result.stdout:
            raise RuntimeError(f"GPU {gpu}, exit {result.returncode}\n{result.stdout[-1800:]}")
        if width:
            import imageio_ffmpeg
            clip = Path(tmp) / "picture.mp4"
            # The long walk includes fast passes over fine paving and foliage.
            # B-frames reduce the review download while retaining small details.
            options = ["-preset", "medium", "-crf", "17", "-profile:v", "high", "-level:v", "4.1",
                       "-maxrate", "26M", "-bufsize", "34M", "-g", "120", "-bf", "3"]
            if width == 1920:
                options = ["-preset", "slow", "-crf", "15", "-profile:v", "high", "-level:v", "4.2",
                           "-maxrate", "55M", "-bufsize", "62M", "-g", "120", "-bf", "3"]
            scale = f"scale={width}:{width*9//16}:in_range=full:out_range=tv:out_color_matrix=bt709"
            # Work from the original RGB output to skip PNG compression and transfer.
            encoder = subprocess.Popen([
                imageio_ffmpeg.get_ffmpeg_exe(), "-v", "error", "-nostdin",
                "-f", "rawvideo", "-video_size", "1920x1080", "-pix_fmt", "rgb24",
                "-framerate", "60", "-i", "pipe:0", "-an",
                "-vf", scale + ":flags=lanczos+accurate_rnd,format=yuv420p,setsar=1",
                "-color_range", "tv", "-colorspace", "bt709", "-color_trc", "bt709",
                "-color_primaries", "bt709", "-c:v", "libx264", "-threads", "4", *options, str(clip)
            ], stdin=subprocess.PIPE)
            with encoder, encoder.stdin:
                for i in range(start, end + 1):
                    rgb = (Path(tmp) / f"{i:05}.rgb").read_bytes()
                    if len(rgb) != 1920 * 1080 * 3:
                        raise RuntimeError(f"Invalid RGB frame {i}")
                    encoder.stdin.write(rgb)
            if encoder.returncode:
                raise RuntimeError(f"Encode failed for {start}–{end}")
            frames = clip.read_bytes()
        else:
            frames = [(Path(tmp) / f"{i:05}.png").read_bytes() for i in range(start, end + 1)]
    return job, gpu, result.stdout, frames


def validate_clip(path, count, width):
    meta = json.loads(subprocess.check_output([
        "ffprobe", "-v", "error", "-show_streams", "-of", "json", str(path)
    ]))["streams"][0]
    if (int(meta["nb_frames"]) != count or meta["avg_frame_rate"] != "60/1"
            or meta["width"] != width or meta["height"] != width * 9 // 16
            or meta["color_space"] != "bt709" or meta["color_transfer"] != "bt709"):
        raise ValueError(f"Clip has unexpected timing, size or color: {path}")


def assemble(folder, jobs, picture_only=False):
    start, end = jobs[0][0], jobs[-1][1]
    manifest = folder / "segments.txt"
    manifest.write_text("".join(f"file '{a:05}-{b:05}.mp4'\n" for a, b, _ in jobs))
    output = folder / "review.part.mp4"
    sound = [] if picture_only else [
        "-ss", f"{start / 60:.9f}", "-i", str(root / "sound/master.wav"),
        "-map", "0:v", "-map", "1:a", "-c:a", "aac", "-b:a", "256k"
    ]
    subprocess.run([
        "ffmpeg", "-y", "-v", "error", "-nostdin", "-f", "concat", "-i", str(manifest),
        *sound, "-t", f"{(end-start+1) / 60:.9f}",
        "-c:v", "copy", "-movflags", "+faststart", str(output)
    ], check=True)
    validate_clip(output, end - start + 1, jobs[0][2])
    output.replace(folder / ("picture.mp4" if picture_only else "review.mp4"))


def save(result, folder):
    (start, end, width), gpu, log, frames = result
    if isinstance(frames, bytes):
        path = folder / f"{start:05}-{end:05}.mp4"
        part = path.with_suffix(".part")
        part.write_bytes(frames)
        validate_clip(part, end - start + 1, width)
        part.replace(path)
    else:
        assert len(frames) == end - start + 1
        for i, data in enumerate(frames, start):
            assert data[:8] == b"\x89PNG\r\n\x1a\n" and data[-8:-4] == b"IEND"
            assert int.from_bytes(data[16:20], "big") == 1920
            assert int.from_bytes(data[20:24], "big") == 1080
            path = folder / f"{i:05}.png"
            part = path.with_suffix(".part")
            part.write_bytes(data)
            part.replace(path)
    (folder / f"{start:05}-{end:05}.log").write_text(gpu + "\n" + log)
    print(time.strftime("%H:%M:%S"), start, end, gpu, log.strip().splitlines()[-1], flush=True)


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("start", type=int)
    parser.add_argument("end", type=int)
    parser.add_argument("output", type=Path)
    parser.add_argument("--chunk", type=int, default=48)
    encode = parser.add_mutually_exclusive_group()
    encode.add_argument("--review", dest="width", action="store_const", const=1280, help="Encode 720p before download")
    encode.add_argument("--master", dest="width", action="store_const", const=1920, help="Encode 1080p before download")
    parser.add_argument("--picture-only", action="store_true", help="Mix the soundtrack separately")
    parser.add_argument("--workers", type=int, default=20)
    parser.add_argument("--gpu", nargs="+", default=["L40S"],
                        help="GPU types to request in order of preference")
    parser.add_argument("--resume", action="store_true", help="Reuse verified clips in this render directory")
    args = parser.parse_args()
    assert 0 <= args.start <= args.end < 58 * 60 and 0 < args.chunk <= 120
    assert args.workers > 0
    folder = args.output
    folder.mkdir(parents=True, exist_ok=True)
    jobs = []
    first = args.start
    while first <= args.end:
        if not args.width and (folder / f"{first:05}.png").is_file():
            first += 1
            continue
        last = first
        limit = min(first + args.chunk - 1, args.end)
        while last < limit and (args.width or not (folder / f"{last+1:05}.png").exists()):
            last += 1
        jobs.append((first, last, args.width))
        first = last + 1
    if not jobs:
        return
    pending = []
    for job in jobs:
        first, last, width = job
        clip = folder / f"{first:05}-{last:05}.mp4"
        if args.resume and width and clip.is_file():
            try:
                validate_clip(clip, last - first + 1, width)
                continue
            except (subprocess.CalledProcessError, ValueError, KeyError, IndexError):
                print("Rebuilding incomplete clip", clip)
        pending.append(job)
    if not pending:
        assemble(folder, jobs, args.picture_only)
        return
    runtime = image.pip_install("imageio-ffmpeg==0.6.0") if args.width else image
    runtime = runtime.add_local_file(root / "walk", "/render/walk")
    runtime = runtime.add_local_file(root / "ray.ptx", "/render/ray.ptx")
    runtime = runtime.add_local_file(root / "optics.ptx", "/render/optics.ptx")
    gpu = args.gpu[0] if len(args.gpu) == 1 else args.gpu
    worker = app.function(image=runtime, gpu=gpu, cpu=4, memory=11264, serialized=True,
                          timeout=1800, max_containers=min(len(pending), args.workers),
                          scaledown_window=10, retries=1)(render)
    started = time.monotonic()
    print(len(pending), "ranges", pending[0], pending[-1], flush=True)
    with modal.enable_output(), app.run():
        if len(pending) == 1:
            save(worker.remote(pending[0]), folder)
        else:
            failures = 0
            for result in worker.map(pending, order_outputs=False, return_exceptions=True):
                if isinstance(result, BaseException):
                    failures += 1
                    print("Failed batch", type(result).__name__, str(result)[:300], flush=True)
                else:
                    save(result, folder)
            if failures:
                raise RuntimeError(f"{failures} incomplete ranges")
    if args.width:
        assemble(folder, jobs, args.picture_only)
    print("Completed in", round(time.monotonic() - started, 2), "seconds")


if __name__ == "__main__":
    main()
