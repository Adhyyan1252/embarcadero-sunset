#include "facades.hpp"
#include "quayside.hpp"
#include "vehicles.hpp"

namespace waterfront {
namespace {
using namespace wharf;
const Mat plaster=mat(0xe9e3d2,Limewash),ledge=mat(0xd3c7b0,CutStone);
const Mat green=mat(0x435043,Enamel),white=mat(0xe6e5de,Enamel);
const Mat doorRed=mat(0x922c22,Enamel),fireLane=mat(0xbe3734,Striping);
const Mat galvanized=mat(0xb6b4a8,Galvanized),paving=mat(0xaba192,Aggregate);
const Mat roofTile=mat(0x9d5035,ClayRoof),iron=mat(0x424546,Metal);
constexpr float width=21.42f,depth=14.18f;
Frame house(){return stall(688.46f,24.61f,-19.1f*deg);}

// The projecting eaves wrap a shallow, hipped clay tile roof.
void tileHip(Mesh &m){
    constexpr float w=width*.5f+1.18f,d=depth*.5f+1.18f;
    constexpr float z=9.832f;
    auto local=m.place(Frame({0,depth*.5f,z}));
    m.block({0,0,-.17f},{2*w,2*d,.262f},green);
    m.block({0,0,-.087f},{2*w+.084f,2*d+.084f,.108f},ledge);
    m.block({0,0,-.41f},{width+.562f,depth+.562f,.308f},ledge);
    m.block({0,0,-.61f},{width+.287f,depth+.287f,.115f},green);
    V peak{w-d,0,2.079f};
    for(int i:{-1,1}){
        V crest{i*peak.x,0,peak.z},a{w*i,-d,0},b{w*i,d,0};
        m.triangle(a,b,crest,roofTile);
        m.face({-w,i*d,0},{w,i*d,0},peak,{-peak.x,0,peak.z},roofTile);
        for(auto p:{a,b})m.pipe(p,crest,.121f,tint(roofTile,1.18f),10);
        for(int k=-14;k<=14;k++){
            float x=k*.773f;
            m.beam({x,i*(d-1.19f),-1.004f},{x,i*(d-.271f),-.236f},.121f,.142f,green);
            m.block({x,i*(d-.58f),-.339f},{.157f,1.106f,.199f},green);
        }
        for(int k=-8;k<=8;k++){
            float y=k*.826f;
            m.beam({i*(w-1.21f),y,-.982f},{i*(w-.242f),y,-.257f},.12f,.142f,green);
        }
        for(int k=-45;k<=45;k++){
            float x=.254f*k;
            float f=min(1.f,(w-abs(x))/d);
            m.pipe({x,d*i,0},{x,d*i*(1-f),peak.z*f},.052f,tint(roofTile,1.112f),5);
            if(abs(x)<d)m.pipe({w*i,x,0},{i*(w-d+abs(x)),x,peak.z*(1-abs(x)/d)},.052f,roofTile,5);
        }
    }
    m.pipe(peak,{-peak.x,0,peak.z},.143f,tint(roofTile,1.23f),14);
    m.pipe({6.435f,-1.58f,1.03f},{6.435f,-1.58f,3.02f},.155f,iron);
}
void bayDoor(Mesh &m,float x){
    auto bay=m.place(Frame({x,0,0}));
    m.block({0,-.031f,2.214f},{3.62f,.107f,4.45f},iron);
    for(int i:{-1,1}){
        float a=i*.828f;
        m.block({a,-.104f,2.106f},{1.642f,.073f,4.21f},doorRed);
        for(int k=0;k<4;k++){
            for(int j:{-1,1})m.plane({a+j*.36f,-.151f,1.977f+.544f*k},east*.651f,up*.488f,glass);
        }
        for(int k=0;k<3;k++)
            m.bevel({a,-.182f,.359f+.444f*k},{1.39f,.043f,.333f},.014f,tint(doorRed,.795f));
        m.block({1.848f*i,-.108f,2.35f},{.26f,.256f,4.7f},ledge);
        m.pipe({i*.119f,-.197f,1.059f},{i*.119f,-.197f,1.398f},.029f,galvanized);
    }
    m.bevel({0,-.11f,4.59f},{4.186f,.339f,.257f},.024f,ledge);
}
void stationFacade(Mesh &m){
    auto at=m.place(house());
    Seed s(1546);
    m.block({0,depth*.5f,4.67f},{width,depth,9.426f},plaster);
    m.block({0,depth*.5f,.319f},{width+.134f,depth+.134f,.74f},ledge);
    m.block({0,depth*.5f,5.39f},{width+.095f,depth+.095f,.122f},tint(ledge,1.13f));
    tileHip(m);
    constexpr float gap=3.049f;
    for(int i=-3;i<=3;i++){
        bool center=abs(i)<2;
        float x=i*gap;
        ::frontage::glazing(m,{x,-.025f,7.361f},center?1.86f:1.49f,1.938f,2,green,s);
        if(!center)::frontage::glazing(m,{x,-.028f,2.675f},1.32f,2.702f,2,green,s);
    }
    for(int side:{-1,1}){
        auto view=m.place(spin({side*width*.5f,depth*.5f,0},side*.5f*pi));
        for(float v:{-4.893f,-.107f,4.893f}){
            ::frontage::glazing(m,{v,-.026f,7.378f},1.512f,1.854f,2,green,s);
            ::frontage::glazing(m,{v,-.026f,2.811f},1.41f,2.474f,2,green,s);
        }
        m.pipe({6.366f,-.153f,.121f},{6.366f,-.153f,9.75f},.077f,ledge);
    }
    for(int side:{-1,1})bayDoor(m,side*2.081f);
    m.block({0,-.181f,5.221f},{8.787f,.221f,.882f},ledge);
    lettering(m,{0,-.305f,5.231f},east,up,"SAN FRANCISCO FIRE DEPT",.352f,doorRed);
    for(float x:{-4.86f,4.86f}){
        m.block({x,-.137f,3.63f},{.504f,.135f,.63f},doorRed);
        lettering(m,{x,-.219f,3.63f},east,up,"35",.303f,white);
        m.pipe({x,-.058f,4.556f},{x,-.574f,4.556f},.047f,iron);
        m.cone({x,-.534f,4.371f},{x,-.534f,4.581f},.228f,.073f,green);
    }
    m.pipe({-1.708f,-.182f,8.898f},{-1.708f,-4.98f,13.16f},.049f,white);
    m.ball({-1.708f,-4.98f,13.16f},.096f,mat(0xc4924d,Brass));
    m.block({0,-1.74f,.019f},{width+1.57f,4.97f,.077f},paving);
    for(int k=0;k<5;k++)
        m.plane({k*2.91f-3.48f,-8.265f,.002f},east*.118f,north*5.717f,white);
    for(int j:{0,1,3}){
        U id=9643+32*j;
        auto shape=j==0?motors::Utility:j==1?motors::Van:motors::Pickup;
        while(motors::Car(id,true).style!=shape)++id;
        motors::Car car(id,true);
        car.color=mat(j==1?0xd7d6d2:0xe5e4dc,CarPaint);
        auto parked=m.place(spin({j*2.91f-2.025f,-8.272f,-.003f},pi+.011f*j));
        car.model(m,0,1);
        if(j==0){
            m.bevel({0,0,1.872f},{1.1f,.249f,.115f},.036f,doorRed);
            for(int i:{-1,1})
                m.plane({.998f*i,.022f,.844f},north*2.986f,up*.164f,fireLane);
        }
    }
}
void fence(Mesh &m,V p,V q){
    V dir=unit(q-p);
    float distance=length(q-p);
    int posts=int(ceilf(distance/2.64f));
    for(int i=0;i<=posts;i++){
        V b=mix(p,q,float(i)/posts);
        m.block(b+up*1.161f,{.092f,.092f,2.322f},white);
        m.bevel(b+up*2.325f,{.115f,.115f,.04f},.011f,white);
    }
    for(float z:{.214f,1.696f,2.158f})m.beam(p+up*z,q+up*z,.071f,.059f,white);
    for(float y=.134f;y<distance;y+=.126f){
        V b=p+dir*y;
        m.block(b+up*1.149f,{.023f,.023f,2.128f},white);
    }
}

// The newer house floats outboard of the original building, with a
// pair of exposed, sloping truss walkways bridging the tidal gap.
void floatStation(Mesh &m){
    auto place=m.place(stall(680.25f,55.19f,-19.1f*deg));
    const Mat cladding=mat(0x94989a,Panel),rib=mat(0x80828a,Metal);
    m.bevel({0,24.04f,-2.591f},{26.84f,54.81f,3.53f},.129f,paving);
    m.block({0,24.9f,3.526f},{21.4f,46.93f,8.814f},cladding);
    for(int i=0;i<=33;i++){
        float x=-10.632f+.644f*i;
        m.block({x,1.414f,3.549f},{.064f,.057f,8.69f},rib);
    }
    m.plane({0,1.289f,5.422f},east*19.36f,up*3.977f,mat(0x283237,StoreGlass));
    for(int i=0;i<16;i++){
        float z=3.449f+i*.261f;
        m.beam({-9.62f,1.113f,z},{9.62f,1.113f,z},.175f,.076f,galvanized);
    }
    for(int i=0;i<7;i++){
        float x=-8.7f+i*2.9f;
        ::frontage::guard(m,{x,1.37f,-.792f},2.897f,.857f,galvanized,false);
        m.plane({x,1.286f,1.35f},east*2.63f,up*3.66f,glass);
    }
    for(int d:{-1,1}){
        auto f=m.place(spin({10.71f*d,24.9f,0},d*pi*.5f));
        for(int k=0;k<51;k++){
            float x=(k-25)*.916f;
            m.block({x,0,3.509f},{.039f,.055f,8.69f},rib);
            if(k%14<11){
                m.plane({x,-.031f,5.361f},east*.876f,up*1.2f,glass);
                m.plane({x,-.031f,1.217f},east*.876f,up*3.472f,glass);
            }
        }
        m.block({0,-.139f,3.271f},{46.9f,.309f,.182f},iron);
        m.block({0,-.181f,7.92f},{47.32f,.469f,.25f},galvanized);
        for(int k=0;k<4;k++){
            V foot{(k-1.5f)*10.32f,-2.11f,-4.06f};
            m.pipe(foot,foot+up*6.14f,.413f,iron,16);
            m.cone(foot+up*6.14f,foot+up*6.37f,.43f,.117f,white);
        }
        m.block({0,4,8.619f},{13.6f,3.11f,1.248f},rib);
    }
    for(float x:{-9.08f,9.08f}){
        V p{x,-19.616f,.156f},q{x,-2.771f,-.786f};
        m.beam(p,q,2.63f,.239f,galvanized);
        for(int d:{-1,1}){
            V a=p+east*(d*1.227f),b=q+east*(d*1.227f);
            for(float z:{0.f,1.247f})m.beam(a+up*z,b+up*z,.124f,.141f,white);
            for(int i=0;i<10;i++){
                V l=mix(a,b,i*.1f),r=mix(a,b,(i+1)*.1f);
                m.beam(l,r+1.187f*up,.083f,.093f,white);
                m.beam(r,l+1.187f*up,.083f,.093f,white);
            }
        }
    }
}
void apron(Mesh &m){
    Frame ref=frontage(674.57f,13.748f);
    auto at=m.place(ref);
    for(int k=0;k<=18;k++) {
        V p{.09f+1.2f*k,0,0};
        if(k<6 || k>14){
            m.pipe(p-up*.014f,p+up*1.03f,.083f,white,12);
            m.ball(p+up*1.03f,.082f,white);
            m.pipe(p+up*.756f,p+up*.832f,.085f,galvanized);
        }
    }
    for(int i=0;i<3;i++){
        V p{1.079f+1.371f*i,1.625f,.485f};
        m.bevel(p,{1.161f,.413f,1.019f},.093f,paving,3);
        m.block(p-up*.426f,{1.23f,.515f,.146f},ledge);
    }
    for(int i=0;i<6;i++){
        V q{-.228f-1.295f*i,-4.352f,0};
        m.pipe(q,q+up*.85f,.046f,white);
        m.pipe(q+north*.88f,q+north*.88f+up*.85f,.046f,white);
        m.beam(q+up*.83f,q+north*.88f+up*.83f,.083f,.083f,white);
    }
    fence(m,{12,4,0},{12,19.21f,0});
    fence(m,{12,4,0},{4.514f,4,0});
    for(int j=0;j<2;j++){
        V p{5.616f+4.13f*j,5.73f,1.038f};
        m.bevel(p,{1.728f,.828f,2.098f},.028f,galvanized);
        for(float x:{-.42f,.42f})
            m.block(p+V(x,-.435f,0),{.787f,.026f,1.923f},white);
    }
    m.bevel({8.164f,3.93f,.046f},{8.424f,.272f,.162f},.027f,fireLane);
}
}

void fireboatStation(World &world) {
    Mesh &m=world.set();
    stationFacade(m);
    floatStation(m);
    apron(m);
}
void stationFlag(Mesh &m,float t) {
    auto at=m.place(house());
    auto fabric=[&](float u,float v){
        float wind=u*(.227f*sinf(t*4.043f-7.12f*u)+.089f*sinf(t*7.45f-14.8f*u+v*1.9f));
        return V(-1.708f-2.49f*u,-4.98f+.479f*u+wind,13.076f-v*1.432f-u*.504f);
    };
    for(int j=0;j<13;j++){
        Mat ink=j%2?mat(0xf0e9db,Fabric):mat(0xa92c29,Fabric);
        m.patch(17,1,ink,[&](float u,float v){
            return fabric(j<7?.41f+.59f*u:u,(j+v)/13.f);
        });
    }
    m.patch(9,7,mat(0x29345a,Fabric),[&](float u,float v){return fabric(.41f*u,7.f/13*v);});
}
}
