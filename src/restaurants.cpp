#include "quayside.hpp"
#include "facades.hpp"

namespace waterfront {
namespace {
using namespace wharf;
const Mat clay=mat(0x9e523b,Brick),dark=mat(0x302e2c,Enamel);
const Mat reveal=mat(0x504c45,Metal),cap=mat(0xb4a790,Limewash);
const Mat chalk=mat(0xd9cfb7,Limewash),tile=mat(0x826347,Wood);
const Mat stone=mat(0x766955,Granite),steel=mat(0x9c988d,Galvanized);
const Mat blue=mat(0x264979,Enamel),red=mat(0x96311c,Enamel);
const Mat window=mat(0x263330,StoreGlass),slab=mat(0x958d7e,Concrete);
const Mat railGlass=mat(0x717776,SashGlass),fascia=mat(0x4a4846,Panel);

void curtain(Mesh &m,V center,float width,float height,int n,Seed &s){
    auto bay=m.place(Frame(center));
    float pitch=width/n;
    for(int i=0;i<n;i++){
        V p=east*(pitch*(i+.5f)-width*.5f);
        m.plane(p-north*.018f,east*pitch,up*height,tint(window,s.range(.817f,1.242f)));
        m.plane(p+V(0,-.035f,height*.38f),east*pitch,up*(height*.24f),tint(railGlass,s.range(.598f,.813f)));
        if(i%4==0){
            for(int j=0;j<4;j++)m.block(p+V(0,-.059f,height*.44f-.094f*j),
                {pitch-.114f,.055f,.053f},dark);
        }
        m.block(p-east*(pitch*.5f)-north*.059f,{.082f,.149f,height+.109f},dark);
    }
    m.block({width*.5f,-.066f,0},{.082f,.149f,height+.109f},dark);
    for(float v:{-.5f,.041f,.26f,.5f})m.block({0,-.073f,v*height},{width+.142f,.183f,.081f},dark);
    m.block({0,-.086f,-height*.5f-.097f},{width+.206f,.281f,.133f},cap);
}

void diningRoom(Mesh &m,Seed &s){
    // A semicircle of steel-framed windows projects beyond the steps.
    constexpr float r=6.279f;
    constexpr int n=15;
    auto rotunda=m.place(Frame({9.621f,9.31f,0}));
    V summit{0,0,7.844f};
    for(int j=0;j<n;j++){
        float a=pi*j/n,b=pi*(j+1)/n;
        V u{cosf(a),sinf(a),0},v{cosf(b),sinf(b),0};
        V p=r*u,q=r*v;
        m.face(p-up*.09f,q-up*.09f,q+up*4.116f,p+up*4.116f,clay);
        m.beam(p+up*.212f,q+up*.212f,.151f,.477f,cap);
        m.beam(p+up*4.119f,q+up*4.119f,.227f,.166f,cap);
        m.face(p+up*4.157f,q+up*4.157f,q+up*7.514f,p+up*7.514f,tint(window,s.range(.87f,1.17f)));
        m.beam(p+up*4.123f,p+up*7.565f,.155f,.122f,dark);
        for(float h:{4.219f,5.045f,5.931f,6.823f,7.379f})
            m.beam(p+up*h,q+up*h,.159f,.073f,dark);
        m.beam(p+up*7.547f,q+up*7.547f,1.29f,.258f,dark);
        m.beam((r+.566f)*u+up*7.674f,(r+.566f)*v+up*7.674f,.172f,.397f,cap);
        m.triangle(summit,(r+.581f)*u+summit,(r+.581f)*v+summit,slab);
    }
    auto doors=m.place(spin({r*.97f,-.836f,0},pi*.5f));
    ::frontage::glazing(m,{0,-.267f,1.65f},3.662f,3.341f,3,dark,s,true);
}
void stair(Mesh &m) {
    for(int i=0;i<22;i++){
        float x=13.81f-i*.314f,h=.174f*(i+1);
        m.block({x,0,h*.5f},{.318f,2.584f,h},clay);
        m.block({x,.201f,h},{.344f,1.896f,.073f},slab);
        m.block({x+.156f,.201f,h+.031f},{.034f,1.869f,.019f},steel);
    }
    for(int d:{-1,1}){
        auto local=m.place(Frame({0,1.266f*d,0}));
        V low{13.902f,0,.383f},high{7.122f,0,4.121f};
        m.beam(low,high,.195f,.317f,dark);
        m.beam(low+up*.884f,high+up*.884f,.073f,.073f,steel);
        for(int i=0;i<9;i++){
            V p=mix(low,high,i/8.f);
            m.pipe(p,p+up*.891f,.027f,steel);
        }
        for(int i=1;i<=4;i++)m.pipe(low+up*(.184f*i),high+up*(.184f*i),.009f,steel);
    }
}
void waterbar(Mesh &m,Seed &s){
    auto f=m.place(waterbarFront());
    m.block({1.128f,9.329f,2.023f},{28.744f,16.098f,4.156f},clay);
    m.block({-3.674f,7.807f,4.08f},{20.989f,15.62f,8.243f},clay);
    m.block({-3.916f,7.807f,8.286f},{21.647f,16.367f,.388f},dark);
    m.block({-3.916f,7.807f,8.531f},{21.803f,16.534f,.175f},cap);
    m.block({4.143f,10.899f,5.875f},{20.879f,10.38f,4.023f},dark);
    m.block({4.146f,10.899f,7.939f},{21.775f,11.279f,.385f},cap);
    curtain(m,{10.94f,5.697f,5.936f},8.118f,3.13f,6,s);
    m.block({12.696f,5.918f,3.46f},{6.24f,6.769f,6.921f},clay);
    {
        auto end=m.place(spin({15.84f,6.891f,0},pi*.5f));
        curtain(m,{0,0,5.824f},6.86f,3.124f,6,s);
        ::frontage::glazing(m,{-.517f,-.08f,1.82f},2.32f,2.735f,2,dark,s,true);
        m.bevel({0,-.178f,7.656f},{7.94f,.894f,.365f},.019f,cap);
        m.block({0,-.021f,7.273f},{7.16f,.24f,.272f},dark);
    }
    diningRoom(m,s);
    stair(m);
    curtain(m,{.892f,-.013f,6.062f},9.816f,2.946f,7,s);
    m.block({-3.67f,-.013f,.136f},{20.997f,.151f,.362f},cap);
    m.block({-.614f,-.058f,3.616f},{12.92f,.212f,.321f},dark);
    curtain(m,{.079f,-.157f,2.871f},10.09f,.816f,6,s);
    m.block({-11.702f,-.704f,1.61f},{8.597f,1.47f,3.391f},clay);
    m.block({-11.702f,-.734f,3.35f},{8.83f,1.68f,.263f},dark);
    m.block({-11.702f,-.703f,.138f},{8.669f,1.51f,.342f},slab);
    curtain(m,{-12.218f,-1.455f,2.727f},6.957f,.734f,5,s);
    for(float x:{-13.88f,-12.81f,-11.74f,-10.67f,-9.6f})
        m.block({x,-.177f,7.64f},{.51f,.144f,.209f},dark);
    for(float x:{-7.634f,6.542f}){
        m.pipe({x,-.198f,.172f},{x,-.198f,8.341f},.069f,reveal);
        for(int j=1;j<8;j+=2)m.pipe({x,-.052f,float(j)},{x,-.192f,float(j)},.033f,reveal);
    }
    lettering(m,{-9.14f,-.109f,5.019f},east,up,"WATERBAR",.617f,blue,1.43f,.877f,2.61f,.091f);
    m.beam({-11.873f,-.114f,4.546f},{-6.386f,-.114f,4.683f},.059f,.073f,steel);
    for(int i=0;i<12;i++){
        V root={s.range(-13.879f,5.131f),-1.529f,.04f};
        if(root.x>-7.28f)root.y=-.157f;
        V tip=root+V(s.around(.854f),0,s.range(.72f,2.187f));
        V bend=root+V(s.around(.257f),0,1.167f);
        m.bend(root,bend,tip,.018f,tile,7);
        for(int j=0;j<58;j++){
            V center=bezier(root,bend,tip,s())+V(s.around(.199f),s.around(.065f),s.around(.167f));
            V length=V(s.around(.127f),s.around(.107f),s.around(.091f));
            m.plane(center,length,unit(cross(north,length))*.062f,mat(0x4c5e30,Foliage));
        }
    }
    for(float x:{10.1f,13.341f}) {
        m.block({x,.062f,1.237f},{2.712f,.18f,2.569f},reveal);
        for(int j=0;j<15;j++){
            for(int k=0;k<13;k++){
                V c{x-1.16f+k*.191f,-.047f,.195f+j*.154f};
                m.pipe(c-north*.013f,c,.043f,black,6);
            }
        }
    }
}

void epic(Mesh &m,Seed &s){
    auto local=m.place(epicFront());
    m.block({0,10.31f,2.091f},{32.14f,20.622f,4.293f},cap);
    m.block({-7.912f,9.716f,4.103f},{14.977f,18.177f,8.314f},clay);
    m.block({3.081f,10.08f,6.103f},{22.748f,17.69f,4.153f},fascia);
    m.block({2.759f,10.074f,8.344f},{24.295f,19.398f,.291f},reveal);
    m.block({2.759f,10.074f,8.568f},{24.559f,19.647f,.193f},cap);
    m.block({-7.863f,9.671f,8.376f},{15.64f,18.893f,.249f},dark);
    m.block({-7.863f,9.671f,8.551f},{15.78f,19.067f,.213f},chalk);
    for(int i=-3;i<=3;i++){
        float x=4.388f*i;
        ::frontage::glazing(m,{x,-.049f,1.698f},3.743f,3.369f,3,dark,s,true);
        m.block({x-2.181f,-.142f,2.021f},{.331f,.381f,4.062f},stone);
    }
    m.block({0,-.021f,4.217f},{32.53f,.71f,.234f},dark);
    curtain(m,{5.463f,1.167f,6.115f},16.429f,3.486f,12,s);
    curtain(m,{-10.339f,.606f,6.487f},7.738f,1.71f,6,s);
    for(int i=0;i<19;i++){
        float z=4.304f+i*.207f;
        m.beam({-5.703f,.508f,z},{-2.294f,.508f,z},.061f,.045f,reveal);
    }
    for(int j:{-1,1}){
        auto side=m.place(spin({j*16.09f,10.31f,0},j*pi*.5f));
        curtain(m,{0,-.02f,1.817f},17.848f,3.47f,12,s);
        curtain(m,{.277f,1.54f,6.149f},16.427f,3.293f,11,s);
        m.bevel({.277f,1.249f,8.34f},{18.559f,1.049f,.398f},.058f,dark);
    }
    m.block({10.826f,-.609f,1.609f},{9.884f,1.543f,3.267f},clay);
    m.block({10.785f,-.688f,3.385f},{10.336f,1.979f,.271f},dark);
    m.block({10.785f,-1.435f,.193f},{10.207f,.128f,.465f},slab);
    lettering(m,{10.961f,-1.417f,2.088f},east,up,"EPIC",.89f,red,1.75f,1.03f,6.44f,.106f);
    lettering(m,{10.876f,-1.417f,1.091f},east,up,"STEAK",.249f,dark,1.41f,.92f,7.f,.076f);
    for(int i=0;i<4;i++){
        auto deck=m.place(Frame({i*3.535f-13.286f,-1.197f,4.286f}));
        m.block({0,.135f,0},{3.566f,2.988f,.242f},chalk);
        m.block({0,-1.307f,.648f},{3.539f,.057f,1.133f},railGlass);
        m.beam({-1.784f,-1.327f,1.264f},{1.784f,-1.327f,1.264f},.106f,.091f,steel);
        m.pipe({1.754f,-1.338f,.031f},{1.754f,-1.338f,1.211f},.034f,steel);
        ::frontage::pot(m,{1.379f,-.695f,.149f},.35f,s);
    }
    for(float x:{-12.72f,-4.017f,3.142f}) {
        m.block({x,9.967f,9.116f},{2.327f,3.768f,1.097f},steel);
        m.cone({x,8.093f,8.638f},{x,8.093f,10.474f},.564f,.342f,reveal);
        m.pipe({x,8.093f,10.458f},{x,8.093f,10.563f},.562f,steel);
    }
}

void diningCourt(Mesh &m,Seed &s) {
    auto ref=m.place(stall(769.56f,13.62f,-12.f*deg));
    for(float x:{-2.354f,2.354f}){
        for(int j=0;j<8;j++){
            V p{x,j*2.673f,0};
            m.block(p+up*2.422f,{.159f,.178f,4.834f},dark);
            m.beam(p+up*4.728f,p+V(0,2.74f,4.728f),.178f,.286f,dark);
        }
    }
    for(int i=0;i<39;i++) {
        float y=i*.551f;
        m.beam({-2.63f,y,4.916f},{2.63f,y,4.916f},.128f,.219f,tile);
    }
    for(int d:{-1,1}){
        ::frontage::pot(m,{d*2.37f,-.772f,-.014f},.555f,s);
        menuBoard(m,{d*1.992f,-1.791f,.004f},d==1?"OYSTERS":"EPIC");
    }
    m.bevel({0,-.041f,4.113f},{5.218f,.263f,.738f},.021f,mat(0xb3aea2,Panel));
    lettering(m,{-1.487f,-.182f,4.143f},east,up,"EPIC",.315f,red);
    lettering(m,{1.089f,-.182f,4.145f},east,up,"WATERBAR",.245f,blue);
    for(int i=0;i<9;i++){
        float x=2.039f, y=6.731f+i*1.533f;
        ::frontage::pot(m,{i%2?x:-x,y,0},s.range(.308f,.511f),s);
    }
}
void bicycleRacks(Mesh &m) {
    auto racks=m.place(frontage(725.77f,9.232f));
    for(int i=0;i<11;i++){
        V p{-.401f+i*.48f,0,i%2==0?.678f:.249f};
        V q=p+east*.48f;
        for(int d:{0,1}){
            V a=d?q:p;
            m.pipe(a,a+up*(i%2==0?-.429f:.429f),.035f,steel);
        }
        m.sweep(13,9,steel,[&](float t){
            return pair{p+east*(.24f-.24f*cosf(pi*t))+up*((i%2==0?.24f:-.24f)*sinf(pi*t)),.035f};
        });
    }
    for(float x:{-.401f,4.879f})m.pipe({x,0,-.012f},{x,0,.401f},.042f,steel);
}
}

void restaurants(World &world){
    Mesh &m=world.set();
    Seed s(762048);
    waterbar(m,s);
    epic(m,s);
    diningCourt(m,s);
    bicycleRacks(m);
}
}
