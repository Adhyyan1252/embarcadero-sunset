#include "vehicles.hpp"

namespace motors {
namespace {
BodyStyle chooseBody(U id){
    Seed s(id+4560);
    return s.choose<BodyStyle>({Sedan,Utility,Fastback,Crossover,Sedan,Wagon,Compact,Fastback,
                              Utility,Pickup,Van,Crossover,Compact,Sedan,Sport,Crossover,Fastback,
                              Utility,Sedan,Wagon,Fastback,Crossover,Pickup,Compact,Van,Crossover});
}
Mat lacquer(U id,BodyStyle shape) {
    Seed s(id+4648);
    U neutral[]={0xe4e3e0,0xebece6,0x16181a,0x46494d,0x242528,0xd6d3cb,0x343840,
                 0xf4f2ee,0x1d2126,0x656a73,0xb1b2b1,0xf1eeea,0x888b8d,0x94999d};
    U hue=neutral[s.index(14)];
    if(s.chance(shape==Sport?.77f:.285f))
        hue=s.choose<U>({0x88251a,0x15447d,0x2c3d54,0xa52925,0x22404d,0x896a5b,0xb5a48b,
                         0x4d6153,0xb41219,0x6d1e2b,0x405671,0x2e4a68,0x581c20,0x205987});
    if(shape==Van && s.chance(.84f))hue=0xeae8df;
    return tint(mat(hue,CarPaint),s.range(.916f,1.063f));
}
}
Car::Car(U id,bool still)
    :serial(id),style(chooseBody(id)),color(lacquer(id,style)),parked(still),
     runningLights(!still && random01(id+763317)>.19f),
     electric(style==Fastback || (style==Crossover && random01(id+34191)<.42f)),
     b(designs[style]),x(b.width*.5f),y(b.length*.5f),axle(b.axles*.5f),
     arch(b.radius+(style==Pickup||style==Utility?.087f:.052f)){}

// Flank sections continue from the outside of the sills up to the belt.
// The upper crease turns into a highlight along both wheel arch shoulders.
V Car::flank(int sign,float along,float u) const {
    float a=abs(along),rear=smooth(-.15f,-1.f,along);
    float fender=expf(-sqr((a*y-axle)/.512f));
    float shaping=.017f*cosf(6.28f*u)+.021f*cosf(4.12f*u-.911f);
    float flare=.025f*fender+.014f*smooth(.592f,.63f,u)-.016f*smooth(.84f,1.f,u);
    float end=smooth(.796f,1.072f,a);
    float round=style==Pickup||style==Van?.64f:style==Sport?1.32f:1.f;
    float corner=.081f*end+.049f*powf(a,26.f);
    float width=x-.027f-.015f*cosf(3.02f*along)+flare-shaping-round*corner;
    float belt=b.window+.113f*rear-.028f*along+.019f*fender;
    belt=mix(belt,b.brow+.133f*rear-.061f,along>.0f?smooth(b.frontGlass-.08f,1.07f,along):0.f);
    float z=mix(b.sill+.039f*end,belt,u);
    float kick=.055f*smooth(.8f,1.f,a)*smooth(.367f,0,u);
    return {sign*width,y*along,z+kick};
}
V Car::glass(int sign,float along,float v) const {
    float a=mix(b.rearGlass,b.backRoof,v),c=mix(b.frontGlass,b.frontRoof,v);
    float t=mix(a,c,along);
    V lower=flank(sign,t,1);
    float dome=1-sqr(2*along-1);
    float width=mix(abs(lower.x),x-b.inset,v)+.029f*sinf(v*pi);
    float rise=mix(lower.z,b.height-.092f+.043f*dome,v);
    return {sign*width,t*y,rise};
}
V Car::top(float across,float along,float v) const {
    V left=glass(-1,along,v),right=glass(1,along,v);
    V p=mix(left,right,.5f+.5f*across);
    float bulge=1-sqr(across);
    p.z+=bulge*(.031f+.022f*v);
    p.y+=bulge*(2*along-1)*mix(.091f,.047f,v);
    return p;
}
V Car::apron(int end,float across,float u) const {
    V side=flank(1,end,u);
    float edge=abs(across);
    float smoothNose=1-powf(edge,3.7f);
    float round=style==Pickup||style==Van?.71f:style==Sport?1.39f:1.f;
    float out=round*(.074f*smoothNose+.067f*(1-powf(edge,12)))+
              .034f*sinf(3*pi*u)*smoothNose-.024f*smooth(.13f,0,u);
    return {side.x*across,end*(y+out),side.z+.031f*smoothNose*u};
}

void Car::coachwork(Mesh &m,int detail) const {
    bool trim=style==Utility || style==Wagon || style==Crossover || style==Pickup;
    Mat surround=trim?gasket:color;
    int zSteps=detail>1?8:4;
    for(int d:{-1,1}){
        auto panel=[&](float a,float c,int n) {
            m.patch(n,zSteps,color,[&](float u,float v){return flank(d,mix(a,c,u)/y,v);});
        };
        float gap=axle-arch;
        panel(-gap,gap,detail>1?13:6);
        panel(-y,-axle-arch,detail?9:4);
        panel(axle+arch,y,detail?9:4);
        m.beam({d*(x-.052f),-gap,b.sill+.009f},{d*(x-.052f),gap,b.sill+.009f},
               .104f,.076f,surround,up,detail>1?.021f:0);
        for(int e:{-1,1}){
            float center=e*axle;
            auto archBase=[&](float u) {
                float angle=pi*u;
                return V(0,center+arch*cosf(angle),b.radius+arch*sinf(angle));
            };
            auto curve=[&](float u,float v){
                V point=archBase(u);
                float start=(point.z-flank(d,point.y/y,0).z)/
                            (flank(d,point.y/y,1).z-flank(d,point.y/y,0).z);
                return flank(d,point.y/y,mix(start,1,v));
            };
            int steps=detail>1?26:detail?15:9;
            m.patch(steps,zSteps,color,curve);
            m.patch(steps,1,gasket,[&](float u,float v){
                V p=curve(u,0);
                return mix(p,V(d*(x-.347f),p.y,p.z),v);
            });
            m.patch(steps,1,gasket,[&](float u,float v){
                V p=archBase(u);
                return V(d*(x-.33f),p.y,mix(b.sill,p.z,v));
            });
            if(detail) {
                m.patch(steps,3,surround,[&](float u,float v){
                    V p=curve(u,0);
                    return p+east*d*(.006f+.013f*sinf(pi*v))+
                       V(0,cosf(u*pi),sinf(u*pi))*(v*(trim?.054f:.028f));
                });
                for(int sign:{-1,1}) {
                    V a=curve(sign==1?0:1,0);
                    V c=flank(d,a.y/y,0);
                    m.beam(a,c,.036f,.044f,surround,east);
                    m.face(a,c,c-east*d*.341f,a-east*d*.341f,gasket);
                }
            }
        }
        if(!detail)continue;
        auto gapLine=[&](float along,float end,float bottom) {
            m.patch(1,12,gasket,[&](float u,float v){
                float y0=mix(end,along,smooth(.01f,.81f,v))+.0043f*(u-.5f)/y;
                return flank(d,y0,mix(bottom,1.f,v))+east*d*.0017f;
            });
        };
        float post=mix(b.rearGlass,b.frontGlass,.557f);
        float leftDoor=max(b.rearGlass+.065f,(-axle+.058f)/y);
        if(style==Pickup)leftDoor=b.rearGlass;
        if(style!=Sport)gapLine(post,post-.023f,.061f);
        gapLine(leftDoor,-(gap-.061f)/y,.087f);
        gapLine(min(.41f,b.frontGlass),min((gap-.09f)/y,.41f),.071f);
        m.patch(24,1,trim?black:brushed,[&](float u,float v){
            return flank(d,mix(-gap,gap,u)/y,.082f+.023f*v)+east*d*.002f;
        });
        for(int door=0;door<(style==Sport?1:2);door++) {
            float t=door?leftDoor+.084f:post+.068f;
            V a=flank(d,t,.854f);
            m.oval(a+east*d*.004f,{.017f,.102f,.032f},tint(color,.63f),10,5);
            m.oval(a+east*d*.024f+up*.004f,{.014f,.091f,.016f},serial%5==1?polished:color,10,5,.65f);
        }
        if(d==-1){
            V a=flank(d,-.756f,.814f);
            m.ring(a+east*d*.004f,east,.073f,.0027f,gasket,20,4);
        }
    }
    m.block({0,0,b.sill+.041f},{2*x-.315f,b.length-.207f,.093f},gasket);
    for(int e:{-1,1}){
        if(e<0 && style==Pickup)
            m.block({0,-1.927f,b.window+.029f},{b.width-.259f,1.591f,.093f},gasket);
        auto deck=[&](float u,float v){
            float across=2*u-1;
            float start=e==1?b.frontGlass:b.rearGlass;
            float travel=mix(start,float(e),v);
            V edge=flank(1,travel,1);
            V p=mix(top(across,e>0?1:0,0),apron(e,across,1),v);
            p.x=edge.x*across;
            p.z=edge.z+(1-sqr(across))*(.031f+.048f*sinf(pi*v));
            return p;
        };
        int steps=detail>1?18:8;
        m.patch(steps,detail?9:4,style==Pickup&&e==-1?gasket:color,deck);
        if(detail && (e>0 || style==Sedan || style==Sport)){
            for(int d:{-1,1}){
                m.patch(1,12,gasket,[&](float u,float v){
                    return deck(.5f+d*(.411f-.063f*v)+.00191f*u,v)+up*.002f;
                });
                m.patch(3,12,color,[&](float u,float v){
                    return deck(.5f+d*(.362f-.056f*v+.048f*u),v)+up*(.003f+.016f*sinf(u*pi)*sinf(v*pi));
                });
            }
        }
    }
}

void Car::glazing(Mesh &m,int detail) const {
    int n=detail>1?14:7;
    Mat pane=detail?glassPane:mat(0x222832,VehicleGlass);
    m.patch(n,n,color,[&](float u,float v){return top(u*2-1,v,1);});
    if(detail && (electric || serial%3==0) && style!=Van) {
        m.patch(n,n,mat(0x212325,VehicleGlass),[&](float u,float v){
            return top((u*2-1)*.841f,.146f+.748f*v,1)+up*.003f;
        });
    }
    for(int e:{-1,1}){
        auto glassPoint=[&](float u,float v) {return top(2*u-1,e==1?1:0,v);};
        m.patch(n,detail?7:3,pane,glassPoint);
        for(int d:{-1,1}) {
            m.patch(3,6,color,[&](float u,float v){
                return glassPoint((1+d*(.886f+.114f*u))*.5f,v)+north*e*(.007f+.015f*sinf(u*pi));
            });
            if(detail){
                m.patch(1,7,black,[&](float u,float v){
                    return glassPoint((1+d*(.868f+.022f*u))*.5f,v)+north*e*.009f;
                });
            }
        }
        for(int k=0;k<2;k++){
            float edge=k?1:0;
            m.patch(n,2,black,[&](float u,float v){
                return glassPoint(u,mix(edge,1.f-edge,v*(k?.083f:.072f)))+north*e*.006f;
            });
        }
        if(detail>1){
            for(int j=0;j<2;j++) {
                V a=glassPoint(.161f+.371f*j,.057f)+north*e*.023f;
                V c=glassPoint(.441f+.416f*j,.041f)+north*e*.023f;
                if(e==1 || (j==0 && (style==Wagon || style==Compact || style==Crossover))){
                    m.pipe(a,c,.012f,black,6);
                    m.beam(a-up*.026f,mix(a,c,.564f),.026f,.014f,black);
                }
            }
            if(e==-1)for(int j=1;j<12;j++){
                float v=j/13.f;
                m.patch(14,1,brushed,[&](float u,float h){
                    return glassPoint(.069f+.862f*u,v+.002f*h)-north*.004f;
                });
            }
        }
    }
    for(int d:{-1,1}) {
        auto paneAt=[&](float u,float v) {return glass(d,u,v);};
        m.patch(n,6,pane,paneAt);
        auto strip=[&](float base,float width,Mat material) {
            m.patch(3,9,material,[&](float u,float v){
                return paneAt(base+width*u,v)+east*d*(.009f+.005f*sinf(u*pi));
            });
        };
        float quarter=style==Sedan||style==Fastback?.183f:style==Pickup?.09f:.131f;
        if(style==Van)quarter=.589f;
        strip(0,quarter,color);
        strip(.951f,.049f,color);
        if(style!=Sport)strip(.522f,.052f,black);
        if(style==Wagon || style==Crossover || style==Utility)strip(.286f,.032f,black);
        for(float k:{0.f,1.f}){
            m.patch(n,2,black,[&](float u,float v){
                return paneAt(u,mix(k,1-k,.08f*v))+east*d*.007f;
            });
            m.patch(n,3,k==0&&serial%3?polished:color,[&](float u,float v){
                return paneAt(u,mix(k,1-k,.044f*v))+east*d*(.013f+.012f*sinf(v*pi));
            });
        }
        if(!detail)continue;
        V mount=glass(d,.863f,.068f),mirror=mount+V(.187f*d,-.079f,.041f);
        m.beam(mount,mirror,.073f,.072f,black);
        m.oval(mirror,{.136f,.076f,.077f},black,14,7,.683f);
        m.oval(mirror+north*.019f+up*.014f,{.134f,.073f,.069f},color,14,7,.738f);
        m.oval(mirror-north*.068f,{.104f,.019f,.058f},polished,11,6,.608f);
        m.oval(mirror+north*.094f-up*.016f,{.093f,.008f,.007f},reflector,10,5);
        if(style==Utility || style==Wagon || (style==Crossover && serial%2)) {
            V front=top(d*.89f,.847f,1),back=top(d*.89f,.063f,1);
            m.beam(front,front+up*.079f,.058f,.133f,black);
            m.beam(back,back+up*.079f,.058f,.133f,black);
            m.bend(back+up*.059f,(back+front)*.5f+up*.141f,front+up*.059f,.032f,brushed,9,6);
        }
    }
    if(detail && !electric && style!=Van) {
        V a=top(0,.11f,1);
        m.oval(a,{.041f,.097f,.066f},color,9,5);
        if(serial%3==1)m.pipe(a,a+V(0,-.076f,.241f),.008f,black,5);
    }
}
}
