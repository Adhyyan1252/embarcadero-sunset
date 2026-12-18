#include "quayside.hpp"

namespace waterfront {
namespace {
using namespace wharf;
const Mat deck=mat(0x998f81,Walkway),rim=mat(0xb0a798,Granite),soffit=mat(0x857f75,Pier);
const Mat gray=mat(0x83888a,Galvanized),steel=mat(0xafb1af,Metal);
const Mat rail=mat(0x3d5053,Rail),paint=mat(0xc7c8c1,MarinePaint);
const Mat pale=mat(0xe6e8df,MarinePaint),whiteSail=mat(0xeae8dd,Sail);
const Mat dark=mat(0x293135,Rubber),salty=mat(0x4c5a57,Timber);
const Mat gateBlue=mat(0x165572,Enamel),wet=mat(0x695f4f,Pier);
const Mat grate=mat(0x3e4142,WearPlate),clampMetal=mat(0x554d46,CastBronze);

void seawallBench(Mesh &m,V center,float length){
    int pieces=ceilf(length/1.94f);
    float bay=length/pieces;
    auto frame=m.place(Frame(center));
    for(int i=0;i<pieces;i++){
        float x=(i-(pieces-1)*.5f)*bay;
        m.bevel({x,0,.116f},{bay-.006f,.562f,.254f},.012f,tint(rim,.944f+.083f*random01(56+i)));
        for(int j=-1;j<=1;j++){
            V p{x+bay*j/3,0,.242f};
            for(int side:{-1,1}){
                m.bevel(p+north*(side*.233f),{.045f,.126f,.019f},.006f,clampMetal);
                m.block(p+north*(side*.287f)-up*.043f,{.042f,.015f,.082f},clampMetal);
            }
        }
    }
}

// The heavy concrete balusters north of Howard give way to the thin,
// horizontal stainless railing on the breakwater itself.
void howardWall(World &world){
    constexpr float length=1144.f-1029.f;
    constexpr int count=42;
    constexpr float pitch=length/count;
    U id=world.create();
    Mesh &m=world.parts[id];
    m.bevel({0,0,.988f},{pitch,.163f,.117f},.013f,rim);
    m.bevel({0,0,.361f},{pitch,.124f,.133f},.008f,soffit);
    m.bevel({pitch*.5f,0,.593f},{.206f,.223f,.911f},.009f,rim);
    for(int i=-5;i<=5;i++){
        float x=.231f*i;
        m.bevel({x,0,.691f},{.086f,.116f,.561f},.006f,tint(soffit,.97f+.09f*random01(i+8)));
    }
    for(int i=0;i<count;i++)world.use(id,frontage(1029+(i+.5f)*pitch,9.663f));
    auto &main=world.set();
    auto wall=main.place(frontage(1029,9.663f));
    seawallBench(main,{-length*.5f,-.392f,0},length);
    for(int i:{0,8,24,38}){
        V p{-i*pitch,-.15f,.61f};
        main.bevel(p,{.306f,.107f,.806f},.015f,gray);
        for(float sign:{-1.f,1.f})
            main.pipe(p+V(0,-.061f,.317f*sign),p+V(0,-.067f,.317f*sign),.022f,grate);
    }
}

void cableRail(Mesh &m,V a,V b,float height=1.105f){
    float span=length(b-a);
    int n=max(1,int(ceilf(span/2.289f)));
    V x=unit(b-a),y=cross(up,x);
    for(int j=0;j<=n;j++){
        V foot=mix(a,b,float(j)/n);
        m.beam(foot,foot+up*height,.078f,.045f,gray,y);
        m.pipe(foot,foot+up*.084f,.11f,gray,8);
        m.pipe(foot+up*(height-.075f),foot+up*height,.049f,steel,8);
    }
    m.pipe(a+up*height,b+up*height,.045f,steel,12);
    for(int j=1;j<10;j++){
        V h=up*(height*j*.1f);
        m.pipe(a+h,b+h,j==1?.022f:.012f,gray,5,false);
    }
}

void caisson(Mesh &m,V center,float r=.327f){
    m.pipe(center-up*.41f,center-up*4.94f,r,soffit,12);
    m.pipe(center-up*2.751f,center-up*4.64f,r+.016f,wet,12);
    m.pipe(center-up*.761f,center-up*1.108f,r+.136f,soffit,12);
}
void pier14(World &world){
    auto &m=world.set();
    {
        auto terrace=m.place(frontage(1150.81f,18.91f));
        m.block({0,7.753f,-.583f},{10.414f,15.649f,.918f},soffit);
        m.bevel({0,7.752f,-.101f},{10.556f,15.935f,.179f},.014f,deck);
        for(int d:{-1,1}){
            V p{5.067f*d,0,0},q{5.067f*d,15.393f,0};
            waterfrontRail(m,p,q,true);
            waterfrontRail(m,q,{d*2.287f,15.393f,0},true);
            for(int i=0;i<4;i++)caisson(m,{d*4.267f,1.672f+4.232f*i,0},.371f);
        }
        for(int j=0;j<6;j++)m.block({0,j*2.716f,-.012f},{10.551f,.015f,.009f},grate);
        for(int i=0;i<2;i++){
            V p{(i?1.f:-1.f)*4.126f,5.31f+i*5.574f,.054f};
            m.bevel(p,{.823f,2.51f,.428f},.023f,rim);
        }
        m.bevel({0,-.55f,-.124f},{10.41f,1.494f,.23f},.001f,deck);
    }
    constexpr float length=194.16f,width=4.569f;
    constexpr int count=42;
    constexpr float pitch=length/count;
    U bay=world.create();
    {
        Mesh &span=world.parts[bay];
        span.bevel({0,pitch*.5f,-.111f},{width,pitch-.005f,.194f},.014f,deck);
        span.block({0,pitch*.5f,-.581f},{width-.179f,pitch,.803f},soffit);
        for(int d:{-1,1}){
            float x=d*(width*.5f-.153f);
            caisson(span,{d*1.612f,.774f,0});
            cableRail(span,{x,0,0},{x,pitch,0});
            span.block({x,pitch*.5f,.045f},{.164f,pitch,.145f},rim);
            span.block({x,.317f,.512f},{.086f,.127f,.277f},grate);
        }
    }
    Frame gate=pierGate();
    for(int i=0;i<count;i++)world.use(bay,gate.local(Frame({0,i*pitch,0})));
    auto axis=m.place(gate);
    for(int side:{-1,1}){
        float x=side*2.032f;
        m.bevel({x,0,2.01f},{.644f,.736f,4.072f},.018f,gray);
        m.block({x,0,3.67f},{.657f,.748f,.037f},rail);
        m.block({x,0,1.228f},{.657f,.748f,.033f},rail);
        m.block({x,0,.168f},{.693f,.768f,.331f},soffit);
        for(int d:{-1,1})
            m.pipe({x+d*.216f,-.387f,.342f},{x+d*.216f,-.387f,3.511f},.014f,steel,7);
        m.block({x*.954f,.446f,1.52f},{.241f,.206f,2.945f},grate);
        for(int i=0;i<14;i++)m.pipe({x*.955f,.631f+i*.108f,.107f},{x*.955f,.631f+i*.108f,2.67f},.017f,rail,6);
        for(float h:{.103f,2.573f,2.672f})m.beam({x*.955f,.531f,h},{x*.955f,2.107f,h},.047f,.041f,rail);
    }
    m.bevel({0,0,3.699f},{4.747f,.778f,.779f},.028f,gray);
    m.block({0,-.004f,3.332f},{4.649f,.798f,.101f},rail);
    for(int d:{-1,1}){
        lettering(m,{0,-d*.403f,3.729f},d*east,up,"PIER 14",.313f,grate,1.611f,.842f,3.617f,.021f);
        for(float x:{-1.57f,1.57f})m.block({x,-d*.39f,3.73f},{.012f,.034f,.681f},rail);
    }
    for(float y:{18.51f,49.4f,85.13f,116.27f,147.71f,183.11f}){
        V center{1.262f,y,.486f};
        m.pipe(center-up*.538f,center,.121f,steel,10);
        m.oval(center,{.453f,.327f,.096f},steel,16);
        m.oval(center+V(.27f,0,.173f),{.083f,.303f,.23f},steel,16);
    }
    m.pipe({0,length,-.866f},{0,length,-.022f},4.103f,deck,32);
    for(int j=0;j<25;j++) {
        float a=(j-12.5f)*.207f;
        cableRail(m,V(0,length,0)+bearing(a)*3.827f,V(0,length,0)+bearing(a+.207f)*3.827f);
    }
}

void ramp(Mesh &m,V a,V b,float w){
    V across=unit(cross(b-a,up));
    m.beam(a-up*.211f,b-up*.211f,w,.391f,gray);
    int n=ceilf(length(a-b)/2.32f);
    for(int sign:{-1,1}){
        V p=a+across*(sign*w*.5f),q=b+across*(sign*w*.5f);
        for(float h:{.027f,1.43f})
            m.beam(p+up*h,q+up*h,.169f,.166f,pale);
        for(float h:{.266f,.471f,.646f,.851f,1.056f})
            m.pipe(p+up*h,q+up*h,.023f,steel,5);
        for(int k=0;k<n;k++){
            V u=mix(p,q,float(k)/n)+up*(k%2?.045f:1.402f);
            V v=mix(p,q,float(k+1)/n)+up*(k%2?1.402f:.045f);
            m.beam(u,v,.151f,.144f,paint,across);
        }
    }
}

void coveredLanding(Mesh &m,int gate){
    auto landingFrame=m.place(landing(gate));
    m.block({0,0,-.86f},{8.689f,9.41f,1.71f},soffit);
    for(float x:{-3.f,3.f})caisson(m,{x,0,0});
    ramp(m,{0,3.142f,.112f},{0,46.831f,-1.083f},4.11f);
    m.bevel({0,65.629f,-2.162f},{7.156f,41.872f,2.147f},.174f,gray);
    for(int side:{-1,1}){
        for(int i=0;i<12;i++){
            V p{side*3.421f,46.14f+3.464f*i,-1.154f};
            m.pipe(p,p+up*3.512f,.086f,pale,10);
            m.pipe(p+up*3.076f,p+up*3.328f,.142f,gray,10);
            m.beam(p+up*3.382f,p+V(-side*.962f,0,4.02f),.081f,.096f,pale);
            if(i%3==0){
                m.pipe(p-up*3.433f,p+up*5.779f,.266f,gray);
                m.cone(p+up*5.662f,p+up*6.31f,.311f,.106f,paint);
            }
            if(i==11)continue;
            m.beam(p+up*3.48f,p+V(0,3.464f,3.48f),.166f,.219f,paint);
            if(i%3!=1)cableRail(m,p,p+north*3.464f);
        }
        for(int i=0;i<8;i++)m.block({3.563f*side,47.f+i*5.234f,-2.18f},{.288f,1.076f,2.174f},dark);
    }
    for(int i=0;i<11;i++){
        m.patch(22,6,whiteSail,[&](float a,float b){
            return V((a-.5f)*7.717f,46.139f+(b+i)*3.464f,2.236f+1.317f*sinf(pi*a)-.116f*sinf(pi*b));
        });
    }
    m.bevel({0,.314f,2.126f},{4.066f,3.112f,4.281f},.045f,paint);
    m.block({0,.307f,2.523f},{4.164f,3.197f,1.438f},glass);
    for(int j=-2;j<=2;j++)
        m.block({j*.945f,-1.31f,2.516f},{.083f,.18f,1.594f},sash);
    m.bevel({0,.29f,4.264f},{5.299f,4.37f,.337f},.037f,gray);
    string letter(1,"GFE"[gate]);
    for(int sign:{-1,1}){
        m.block({sign*2.127f,.182f,2.1f},{.079f,2.189f,2.147f},gateBlue);
        lettering(m,{sign*2.182f,.182f,2.108f},north*sign,up,letter,1.378f,pale);
    }
}
void ferryApron(Mesh &m){
    // Eastway walkway between the terminal gates. The outer sections
    // cant out beyond the old seawall.
    for(int i=0;i<=2;i++){
        coveredLanding(m,i);
        if(i==2)break;
        Frame f=landing(i),g=landing(i+1);
        V a=f.p,b=g.p,across=unit(cross(b-a,up));
        m.beam(a-up*.54f,b-up*.54f,8.601f,1.044f,soffit);
        m.beam(a+up*.018f,b+up*.018f,8.704f,.092f,deck);
        for(int k=0;k<9;k++){
            V p=mix(a,b,(k+.5f)/9.f);
            caisson(m,p);
            for(int side:{-1,1})m.pipe(p+across*(side*2.085f),p+up*4.579f,.099f,steel);
        }
        for(int side:{-1,1}){
            V p=a+side*across*4.212f,q=b+side*across*4.212f;
            cableRail(m,p+unit(b-a)*4.147f,q-unit(b-a)*4.147f);
        }
        m.beam(a+up*4.743f,b+up*4.743f,6.392f,.241f,gray);
    }
    auto walk=m.place(frontage(1194.08f,19.01f));
    ramp(m,{0,.071f,.244f},{0,36.114f,.175f},2.91f);
    for(int side:{-1,1}){
        V p{side*2.33f,2.097f,0};
        m.pipe(p-up*4.763f,p+up*1.737f,.37f,pale);
        m.cone(p+up*1.727f,p+up*2.098f,.383f,.032f,paint);
    }
}
void seats(Mesh &m){
    auto apron=m.place(frontage(1177.61f,12.899f));
    for(int j=0;j<7;j++){
        V p{j*3.86f-11.59f,0,.192f};
        m.bevel(p,{2.799f,1.48f,.444f},.018f,tint(rim,.89f+.11f*random01(j*741)));
        for(int d:{-1,1}){
            for(float x:{-1.071f,.187f,1.139f}){
                V face=p+V(x,d*.734f,.218f);
                m.block(face,{.043f,.048f,.042f},clampMetal);
                m.block(face-north*(d*.054f),{.045f,.106f,.021f},clampMetal);
            }
        }
    }
    seawallBench(m,{10.631f,-3.284f,0},10.718f);
    seawallBench(m,{-9.47f,-3.284f,0},9.1f);
    for(float x:{-28.61f,15.32f}){
        V post{x,3.234f,0};
        m.pipe(post,post+up*3.641f,.086f,gray);
        m.pipe(post+up*3.284f,post+up*3.382f,.192f,gray);
        m.oval(post+up*3.593f,{.155f,.155f,.272f},pale);
    }
}
}
void ferryTerminal(World &world){
    howardWall(world);
    pier14(world);
    ferryApron(world.set());
    seats(world.set());
}
}
