from pathlib import Path
import subprocess
objs=[str(f) for f in Path("build").glob("*.o") if f.stem not in ('renderer','population')]
subprocess.run(["g++","-Isrc","-O3","-march=native","-ffast-math","-fopenmp","-std=c++20","build/clearance10.cpp",*objs,"-l:libfftw3f.so.3","-lz","-lcuda","-o","build/clearance10"],check=True)
subprocess.run(["build/clearance10"],check=True)
