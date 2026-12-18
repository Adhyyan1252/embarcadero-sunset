#pragma once
#include "common.hpp"
#include <cuda.h>
#include <cstdio>
#include <stdexcept>
#include <utility>
#include <vector>

inline void checked(CUresult result, const char *expr) {
    if(result==CUDA_SUCCESS) return;
    const char *message=nullptr;
    cuGetErrorString(result,&message);
    fprintf(stderr,"CUDA %s: %s\n",expr,message);
    throw std::runtime_error("CUDA error");
}
#define CU(expr) checked((expr),#expr)

struct Buffer {
    CUdeviceptr data=0;
    size_t capacity=0;
    Buffer()=default;
    Buffer(Buffer const &)=delete;
    Buffer(Buffer &&v) noexcept :data(v.data),capacity(v.capacity){ v.data=0; v.capacity=0; }
    void reset(){
        if(data) cuMemFree(data);
        capacity=data=0;
    }
    ~Buffer(){ reset(); }
    void reserve(size_t bytes){
        if(bytes<=capacity) return;
        reset();
        CU(cuMemAlloc(&data,bytes));
        capacity=bytes;
    }
    void send(const void *ptr, size_t bytes){
        reserve(bytes);
        CU(cuMemcpyHtoD(data,ptr,bytes));
    }
    template<class T> void send(const std::vector<T> &v){ send(v.data(),v.size()*sizeof(T)); }
    template<class T> T *as() const { return reinterpret_cast<T*>(data); }
};
struct Texture {
    CUarray image=nullptr;
    CUtexObject tex=0;
    void allocate(int width,int height,bool wrapX=true,bool wrapY=true,bool bytes=false) {
        CUDA_ARRAY_DESCRIPTOR desc{};
        desc.Format=bytes?CU_AD_FORMAT_UNSIGNED_INT8:CU_AD_FORMAT_FLOAT;
        desc.Width=width; desc.Height=height; desc.NumChannels=4;
        CU(cuArrayCreate(&image,&desc));
        CUDA_RESOURCE_DESC resource{};
        resource.resType=CU_RESOURCE_TYPE_ARRAY;
        resource.res.array.hArray=image;
        CUDA_TEXTURE_DESC options{};
        options.addressMode[0]=wrapX?CU_TR_ADDRESS_MODE_WRAP:CU_TR_ADDRESS_MODE_CLAMP;
        options.addressMode[1]=wrapY?CU_TR_ADDRESS_MODE_WRAP:CU_TR_ADDRESS_MODE_CLAMP;
        options.filterMode=CU_TR_FILTER_MODE_LINEAR;
        options.flags=CU_TRSF_NORMALIZED_COORDINATES;
        CU(cuTexObjectCreate(&tex,&resource,&options,nullptr));
    }
    void send(void *ptr,int w,int h,int stride=16){
        CUDA_MEMCPY2D copy{};
        copy.srcMemoryType=CU_MEMORYTYPE_HOST;
        copy.srcHost=ptr;
        copy.srcPitch=copy.WidthInBytes=w*stride;
        copy.Height=h;
        copy.dstMemoryType=CU_MEMORYTYPE_ARRAY;
        copy.dstArray=image;
        CU(cuMemcpy2D(&copy));
    }
    ~Texture(){
        if(tex) cuTexObjectDestroy(tex);
        if(image) cuArrayDestroy(image);
    }
};

struct Optics {
    CUmodule module=nullptr;

    Optics(){ CU(cuModuleLoad(&module,"optics.ptx")); }
    ~Optics(){ if(module) cuModuleUnload(module); }

    template<class... Args>
    void run(const char *name,int w,int h,Args... args) {
        CUfunction kernel;
        CU(cuModuleGetFunction(&kernel,module,name));
        void *params[]={&args...};
        CU(cuLaunchKernel(kernel,(w+15)/16,(h+15)/16,1,16,16,1,0,nullptr,params,nullptr));
    }
};
