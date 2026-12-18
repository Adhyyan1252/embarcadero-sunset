#include "mesh.hpp"
#include "gpu.hpp"

// San Francisco, June 21, about 20:26 PDT. Local north points 3.8 degrees
// east of true north. The sun drops behind the city, across the water from
// the park. Use apparent altitude here to include refraction near the horizon.
void sunLight(Params &p) {
    p.sun=bearing(deg*setting("SUN",299.61f-3.8f),deg*setting("ELEV",1.07f));
    p.solar=V(.624f,.217f,.089f)*setting("KEY",1.f);
    p.haze=setting("HAZE",1.17f);
    p.exposure=setting("EXP",2.63f);
}

namespace {
constexpr float radius=6371;

// Curved slant column through an exponential atmosphere. At sunset the
// flat-Earth secant factor is singular, even for rays above the horizon.
// Approximate the tangent integral by matching its horizontal limit.
float airColumn(float height,float scale,float sine){
    float tangent=height-.5f*radius*sine*sine;
    if(sine<0 && tangent<0) return 1.e6f;
    float horizontal=sqrtf(2*scale/(pi*radius));
    float length=scale/(.5f*abs(sine)+sqrtf(.25f*sine*sine+horizontal*horizontal));
    float column=length*expf(-height/scale);
    if(sine<0)column=2*scale/horizontal*expf(-tangent/scale)-column;
    return column;
}

V skyClear(V dir,V sun) {
    const V molecular(.00535f,.0132f,.0309f), aerosol(.0171f,.0179f,.0196f);
    constexpr float hr=8.1f,hm=1.22f;
    const float column=radius*dir.z;
    const float far=sqrtf(sqr(column)+2*radius*90+90*90)-column;
    float mu=dot(dir,sun),g=.81f;
    float pr=.75f*(1+mu*mu),pm=(1-g*g)/powf(1+g*g-2*g*mu,1.5f);
    float depthR=0,depthM=0;
    V rsum,msum;
    const int samples=42;
    for(int s=0;s<samples;s++){
        float a=sqr(float(s)/samples)*far, b=sqr(float(s+1)/samples)*far;
        float d=.5f*(a+b);
        float alt=d*dir.z+sqr(d)*(1-sqr(dir.z))/(2*radius);
        float dr=expf(-alt/hr),dm=expf(-alt/hm);
        float towardSun=sun.z+d*mu/radius;
        V viewDepth=molecular*(depthR+.5f*(b-a)*dr)+aerosol*(depthM+.5f*(b-a)*dm);
        V sunDepth=molecular*airColumn(alt,hr,towardSun)+aerosol*airColumn(alt,hm,towardSun);
        V lit=vexp(-viewDepth-sunDepth);
        rsum+=lit*((b-a)*dr);
        msum+=lit*((b-a)*dm);
        depthR+=(b-a)*dr;
        depthM+=(b-a)*dm;
    }
    // Short wavelengths reach the sky overhead via multiple scattering.
    // The warm aerosol band is strongest in the direction of the sunset.
    V scatter=(rsum*molecular*pr+msum*aerosol*(pm*.74f))*V(.456f,.493f,.59f);
    float west=powf(sat(mu),4);
    float glow=expf(-dir.z*7.2f);
    V twilight=mix(V(.025f,.064f,.155f),V(.096f,.129f,.221f),expf(-3.17f*dir.z));
    twilight+=mix(V(.154f,.027f,.013f),V(.584f,.149f,.011f),west)*glow;
    V haze=mix(V(.198f,.143f,.235f),V(.827f,.313f,.105f),west);
    V aureole=V(1.12f,.404f,.094f)*(.0051f/(1.00078f-mu));
    return mix(twilight+scatter,haze,.68f*expf(-22*dir.z))+aureole;
}
}
void skyTexture(Params &p){
    static Texture sky;
    constexpr int w=4096,h=1024;
    // At each elevation the clear-sky phase function depends only on the scattering angle.
    constexpr int nw=1024,nh=384;
    vector<V> lut(nw*nh);
    float azimuth=atan2f(p.sun.x,p.sun.y);
    #pragma omp parallel for schedule(static)
    for(int j=0;j<nh;j++) for(int i=0;i<nw;i++) {
        float a=azimuth+i*pi/(nw-1);
        lut[j*nw+i]=skyClear(bearing(a,asinf(float(j)/(nh-1))),p.sun);
    }
    struct Texel { V value; float pad; };
    vector<Texel> atlas(w*h);
    const float moisture=setting("CLOUDS",-.009f),warmth=setting("ROSE",.949f);
    #pragma omp parallel for schedule(static)
    for(int j=0;j<h;j++) for(int i=0;i<w;i++){
        float theta=(i+.5f)*tau/w;
        float z=(j+.5f)/h;
        float t=fabsf(fract((theta-azimuth)/tau+.5f)-.5f)*2*(nw-1);
        float u=z*(nh-1);
        int x=min(nw-2,int(t)),y=int(u);
        int k=y*nw+x;
        V c=mix(mix(lut[k],lut[k+1],t-x),mix(lut[k+nw],lut[k+nw+1],t-x),u-y);
        atlas[j*w+i]={c,0};
    }
    // Fill two adjacent z slices of a wrapped 3D lattice.
    constexpr int n=512;
    vector<Texel> random(n*n);
    for(int y=0;y<n;y++) for(int x=0;x<n;x++){
        int next=(x+37)%n+((y+91)%n)*n;
        random[y*n+x]={{random01(x+y*n),random01(next),0},0};
    }
    Texture field;
    field.allocate(n,n);
    field.send(random.data(),n,n);
    Buffer volume;
    volume.send(atlas);
    Optics optics;
    optics.run("sunset",w,h,volume.data,w,h,p.sun,field.tex,moisture,warmth);
    CU(cuMemcpyDtoH(atlas.data(),volume.data,atlas.size()*sizeof(Texel)));
    V irradiance;
    for(int j=0;j<h;j++){
        V row;
        for(int i=0;i<w;i++)row+=atlas[j*w+i].value;
        irradiance+=row*((j+.5f)/h);
    }
    p.skyIrradiance=irradiance*(2.f/(w*h));
    printf("Sky irradiance %.3f %.3f %.3f\n",p.skyIrradiance.x,p.skyIrradiance.y,p.skyIrradiance.z);
    sky.allocate(w,h,true,false);
    sky.send(atlas.data(),w,h);
    p.sky=sky.tex;
}
