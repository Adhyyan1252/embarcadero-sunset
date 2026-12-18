from pathlib import Path
import subprocess
p = Path('build/motion10')
subprocess.run(['g++', '-std=c++20', '-Isrc', '-O3','-ffast-math','-ffunction-sections',
    '-fdata-sections','-Wl,--gc-sections', 'sound/motion.cpp', 'src/pedestrian.cpp',
    'src/coachwork.cpp','src/walking.cpp', '-o', str(p)],check=True)
subprocess.run([str(p)],check=True)
import numpy as np
from scipy.spatial import cKDTree
def data(name):
    return np.loadtxt('sound/'+name+'.csv',delimiter=',',skiprows=1)
camera=data('listener')
duration=round(camera[-1,0])-2
fans=data('fans')
fans=fans[(fans[:,1]>=0)&(fans[:,1]<=duration)]
def segment(arr,t,f):
    return arr[np.abs(arr[:,t]-f)<.003]
def nearest(arr):
    done={}
    for x in arr[np.argsort(arr[:,10])]:
        done.setdefault(int(x[0]), [round(float(e),2) for e in x[[1,2,3,6,10,12]]])
    print('nears',len(done),list(done.items())[:25])
nearest(fans[(fans[:,10]<2.12)])
a=camera[(camera[:,0]>=0)&(camera[:,0]<=duration)]
speed=np.linalg.norm(np.diff(a[:,1:4],axis=0),axis=1)*60
yaw=np.degrees(np.unwrap(np.arctan2(a[:,6],a[:,7])))
print('distance (m)',round(speed.sum()/60,2),'max speed',round(speed.max(),2),
      'max pan (deg/s)',round(np.max(np.abs(np.diff(yaw)))*60,2))
print('speed',np.round(speed.reshape(-1,60).mean(axis=1),1) if len(speed)%60==0 else np.round(speed[::60],1))
overlaps={}
for group in np.split(fans,np.flatnonzero(np.diff(fans[:,1]))+1):
    loc=group[:,2:5]
    for i,j in cKDTree(loc).query_pairs(.68):
        if min(group[i,10],group[j,10])>42 or min(group[i,12],group[j,12])<0: continue
        if min(abs(group[i,13]),abs(group[j,13]))>1.1: continue
        key=int(group[i,0]),int(group[j,0])
        what=(np.linalg.norm(loc[i]-loc[j]),group[i,1],*loc[i,:2],group[i,10])
        if key not in overlaps or what<overlaps[key]:overlaps[key]=what
print("overlaps",len(overlaps))
for ids,v in sorted(overlaps.items(),key=lambda i:i[1][4])[:30]:
    print(*ids,*np.round(v,2))
