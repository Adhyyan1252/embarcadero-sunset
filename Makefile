CUDA = lib/cuda/nvidia
CPPFLAGS = -Isrc -Ilib/optix/include -I$(CUDA)/cuda_runtime/include -I$(CUDA)/cuda_nvcc/include
CXXFLAGS = -std=c++20 -O3 -march=native -fopenmp -ffast-math -fno-math-errno -Wall -Wno-unused-function -MMD -MP
LDLIBS = -lcuda -ldl -lz -l:libfftw3f.so.3 -fopenmp
sources = $(wildcard src/*.cpp)
objects = $(sources:src/%.cpp=build/%.o)
all: walk ray.ptx optics.ptx
walk: $(objects)
	$(CXX) -o $@ $^ $(LDLIBS)
build/%.o: src/%.cpp | build
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -c $< -o $@
build:
	mkdir -p build
ray.ptx: src/ray.cu $(wildcard src/*.cuh) src/common.hpp nvrtc.py
	python3 nvrtc.py $< $@ $(CPPFLAGS)
optics.ptx: src/optics.cu src/common.hpp nvrtc.py
	python3 nvrtc.py $< $@ $(CPPFLAGS)
-include $(objects:.o=.d)
