"""Inspect frames taken from the actual moving shot."""
import sys
import os
from pathlib import Path
sys.path.insert(0,str(Path(__file__).parent/'vision'))
import cv2
src, target = sys.argv[1:3]
os.makedirs(target, exist_ok=True)
clip = cv2.VideoCapture(src)
for frame in map(int, sys.argv[3:]):
    clip.set(cv2.CAP_PROP_POS_FRAMES, frame)
    ok, img = clip.read()
    assert ok, frame
    cv2.imwrite(f'{target}/{frame:05d}.png', img, [cv2.IMWRITE_PNG_COMPRESSION, 2])
