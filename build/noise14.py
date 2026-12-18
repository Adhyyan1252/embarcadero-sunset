"""Measure temporal luminance variation on pairs rendered at identical camera times."""
from pathlib import Path
import numpy as np
from PIL import Image
import sys
regions=[
    (0, 'cloud', (470,64,1050,243)),
    (0, 'grass', (67,926,422,1044)),
    (0, 'water', (1334,700,1583,805)),
    (11900000, 'brick', (1412,430,1579,512)),
    (11900000, 'street', (622,846,1262,1017)),
    (57970000,'arcade', (1246,470,1793,783)),
    (57970000,'sky', (1086,94,1376,192)),
    (57970000,'stone', (878,475,940,544)),
    (57970000,'walk', (489,988,674,1070))
]
for folder in sys.argv[1:]:
    print(folder)
    for frame, area, box in regions:
        paths=[Path(folder)/f"{frame+i:05d}.png" for i in (0,1)]
        if any(not p.exists() for p in paths): continue
        a,b=[np.asarray(Image.open(p).crop(box),dtype=float) @ [0.2126,0.7152,0.0722] for p in paths]
        delta=(a-b)/np.sqrt(2)
        print(f"{area:8} rms {np.std(delta):4.2f} 95% {np.quantile(np.abs(delta),.95):4.2f} mean {a.mean():5.1f}")
