#include "pier40.hpp"

namespace {
using namespace pier40;
const Mat white=mat(0xf1eddf,Enamel),navy=mat(0x1f3773,Enamel),black=mat(0x231f1e,Rubber);
const Mat steel=mat(0xc0c3c3,Galvanized),chrome=mat(0xc2c4c3,Metal),brass=mat(0xd2ac58,Brass);
const Mat walnut=mat(0x845031,WeatheredBench),oak=mat(0xab6c40,WeatheredBench);
const Mat red=mat(0xa82932,Sail),blue=mat(0x222c69,Sail),linen=mat(0xf5eddc,Sail);
const Mat gold=mat(0xf3ba35,Sail),orange=mat(0xc45432,Sail),dark=mat(0x201b23,Sail);

void bunting(Mesh &m,V center){
    auto scallop=m.place(scaled(center,V(1.014f,1,.976f)));
    float boundary[]={.011f,.128f,.219f,.367f,.46f,.576f};
    Mat stripe[]={red,linen,blue,linen,red};
    for(int i=0;i<5;i++){
        m.patch(86,6,stripe[i],[&](float u,float v){
            float a=u*pi,r=mix(boundary[i],boundary[i+1],v);
            float pleat=r*.038f*sinf(31.f*a)+.047f*sinf(a)*cosf(2*a);
            return V(r*cosf(a),-.051f+pleat,-.764f*r*sinf(a)*(1.f+.053f*sinf(12*a)));
        });
    }
    for(int i=0;i<7;i++) {
        float a=pi*(i+.5f)/7.f;
        V p{.298f*cosf(a),-.079f+.047f*sinf(a)*cosf(2*a),-.228f*sinf(a)};
        for(int j=0;j<5;j++){
            float t=j*tau/5;
            m.triangle(p+V(.032f*sinf(t),0,.032f*cosf(t)),
                       p+V(.013f*sinf(t+1.62f),0,.013f*cosf(t+1.62f)),
                       p+V(.013f*sinf(t-1.62f),0,.013f*cosf(t-1.62f)),linen);
        }
    }
}

// The zinc rail doubles as an outdoor drinks counter with a timber ledge.
void counter(Mesh &m,V a,V b,int flags,int scallops=0,bool continued=false) {
    float len=length(b-a);
    auto frame=m.place(Frame(a,unit(b-a),unit(cross(up,b-a)),up));
    int panels=ceilf(len/1.861f);
    for(int i=continued?1:0;i<=panels;i++){
        V p=east*(i*len/panels);
        m.bevel(p+up*.538f,{.046f,.063f,1.076f},.004f,steel);
        m.bevel(p+up*.013f,{.089f,.38f,.026f},.006f,steel);
        m.bevel(p+up*.063f,{.062f,.077f,.098f},.004f,chrome);
        m.block(p+up*1.079f,{.065f,.276f,.04f},steel);
        for(int d:{-1,1}){
            m.beam(p+up*.959f,p+up*1.073f+north*(d*.13f),.02f,.027f,chrome);
            m.pipe(p+north*(.174f*d)+up*.025f,p+north*(.174f*d)+up*.034f,.014f,chrome,6);
        }
    }
    for(float h:{.202f,.807f,1.032f})m.bevel({len*.5f,0,h},{len,.043f,.036f},.005f,steel);
    for(int panel=0;panel<panels;panel++){
        float w=len/panels;
        V seat{w*(panel+.5f),.01f,1.113f};
        m.bevel(seat,{w-.004f,.253f,.039f},.005f,tint(oak,1.09f+.066f*sinf(panel*4.71f)),2);
        for(int d:{-1,1})for(int k:{-1,1}){
            V screw=seat+V((w*.5f-.034f)*d,.084f*k,.019f);
            m.pipe(screw,screw+up*.002f,.007f,chrome,6);
        }
    }
    for(int i=0;i<flags;i++) {
        V p{len*(i+.5f)/flags,-.101f,1.069f};
        V wide=east*(len*(.392f+.031f*sinf(i*3.413f))/flags);
        V tip=p-up*(.246f+.026f*sinf(2.13f*i))+north*(.034f*cosf(i*.61f)-.018f)
              +east*(.031f*sinf(i*.846f));
        Mat flag=i%2?mat(0x4770aa,Sail):mat(0xd36438,Sail);
        m.triangle(p-wide,p-north*.012f,tip,flag);
        m.triangle(p-north*.012f,p+wide,tip,tint(flag,.921f));
        m.pipe(p+V(0,-.018f,-.078f),p+V(0,-.022f,-.078f),.063f,i%2?gold:linen,16);
        lettering(m,p+V(0,-.024f,-.081f),east,up,i%2?"BAY":"SF",.045f,i%2?blue:black,1.737f);
        for(int j=0;j<3;j++)
            m.plane(p+V(0,-.025f,-.16f-j*.017f),east*(.068f-.014f*j),up*.008f,linen);
    }
    for(int i=0;i<scallops;i++) {
        float start=continued?.757f:len-3.154f;
        V pos{start+1.232f*i,-.063f,.824f+.024f*sinf(i*1.46f)};
        auto tie=m.place(turn(pos,north,.043f*sinf(i*4.05f)));
        bunting(m,{});
    }
}

void picnic(Mesh &m,V p,Seed &s){
    auto table=m.place(spin(p,s.around(.052f)));
    for(int i=-2;i<=2;i++)
        m.bevel({0,.152f*i,.763f},{1.917f,.148f,.051f},.006f,tint(oak,s.range(.735f,1.115f)));
    for(int d:{-1,1}){
        m.bevel({0,.612f*d,.448f},{1.944f,.281f,.053f},.007f,tint(walnut,s.range(.92f,1.19f)));
        for(int sign:{-1,1}){
            float x=.713f*d;
            m.beam({x,.126f*sign,.739f},{x,.587f*sign,.019f},.085f,.137f,walnut,up,.004f);
            m.pipe({x,.611f*sign,.474f},{x,.611f*sign,.479f},.018f,steel,7);
        }
        m.block({.711f*d,0,.374f},{.112f,1.559f,.113f},walnut);
        m.block({.711f*d,0,.699f},{.082f,.767f,.107f},walnut);
    }
    for(int k=0;k<3;k++){
        V cup{s.around(.77f),s.around(.247f),.789f};
        m.cone(cup,cup+up*.136f,.036f,.054f,s.chance(.6f)?white:orange,10);
        m.ring(cup+up*.135f,up,.054f,.004f,white,11,4);
        m.pipe(cup+up*.133f,cup+up*.1366f,.049f,mat(0x723821,Glass));
    }
}

void stringLights(Mesh &m,V a,V b){
    auto wire=[&](float t){return mix(a,b,t)-up*(1.629f*t*(1-t));};
    for(int j=0;j<13;j++){
        V p=wire(j/13.f),q=wire((j+1)/13.f);
        m.pipe(p,q,.009f,black,5,false);
        m.pipe(p,p-up*.07f,.023f,black,7);
        m.oval(p-up*.102f,{.037f,.037f,.061f},mat(0xe6e1c7,Glass),7,4);
    }
}
void deck(Mesh &m){
    Seed s(474122);
    m.block({-3.349f,2.519f,.055f},{6.553f,6.452f,.117f},mat(0x544039,Timber));
    for(int i=0;i<43;i++){
        V p{-3.347f,-.613f+i*.149f,deckTop-.022f};
        m.block(p,{6.566f,.146f,.044f},tint(oak,s.range(.713f,.947f)));
    }
    for(V p:picnicTables)picnic(m,p,s);
    for(auto [a,b]:vector<pair<V,V>>{{{-6.63f,-.693f,0},{-6.63f,5.73f,0}},
            {{-6.64f,5.734f,0},{-.178f,5.734f,0}},{{-6.633f,-.684f,0},{-2.17f,-.684f,0}}}){
        for(int i=0;i<=4;i++) {
            V p=mix(a,b,i/4.f);
            m.beam(p,p+up*1.189f,.092f,.092f,walnut);
        }
        for(float h:{.331f,.583f,.842f,1.113f})
            m.beam(a+up*h,b+up*h,.061f,.166f,tint(walnut,s.range(.841f,1.189f)),up,.007f);
    }
    for(float y:{-.679f,5.722f}) {
        V post{-6.625f,y,0};
        m.beam(post,post+up*3.141f,.114f,.115f,walnut);
        stringLights(m,post+up*3.074f,{0,y+.66f,3.062f});
    }
    stringLights(m,{-6.625f,-.679f,3.084f},{-6.625f,5.722f,3.089f});
    // The two power cabinets and a loose crowd barrier sit just off the deck.
    for(int i=0;i<2;i++){
        auto base=m.place(spin(i?V(-4.658f,-2.769f,0):V(-5.422f,-1.817f,0),-pi*.5f));
        V p;
        float w=i?.471f:1.247f,h=i?1.031f:1.304f;
        m.bevel({0,0,.046f},{w+.079f,.597f,.092f},.009f,mat(0x8c857c,Aggregate));
        m.bevel(p+up*(h*.5f),{w,.488f,h},.019f,mat(0xcac8bc,Enamel));
        m.bevel(p+up*h,{w+.057f,.53f,.063f},.009f,white);
        m.block(p-north*.25f+up*(.616f*h),{w-.062f,.018f,.681f*h},mat(0xc6c6bd,Enamel));
        for(int d:{-1,1}){
            for(int j=0;j<7;j++){
                m.block({w*.225f*d,-.254f,.187f+j*.023f},{w*.271f,.019f,.012f},steel);
            }
            m.bevel({w*.483f*d,-.261f,.559f},{.028f,.027f,.077f},.005f,chrome);
        }
        m.pipe({.063f,-.263f,.673f},{.063f,-.293f,.673f},.026f,black,10);
        for(float z:{.242f,h-.151f}){
            m.block({-.247f*w,-.265f,z},{w*.315f,.014f,.023f},steel);
            m.pipe({.391f*w,-.271f,z-.049f},{.391f*w,-.271f,z+.049f},.011f,chrome,8);
        }
        for(int j=0;j<6;j++){
            V vent{0,.248f,.189f+j*.029f};
            m.block(vent,{w*.696f,.014f,.022f},dark);
            m.bevel(vent+up*.006f+north*.008f,{w*.713f,.024f,.014f},.003f,steel);
        }
        m.block({.124f*w,.248f,h-.246f},{.137f,.015f,.083f},black);
        m.block({.124f*w,.258f,h-.239f},{.119f,.007f,.057f},linen);
    }
    auto fence=m.place(spin({-7.244f,1.497f,0},1.616f));
    for(int j=-7;j<=7;j++){
        V p=east*(.121f*j);
        m.pipe(p+up*.186f,p+up*.996f,.013f,steel,6);
    }
    for(float h:{.193f,.978f})m.pipe({-.868f,0,h},{.868f,0,h},.022f,steel,7);
    for(int d:{-1,1}){
        V p=east*(.727f*d);
        m.pipe(p,p+up*.218f,.021f,steel,6);
        m.pipe(p-north*.31f+up*.021f,p+north*.31f+up*.021f,.022f,steel,6);
        V cap=p+east*(.137f*d)+up*.856f;
        m.bend(cap+up*.134f-east*(d*.09f),cap+up*.134f,cap,.023f,steel);
        m.pipe(cap,cap-up*.636f,.024f,steel);
    }
    // A hired kick scooter leaning against the loose barrier.
    {
        auto scooter=m.place(spin({-.047f,.299f,0},-.281f));
        Mat mint=mat(0x73c534,Enamel);
        for(int side:{-1,1}){
            V axle{side*.454f,0,.129f};
            m.ring(axle,north,.095f,.033f,black,24,8);
            m.pipe(axle-north*.036f,axle+north*.036f,.073f,chrome,14);
            m.pipe(axle-north*.051f,axle+north*.051f,.042f,black,11);
        }
        m.bevel({-.061f,0,.117f},{.671f,.178f,.089f},.026f,white);
        m.bevel({-.061f,0,.166f},{.636f,.163f,.017f},.006f,black);
        V base{.399f,0,.319f},handle{.275f,-.083f,1.196f};
        m.beam({.193f,0,.123f},base,.093f,.079f,white);
        for(int d:{-1,1}){
            V y=north*(.055f*d);
            m.beam(V(.454f,0,.128f)+y,base+y,.026f,.044f,steel);
            m.beam(V(-.454f,0,.128f)+y,V(-.305f,0,.107f)+y,.027f,.043f,white);
        }
        m.pipe(base,handle,.039f,mint);
        m.pipe(base,mix(base,handle,.36f),.044f,white);
        m.pipe(handle-north*.291f,handle+north*.291f,.019f,steel,8);
        for(int side:{-1,1}){
            m.pipe(handle+north*(side*.164f),handle+north*(side*.287f),.024f,black);
        }
        m.bevel(handle+up*.012f,{.129f,.114f,.078f},.017f,black);
        m.bend(handle-north*.137f,base-east*.369f,base,.008f,black,14,5);
        m.pipe({-.096f,.069f,.103f},{-.17f,.206f,.011f},.012f,black);
    }
}

void sandwichBoard(Mesh &m,V origin,float angle,bool pale){
    auto stand=m.place(spin(origin,angle));
    Mat paint=pale?white:mat(0x2e2c29,Enamel);
    Mat pen=pale?navy:white;
    for(int d:{-1,1}){
        auto panel=m.place(spin({0,0,1.093f},d>0?0:pi).local(pitch({},-.331f)));
        m.bevel({0,0,-.528f},{.663f,.061f,1.016f},.028f,paint);
        for(int k:{-1,1})m.bevel({k*.294f,0,-1.028f},{.079f,.069f,.257f},.011f,paint);
        m.bevel({0,-.031f,-.544f},{.592f,.017f,.789f},.006f,pale?mat(0xa0cee4,Enamel):black);
        lettering(m,{0,-.047f,-.284f},east,up,pale?"BOAT":"JAVA",.093f,pen,1.994f);
        lettering(m,{0,-.047f,-.428f},east,up,pale?"TOURS":"HOUSE",.113f,pen,1.941f);
        if(pale){
            Mat bay=mat(0x246e92,Letter),cloud=mat(0xefede3,Letter);
            m.plane({0,-.046f,-.643f},east*.524f,up*.213f,bay);
            m.plane({0,-.048f,-.581f},east*.524f,up*.089f,mat(0xd9ab70,Letter));
            for(float x:{-.148f,.131f}) {
                V mast{x,-.054f,-.682f};
                m.triangle(mast,mast+up*.133f,mast+east*.076f,cloud);
                m.plane(mast-up*.015f,east*.164f,up*.021f,navy);
            }
            lettering(m,{0,-.048f,-.822f},east,up,"PIER 40",.066f,navy,1.872f);
        }else{
            for(int i=0;i<3;i++) {
                const char* lines[]={"BURGERS","ON TAP","OPEN"};
                lettering(m,{0,-.048f,-.581f-.105f*i},east,up,lines[i],.051f,i%2?orange:pen,1.54f);
            }
        }
    }
    m.pipe({-.315f,0,1.077f},{.315f,0,1.077f},.034f,paint);
}

void sportsFlag(Mesh &m,int id,float time){
    V bracket{5.924f+1.572f*id,-.18f,3.324f};
    V pole=unit(V(.107f*(id-1),-1,.762f));
    V tip=bracket+pole*1.737f;
    m.bevel(bracket,{.171f,.248f,.133f},.021f,steel);
    m.pipe(bracket,tip,.019f,chrome,8);
    m.ball(tip,.044f,brass,9);
    V normal=unit(cross(pole,V(.108f,-.331f,-.856f)));
    float gust=.5f+.5f*sinf(time*2.193f+id*1.343f+.54f*sinf(time*3.48f));
    float drape=.15f+.53f*(1.f-gust);
    auto panel=[&](float u,float v){
        float phase=7.35f*u-4.313f*time+id*2.01f+.991f*v;
        float wave=.126f*sinf(phase)+.069f*sinf(phase*2.17f-1.6f*v);
        wave+=.028f*sinf(12.8f*v+5.7f*time+3.7f*u);
        V drop{.063f+.21f*sinf(time*1.23f+id),-.13f-.199f*gust-.132f*sinf(phase),
               -.886f-.063f*cosf(phase)};
        drop+=pole*(.074f*sinf(phase+2.f*v)+.068f*id);
        float furl=drape*(1.f-cosf(v*4.529f))*.291f;
        V fold=normal*(wave*(.61f+.41f*gust)+furl)+north*(.221f*drape*sinf(v*4.83f));
        return tip-pole*(.173f+v*.768f)+u*(drop+fold);
    };
    Mat base=id==1?blue:id==2?orange:red;
    m.patch(17,10,base,panel);
    for(float h:{.019f,.939f}){
        m.patch(17,1,id==1?gold:dark,[&](float u,float v){
            return panel(u,h+.036f*v)+normal*.004f;
        });
    }
    for(int d:{-1,1}){
        m.patch(25,3,id==1?gold:linen,[&](float u,float v){
            float r=.226f+.051f*v;
            return panel(.492f+r*cosf(u*tau),.491f+r*sinf(u*tau))+normal*(.008f*d);
        });
        // Small pennant devices sewn into the cloth. Keep each chord on the
        // same wave as the field while it folds back around the pole.
        auto stripe=[&](float x0,float y0,float x1,float y1,float width,Mat dye){
            float len=hypotf(y1-y0,x1-x0);
            m.patch(8,2,dye,[&](float u,float v){
                float w=(v-.5f)*width/len;
                return panel(mix(x0,x1,u)+(y1-y0)*w,mix(y0,y1,u)-(x1-x0)*w)+normal*(.012f*d);
            });
        };
        if(id==1){
            stripe(.577f,.299f,.363f,.486f,.041f,gold);
            stripe(.366f,.486f,.534f,.604f,.034f,gold);
            stripe(.545f,.364f,.547f,.691f,.036f,gold);
            for(int i=0;i<4;i++)stripe(.492f,.403f+.064f*i,.389f,.413f+.064f*i,.014f,gold);
        }else if(id==0){
            stripe(.384f,.648f,.342f,.412f,.041f,linen);
            stripe(.342f,.412f,.494f,.374f,.046f,linen);
            stripe(.494f,.374f,.508f,.611f,.043f,linen);
            stripe(.508f,.611f,.652f,.567f,.041f,linen);
            stripe(.652f,.567f,.628f,.346f,.048f,linen);
        }else{
            for(int i=0;i<8;i++){
                float t=i*tau/8.f;
                stripe(.511f+.078f*cosf(t),.494f+.078f*sinf(t),
                       .511f+.181f*cosf(t),.494f+.181f*sinf(t),.047f,dark);
            }
        }
    }
}

void starsAndStripes(Mesh &m,float t){
    V pole{2.578f,5.176f,5.994f};
    auto point=[&](float u,float v){
        float wave=.139f*sinf(7.24f*u+1.63f*v-5.141f*t)+.062f*sinf(18.1f*u-8.9f*t-.31f*v);
        return pole+V(1.102f*u+.061f*u*wave,-.431f*u+u*wave,-v*.62f-.218f*u+.499f*u*wave);
    };
    for(int i=0;i<13;i++){
        m.patch(17,2,i%2?linen:red,[&](float u,float v){
            return point(i<7?.412f+.588f*u:u,(v+i)/13);
        });
    }
    m.patch(12,8,blue,[&](float u,float v){return point(.412f*u,v*7.f/13);});
    for(int j=0;j<9;j++)for(int i=0;i<6-j%2;i++){
        float x=(i+.5f+.5f*(j%2))*.06866f,y=(j+.5f)*.0589f;
        for(int d:{-1,1})m.plane(point(x,y)+V(.001f*d,.006f*d,0),V(.024f,-.009f,0),up*.025f,linen);
    }
}
}
void cafePatio(Mesh &m){
    sandwichBoard(m,wharf::roadPoint(1.248f,-314.341f,quay+.002f),-.501f,true);
    auto patio=m.place(barWall());
    deck(m);
    V railLeft{-4.746f,-3.54f,0},corner{2.778f,-3.851f,0},railRight{6.522f,-2.328f,0};
    counter(m,railLeft,corner,19,3);
    counter(m,corner,railRight,10,1,true);
    counter(m,railRight,{6.522f,-.222f,0},5,0,true);
    counter(m,{6.522f,-.222f,0},{8.474f,-.222f,0},6,0,true);
    // Standing tables fill the gap between the patio and the bar.
    for(float x:{-3.488f,-2.016f,-.141f,1.348f,2.936f,4.39f}){
        V p{x,x>3.f?-1.634f:-2.132f,0};
        m.pipe(p+up*.046f,p+up*.881f,.049f,steel);
        for(int d=0;d<4;d++)m.beam(p+up*.071f,p+bearing(d*pi*.5f)*.36f+up*.019f,.054f,.041f,steel);
        m.bevel(p+up*.911f,{.694f,.699f,.051f},.013f,steel);
        m.bevel(p+up*.94f,{.663f,.669f,.014f},.005f,mat(0xadaca2,Metal));
    }
    sandwichBoard(m,{7.842f,-2.427f,0},-.351f,false);
    sandwichBoard(m,{-11.365f,-1.96f,0},-1.031f,true);
}
void harborFlags(Mesh &m,float t){
    auto site=m.place(barWall());
    for(int i=0;i<3;i++)sportsFlag(m,i,t);
    starsAndStripes(m,t);
}
