#include "quayside.hpp"

namespace waterfront {
namespace {
using namespace wharf;
const Mat cement=mat(0x988f80,Concrete),salt=mat(0xb8b1a0,ConcreteCap);
const Mat ivory=mat(0xe4e0d4,Enamel),crimson=mat(0xa12727,Enamel);
const Mat iron=mat(0x3b3b37,CastBronze),tin=mat(0xb0ada0,Galvanized);
const Mat shingle=mat(0x564e45,Bitumen),wainscot=mat(0xc7b9a4,PaintedSiding);
const Mat teak=mat(0x9e6c44,WeatheredBench),mint=mat(0x789688,PaintedSiding);
const Mat espresso=mat(0x533532,Enamel),soot=mat(0x292621,Metal),board=mat(0x23302f);
const Mat golden=mat(0xc88b34,Enamel),carbon=mat(0x293336,StoreGlass);

void lunchWindow(Mesh &m,V center,float w,float h,Mat frame,bool divided=true){
    auto local=m.place(Frame(center));
    m.block({0,.022f,0},{w,.129f,h},frame);
    m.block({0,-.053f,0},{w-.167f,.04f,h-.135f},carbon);
    for(float sign:{-1.f,1.f}){
        m.block({0,-.104f,sign*h*.5f},{w+.162f,.183f,.078f},frame);
        m.block({sign*(w*.5f-.051f),-.079f,0},{.094f,.116f,h},frame);
    }
    m.block({0,-.133f,-.5f*h-.048f},{w+.257f,.277f,.038f},tint(frame,.62f));
    if(divided){
        m.block({0,-.093f,0},{.041f,.044f,h},frame);
        m.block({0,-.093f,.24f*h},{w,.044f,.039f},frame);
    }
}
void exhaust(Mesh &m,V p,float r){
    auto frame=m.place(Frame(p));
    m.block(up*.46f,{2*r,2*r,.922f},tin);
    m.block(up*.84f,{2.24f*r,2.24f*r,.12f},iron);
    m.lathe(up*.887f,{{r*.82f,0},{r*.79f,.13f},{r*1.48f,.28f},{r*1.43f,.37f},{r*.89f,.51f},{.1f,.52f}},soot,22);
    m.ring(up*1.201f,up,r*1.46f,.02f,tin);
    m.pipe({r,.082f,.091f},{r+.089f,.082f,.912f},.021f,soot);
}
void ventilator(Mesh &m,V base,float w,float h){
    auto frame=m.place(Frame(base));
    m.block({0,0,h/2},{w,w,h},tin);
    m.block(up*(h*.5f)-north*(w*.503f),{.748f*w,.033f,.781f*h},soot);
    for(int j=0;j<12;j++)
        m.block(up*(h*(.139f+.064f*j))-north*(w*.553f),{w*.816f,.083f,.029f},tin);
}
void houseSign(Mesh &m){
    constexpr float w=8.43f;
    auto local=m.place(Frame({0,-.639f,3.74f}));
    m.bevel({0,.041f,0},{w,.176f,.848f},.036f,ivory);
    m.block({0,-.029f,-.436f},{w+.066f,.201f,.04f},tin);
    lettering(m,{w*.159f,-.063f,-.009f},east,up,"JAVA HOUSE",.553f,crimson,2.29f,.874f,2.83f,.014f);
    // The cursive first word is painted across the short end of the sign.
    auto script=m.place(scaled({-w*.477f,-.079f,-.268f},{w*.0711f,.391f,.599f}));
    auto stroke=[&](std::initializer_list<V> list,float weight){
        auto a=list.begin();
        for(auto b=a+1;b!=list.end();a=b++){
            m.beam(*a,*b,.045f,weight,crimson,north);
            m.oval(*b,{weight*.5f,.023f,weight*.5f},crimson,8,4);
        }
    };
    stroke({{.371f,0,.08f},{.617f,0,.879f}},.247f);
    stroke({{.019f,0,.602f},{.119f,0,.848f},{.476f,0,.986f},{.941f,0,1.027f},
        {1.23f,0,.939f},{1.269f,0,.783f},{1.089f,0,.624f},{.652f,0,.54f},
        {.886f,0,.411f},{1.144f,0,.08f},{1.43f,0,.073f},{1.772f,0,.246f}},.156f);
    stroke({{1.451f,0,.268f},{1.844f,0,.358f},{1.917f,0,.491f},{1.776f,0,.578f},
        {1.529f,0,.527f},{1.374f,0,.292f},{1.454f,0,.097f},{1.749f,0,.056f},{2.146f,0,.248f}},.146f);
    stroke({{2.773f,0,.457f},{2.386f,0,.559f},{2.175f,0,.341f},{2.142f,0,.163f},
        {2.25f,0,.057f},{2.581f,0,.161f},{3.004f,0,1.039f},{2.647f,0,.17f},
        {2.739f,0,.076f},{3.213f,0,.242f}},.152f);
    stroke({{3.542f,0,.974f},{3.461f,0,.792f}},.172f);
    stroke({{3.029f,0,.169f},{3.543f,0,.559f},{3.637f,0,.246f},{3.541f,0,.086f},
        {3.291f,0,.058f},{3.151f,0,.161f},{3.519f,0,.044f},{3.941f,0,.231f}},.142f);
}
void alley(Mesh &m){
    Mat fence=mat(0x858278,Galvanized),ocean=mat(0x273e62,Panel);
    for(int i=0;i<4;i++){
        V post{4.17f+i*1.719f,.463f,0};
        m.pipe(post,post+up*2.737f,.041f,fence);
        m.pipe(post+up*2.523f,post+up*2.77f,.049f,tin);
        if(i==3)break;
        m.beam(post+up*2.644f,post+east*1.719f+up*2.644f,.041f,.051f,fence);
        for(int j=0;j<13;j++){
            V p=post+east*(.132f*j);
            m.pipe(p,p+up*2.639f,.005f,iron,4);
            m.pipe(post+up*(.208f*j),post+east*1.718f+up*(.208f*j),.006f,fence,4);
        }
    }
    for(int j=0;j<7;j++){
        V foot{4.883f+j*.632f,.726f,0};
        m.bevel(foot+up*.506f,{.62f,.751f,1.012f},.089f,j%2?mat(0x29493c,Enamel):soot,2);
        m.block(foot+up*1.02f,{.671f,.769f,.07f},soot);
    }
    m.patch(32,5,golden,[](float u,float v){
        return V{4.154f+4.84f*u,.393f+.036f*sinf(52*u),1.092f+1.183f*v-.199f*sinf(pi*u)};
    });
    m.plane({6.697f,.339f,1.542f},east*4.387f,up*.753f,ocean);
    lettering(m,{6.692f,.324f,1.653f},east,up,"PIER 30",.227f,ivory);
    lettering(m,{6.692f,.324f,1.357f},east,up,"WATERFRONT",.124f,ivory,1.54f,1.08f,5.7f);
    m.block({6.219f,6.094f,1.539f},{3.39f,9.839f,3.085f},wainscot);
    for(float y:{2.53f,4.387f,7.f})exhaust(m,{6.033f,y,3.1f},.382f);
}
void redsLunchCounter(Mesh &m){
    auto root=m.place(reds());
    m.block({0,7.87f,-.712f},{10.17f,17.73f,1.416f},cement);
    for(int j=0;j<6;j++){
        V p{-4.617f,1.019f+j*2.963f,0};
        m.pipe(p-up*4.41f,p,.311f,iron,13);
        m.cone(p-up*1.81f,p-up*1.377f,.287f,.513f,iron,13);
    }
    m.block({0,7.282f,1.621f},{8.26f,12.417f,3.283f},salt);
    for(int side:{-1,1}){
        m.block({side*2.731f,.599f,1.618f},{2.796f,1.199f,3.238f},wainscot);
        lunchWindow(m,{side*2.512f,0,1.875f},2.012f,1.524f,crimson,false);
        m.block({side*1.313f,.044f,1.486f},{.327f,.401f,2.971f},salt);
        m.block({side*4.125f,6.77f,1.591f},{.144f,13.531f,3.182f},salt);
        m.block({side*4.213f,6.74f,.344f},{.08f,13.57f,.094f},tin);
        auto flank=m.place(spin({side*4.211f,0,0},side*pi*.5f));
        for(int j=0;j<5;j++)lunchWindow(m,{side*(1.521f+j*2.516f),0,1.871f},1.649f,1.358f,ivory);
    }
    m.block({0,.524f,2.927f},{2.75f,1.104f,.646f},salt);
    m.block({0,1.048f,1.295f},{2.516f,.161f,2.59f},soot);
    for(int j:{-1,1}){
        m.block({.578f*j,.942f,1.197f},{1.067f,.067f,2.417f},espresso);
        m.block({.578f*j,.89f,1.489f},{.93f,.054f,1.693f},carbon);
        m.pipe({.144f*j,.786f,.952f},{.144f*j,.786f,1.319f},.022f,tin);
    }
    m.ring({-2.614f,-.102f,1.859f},north,.422f,.028f,mat(0x2e47bb,Neon));
    lettering(m,{-2.619f,-.174f,1.864f},east,up,"OPEN",.164f,mat(0xcb842d,Neon));
    lettering(m,{2.667f,-.137f,2.283f},east,up,"BURGERS",.122f,ivory);
    m.block({0,6.589f,3.24f},{9.558f,14.434f,.188f},tint(shingle,1.43f));
    for(int i=-5;i<=5;i++)
        m.beam({i*.796f,.087f,2.997f},{i*.796f,-.57f,3.224f},.078f,.09f,iron);
    for(int s:{-1,1}){
        m.beam({0,6.67f,4.594f},{4.819f*s,6.67f,3.325f},14.482f,.164f,shingle);
        m.triangle({0,-.36f,4.627f},{4.76f*s,-.36f,3.323f},{0,-.36f,3.323f},wainscot);
        m.beam({0,-.392f,4.654f},{4.81f*s,-.392f,3.335f},.169f,.119f,iron);
        auto sign=m.place(spin({4.22f*s,.523f,3.722f},s*pi*.5f));
        m.block({0,0,0},{2.22f,.133f,.759f},ivory);
        lettering(m,{0,-.079f,.004f},east,up,"RED'S",.363f,crimson,2.147f);
    }
    houseSign(m);
    ventilator(m,{-1.648f,1.304f,3.93f},.826f,.909f);
    exhaust(m,{1.123f,3.506f,4.124f},.441f);
    exhaust(m,{-.291f,5.799f,4.592f},.28f);
    m.pipe({1.893f,.287f,3.618f},{1.893f,.287f,6.952f},.019f,tin,6);
    menuBoard(m,{-1.412f,-.783f,0},"BURGERS");
    menuBoard(m,{1.262f,-.653f,0},"LUNCH");
    alley(m);
    for(int k=0;k<11;k++){
        V origin{-6.5f,-9.378f+1.567f*k,0};
        if(k==5||k==6)continue;
        m.bevel(origin+up*.299f,{.859f,1.164f,.598f},.038f,tint(salt,.8f+.088f*sinf(k*2.18f)),2);
        m.block(origin+up*.276f,{.864f,1.17f,.126f},cement);
        for(int j:{-1,1})m.pipe(origin+V(0,j*.31f,.582f),origin+V(0,j*.31f,.659f),.025f,iron,6);
    }
    m.pipe({10.991f,-.928f,0},{10.991f,-.928f,4.209f},.067f,golden);
    m.beam({10.991f,-.928f,4.175f},{22.142f,-.928f,4.175f},.143f,.131f,golden);
    m.pipe({22.142f,-.928f,0},{22.142f,-.928f,4.209f},.067f,golden);
}
void hiDiveBar(Mesh &m){
    auto root=m.place(hiDive());
    m.block({0,5.61f,-.663f},{20.06f,14.01f,1.319f},cement);
    m.block({-2.79f,5.475f,1.703f},{12.071f,10.91f,3.406f},mint);
    m.triangle({-8.81f,.019f,3.347f},{3.245f,.019f,3.347f},{-2.801f,.019f,5.117f},mint);
    for(int sign:{-1,1}){
        V ridge{-2.784f,5.284f,5.028f},eave=ridge+V(sign*6.498f,0,-1.759f);
        m.beam(ridge,eave,11.988f,.156f,shingle);
        m.beam(ridge-north*5.98f,eave-north*5.98f,.092f,.184f,espresso);
        m.block({-2.792f,0,1.29f+sign*.06f},{12.078f,.088f,.076f},espresso);
    }
    for(int i=0;i<4;i++)
        lunchWindow(m,{-7.401f+i*3.024f,0,2.543f},1.867f,1.371f,espresso);
    m.block({-2.728f,0,4.021f},{1.045f,.184f,.684f},espresso);
    for(int j=0;j<3;j++)m.block({-2.728f,-.099f,3.813f+j*.17f},{.754f,.088f,.096f},soot);
    m.block({5.883f,5.43f,2.462f},{5.34f,10.86f,4.924f},mat(0x758b7c,Stucco));
    m.beam({5.899f,-.586f,5.093f},{5.899f,11.28f,4.748f},6.48f,.166f,shingle);
    m.block({5.892f,-.555f,5.063f},{6.62f,.183f,.162f},espresso);
    m.block({5.892f,-.038f,3.348f},{5.34f,.107f,.091f},espresso);
    lettering(m,{5.501f,-.133f,4.061f},east,up,"HI DIVE",.572f,soot,1.97f,.915f,1.716f,.077f);
    for(int j=0;j<3;j++)m.ring({7.092f+j*.367f,-.084f,3.793f},north,.137f,.032f,salt,16);
    lunchWindow(m,{5.404f,0,2.01f},2.367f,1.124f,espresso,false);
    lettering(m,{5.439f,-.175f,1.239f},east,up,"DRAANKS",.156f,ivory);
    m.beam({5.431f,-.03f,3.01f},{5.431f,-.628f,2.559f},2.81f,.049f,espresso);
    m.block({5.431f,-.605f,2.47f},{2.818f,.051f,.205f},espresso);
    for(int j:{-1,1})m.pipe({5.43f+j*1.264f,-.061f,1.982f},{5.43f+j*1.293f,-.561f,2.515f},.026f,soot);
    m.block({7.437f,-.016f,1.84f},{.866f,.146f,1.292f},ivory);
    m.plane({7.437f,-.099f,1.842f},east*.792f,up*1.184f,carbon);
    for(int j=0;j<11;j++)m.plane({7.4f,-.111f,2.231f-.074f*j},east*(.497f+.093f*sinf(j)),up*.011f,ivory);
    {
        auto side=m.place(spin({8.57f,.283f,0},.5f*pi));
        m.block({1.09f,-.09f,1.28f},{1.629f,.173f,2.56f},espresso);
        lunchWindow(m,{1.09f,-.176f,1.74f},1.254f,1.432f,espresso);
        for(float x:{3.543f,5.923f,8.316f})lunchWindow(m,{x,0,2.05f},1.795f,1.478f,espresso);
        m.beam({1.18f,0,3.276f},{1.18f,-1.199f,2.799f},2.967f,.103f,espresso);
        m.block({1.18f,-1.221f,2.727f},{2.991f,.066f,.19f},espresso);
        lettering(m,{1.18f,-1.263f,2.739f},east,up,"HI DIVE",.099f,ivory);
    }
    exhaust(m,{-4.122f,1.84f,4.58f},.319f);
    ventilator(m,{1.106f,3.263f,3.961f},1.084f,.952f);
    exhaust(m,{4.17f,5.223f,4.85f},.421f);
    m.pipe({-1.81f,1.431f,4.639f},{-1.81f,1.431f,6.462f},.133f,tin,6);
}
void dockPatio(Mesh &m){
    auto root=m.place(frontage(432.416f,12.279f));
    m.block({0,3.154f,-.43f},{12.183f,12.53f,.855f},cement);
    Mat canvas=mat(0xe0dacc,Fabric);
    for(int sign:{-1,1}){
        for(int side:{-1,1})
            m.pipe({sign*3.182f,side*2.952f+4.117f,0},{sign*3.182f,side*2.952f+4.117f,2.766f},.03f,tin);
        m.beam({0,4.117f,3.913f},{sign*3.374f,4.117f,2.753f},6.36f,.071f,canvas);
        m.triangle({0,4.117f+sign*3.174f,3.913f},{-3.39f,4.117f+sign*3.174f,2.711f},{3.39f,4.117f+sign*3.174f,2.711f},canvas);
        m.block({sign*3.353f,4.11f,2.629f},{.061f,6.304f,.219f},canvas);
    }
    for(int i=0;i<6;i++){
        float x=(i%3-1)*2.744f;
        float y=i<3?.201f:3.396f;
        auto table=m.place(Frame({x,y,0}));
        for(int sign:{-1,1}){
            m.bevel({0,sign*.66f,.471f},{2.301f,.278f,.063f},.016f,teak);
            for(int d:{-1,1})m.beam({d*.841f,sign*.649f,0},{d*.841f,sign*.101f,.771f},.09f,.092f,iron);
        }
        for(int j=-2;j<=2;j++)m.block({0,j*.159f,.799f},{2.319f,.151f,.074f},teak);
        m.cone({.38f,.15f,.838f},{.38f,.15f,1.033f},.047f,.064f,ivory);
        m.cone({-.167f,-.14f,.838f},{-.167f,-.14f,.973f},.049f,.054f,crimson);
        m.pipe({.38f,.15f,1.007f},{.38f,.15f,1.027f},.071f,soot);
    }
    m.block({0,-1.58f,.941f},{8.17f,.052f,.087f},iron);
    for(int j=-22;j<=22;j++)m.pipe({j*.182f,-1.58f,.058f},{j*.182f,-1.58f,.932f},.017f,iron,6);
    for(int j=-4;j<=4;j++)m.bevel({j*1.01f,-1.58f,.131f},{.307f,.367f,.263f},.022f,salt);
}
}
void pierCafes(World &world){
    Mesh &m=world.set();
    redsLunchCounter(m);
    hiDiveBar(m);
    dockPatio(m);
    for(float s=390.32f;s<409.f;s+=1.673f) {
        V base=roadPoint(2.246f,s,quay);
        m.pipe(base,base+up*.039f,.139f,cement);
        m.cone(base,base+up*.963f,.047f,.04f,ivory,9);
        for(float h:{.519f,.797f})m.pipe(base+up*h,base+up*(h+.067f),.047f,tint(ivory,.63f),8);
    }
    V p=roadPoint(.996f,382.45f,quay);
    m.pipe(p,p+up*3.3f,.396f,mat(0x3589ad,Enamel),28);
    m.pipe(p,p+up*.49f,.458f,tin,28);
    m.pipe(p+up*3.09f,p+up*3.452f,.424f,golden,28);
    m.pipe(p+up*3.459f,p+up*3.814f,.396f,tin,28);
    for(int j=0;j<8;j++)m.ring(p+up*(.059f*j),up,.444f,.026f,tin);
    lettering(m,p+up*1.894f-north*.402f,up,-east,"PORT OF SAN FRANCISCO",.123f,ivory,1.55f,.87f);
}
}
