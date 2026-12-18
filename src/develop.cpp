#include "mesh.hpp"
#include <zlib.h>
#include <fstream>
#include <filesystem>

namespace {
using Bytes=vector<unsigned char>;
void integer(Bytes &data,U n){
    for(int i:{24,16,8,0}) data.push_back((n>>i)&255);
}
void chunk(Bytes &data,const char *name,const Bytes &v){
    integer(data,v.size());
    size_t index=data.size();
    data.insert(data.end(),name,name+4);
    data.insert(data.end(),v.begin(),v.end());
    integer(data,crc32(0,data.data()+index,data.size()-index));
}
Bytes png(const Bytes &rgb,int w,int h){
    Bytes raw((w*3+1)*h);
    for(int j=0;j<h;j++){
        auto *r=&raw[(w*3+1)*j];
        auto *src=&rgb[w*3*j];
        r[0]=1;
        for(int i=0;i<w*3;i++) r[i+1]=i<3?src[i]:src[i]-src[i-3];
    }
    Bytes pngBytes{137,80,78,71,13,10,26,10},params;
    integer(params,w); integer(params,h);
    params.insert(params.end(),{8,2,0,0,0});
    chunk(pngBytes,"IHDR",params);
    unsigned long size=compressBound(raw.size());
    Bytes packed(size);
    if(compress2(packed.data(),&size,raw.data(),raw.size(),3)!=Z_OK) throw std::runtime_error("PNG compression");
    packed.resize(size);
    chunk(pngBytes,"IDAT",packed);
    chunk(pngBytes,"IEND",{});
    return pngBytes;
}

float gammaSRGB(float x){
    if(x<.0031308f) return 12.92f*x;
    return 1.055f*powf(x,1.f/2.4f)-.055f;
}
float tone(float x){
    x=fmaxf(x,0);
    return x*(x+.009f)/(x*(x+.244f)+.132f);
}
V film(V col){
    V c=positive(col);
    V filmic(tone(c.x),tone(c.y),tone(c.z));
    float l=lum(c);
    V chroma=c*(tone(l)/max(l,.00001f));
    V exposure=mix(filmic,chroma,.29f*smooth(1.45f,.35f,l));
    exposure=mix(V(lum(exposure)),exposure,.948f);
    return saturate(V(gammaSRGB(exposure.x),gammaSRGB(exposure.y),gammaSRGB(exposure.z)));
}

struct Image {
    int w,h;
    vector<V> c;
    Image(int width,int height):w(width),h(height),c(w*h){}
    const V& at(int x,int y) const {
        return c[max(0,min(w-1,x))+max(0,min(h-1,y))*w];
    }
    V sample(float u,float v) const {
        int x=floorf(u),y=floorf(v);
        return mix(mix(at(x,y),at(x+1,y),u-x),mix(at(x,y+1),at(x+1,y+1),u-x),v-y);
    }
    Image halve() const {
        Image out((w+1)/2,(h+1)/2);
        #pragma omp parallel for num_threads(4)
        for(int y=0;y<out.h;y++) for(int x=0;x<out.w;x++)
            out.c[x+y*out.w]=(at(x*2,y*2)+at(x*2+1,y*2)+at(x*2,y*2+1)+at(x*2+1,y*2+1))*.25f;
        return out;
    }
    void soften(){
        Image tmp(w,h);
        #pragma omp parallel for num_threads(4)
        for(int i=0;i<w*h;i++){
            int x=i%w,y=i/w;
            tmp.c[i]=(at(x-2,y)+at(x+2,y)+4*(at(x-1,y)+at(x+1,y))+6*at(x,y))*.0625f;
        }
        #pragma omp parallel for num_threads(4)
        for(int i=0;i<w*h;i++){
            int x=i%w,y=i/w;
            c[i]=(tmp.at(x,y-2)+tmp.at(x,y+2)+4*(tmp.at(x,y-1)+tmp.at(x,y+1))+6*tmp.at(x,y))*.0625f;
        }
    }
};

V filterLight(const vector<Pixel> &px,int i,int w,int h) {
    auto &a=px[i];
    if(!a.normal || length2(a.indirect)<.00000001f) return a.value+a.indirect;
    int x=i%w,y=i/w;
    float delta=sqr(a.distance*(35.f/w))+.000001f;
    V norm=normalOf(a.normal);
    // Filter irradiance rather than the reflected colour. Otherwise every
    // pixel of brick, mortar or aggregate in shadow takes its neighbours'
    // pigment, while the identical surface in sunlight stays sharp.
    V center=a.indirect/a.albedo;
    float l=lum(center);
    float limit=sqr(.006f+l*.59f);
    float dl=sqr(.007f+lum(a.value)*.26f);
    V sum=center;
    float wt=1;
    for(int v=max(-2,-y);v<=min(2,h-1-y);v++) for(int u=max(-2,-x);u<=min(2,w-1-x);u++){
        if(!u&&!v) continue;
        auto &b=px[i+v*w+u];
        if(!b.normal) continue;
        float z=sqr(b.distance-a.distance)/delta;
        if(z>1) continue;
        float an=dot(norm,normalOf(b.normal));
        if(an<.87f) continue;
        V incoming=b.indirect/b.albedo;
        float s=sqr(lum(incoming)-l)/limit;
        float t=sqr(lum(b.value)-lum(a.value))/dl;
        float weight=1.f/(1.f+.42f*(u*u+v*v)+8*z+17*(1-an)+s+t);
        weight*=weight;
        sum+=weight*incoming;
        wt+=weight;
    }
    return a.value+a.albedo*(sum/wt);
}

// Remove residual sampling noise in reflected light. The variance of the
// pixel mean sets the colour tolerance, capped to protect edges in motion.
// Different surface colours and the sky/water boundary stop the filter.
V cleanSample(const vector<Pixel> &pixels,const Image &radiance,int i) {
    const auto &a=pixels[i];
    V center=radiance.c[i];
    if(a.distance>50000 || a.variance<1e-9f) return center;
    float error=a.variance/max(1.f,a.samples-1);
    float limit=min(3.5f*error,sqr(.0014f+.053f*lum(center)));
    float pigment=sqr(.028f+.23f*lum(a.albedo));
    V sum=center;
    float weight=1;
    int x=i%radiance.w,y=i/radiance.w;
    for(int v=max(-1,-y);v<=min(1,radiance.h-1-y);v++){
        for(int u=max(-1,-x);u<=min(1,radiance.w-1-x);u++){
            if(!u && !v) continue;
            int j=i+v*radiance.w+u;
            const auto &b=pixels[j];
            if(bool(a.normal)!=bool(b.normal) || b.distance>50000) continue;
            V rgb=radiance.c[j];
            float difference=length2(center-rgb)/(3*limit);
            float edge=length2(a.albedo-b.albedo)/(3*pigment);
            float w=(u && v?.46f:.82f)/sqr(1+difference+edge);
            sum+=rgb*w;
            weight+=w;
        }
    }
    return sum/weight;
}
}
void saveFrame(const vector<Pixel> &px,const Params &p,const string &path) {
    const int w=p.width,h=p.height;
    Image radiance(w,h),frame(w,h),hot(w,h);
    double samples=0;
    // Small exposure adjustments as the view moves from the bright
    // western horizon into the shade along the right-field wall.
    float cove=smooth(12.37f,15.01f,p.elapsed)*smooth(22.43f,19.43f,p.elapsed);
    float shade=.892f+.186f*cove;
    float exposure=p.exposure*(1.f+.144f*cove);
    #pragma omp parallel for num_threads(4) reduction(+:samples)
    for(int i=0;i<w*h;i++) {
        samples+=px[i].samples;
        radiance.c[i]=filterLight(px,i,w,h);
    }
    #pragma omp parallel for num_threads(4)
    for(int i=0;i<w*h;i++) {
        V rgb=p.mode?radiance.c[i]:cleanSample(px,radiance,i);
        frame.c[i]=rgb*exposure;
        hot.c[i]=positive(frame.c[i]-V(.56f));
    }
    if(getenv("STATS")) printf("Samples per pixel %.2f\n",samples/(w*h));
    vector<Image> pyramid;
    if(!p.mode) {
        pyramid.push_back(hot.halve());
        while(pyramid.size()<7) pyramid.push_back(pyramid.back().halve());
        for(auto &im:pyramid) im.soften();
    }
    Bytes out(w*h*3);
    const float bloom=setting("BLOOM",1),grain=setting("GRAIN",0);
    const float aberration=setting("CA",.21f)*w/2560;
    #pragma omp parallel for num_threads(4)
    for(int i=0;i<w*h;i++) {
        int x=i%w,y=i/w;
        float dx=(2.f*x-w)/w,dy=(2.f*y-h)/w;
        float d=dx*dx+dy*dy;
        float k=aberration*(.37f+.63f*d);
        V value=frame.c[i];
        value.x=frame.sample(x+k*dx,y+k*dy).x;
        value.z=frame.sample(x-k*dx,y-k*dy).z;
        V halo;
        float scale=.5f,amplitude=.065f;
        for(auto &im:pyramid) {
            halo+=amplitude*im.sample((x+.5f)*scale-.5f,(y+.5f)*scale-.5f);
            amplitude*=.66f; scale*=.5f;
        }
        value=(value+halo*bloom)*(1-.123f*d);
        float lift=shade*smooth(.44f,.0f,lum(value));
        value+=lift*(V(.0097f,.0102f,.0121f)+value*V(.328f,.448f,.36f));
        value*=V(.985f,1.033f,.975f);
        value=film(value);
        U seed=hash32(U(i)+U(p.frame)*34932541u);
        float n=grain*(unorm(seed)+random01(seed)-1.f)*.0094f;
        value+=V(n);
        value.x+=grain*(random01(seed+781)-.5f)*.0036f;
        value.z+=grain*(random01(seed+372)-.5f)*.0044f;
        V bytes=saturate(value)*255+V(.5f);
        out[3*i]=bytes.x; out[3*i+1]=bytes.y; out[3*i+2]=bytes.z;
    }
    if(path.ends_with(".png")) out=png(out,w,h);
    std::ofstream file(path+".part",std::ios::binary);
    file.write(reinterpret_cast<char*>(out.data()),out.size()); file.close();
    if(!file) throw std::runtime_error("frame output failed");
    std::filesystem::rename(path+".part",path);
}
