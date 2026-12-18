#include "market.hpp"

namespace waterfront {
namespace {
// National Register inventory of the Union Ferry Depot: 235-foot tower
// with four 23-foot dials. Each dial sits on radial metal brackets.
constexpr float dialRadius=23*.3048f/2;
constexpr float clockHeight=40.03f;
constexpr float shaft=11.38f;
const Mat iron=mat(0x212427,Metal),porcelain=mat(0xffda98,Light);
const Mat gilt=mat(0xb79457,Brass),cladding=mat(0xbab4a7,Panel);

void numeral(Mesh &m,int index) {
    const char *digits[]={"XII","I","II","III","IIII","V","VI","VII","VIII","IX","X","XI"};
    string label=digits[index];
    float advance=0;
    for(char c:label)advance+=c=='I'?.169f:.342f;
    float x=-advance*.5f;
    auto line=[&](float a,float b,float c,float d,float w) {
        m.beam({a,-.424f,b},{c,-.424f,d},w,.054f,iron,north);
    };
    for(char c:label) {
        float w=c=='I'?.169f:.342f;
        float left=x+.036f,right=x+w-.036f;
        float top=3.287f,foot=2.579f;
        if(c=='I') line(x+w/2,foot,x+w/2,top,.071f);
        if(c=='X'){
            line(left,top,right,foot,.067f);
            line(right,top,left,foot,.032f);
        }
        if(c=='V'){
            line(left,top,x+w/2,foot,.074f);
            line(right,top,x+w/2,foot,.039f);
        }
        line(x+.009f,top,x+w-.009f,top,.042f);
        if(c!='V')line(x+.009f,foot,x+w-.009f,foot,.039f);
        x+=w;
    }
}

void dial(Mesh &m) {
    for(int i=0;i<12;i++){
        auto local=m.place(turn({},north,i*tau/12));
        m.beam({0,.14f,3.159f},{0,-.217f,3.364f},.081f,.106f,iron);
        m.beam({0,.135f,2.85f},{0,-.249f,3.341f},.05f,.067f,iron);
        numeral(m,i);
    }
    m.pipe(-north*.159f,-north*.273f,dialRadius,iron,96);
    m.pipe(-north*.269f,-north*.322f,dialRadius-.064f,porcelain,96);
    m.pipe(-north*.316f,-north*.348f,2.536f,bronze,80);
    m.pipe(-north*.344f,-north*.365f,2.142f,mat(0xbeaa8a,Light),80);
    m.ring(-north*.353f,north,3.437f,.043f,iron,96,7);
    for(float r:{2.47f,2.182f,1.791f,1.636f,.39f})
        m.ring(-north*.39f,north,r,.025f,r>2?gilt:trim,72,6);
    for(int i=0;i<60;i++){
        auto local=m.place(turn({},north,i*tau/60));
        bool hour=i%5==0;
        m.block({0,-.381f,3.413f},{hour?.119f:.059f,.051f,hour?.259f:.152f},iron);
        if(!hour)continue;
        m.block({0,-.393f,1.174f},{.024f,.023f,1.931f},trim);
        m.block({0,-.369f,2.31f},{.027f,.023f,.336f},gilt);
    }
    // 8:26 pm, a few minutes before sunset.
    for(int i=0;i<2;i++){
        auto local=m.place(turn({0,-.508f-.096f*i,0},north,(i?156.f:253.f)*deg));
        float reach=i?3.229f:1.992f;
        float width=i?.096f:.148f;
        m.polygon({{-width*.61f,0,-.53f},{width*.61f,0,-.53f},
                   {width,0,reach*.69f},{0,0,reach},{-width,0,reach*.69f}},
                  -north*.056f,iron,iron);
    }
    m.pipe(-north*.46f,-north*.76f,.196f,iron,24);
    m.pipe(-north*.744f,-north*.808f,.08f,gilt,18);
}

void column(Mesh &m,V p,float radius,float height){
    auto local=m.place(scaled(p,{radius,radius,height}));
    m.block({0,0,.029f},{2.672f,2.672f,.058f},trim);
    m.lathe({},{{1.33f,.047f},{1.33f,.063f},{1.03f,.096f},{1.f,.128f},
                {.84f,.854f},{.95f,.878f},{.94f,.908f},{1.32f,.94f},
                {1.32f,.963f}},sandstone,16);
    m.block({0,0,.975f},{2.782f,2.782f,.063f},trim);
    for(int sign:{-1,1})m.oval({sign*.914f,-1.042f,.932f},{.39f,.32f,.026f},trim,8);
}
void cap(Mesh &m,float z,float width,bool teeth) {
    auto course=[&](float h,float size,float depth,Mat tone){
        m.block({0,0,z+h},{width+size,width+size,depth},tone);
    };
    course(-.84f,-1.34f,.763f,sandstone);
    course(-.563f,-.956f,.119f,trim);
    course(-.291f,-.613f,.179f,sandstone);
    course(-.17f,-.328f,.108f,trim);
    course(-.071f,0,.142f,sandstone);
    if(!teeth)return;
    int n=int(width/.205f);
    for(int j=0;j<4;j++){
        auto scope=m.place(spin({},j*.5f*pi));
        for(int i=0;i<n;i++){
            float x=(i+.5f-n*.5f)*(width-.8f)/n;
            m.block({x,.456f-width*.5f,z-.456f},{.11f,.27f,.175f},trim);
        }
    }
}
void towerFace(Mesh &m){
    // Recessed vertical strips and small slit windows below the dial.
    m.block({0,.382f,33.034f},{shaft,.574f,27.765f},ashlar);
    for(int sign:{-1,1}){
        m.block({sign*5.002f,.007f,32.13f},{1.39f,.273f,26.18f},sandstone);
        m.block({sign*1.724f,.026f,30.68f},{.493f,.293f,23.4f},sandstone);
        m.block({sign*4.179f,.057f,31.67f},{.151f,.277f,24.94f},sandstone);
        m.block({sign*3.022f,.121f,31.37f},{2.111f,.109f,24.38f},sandstone);
    }
    m.block({0,.097f,29.234f},{2.575f,.104f,22.06f},sandstone);
    for(int i=-1;i<2;i++){
        float z=i?27.06f:33.84f;
        float x=i*3.056f;
        m.block({x,.029f,z},{.882f,.097f,2.774f},trim);
        m.block({x,-.023f,z},{.576f,.016f,2.352f},glass);
        m.block({x,-.052f,z},{.576f,.052f,.09f},sash);
        m.block({x,-.11f,z-1.32f},{.917f,.388f,.108f},sandstone);
    }
    m.block({0,-.034f,44.53f},{9.221f,.324f,1.482f},sandstone);
    m.block({0,-.282f,45.13f},{shaft+.426f,.71f,.131f},trim);
    for(int k=-3;k<=3;k++){
        m.block({k*1.24f,.049f,46.048f},{.971f,.122f,1.16f},glass);
        for(int i:{-1,1})m.block({k*1.24f+i*.55f,-.011f,46.048f},{.197f,.255f,1.35f},sandstone);
    }
    m.block({0,-.23f,46.83f},{shaft,.516f,.25f},sandstone);
    auto local=m.place(Frame({0,-.25f,clockHeight}));
    dial(m);
}
void lantern(Mesh &m){
    m.lathe({},{{2.28f,60.64f},{2.28f,61.35f},{1.17f,61.35f},{1.17f,65.1f},
                {2.15f,65.1f},{2.18f,65.39f},{1.94f,65.61f},{1.94f,65.97f},
                {.82f,65.97f},{.82f,68.55f},{1.48f,68.55f},{1.55f,68.81f},
                {1.48f,69.14f},{1.17f,69.14f}},sandstone,40);
    for(int i=0;i<12;i++){
        auto scope=m.place(spin({},i*tau/12));
        column(m,{0,-1.746f,61.36f},.188f,3.78f);
        column(m,{0,-1.146f,65.97f},.122f,2.62f);
    }
    m.lathe({},{{1.347f,69.14f},{1.235f,69.71f},{.85f,70.28f},{.36f,70.62f},
                {.36f,70.87f},{.083f,71.622f}},cladding,36,true);
    m.pipe(up*70.53f,up*80.51f,.057f,sash,12);
    m.ball(up*80.53f,.182f,gilt);
}
}

void belfry(World &world){
    Frame root=marketFront().local(Frame({0,9.544f,0}));
    Mesh &m=world.set();
    auto scope=m.place(root);
    m.block({0,0,33.23f},{shaft-.844f,shaft-.844f,28.519f},ashlar);
    U detail=world.create();
    towerFace(world.parts[detail]);
    for(int j=0;j<4;j++){
        auto pose=spin({},j*.5f*pi);
        world.use(detail,root.local(pose).local(Frame({0,-shaft/2,0})));
        auto side=m.place(pose);
        m.block({4.531f,-4.531f,50.978f},{1.351f,1.351f,5.81f},sandstone);
        m.block({2.247f,-2.247f,58.582f},{1.33f,1.33f,3.664f},sandstone);
        for(int i:{-1,1})column(m,{i*.546f,-2.288f,56.915f},.191f,2.78f);
        for(int i=-2;i<=2;i++)column(m,{1.522f*i,-4.771f,48.226f},.228f,4.629f);
    }
    cap(m,47.994f,12.95f,true);
    m.block({0,0,48.327f},{10.59f,10.59f,.735f},sandstone);
    m.block({0,0,51.377f},{4.874f,4.874f,5.429f},ashlar);
    m.block({0,0,53.12f},{10.407f,10.407f,1.112f},sandstone);
    cap(m,54.369f,11.532f,true);
    for(int j=0;j<4;j++){
        float side=9.853f-j*1.21f;
        m.block({0,0,54.735f+j*.631f},{side,side,.76f},sandstone);
        m.block({0,0,55.05f+j*.631f},{side+.315f,side+.315f,.164f},trim);
        for(int a:{-1,1})for(int b:{-1,1})m.ball({a*(side*.5f-.31f),b*(side*.5f-.31f),55.29f+j*.631f},.243f,trim);
    }
    cap(m,60.969f,6.824f,true);
    lantern(m);
}
}
