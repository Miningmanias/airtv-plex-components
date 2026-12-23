"""Minimal task-local NVRTC/driver wrapper; no installed environment changes."""
import ctypes as C
class Cuda:
 def __init__(self,source):
  self.d=C.CDLL('/usr/lib/wsl/lib/libcuda.so.1');self.n=C.CDLL('/root/lfm25-venv/lib/python3.12/site-packages/nvidia/cuda_nvrtc/lib/libnvrtc.so.12')
  self.allocations=[]
  self.check(self.d.cuInit(0));device=C.c_int();self.check(self.d.cuDeviceGet(C.byref(device),0));self.device=device
  self.context=C.c_void_p();self.check(self.d.cuDevicePrimaryCtxRetain(C.byref(self.context),device));self.check(self.d.cuCtxSetCurrent(self.context))
  program=C.c_void_p();self.check(self.n.nvrtcCreateProgram(C.byref(program),source.encode(),b'recovery.cu',0,None,None));options=(C.c_char_p*2)(b'--gpu-architecture=compute_120',b'--std=c++11')
  status=self.n.nvrtcCompileProgram(program,2,options)
  if status:
   size=C.c_size_t();self.n.nvrtcGetProgramLogSize(program,C.byref(size));log=C.create_string_buffer(size.value);self.n.nvrtcGetProgramLog(program,log);raise RuntimeError(log.value.decode())
  size=C.c_size_t();self.check(self.n.nvrtcGetPTXSize(program,C.byref(size)));ptx=C.create_string_buffer(size.value);self.check(self.n.nvrtcGetPTX(program,ptx));self.n.nvrtcDestroyProgram(C.byref(program))
  self.module=C.c_void_p();self.check(self.d.cuModuleLoadData(C.byref(self.module),ptx));self.function=C.c_void_p();self.check(self.d.cuModuleGetFunction(C.byref(self.function),self.module,b'search'))
 @staticmethod
 def check(code):
  if code:raise RuntimeError(f'CUDA/NVRTC status {code}')
 def allocate(self,size):
  ptr=C.c_uint64();self.check(self.d.cuMemAlloc_v2(C.byref(ptr),C.c_size_t(size)));self.allocations.append(ptr);return ptr
 def put(self,ptr,data):
  buf=C.create_string_buffer(data);self.check(self.d.cuMemcpyHtoD_v2(ptr,buf,C.c_size_t(len(data))))
 def get(self,ptr,size):
  buf=C.create_string_buffer(size);self.check(self.d.cuMemcpyDtoH_v2(buf,ptr,C.c_size_t(size)));return buf.raw
 def launch(self,args,blocks=512,threads=128):
  pointers=(C.c_void_p*len(args))(*[C.addressof(a)for a in args]);self.check(self.d.cuLaunchKernel(self.function,blocks,1,1,threads,1,1,0,None,pointers,None));self.check(self.d.cuCtxSynchronize())
 def close(self):
  for ptr in self.allocations:self.d.cuMemFree_v2(ptr)
  self.d.cuModuleUnload(self.module);self.d.cuDevicePrimaryCtxRelease_v2(self.device)
