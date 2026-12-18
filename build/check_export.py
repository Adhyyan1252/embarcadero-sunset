import json
import subprocess
import sys
from fractions import Fraction
from pathlib import Path


def probe(path, *options):
    return json.loads(subprocess.check_output([
        "ffprobe", "-v", "error", *options, "-of", "json", str(path)
    ]))


def validate(path, width, seconds=58):
    frames = seconds * 60
    report = probe(path, "-show_streams", "-show_format")
    video, audio = report["streams"]
    assert video["codec_name"] == "h264"
    assert video["pix_fmt"] == "yuv420p"
    assert video["width"] == width and video["height"] == width * 9 // 16
    assert all(video[k] == "bt709" for k in ("color_space", "color_transfer", "color_primaries"))
    assert int(video["nb_frames"]) == frames
    assert video["avg_frame_rate"] == video["r_frame_rate"] == "60/1"
    assert video["start_time"] == audio["start_time"] == "0.000000"
    assert video["duration"] == audio["duration"] == report["format"]["duration"] == f"{seconds:.6f}"
    assert audio["codec_name"] == "aac" and audio["channel_layout"] == "stereo"
    assert int(audio["channels"]) == 2 and int(audio["sample_rate"]) == 48000
    assert int(audio["duration_ts"]) * Fraction(audio["time_base"]) == seconds
    assert int(audio["duration_ts"]) * Fraction(audio["time_base"]) * 48000 == 48000 * seconds
    packets = probe(path, "-select_streams", "v:0", "-show_entries", "packet=pts,duration")["packets"]
    tick = 1 / (60 * Fraction(video["time_base"]))
    assert len(packets) == frames
    assert sorted(p["pts"] for p in packets) == [i*tick for i in range(frames)]
    assert all(p["duration"] == tick for p in packets)
    subprocess.run(["ffmpeg", "-v", "error", "-xerror", "-nostdin", "-i", str(path),
                    "-map", "0:v:0", "-map", "0:a:0", "-f", "null", "-"], check=True)
    print(path.name, round(path.stat().st_size / 1e6, 2), "MB", width, "x", video["height"],
          "H.264 BT.709", video["nb_frames"], "distinct evenly spaced PTS", video["avg_frame_rate"],
          "fps", audio["codec_name"], audio["sample_rate"], "Hz", audio["channel_layout"],
          audio["duration"], "s on both tracks, full decode OK.")


if __name__ == "__main__":
    validate(Path(sys.argv[1]), int(sys.argv[2]), int(sys.argv[3]) if len(sys.argv)>3 else 58)
