#include "mesh.hpp"
#include "gpu.hpp"
#include <memory>

// Use the system's FFTW library for the four independent gravity/capillary bands.
extern "C" {
    struct fftwf_plan_s;
    using Plan=fftwf_plan_s*;
    using Complex=float[2];
    Plan fftwf_plan_dft_2d(int,int,Complex*,Complex*,int,unsigned);
    void fftwf_execute(Plan);
    void fftwf_destroy_plan(Plan);
}

namespace {
struct Element { float amplitude,omega,phase; };
struct Swell { float h,dx,dy,crest; };

struct Band {
    int n;
    float scale;
    vector<Element> amplitudes;
    vector<Complex> bins;
    vector<Swell> wave;
    Plan plan;
    Texture texture;
    Band(int band,int samples,float metres,float target):
            n(samples), scale(metres),amplitudes(n*n),bins(n*n),wave(n*n) {
        Seed rand(6345+band*342149);
        V wind=bearing((73+band*5)*deg);
        double energy=0;
        for(int y=0;y<n;y++) for(int x=0;x<n;x++){
            float kx=tau*(x<n/2?x:x-n)/scale;
            float ky=tau*(y<n/2?y:y-n)/scale;
            float k=sqrtf(kx*kx+ky*ky);
            if(k<.1f) continue;
            float wavelength=tau/k;
            float lo=scale*.0047f,hi=(band==0)?26.f:scale*.046f;
            float weight=smooth(lo,lo*1.6f,wavelength)*smooth(hi,hi*.66f,wavelength);
            if(weight==0) continue;
            float d=(wind.x*kx+wind.y*ky)/k;
            float s=powf(sat(d),band==0?5:2);
            float broad=.067f+.032f*band;
            float power=(s+broad*(1+.72f*d*d))*expf(-1.25f*sqr(.558f/k))/sqr(sqr(k));
            float h=sqrtf(power*weight)*rand.gaussian();
            energy+=.5*h*h*k*k;
            // Deep water dispersion including near-field surface tension.
            float drift=.043f*kx-.072f*ky;
            float omega=sqrtf(k*(9.81f+.000074f*k*k))+drift;
            amplitudes[y*n+x]={h,omega,tau*rand()};
        }
        for(auto &a:amplitudes) a.amplitude*=target/sqrt(energy);
        plan=fftwf_plan_dft_2d(n,n,bins.data(),bins.data(),1,64u);
        texture.allocate(n,n);
    }
    ~Band(){ fftwf_destroy_plan(plan); }
    void step(float t) {
        for(int i=0;i<n*n;i++){
            auto a=amplitudes[i];
            if(!a.amplitude){ bins[i][0]=bins[i][1]=0; continue; }
            float arg=a.phase-t*a.omega;
            bins[i][0]=cosf(arg)*a.amplitude;
            bins[i][1]=sinf(arg)*a.amplitude;
        }
        fftwf_execute(plan);
        float inv=.5f*n/scale;
        for(int y=0;y<n;y++) {
            int above=(y+1==n?0:y+1)*n,below=(y?y-1:n-1)*n;
            for(int x=0;x<n;x++) {
                int i=x+y*n;
                float left=bins[x?i-1:i+n-1][0],right=bins[x==n-1?i+1-n:i+1][0];
                float top=bins[x+above][0],bottom=bins[x+below][0];
                float dx=(right-left)*inv,dy=(top-bottom)*inv;
                float crest=inv*(4*bins[i][0]-left-right-top-bottom);
                float steep=clamp(1+crest*3,.57f,1.67f);
                wave[i]={bins[i][0],dx*steep,dy*steep,crest};
            }
        }
    }
};
}
void ocean(Params &p) {
    static std::unique_ptr<Band> bands[4];
    if(!bands[0]) {
        float wind=setting("CHOP",1);
        bands[0]=std::make_unique<Band>(0,768,327.72f,.079f*wind);
        bands[1]=std::make_unique<Band>(1,768,48.61f,.103f*wind);
        bands[2]=std::make_unique<Band>(2,512,6.91f,.098f*wind);
        bands[3]=std::make_unique<Band>(3,512,.877f,.067f*wind);
    }
    #pragma omp parallel for num_threads(4)
    for(int i=0;i<4;i++) bands[i]->step(140.f+p.elapsed);
    for(int i=0;i<4;i++){
        Band &a=*bands[i];
        a.texture.send(a.wave.data(),a.n,a.n);
        p.water[i]={a.texture.tex,a.scale,float(a.n)};
    }
}
