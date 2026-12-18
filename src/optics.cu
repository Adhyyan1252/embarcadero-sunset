#include "common.hpp"

namespace {
// Heights and slant distances are in kilometres. The cloud layers follow
// the curvature of the atmosphere rather than extending to the horizon.
constexpr float earth=6371.f;
INLINE float rangeAt(float z,float h) {
    return (2*h+h*h/earth)/(z+sqrtf(z*z+2*h/earth+sqr(h/earth)));
}
INLINE float altitude(V p) {
    return p.z+.5f*(p.x*p.x+p.y*p.y)/earth;
}

struct CloudField {
    Handle lattice;
    float humidity;

    // Stagger successive planes by prime lattice strides. Each texel also
    // holds the next plane so the hardware filters both with one lookup.
    INLINE float noise(V pos) const {
        float x=floorf(pos.x),y=floorf(pos.y),z=floorf(pos.z);
        float u=x+smooth(0,1,pos.x-x)+37*z;
        float v=y+smooth(0,1,pos.y-y)+91*z;
        float4 s=tex2D<float4>(lattice,(u+.5f)/512,(v+.5f)/512);
        return mix(s.x,s.y,smooth(0,1,pos.z-z));
    }

    // High, wind-sheared ice crystals above the broken layer. Curl the
    // fall streaks over several kilometres before adding fine fibres.
    INLINE float cirrus(V p) const {
        p=V(.482f*p.x+.876f*p.y,.482f*p.y-.876f*p.x,p.z);
        float broad=noise(p*.057f+V(97,31,17));
        float wave=noise(p*.16f+V(3,86,19));
        p.y+=2.61f*broad+.47f*wave;
        V a=p*V(.49f,1.14f,.1f);
        a.x+=.67f*noise(.84f*p+V(9,15,7));
        float curl=noise(a)+.45f*noise(a*2.17f);
        a.y+=curl*.36f+.239f*noise(3.42f*a);
        float silk=.52f*noise(a*2.32f)+.29f*noise(a*4.83f)+.19f*noise(a*10.51f);
        float coverage=smooth(.336f,.706f,.62f*broad+.38f*wave+humidity);
        float wisps=.46f*noise(a*13.34f)+.32f*noise(a*22.11f)+.22f*noise(a*58.75f);
        return coverage*smooth(.393f,.81f,.338f*curl+.458f*silk+.204f*wisps);
    }

    INLINE float density(V p) const {
        float h=(altitude(p)-3.18f)/.86f;
        if(h<=0 || h>=1) return 0;
        // Moisture and lift vary more slowly than the turbulent edges.
        // An inversion flattens the cloud bases while the tops billow.
        V q=V(.902f*p.x-.431f*p.y,.431f*p.x+.902f*p.y,h);
        q+=V(.35f,-1.54f,0);
        q.x-=.47f*h;
        // Break the smooth contours with small eddies at the inversion.
        float roll=noise(q*V(.93f,1.73f,1.44f));
        q.x+=.36f*roll;
        q.y+=.25f*noise(1.8f*q+V(3,21,74));
        q.z+=.18f*(roll-.5f);
        V region=q*V(.091f,.152f,.123f)+V(16.2f,94.7f,51.3f);
        float lift=noise(region);
        float drift=noise(q*V(.253f,.47f,.34f)+V(72,43,31));
        float bank=.423f*lift+.387f*drift+.19f*roll+humidity+.033f;
        float cap=1.41f*sqr(fmaxf(0.f,h-.276f))+.22f*smooth(.274f,0,h);
        if(bank<.193f+cap) return 0;
        V a=q*V(1.44f,2.46f,1.29f)+V(2.29f*drift,2.16f*lift,.19f*drift);
        float body=.494f*noise(a)+.296f*noise(a*2.12f)+.21f*noise(a*4.38f);
        float amount=bank+.482f*(body-.5f)-cap;
        if(amount<.395f) return 0;
        float edge=.54f*noise(a*8.4f)+.29f*noise(a*17.9f)+.17f*noise(a*36.3f);
        amount+=.254f*(edge-.5f);
        return smooth(.537f,.743f,amount)*smooth(0,.21f,h+.116f*(body-.5f))*smooth(1,.716f,h);
    }

    INLINE float towardSun(V p,V sun) const {
        float column=0;
        float span=.048f;
        float t=0;
        #pragma unroll 1
        for(int k=0;k<16;k++){
            column+=density(p+sun*(t+span*.5f))*span;
            t+=span;
            span*=1.293f;
        }
        return column;
    }
};

INLINE V upperAir(V clear,V d,V sun,CloudField field,float warmth){
    float mu=dot(d,sun);
    float west=pow5(sat(mu));
    float eastGlow=smooth(.28f,-.78f,mu);
    V c=clear;
    // The shadow of the lower atmosphere cools the lowest strip over
    // Oakland. Sunlight above it still reaches the backscatter band.
    float belt=expf(-sqr((d.z-.152f)/.111f))*eastGlow;
    c+=V(.162f,.011f,.025f)*(belt*warmth);
    // Integrate the depth of the cirrus layer. Near the horizon a single
    // sheet compresses into unnaturally sharp, parallel stripes.
    float silk=0;
    if(d.z>.055f){
        for(int k=-3;k<=3;k++){
            V p=d*rangeAt(d.z,9.5f+.096f*k);
            silk+=(4-abs(k))*field.cirrus(p);
        }
        silk*=smooth(.055f,.284f,d.z)/16.f;
    }
    V veil=mix(V(.551f,.167f,.208f),V(1.38f,.37f,.158f),west);
    c=mix(c,veil*warmth,silk*.46f);

    if(d.z>.023f) {
        float begin=rangeAt(d.z,3.18f),end=rangeAt(d.z,4.04f);
        constexpr int steps=156;
        float stride=(end-begin)/steps;
        V sum;
        float trans=1;
        // Account for the long, warm optical path under the layer, then
        // integrate absorption and scattering through sunlit and shaded
        // sections separately. The direct term reddens inside the cloud.
        V base=mix(V(.078f,.077f,.136f),V(.221f,.096f,.126f),west);
        V direct=mix(V(.724f,.136f,.082f),V(1.711f,.412f,.139f),west)*warmth;
        float aureole=.031f/(1.02f-mu);
        #pragma unroll 1
        for(int i=0;i<steps && trans>.009f;i++){
            V p=d*(begin+(i+.5f)*stride);
            float mass=field.density(p);
            if(mass<.001f) continue;
            float shadow=field.towardSun(p,sun);
            float upLight=sat((altitude(p)-3.18f)/.86f);
            V scatter=base*(.75f+.51f*upLight);
            V beam=vexp(V(-2.45f,-3.14f,-3.88f)*shadow);
            scatter+=direct*(beam*(.69f+aureole)+V(.169f*expf(-.48f*shadow)));
            float alpha=1-expf(-mass*stride*5.39f);
            sum+=scatter*(trans*alpha);
            trans*=1-alpha;
        }
        float transmission=expf(-.0152f*begin)*smooth(.023f,.105f,d.z);
        c=mix(c,c*trans+sum,transmission);
    }

    if(d.z<.089f){
        float bank=field.noise(d*7+V(7,21,32));
        float detail=field.noise(d*39+V(41,86,0))+.41f*field.noise(d*104);
        float line=.032f*bank+.018f*(detail-.65f);
        float fog=smooth(line+.017f,line-.009f,d.z);
        V grey=mix(V(.161f,.132f,.202f),V(.49f,.237f,.154f),west);
        c=mix(c,grey*(.922f+.11f*detail),.72f*fog);
    }
    return c;
}
}

extern "C" __global__ void sunset(float4 *atlas,int w,int h,V sun,Handle noise,float humidity,float warmth){
    int i=blockIdx.x*blockDim.x+threadIdx.x;
    int j=blockIdx.y*blockDim.y+threadIdx.y;
    if(i>=w || j>=h) return;
    float4 texel=atlas[j*w+i];
    V d=bearing((i+.5f)*tau/w,asinf((j+.5f)/h));
    V c=upperAir({texel.x,texel.y,texel.z},d,sun,{noise,humidity},warmth);
    atlas[j*w+i]=make_float4(c.x,c.y,c.z,0);
}
