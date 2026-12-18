"""Compile OptiX programs to PTX with NVIDIA's runtime compiler."""
from pathlib import Path
from ctypes import byref, create_string_buffer, c_size_t, c_void_p, c_char_p, CDLL
import sys

source, destination, *extra = sys.argv[1:]
nvrtc = CDLL(str(next(Path("lib/cuda/nvidia/cuda_nvrtc/lib").glob("libnvrtc.so.*"))))
nvrtc.nvrtcGetErrorString.restype = c_char_p

def check(code):
    if code:
        raise RuntimeError(nvrtc.nvrtcGetErrorString(code).decode())

program = c_void_p()
check(nvrtc.nvrtcCreateProgram(byref(program), Path(source).read_bytes(), source.encode(), 0, None, None))
options = ["--std=c++17", "--gpu-architecture=compute_75", "--use_fast_math",
           "--device-as-default-execution-space", *extra]
opts = (c_char_p * len(options))(*[s.encode() for s in options])
status = nvrtc.nvrtcCompileProgram(program, len(options), opts)
size = c_size_t()
check(nvrtc.nvrtcGetProgramLogSize(program, byref(size)))
logs = create_string_buffer(size.value)
check(nvrtc.nvrtcGetProgramLog(program, logs))
if logs.value:
    print(logs.value.decode())
check(status)
check(nvrtc.nvrtcGetPTXSize(program, byref(size)))
ptx = create_string_buffer(size.value)
check(nvrtc.nvrtcGetPTX(program, ptx))
Path(destination).write_bytes(ptx.value)
check(nvrtc.nvrtcDestroyProgram(byref(program)))
