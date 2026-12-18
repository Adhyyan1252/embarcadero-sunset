#include "market.hpp"
#include "vehicles.hpp"

namespace waterfront {
namespace {
using namespace wharf;
const Mat steel=mat(0xbfc3bf,Metal),galv=mat(0xb2aba0,Galvanized);
const Mat slate=mat(0x474543,Granite),deck=mat(0x827e72,Aggregate);
const Mat white=mat(0xe4e1d5,Enamel),cream=mat(0xe6dfc9,Fabric);
const Mat board=mat(0x202d2c,Matte),pine=mat(0xa67a49,Wood);
const Mat green=mat(0x254537,Enamel),navy=mat(0x173657,Enamel);

}
void menuBoard(Mesh &m,V origin,const char *name) {
    auto local=m.place(Frame(origin));
    for(int i:{-1,1}){
        auto stand=m.place(pitch({0,i*.321f,0},i*.342f));
        for(int j:{-1,1})m.beam({j*.313f,0,0},{j*.313f,0,1.107f},.051f,.051f,pine);
        m.block({0,0,.636f},{.644f,.038f,.832f},board);
        m.block({0,0,.218f},{.649f,.053f,.062f},pine);
        m.block({0,0,1.062f},{.648f,.051f,.054f},pine);
        if(i>0)continue;
        lettering(m,{0,-.028f,.877f},east,up,name,.061f,cream,1.638f,.82f);
        lettering(m,{0,-.029f,.684f},east,up,"FRESH",.051f,cream);
        for(int k=0;k<4;k++)
            m.plane({0,-.029f,.532f-.054f*k},east*(k%2?.25f:.392f),up*.009f,cream);
    }
}

namespace {
void crate(Mesh &m,Seed &r,int variety) {
    const U hues[]={0xd66425,0xc44823,0xdbac42,0x749b40,0x9f2b34,0xc38c32};
    Mat oak=tint(pine,r.range(.76f,1.12f));
    m.block({0,0,.042f},{.562f,.43f,.068f},oak);
    for(int sign:{-1,1}){
        for(int j=0;j<2;j++){
            m.block({0,sign*.216f,.102f+.072f*j},{.567f,.022f,.059f},oak);
            m.block({sign*.281f,0,.101f+.073f*j},{.019f,.416f,.058f},oak);
        }
        for(int k:{-1,1})m.block({sign*.259f,k*.188f,.124f},{.042f,.046f,.19f},oak);
    }
    for(int i=0;i<6;i++)for(int j=0;j<4;j++){
        V p={.084f*(i-2.5f)+r.around(.008f),.09f*(j-1.5f)+r.around(.01f),.17f+r.around(.015f)};
        m.oval(p,{.044f,.044f,r.range(.042f,.063f)},tint(mat(hues[variety],Matte),r.range(.64f,1.11f)),7,4);
        if(r.chance(.255f))m.oval(p+V(.026f,0,.045f),{.041f,.019f,.008f},mat(0x5f7431,Leaf),6,3);
    }
    m.plane({0,-.231f,.124f},east*.167f,up*.096f,cream);
    lettering(m,{0,-.235f,.127f},east,up,variety%2?"4.50":"3.00",.03f,board,1.65f,.79f);
}
void awning(Mesh &m,Mat cloth,float w,float h) {
    Mat seam=tint(cloth,.72f);
    for(int i=0;i<4;i++){
        auto side=m.place(spin({},i*pi/2));
        auto fabric=[&](float u,float v){
            float drape=.044f*sinf(pi*u)+.009f*sinf(7*pi*u);
            return V{(2*u-1)*w*v,-w*v,h+.813f*(1-v)-v*drape-.086f*sinf(pi*v)};
        };
        for(int j=0;j<13;j++){
            float a=j/13.f,b=(j+1)/13.f;
            V x=fabric(a,1),y=fabric(b,1);
            m.triangle(fabric(a,0),fabric(a,.25f),fabric(b,.25f),cloth);
            for(int k=1;k<4;k++){
                float s=k/4.f,t=(k+1)/4.f;
                m.face(fabric(a,s),fabric(a,t),fabric(b,t),fabric(b,s),cloth);
            }
            m.face(x,y,y-up*.24f,x-up*.24f,cloth);
            m.beam(x-up*.227f,y-up*.227f,.009f,.021f,seam);
        }
        V base{w-.093f,-w+.093f,0};
        m.beam(base,base+up*h,.037f,.037f,steel);
        m.block(base+up*.093f,{.29f,.27f,.161f},black);
        m.pipe(base+up*h,up*(h+.799f),.028f,seam,8);
        for(int j=0;j<5;j++){
            V a{mix(-w+.091f,w-.091f,j*.2f),-w+.093f,h};
            for(int s:{-1,1})m.beam(a+up*(s*.131f-.158f),a+east*(.4f*w-.036f)-up*(s*.131f+.158f),
                                      .028f,.026f,galv);
        }
    }
}
void farmBooth(Mesh &m,int id,Seed &r){
    const char *names[]={"ORCHARD","BREAD","FLOWERS","BERRIES","COFFEE","FRUIT"};
    const U hues[]={0x283445,0xf4ede0,0xa44728,0xf1ebe6,0x2a2b29,0xd68a2b};
    Mat cloth=mat(hues[id],Fabric);
    float eave=r.range(2.225f,2.386f);
    awning(m,cloth,1.612f,eave);
    // Warm task lights hang just inside the valance over the fruit cases.
    for(int j:{-1,1}){
        V cord{j*.836f,-.969f,eave-.199f};
        m.pipe(cord,cord+up*.452f,.012f,black,6);
        m.cone(cord-up*.092f,cord,.127f,.043f,black,12);
        m.oval(cord-up*.129f,{.085f,.085f,.066f},mat(0xffd68e,Neon),10,6);
    }
    Mat ink=id==1||id==3?green:cream;
    m.block({0,-1.462f,1.926f},{2.549f,.048f,.331f},cloth);
    lettering(m,{0,-1.499f,1.927f},east,up,names[id],.153f,ink,1.73f,.914f,5);
    for(int j:{-1,1}){
        V p{j*1.183f,-.929f,.383f};
        m.block(p,{.041f,.711f,.77f},galv);
        m.block(p+up*.069f+north*1.719f,{.47f,.573f,.891f},tint(black,2.17f));
        m.block(p+up*.561f+north*1.719f,{.496f,.601f,.071f},steel);
    }
    m.block({0,-.943f,.801f},{2.736f,.786f,.079f},pine);
    m.patch(54,3,id%2?cream:green,[&](float u,float v) {
        return V{(u-.5f)*2.717f,-1.336f+.017f*cosf(93*u)*(1-v),.051f+.769f*v};
    });
    if(id==4){
        m.bevel({0,-.944f,1.126f},{.77f,.487f,.577f},.041f,steel);
        for(int i:{-1,1}) {
            m.lathe({i*.717f,-.861f,.849f},{{.126f,0},{.131f,.433f},{.09f,.478f}},black);
            for(int k=0;k<12;k++)m.cone({i*1.101f,-1.164f,.848f+k*.015f},
                                      {i*1.101f,-1.164f,.977f+k*.015f},.04f,.053f,cream,9);
        }
    }else if(id==2){
        for(int i=-3;i<=3;i++){
            V base{i*.349f,-.893f,.843f};
            m.cone(base,base+up*.338f,.12f,.156f,galv);
            for(int j=0;j<15;j++){
                V end=base+up*r.range(.463f,.772f)+r.circle()*r.range(.028f,.21f);
                m.pipe(base+up*.171f,end,.006f,green,4);
                m.oval(end,{.047f,.051f,.04f},mat(r.choose<U>({0xd4a321,0xcb4549,0xf4d6c1}),Fabric),6);
            }
        }
    }else{
        for(int j=0;j<4;j++){
            auto basket=m.place(pitch({.643f*(j-1.5f),-1.053f,.859f},.079f));
            crate(m,r,(id+j)%6);
        }
    }
    if(id%2==0)menuBoard(m,{1.132f,-1.991f,0},names[id]);
}
void parasol(Mesh &m){
    m.pipe({},up*.102f,.282f,black);
    m.pipe({},up*2.963f,.032f,pine);
    for(int j=0;j<8;j++){
        auto local=m.place(spin({},j*pi*.25f));
        m.pipe(up*2.397f,{-1.641f,-.662f,2.222f},.015f,pine,7);
        m.patch(9,8,mat(0xebae22,Fabric),[&](float u,float v){
            return V{-1.668f*v,(2*u-1)*.691f*v,2.997f-.748f*v-.041f*v*sinf(u*pi)-.121f*sinf(v*pi)};
        });
        m.beam({-1.668f,-.691f,2.249f},up*2.997f,.027f,.018f,mat(0x916627,Fabric));
    }
    m.ball(up*3.014f,.067f,bronze);
    m.pipe(up*.728f,up*.773f,.528f,green,32);
    for(int j=0;j<4;j++){
        auto chair=m.place(spin({},j*.5f*pi).local(Frame({0,-.756f,0})));
        m.block(up*.468f,{.378f,.391f,.046f},green);
        for(int k:{-1,1}){
            m.pipe({k*.173f,-.173f,0},{k*.173f,-.195f,.857f},.018f,green);
            m.pipe({k*.173f,.162f,0},{k*.173f,.162f,.481f},.018f,green);
        }
        for(float z:{.613f,.694f,.774f,.845f})m.block({0,-.195f,z},{.366f,.022f,.052f},green);
    }
}
void enclosure(Mesh &m,float w){
    for(int i=0;i<4;i++){
        float x=(i-1.5f)*w*.25f;
        float span=w*.125f;
        for(int d:{-1,1}){
            m.pipe({x-span,0,.516f+d*.331f},{x+span,0,.516f-d*.331f},.011f,black,6);
            m.block({x,0,.514f+d*.339f},{2*span,.047f,.032f},black);
        }
        m.block({x+span,0,.493f},{.046f,.052f,.871f},black);
    }
    for(float x:{-w/2,0.f,w/2}){
        m.bevel({x,0,.48f},{.339f,.293f,.973f},.028f,green);
        m.block({x,0,.968f},{.384f,.373f,.054f},black);
        m.cone({x,0,.985f},{x,0,1.102f},.221f,.074f,green,4);
    }
}
void marketDay(World &world){
    Mesh &m=world.set();
    Seed produce(88228);
    U forms[6];
    for(int i=0;i<6;i++){
        forms[i]=world.create();
        farmBooth(world.parts[forms[i]],i,produce);
    }
    int choices[]={3,4,2,-1,1,3,0,-1,5,1,4};
    for(size_t i=0;i<std::size(farmBooths);i++){
        int id=choices[i];
        if(id>=0)world.use(forms[id],stall(farmBooths[i],18.61f,produce.around(.052f)));
    }
    U table=world.create();
    parasol(world.parts[table]);
    for(float s:cafeTables) {
        world.use(table,stall(s,16.53f,produce.around(.12f)));
        if(s<1494)world.use(table,stall(s+.22f,20.773f,produce.around(.124f)));
    }
    for(float s:{1347.48f,1354.64f,1361.81f}){
        auto frame=m.place(frontage(s,11.686f));
        enclosure(m,7.172f);
    }
    for(float s:{1343.89f,1365.394f}){
        auto frame=m.place(roadFrame(s).local(Frame({15.269f,0,quay})));
        enclosure(m,7.175f);
    }
}
void historyHere(Mesh &m,Frame f){
    auto frame=m.place(f);
    Mat color=mat(0x356077,Enamel),gold=mat(0xe3bb4d,Letter);
    m.pipe({},up*3.565f,.399f,color,32);
    for(int k=0;k<9;k++){
        auto ring=[&](float t){
            V d=bearing(t*tau);
            return d*.413f+up*(3.433f+k*.047f+.252f*d.y);
        };
        m.sweep(40,7,galv,[&](float t){return pair{ring(t),.0261f};});
        m.ring(up*(.027f+.045f*k),up,.413f,.026f,galv,32,6);
    }
    m.pipe(up*.44f,up*3.138f,.405f,navy,32);
    for(int i=0;i<3;i++){
        auto face=m.place(spin({},i*tau/3));
        m.block({0,-.39f,1.861f},{.482f,.056f,2.307f},color);
        m.plane({0,-.42f,2.064f},east*.426f,up*1.582f,navy);
        lettering(m,{0,-.426f,2.914f},east,up,"WATERFRONT",.055f,cream);
        lettering(m,{-.056f,-.424f,2.023f},up,-east,"HISTORY HERE",.114f,gold,1.77f,.917f);
        for(int j=0;j<16;j++)m.plane({0,-.427f,1.129f-.02f*j},east*(.384f-.027f*(j%4)),up*.008f,cream);
    }
}
void portBins(Mesh &m,Frame f) {
    auto local=m.place(f);
    for(int s:{-1,1}){
        auto bin=m.place(Frame({s*.379f,0,0}));
        m.bevel(up*.604f,{.739f,.733f,1.217f},.058f,navy,2);
        m.bevel(up*1.192f,{.729f,.734f,.162f},.067f,slate,2);
        m.bevel({0,-.131f,1.252f},{.521f,.329f,.052f},.017f,black);
        for(int j=0;j<4;j++){
            auto face=m.place(spin({},j*.5f*pi));
            lettering(m,{0,-.375f,.85f},east,up,"PORT",.093f,white,1.14f,1.2f);
            lettering(m,{0,-.375f,.737f},east,up,"SAN FRANCISCO",.036f,white,1.24f,.73f);
            for(int k=0;k<3;k++)
                m.beam({-.36f,-.374f,.169f-.043f*k},{.36f,-.374f,.402f-.043f*k},.022f,.014f,
                      k==1?mat(0xc24729,Enamel):mat(0x4877a0,Enamel),north);
        }
    }
}
void landingSteps(Mesh &m) {
    auto local=m.place(frontage(1309.4f,24.18f));
    for(int j=0;j<7;j++){
        float h=(j+1)*.432f;
        float w=32.41f-j*.692f;
        m.block({0,j*1.293f,h/2},{w,1.352f,h},slate);
        m.block({0,j*1.293f,h},{w+.039f,1.387f,.074f},deck);
    }
    m.block({0,17.057f,1.471f},{28.37f,17.384f,3.109f},slate);
    for(int sign:{-1,1}){
        for(int j=0;j<21;j++){
            float h=.144f*(j+1);
            m.block({sign*9.38f,-2.029f+j*.431f,h*.5f},{2.453f,.453f,h},deck);
        }
        for(float d:{-1.1f,1.1f}){
            V a{sign*9.38f+d,-2.231f,0},rise{0,.431f,.144f};
            for(int i:{0,5,10,15,20})m.pipe(a+rise*i,a+rise*i+up*1.118f,.031f,steel);
            for(float h:{.723f,1.107f})m.pipe(a+up*h-rise*.617f,a+rise*21+up*h,.038f,steel);
        }
        for(int i=0;i<4;i++){
            V p{sign*(1.811f+i*3.304f),15,3.038f};
            m.cone(p,p+V(0,-1.271f,4.763f),.113f,.067f,steel,12);
            m.beam(p+V(0,-1.271f,4.763f),p+V(0,-1.413f,4.891f),.174f,.14f,black);
        }
    }
    m.block({0,37.132f,.513f},{52.7f,31.64f,1.187f},deck);
    for(int j=0;j<5;j++){
        V p{12.87f,43.893f+j*6.773f,0};
        m.pipe(p-up*4,p+up*4.097f,.369f,white);
        m.cone(p+up*4.071f,p+up*4.433f,.389f,.043f,white);
    }
}
void rentalScooter(Mesh &m,int i) {
    Mat paint=mat(i%3==0?0xca4c27:i%3==1?0x74ba26:0xdedbc9,CarPaint);
    for(int s:{-1,1}){
        V hub{0,s*.472f,.132f};
        m.ring(hub,east,.11f,.027f,black,18);
        m.pipe(hub-east*.038f,hub+east*.038f,.09f,slate,16);
        m.pipe(hub-east*.044f,hub+east*.044f,.046f,galv);
    }
    m.bevel({0,-.052f,.127f},{.154f,.876f,.069f},.026f,paint);
    m.block({0,-.047f,.161f},{.134f,.685f,.011f},black);
    m.beam({0,.228f,.156f},{0,.45f,.419f},.061f,.051f,black);
    m.pipe({0,.458f,.091f},{0,.277f,1.23f},.032f,black);
    m.pipe({0,.43f,.269f},{0,.349f,.824f},.04f,paint);
    m.pipe({-.271f,.284f,1.213f},{.271f,.284f,1.213f},.024f,black);
    m.block({0,.293f,1.196f},{.106f,.061f,.095f},paint);
    m.beam({.052f,-.287f,.139f},{.144f,-.31f,.003f},.02f,.018f,slate);
}
void scooters(World &world){
    U models[3];
    for(int i=0;i<3;i++){
        models[i]=world.create();
        rentalScooter(world.parts[models[i]],i);
    }
    Seed r(43888);
    for(float site:{406.28f,407.04f,407.89f,420.561f,422.759f,423.498f}){
        float offset=site<410?9.59f:9.782f;
        world.use(models[int(site)%3],roadFrame(site).local(spin({offset,0,quay},.874f*sinf(site*2.4f))));
    }
    for(float start:{1299.28f,1314.833f,1471.36f}) {
        int n=start<1310?9:4;
        for(int i=0;i<n;i++){
            auto p=roadFrame(start+i*.679f);
            world.use(models[r.index(3)],p.local(spin({1.119f+r.around(.183f),0,quay},
                                                      1.707f+r.around(.173f))));
        }
    }
}
}
void ferrySquare(World &world){
    Mesh &m=world.set();
    marketDay(world);
    scooters(world);
    landingSteps(m);
    historyHere(m,stall(1456.93f,1.337f,.849f));
    historyHere(m,stall(1426.68f,1.334f,1.786f));
    portBins(m,frontage(1449.28f,1.51f));
    portBins(m,frontage(1430.31f,1.391f));
    portBins(m,frontage(1297.87f,1.196f));
    portBins(m,frontage(1359.74f,7.933f));
    for(float s:{1325.5f,1461.8f,1418.72f}){
        Frame f=roadFrame(s).local(Frame({.987f,0,quay}));
        auto side=m.place(f);
        m.block(up*1.94f,{.357f,.357f,3.919f},white);
        for(int j=0;j<4;j++)
            m.block(up*(.724f+j*.813f),{.371f,.371f,.401f},black);
        m.block({.192f,0,1.852f},{.029f,.357f,2.92f},mat(0xb78439,Enamel));
    }
    for(float s:{1435.918f,1452.611f}){
        auto local=m.place(roadFrame(s).local(Frame({1.336f,0,quay})));
        promenadeLight(m,{},false);
    }
    motors::deliveryTruck(m,roadFrame(1336.381f).local(spin({16.617f,0,quay},1.428f)),true);
}
}
