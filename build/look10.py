"""Inspect a render as the individual ranges finish. No filtering of the movie."""
from pathlib import Path
from PIL import Image, ImageFont, ImageDraw
import argparse
import subprocess
import numpy as np

root = Path('build/route15')
fps = 60
frames_total = 58 * fps
chunk = 72


def clip_at(frame):
    start = frame//chunk*chunk
    end = min(start+chunk, frames_total)-1
    return root / f'{start:05}-{end:05}.mp4'


def snapshot(frame):
    filename = clip_at(frame)
    if not filename.exists():
        return None
    command = ['ffmpeg', '-v', 'error', '-nostdin', '-threads', '2',
               '-ss', f'{frame%chunk/fps:.8f}', '-i', str(filename),
               '-frames:v', '1', '-f', 'rawvideo', '-pix_fmt', 'rgb24', 'pipe:1']
    pixels = subprocess.check_output(command)
    return Image.frombytes('RGB', (1920,1080), pixels)


def board(times, name, columns, width, crop):
    frames = [min(frames_total-1, round(t*fps)) for t in times]
    aspect = (crop[3]-crop[1])/(crop[2]-crop[0]) if crop else 9/16
    height = round(width*aspect)
    rows = (len(times)+columns-1)//columns
    sheet = Image.new('RGB',(columns*width,rows*height),(31,34,36))
    font = ImageFont.truetype('/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf',13)
    draw = ImageDraw.Draw(sheet)
    missing = []
    for idx, frame in enumerate(frames):
        x = idx%columns*width
        y = idx//columns*height
        cell = snapshot(frame)
        if cell is not None:
            if crop:
                cell = cell.crop(crop)
            if width!=cell.width:
                cell = cell.resize((width,height), Image.Resampling.LANCZOS)
            sheet.paste(cell,(x,y))
        else:
            missing.append(frame)
        if len(times)>1:
            draw.text((x+8,y+6),f'{frame/fps:.2f}',fill='white',stroke_fill='black',stroke_width=2,font=font)
    if missing:
        print("Missing frames",missing)
    sheet.save(root/(name+'.png'))


def report(movie):
    """Adjacent-frame differences, local cuts and any change at chunk boundaries."""
    cmd = ['ffmpeg','-v','error','-xerror','-nostdin','-threads','5','-i',str(movie),'-map','0:v',
           '-vf','scale=240:135:flags=area,format=gray','-f','rawvideo','pipe:1']
    features = []
    prev = None
    with subprocess.Popen(cmd,stdout=subprocess.PIPE) as pipe:
        while True:
            raw = pipe.stdout.read(240*135)
            if not raw:
                break
            pixels = np.frombuffer(raw,dtype=np.uint8).reshape(135,240).astype(np.float32)
            if prev is None:
                prev = pixels
            delta = np.abs(pixels-prev)
            features.append([pixels.mean(), pixels.std(), delta.mean(), (delta>80).mean(),
                             (pixels<6).mean(), (pixels>250).mean()])
            prev = pixels
    assert pipe.returncode == 0 and len(features)==frames_total
    stats = np.array(features)
    np.savetxt(root/'frame-check.csv', stats, delimiter=',', fmt='%.6f',header='luma,contrast,change,flash,dark,light')
    for i, feature in enumerate(['luma','contrast','change','flash','dark','light']):
        a = stats[1:,i]
        print(feature,'min',round(float(min(a)),4),'at',round((np.argmin(a)+1)/fps,3),
              'median',round(float(np.median(a)),4),'max',round(float(max(a)),4),'at',round((np.argmax(a)+1)/fps,3))
    assert not np.any(stats[1:,2]==0)
    change = stats[:,2]
    motion = np.convolve(change, np.ones(11)/11, mode='same')
    ratio = change/np.maximum(motion,.75)
    spikes = np.argwhere((ratio>1.45)&(change>3)).flatten()
    print('Isolated changes:',[(round(i/fps,3),round(float(ratio[i]),3)) for i in spikes[:30]])
    print('Top movement seconds:',[round(i/fps,3) for i in np.argsort(change)[-8:]])
    print('Join mean',round(change[chunk::chunk].mean(),3),'all',round(change.mean(),3))
    print('Maximum relative change at join', round(ratio[chunk::chunk].max(),3))


if __name__ == "__main__":
    cli = argparse.ArgumentParser()
    cli.add_argument('name')
    cli.add_argument('times', type=float, nargs='*')
    cli.add_argument('--width',default=320,type=int)
    cli.add_argument('--columns',default=4,type=int)
    cli.add_argument('--crop',nargs=4,type=int)
    cli.add_argument('--scan',action='store_true')
    opts = cli.parse_args()
    if opts.scan:
        movie = Path(opts.name)
        if movie.is_file():
            root = movie.parent
        else:
            movie = root/movie
        report(movie)
    else:
        board(opts.times,opts.name,opts.columns,opts.width,opts.crop)
