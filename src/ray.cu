#include <optix.h>
#include "common.hpp"
extern "C" { __constant__ __align__(16) unsigned char scene[sizeof(Params)]; }
#define scene (*reinterpret_cast<const Params*>(scene))
#include "trace.cuh"
#include "material.cuh"
#include "water.cuh"

INLINE Ray primary(int x,int y,const Sampler &s) {
    float du=s.value(0),dv=s.value(1),time=s.value(2);
    const Camera &a=scene.open,&b=scene.close;
    float u=(x+du)*2.f/scene.width-1;
    float v=(scene.height-2*(y+dv))/scene.width;
    float r2=u*u+v*v;
    float barrel=1+.008f*r2-.0025f*r2*r2;
    V right=mix(a.right,b.right,time),top=mix(a.top,b.top,time);
    V forward=mix(a.forward,b.forward,time);
    V v0=forward+barrel*(right*u+top*v);
    float pupil=mix(a.pupil,b.pupil,time);
    V lens=disc(forward,s.value(13),s.value(14))*pupil;
    V pos=mix(a.pos,b.pos,time)+lens;
    V d=unit(v0-lens/mix(a.focus,b.focus,time));
    float cone=2*length(top)/scene.width;
    return {pos,d,time,cone};
}

INLINE Contribution light(Ray r,const Sampler &s) {
    V sun=unit(scene.sun+disc(scene.sun,s.value(3),s.value(4))*.00466f);
    float maxD=r.d.z<-.00001f?fminf(52000.f,-(r.o.z+.89f)/r.d.z):52000.f;
    Hit h=trace(r,maxD);
    if(r.d.z<-.0001f && (h.prim==invalid || r.o.z+h.t*r.d.z<.81f)){
        float t=seaDistance(r);
        if(t<h.t || h.prim==invalid) return seawater(r,t,sun,s);
    }
    if(h.prim==invalid) {
        V col=sky(r.d);
        if(dot(r.d,scene.sun)>.9999891f) col+=scene.solar*150.f;
        return {col,{},52000,0};
    }
    return shade(r,h,sun,s);
}
extern "C" __global__ void __raygen__shoot(){
    auto pixel=optixGetLaunchIndex();
    U k=pixel.x+pixel.y*scene.width;
    Pixel acc{};
    int begin=0,end=scene.spp;
    if(scene.pass) {
        acc=scene.pixels[k];
        begin=scene.spp;
        if(acc.distance>50000.f && acc.variance<.00001f) return;
        float relative=sqrtf(fmaxf(0,acc.variance))/(.045f+lum(acc.value+acc.indirect));
        float goal=smooth(.044f,.56f,relative);
        // Keep complete strata when the sample budget allows.
        int block=scene.adapt%32==0 ? 32 : 1;
        end+=block*int((scene.adapt/block)*goal+.5f);
        if(end==begin) return;
    }
    U seed=hash32(k^hash32(scene.frame));
    V lightSum=acc.value*begin, diffuseSum=acc.indirect*begin;
    V albedoSum=acc.albedo*begin;
    float squareSum=(acc.variance+sqr(lum(acc.value+acc.indirect)))*begin;
    float dist=acc.distance*begin;
    U normal=acc.normal;
    for(int j=begin;j<end;j++){
        Sampler s{seed,U(j)};
        Ray r=primary(pixel.x,pixel.y,s);
        Contribution c=light(r,s);
        albedoSum+=c.albedo;
        lightSum+=c.direct;
        diffuseSum+=c.bounce;
        squareSum+=sqr(lum(c.direct+c.bounce));
        dist+=c.dist;
        if(j==0) normal=c.normal;
    }
    float inv=1.f/end;
    acc.value=lightSum*inv; acc.indirect=diffuseSum*inv;
    acc.albedo=albedoSum*inv;
    acc.distance=dist*inv; acc.normal=normal;
    acc.variance=fmaxf(0,squareSum*inv-sqr(lum(acc.value+acc.indirect)));
    acc.samples=float(end);
    scene.pixels[k]=acc;
}
