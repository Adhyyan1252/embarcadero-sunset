"""Report horizontal motion at the playback frame rate."""
import sys
import numpy as np

def gradient(x):
    return np.gradient(x,axis=0)*60

def motion(path):
    data=np.loadtxt(path,delimiter=',',skiprows=1)
    d=data[(data[:,0]>=0)&(data[:,0]<58.001)]
    assert len(d)==3481
    xy=d[:,1:3]
    yaw=np.unwrap(np.arctan2(d[:,6],d[:,7]))
    right=np.stack([np.cos(yaw),-np.sin(yaw)],axis=1)
    vel=gradient(xy)
    side=(vel*right).sum(1)
    acceleration=gradient(vel)
    pan=gradient(np.degrees(yaw))
    print(path)
    for label,series in (('side speed',side),('side acc',(acceleration*right).sum(1)),
                         ('side speed change',gradient(side)),('acc',np.linalg.norm(acceleration,axis=1)),
                         ('pan speed',pan),('pan acc',gradient(pan)),('pan jerk',gradient(gradient(pan)))):
        values=abs(series[3:-3])
        peaks=np.argsort(values)[::-1]
        picked=[]
        for idx in peaks:
            if all(abs(j-idx)>=36 for j in picked): picked.append(idx)
            if len(picked)>=5: break
        print(f'{label:18} rms {np.sqrt(np.mean(values**2)):6.1f}   peak '+
              ' '.join(f'{values[i]:.1f}@{(i+3)/60:.2f}' for i in picked))
    return d
for path in sys.argv[1:] or ['sound/listener.csv']:
    motion(path)
