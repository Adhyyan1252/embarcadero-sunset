#include "wharf.hpp"

namespace {
using namespace wharf;
const Mat plaster=mat(0xe3dcc6,Stucco),trim=mat(0xf2eadc,Stucco);
const Mat recess=mat(0x8e8576,Stucco),concrete=mat(0xa7a499,Aggregate);
const Mat cap=mat(0xbfb8a6,Aggregate),base=mat(0x848072,Granite);
const Mat black=mat(0x272825,Enamel),rust=mat(0x684239,WearPlate);
const Mat iron=mat(0x43453f,Rail),grey=mat(0x636b66,Enamel),putty=mat(0xa9a795,Enamel);
const Mat brown=mat(0x563e2d,Wood),dark=mat(0x39291f,Wood),red=mat(0xa03e2a,Enamel);
const Mat white=mat(0xededda,Letter),tile=mat(0x875338,Tile);
const Mat charcoal=mat(0x202b2e,Glass),shade=mat(0x34403f,DarkWindow);
const Mat brass=mat(0xb59957,Brass),galv=mat(0x9a9b87,Galvanized);

// The principal portal faces the Embarcadero. The roll-up freight door
// is recessed beneath a semicircular multipane steel arched transom.
void portal(Mesh &m,float radius,float h){
    Seed s(280118);
    V center{0,.097f,h};
    auto arc=[&](float r,float a){
        return center+V(r*cosf(a),0,r*sinf(a));
    };
    m.block({0,.22f,h*.5f},{radius*2.2f,.177f,h},black);
    m.block({0,.093f,.11f},{radius*1.96f,.219f,.22f},grey);
    for(int k=0;k<64;k++){
        float pitch=h/64;
        float z=pitch*(k+.5f);
        m.block({0,.082f,z},{2*radius,.073f,pitch-.002f},tint(grey,s.range(.949f,1.027f)));
        m.block({0,.039f,z-.31f*pitch},{2*radius,.019f,.013f},tint(grey,.82f));
    }
    for(int d:{-1,1}){
        float x=radius*d;
        m.block({x,.11f,h*.5f},{.37f,.63f,h},recess);
        m.block({x-d*.122f,-.107f,h*.5f},{.128f,.181f,h},brown);
        m.bevel({x+.203f*d,-.236f,h*.5f},{.452f,.307f,h},.016f,trim);
        m.bevel({x+.224f*d,-.274f,.61f},{.534f,.482f,1.22f},.016f,base);
        m.bevel({x+.22f*d,-.214f,h-.092f},{.68f,.551f,.217f},.047f,cap);
        m.bevel({x+.22f*d,-.224f,h+.058f},{.757f,.628f,.103f},.011f,trim);
        V guard{x-.096f*d,-.491f,0};
        m.pipe(guard,guard+up*.85f,.178f,black,19);
        m.oval(guard+up*.85f,{.178f,.178f,.114f},iron,18);
        m.pipe(guard+up*.591f,guard+up*.664f,.18f,mat(0xcdb26a,Enamel));
        m.pipe(guard,guard+up*.136f,.243f,iron,18);
    }
    for(int i=0;i<64;i++){
        float a=pi*i/64,b=pi*(i+1)/64;
        V p=arc(radius,a),q=arc(radius,b);
        m.triangle(center,p,q,tint(shade,s.range(.92f,1.14f)));
        m.face(p,q,q-north*.291f,p-north*.291f,recess);
        V a0=arc(radius+.016f,a)-north*.461f,b0=arc(radius+.016f,b)-north*.461f;
        V a1=arc(radius+.483f,a)-north*.461f,b1=arc(radius+.483f,b)-north*.461f;
        m.face(a0,a1,b1,b0,tint(trim,1+.016f*cosf(.92f*i)));
        m.face(a1,a1+north*.49f,b1+north*.49f,b1,recess);
        m.face(a0,a0+north*.49f,b0+north*.49f,b0,plaster);
        m.beam(p-north*.102f,q-north*.102f,.101f,.139f,brown,north);
        m.pipe(a1,b1,.056f,cap,7,false);
        if(i%4==0)m.beam(a0,a1,.014f,.018f,concrete,north);
    }
    for(int i=-10;i<=10;i++){
        float x=i*radius/11;
        float rise=sqrtf(sqr(radius)-sqr(x));
        m.beam({x,.012f,h},{x,.012f,h+rise},i%4?.046f:.086f,.113f,iron,north);
    }
    for(int i=0;i<8;i++){
        float y=float(i)*radius/8;
        float w=sqrtf(sqr(radius)-sqr(y));
        m.block({0,.019f,h+y},{2*w,.111f,.064f},iron);
    }
    m.bevel({0,-.033f,h},{2*radius,.42f,.283f},.027f,iron);
    m.block({0,-.243f,h+.13f},{2*radius,.067f,.039f},putty);
    m.bevel({0,-.425f,h+radius+.269f},{.574f,.237f,.681f},.017f,trim);
    m.block({0,-.461f,h+radius+.55f},{.659f,.228f,.133f},cap);
}

void glassBay(Mesh &m,float x,float z,float w,float h,int cols,int rows,Seed &s,bool shop){
    auto f=m.place(Frame({x,0,z}));
    Mat panelFrame=shop?iron:grey;
    m.block({0,.057f,0},{w+.198f,.123f,h+.128f},recess);
    m.block({0,-.019f,0},{w,.079f,h},black);
    float pane=w/cols,row=h/rows;
    for(int j=0;j<rows;j++)for(int i=0;i<cols;i++) {
        float x=(i+.5f)*pane-w*.5f;
        float y=(j+.5f)*row-h*.5f;
        Mat glass=tint(shop?charcoal:shade,s.range(.765f,1.321f));
        if(!shop && s.chance(.057f)) glass=tint(mat(0x7b766b,Glass),s.range(.66f,.841f));
        m.block({x,-.064f,y},{pane-.026f,.029f,row-.029f},glass);
        if(s.chance(.23f)){
            m.block({x,-.083f,y+row*.38f},{pane-.025f,.011f,row*.192f},tint(glass,1.47f));
        }
    }
    for(int i=0;i<=cols;i++){
        float x=-w*.5f+pane*i;
        bool upright=i==0 || i==cols || i%3==0;
        m.bevel({x,-.099f,0},{upright?.076f:.033f,.108f,h+.056f},.003f,panelFrame);
        if(upright)m.block({x,-.154f,0},{.019f,.022f,h+.039f},grey);
    }
    for(int i=0;i<=rows;i++){
        float y=i*row-h*.5f;
        m.block({0,-.114f,y},{w+.081f,.099f,i==0||i==rows?.069f:.037f},panelFrame);
    }
    for(int d:{-1,1}){
        m.block({d*(.5f*w+.087f),-.093f,0},{.092f,.168f,h+.193f},plaster);
    }
    m.bevel({0,-.096f,-h*.5f-.115f},{w+.392f,.379f,.164f},.011f,cap);
    m.bevel({0,-.11f,-h*.5f-.027f},{w+.461f,.431f,.068f},.011f,trim);
    m.block({0,-.092f,.5f*h+.066f},{w+.33f,.213f,.107f},plaster);
}

void doorway(Mesh &m,V p,float width) {
    auto f=m.place(Frame(p));
    m.bevel({0,-.07f,1.74f},{width+.318f,.18f,3.44f},.026f,recess);
    m.bevel({0,-.154f,1.695f},{width,.088f,3.39f},.006f,black);
    for(int d:{-1,1}){
        float x=.25f*d*width;
        m.block({x,-.224f,1.275f},{.486f*width,.069f,2.55f},iron);
        m.block({x,-.261f,1.468f},{.488f*width-.17f,.018f,1.901f},charcoal);
        m.block({x,-.261f,2.992f},{.48f*width-.123f,.056f,.653f},shade);
        m.block({x,-.262f,.226f},{.484f*width-.081f,.015f,.327f},grey);
        m.pipe({.116f*d,-.353f,.806f},{.116f*d,-.353f,1.411f},.021f,brass);
        for(float z:{.819f,1.391f})m.pipe({.116f*d,-.353f,z},{.116f*d,-.244f,z},.019f,brass);
    }
    m.block({-.34f,-.278f,1.668f},{.211f,.016f,.284f},white);
    for(int i=0;i<8;i++)m.block({-.34f,-.288f,1.76f-i*.026f},{.18f,.002f,.006f},iron);
    m.bevel({0,-.228f,.022f},{width+.291f,.571f,.051f},.013f,concrete);
}

void lantern(Mesh &m,V origin) {
    auto f=m.place(Frame(origin));
    m.pipe({},-north*.168f,.172f,brown,20);
    m.bend(-north*.139f,-north*.79f+up*.422f,-north*.756f-up*.003f,.037f,iron,9);
    V p{0,-.755f,-.044f};
    m.lathe(p,{{.091f,.091f},{.152f,.042f},{.182f,-.046f},{.292f,-.182f},
                {.334f,-.201f},{.339f,-.231f},{.282f,-.221f},{.081f,-.114f}},iron,28,true);
    m.oval(p-up*.22f,{.257f,.257f,.071f},mat(0xdbd6bd,Ceramic),18);
    m.ring(p-up*.22f,up,.333f,.012f,grey,24,6);
}
void drain(Mesh &m,float x,float eave){
    for(float h=.52f;h<eave;h+=1.95f){
        m.block({x,-.21f,h},{.099f,.427f,.058f},rust);
        m.pipe({x,-.341f,h-.033f},{x,-.341f,h+.033f},.112f,grey,14);
    }
    m.pipe({x,-.341f,.217f},{x,-.341f,eave-.537f},.092f,putty,18);
    m.pipe({x,-.341f,.136f},{x,-.341f,.942f},.104f,grey,17);
    m.bend({x,-.341f,.208f},{x,-.341f,.112f},{x,-.53f,.108f},.102f,grey,7);
    m.pipe({x,-.53f,.108f},{x,-.539f,.108f},.091f,black,17);
    m.bend({x,-.341f,eave-.545f},{x,-.389f,eave-.283f},{x,-.793f,eave-.242f},.089f,putty,8);
    m.cone({x,-.787f,eave-.291f},{x,-.788f,eave-.014f},.121f,.219f,grey,11);
}

void tileRun(Mesh &m,V a,V b,float spacing,int rows,bool hipStart=false,bool hipEnd=false) {
    // Roof fields run up the slope in pan tiles, with glazed half-round caps.
    Seed s(361);
    V axis=unit(b-a),step=unit(cross(up,axis))*spacing;
    for(int n=0;n<rows;n++){
        V p=a+step*n;
        float span=length(b-a);
        // Both adjacent eaves meet the hip at the same pitch.
        float run=span;
        if(hipStart)run=min(run,spacing*(.5f+n)*1.031f);
        if(hipEnd)run=min(run,spacing*(rows-.5f-n)*1.031f);
        V end=p+axis*run;
        Mat terracotta=tint(tile,s.range(.76f,1.161f));
        m.beam(p,end,spacing,.064f,terracotta);
        m.pipe(p-step*.43f,end-step*.43f,.082f,terracotta,10);
        for(int j=0;j<5 && j*.341f<run;j++) {
            V start=p-step*.43f+axis*(.341f*j);
            m.cone(start,start+axis*min(run-j*.341f,.333f),.102f,.083f,tint(terracotta,s.range(.91f,1.07f)),10,false);
            m.ring(start,axis,.093f,.009f,terracotta,11,4);
        }
        m.pipe(p-step*.43f-axis*.002f,p-step*.43f-axis*.005f,.076f,dark,10);
    }
}
void eaves(Mesh &m,float x0,float x1,float h,bool hipStart=false,bool hipEnd=false) {
    float len=x1-x0;
    m.bevel({.5f*(x1+x0),-.19f,h-.181f},{len+.13f,1.631f,.237f},.024f,dark);
    m.bevel({.5f*(x1+x0),-.999f,h-.151f},{len+.13f,.117f,.312f},.013f,brown);
    m.beam({x0,-1.125f,h-.042f},{x1,-1.125f,h-.042f},.216f,.151f,grey,up,.041f);
    int n=roundf(len/.56f);
    for(int i=0;i<n;i++){
        float x=mix(x0,x1,(i+.5f)/n);
        m.beam({x,-.013f,h-.472f},{x,-.986f,h-.343f},.145f,.201f,brown);
        m.bevel({x,-.87f,h-.423f},{.142f,.228f,.128f},.021f,brown);
        if(i%4==2 && !(hipStart && hipEnd && abs(x)<1.96f)) {
            m.bevel({x,-.106f,h-.717f},{.174f,.236f,.714f},.018f,brown);
            m.beam({x,-.191f,h-.951f},{x,-.747f,h-.405f},.121f,.18f,brown);
            m.pipe({x,-.229f,h-1.008f},{x,-.249f,h-1.008f},.031f,iron);
        }
    }
    float spacing=len/(2*n);
    float from=x1-spacing*.5f;
    tileRun(m,{from,-1.063f,h+.018f},{from,2.8f,h+.98f},spacing,2*n,hipEnd,hipStart);
}

void sideBays(Mesh &m,float start,float end,int count,Seed &s) {
    const float height=8.411f;
    float span=end-start,w=span/count;
    float mid=(end+start)*.5f;
    m.block({mid,pierDepth*.5f,height*.5f},{span,pierDepth,height},plaster);
    m.bevel({mid,.013f,.416f},{span,.294f,.837f},.014f,base);
    m.bevel({mid,-.097f,.869f},{span,.234f,.139f},.021f,cap);
    m.block({mid,-.087f,4.211f},{span,.258f,.127f},trim);
    m.block({mid,-.014f,4.013f},{span,.101f,.176f},cap);
    for(int i=0;i<count;i++){
        float x=start+(i+.5f)*w;
        m.block({x-w*.5f,-.01f,4.2f},{.486f,.349f,8.4f},plaster);
        m.bevel({x-w*.5f,-.105f,1.01f},{.607f,.431f,2.023f},.018f,base);
        m.block({x-.5f*w,-.169f,2.039f},{.692f,.416f,.14f},cap);
        Mat color=tint(plaster,s.range(.962f,1.039f));
        m.block({x,.021f,4.23f},{w-.474f,.082f,8.29f},color);
        glassBay(m,x,5.983f,w*.737f,2.223f,7,4,s,false);
        if(i%3==0 && w>5.2f){
            doorway(m,{x,0,0},1.84f);
            for(int d:{-1,1})
                glassBay(m,x+d*(w*.251f+.391f),2.162f,w*.5f-1.809f,2.216f,3,4,s,true);
        }else{
            glassBay(m,x,2.214f,w-.981f,2.363f,8,4,s,true);
        }
        if(i%2==0)lantern(m,{x-.5f*w,-.167f,3.907f});
        if(i%4==1)drain(m,x-.5f*w,height);
    }
    eaves(m,start<0?start-1.083f:start,end,height,start<0);
}

void pediment(Mesh &m,Seed &s){
    const float w=7.112f,h=9.37f,rise=2.44f;
    m.block({0,pierDepth*.5f-.099f,h*.5f},{2*w,pierDepth+.081f,h},plaster);
    m.polygon({{-w,-.14f,h},{w,-.14f,h},{0,-.14f,h+rise}},north*pierDepth,plaster,plaster);
    {
        auto arch=m.place(Frame(-north*.261f));
        portal(m,3.835f,5.806f);
    }
    lettering(m,{0,-.196f,10.653f},east,up,"PIER 38",.636f,black,1.519f,.899f,4.5f,.099f);
    for(int d:{-1,1}){
        doorway(m,{d*5.657f,-.176f,0},1.426f);
        {
            auto jamb=m.place(Frame(-north*.167f));
            glassBay(m,d*5.669f,5.913f,1.491f,2.362f,3,5,s,false);
        }
        lantern(m,{d*5.642f,-.183f,4.142f});
        m.bevel({d*6.917f,-.16f,4.56f},{.551f,.416f,9.13f},.023f,trim);
        m.bevel({d*6.917f,-.209f,.835f},{.73f,.551f,1.671f},.016f,base);
        m.bevel({d*6.917f,-.208f,1.719f},{.819f,.612f,.117f},.008f,cap);
        V a{d*(w+.81f),5.58f,h-.079f},b{0,5.58f,h+rise};
        m.beam(a,b,13.94f,.248f,dark);
        tileRun(m,a+north*(d*6.83f)+up*.137f,b+north*(d*6.83f)+up*.137f,.256f,54);
        for(int start=0;start<2;start++){
            float dy=6.90f-start*.083f;
            m.beam(a-north*dy,b-north*dy,.157f,.421f,brown);
            m.beam(a-north*dy-up*.147f,b-north*dy-up*.147f,.192f,.043f,cap);
        }
        for(int j=0;j<5;j++){
            V p=mix(a,b,(j+.85f)/5)-north*6.231f-up*.223f;
            m.bevel(p,{.211f,1.492f,.294f},.024f,brown);
            m.bevel(p-north*.582f-up*.114f,{.181f,.281f,.239f},.027f,dark);
            m.ball(p-north*.749f,.056f,iron,9);
        }
        m.beam({d*6.91f,-.33f,8.99f},{d*6.91f,-1.071f,h-.113f},.212f,.239f,dark);
    }
    m.pipe({0,-1.41f,h+rise+.14f},{0,12.47f,h+rise+.14f},.16f,tile,18);
    m.cone({0,-.61f,h+1.9f},{0,-.61f,15.71f},.074f,.036f,putty,14);
    m.ball({0,-.61f,15.73f},.081f,brass);
    for(float z:{11.28f,11.67f})m.beam({0,-.643f,z},{0,.139f,z},.181f,.111f,brown);
    m.pipe({-.079f,-.61f,15.66f},{-.128f,-.61f,11.89f},.0061f,putty,5);
}

void endOffice(Mesh &m,Seed &s,Frame wall) {
    auto face=m.place(wall);
    const float hw=.5f*pierDepth;
    for(int d:{-1,1}){
        float center=hw*.481f*d;
        for(int k=-1;k<=1;k++)
            glassBay(m,center+k*1.511f,6.116f,1.111f,1.683f,2,4,s,false);
        glassBay(m,center,3.078f,4.24f,1.868f,8,4,s,true);
        m.bevel({d*(hw-.212f),-.106f,4.076f},{.381f,.225f,8.036f},.013f,trim);
        m.bevel({d*hw*.5f,-.125f,2.05f},{hw-.113f,.27f,.092f},.011f,plaster);
    }
    m.bevel({0,-.109f,4.22f},{.492f,.246f,8.37f},.011f,trim);
    m.bevel({0,-.114f,.171f},{pierDepth,.33f,.34f},.02f,cap);
    m.block({0,-.113f,4.417f},{pierDepth,.216f,.113f},trim);
    m.block({0,-.113f,7.688f},{pierDepth,.216f,.154f},trim);
    m.bevel({-2.91f,-.179f,1.397f},{2.369f,.161f,2.794f},.018f,iron);
    m.block({-2.91f,-.275f,1.415f},{2.227f,.053f,2.643f},grey);
    m.block({-2.91f,-.306f,1.433f},{.029f,.023f,2.606f},iron);
    m.bevel({-2.91f,-.786f,.115f},{3.641f,1.391f,.229f},.021f,base);
    for(int d:{-1,1}){
        m.pipe({-2.91f+d*.087f,-.342f,1.102f},{-2.91f+d*.087f,-.342f,1.452f},.022f,galv);
    }
    drain(m,hw-.163f,8.53f);
    eaves(m,-hw-1.06f,hw+1.062f,8.411f,true,true);
    for(int d:{-1,1}){
        V a{d*(hw+1.062f),-1.063f,8.479f},b{d*(hw-2.8f),2.8f,9.441f};
        m.pipe(a,b,.161f,tile,16);
        for(int i=0;i<16;i++){
            float t=i/16.f;
            m.cone(mix(a,b,t),mix(a,b,t+.06f),.178f,.163f,tint(tile,s.range(.82f,1.15f)),14);
        }
    }
    m.beam({-hw+2.8f,2.82f,9.39f},{hw-2.8f,2.82f,9.39f},.24f,.18f,grey);
}
}

void bulkhead(World &world){
    Mesh &m=world.set();
    Seed s(725673);
    float mid=(pierApron-229.75f)*.5f,len=229.75f+pierApron;
    m.block({13.92f,mid,quay-.621f},{12.14f,len,1.212f},base);
    m.block({13.91f,mid,quay-.042f},{11.942f,len-.017f,.081f},concrete);
    for(float y=-229.61f;y<pierApron-.76f;y+=4.819f){
        m.pipe({18.24f,y,-.7f},{18.24f,y,2.64f},.41f,base,8);
    }
    {
        auto f=m.place(Frame({pierFront,pierCenter,quay},-north,east,up));
        sideBays(m,-23.27f,-7.109f,3,s);
        sideBays(m,7.109f,72.44f,11,s);
        pediment(m,s);
    }
    const float center=pierFront+pierDepth*.5f;
    endOffice(m,s,Frame({center,pierOfficeEnd+.026f,quay},-east,-north,up));
    endOffice(m,s,Frame({center,pierCenter-72.466f,quay},east,north,up));
    // A mooring stripe at the corner and the short fence at the end
    // of the loading yard are visible through the promenade railing.
    V corner{9.04f,pierApron-.224f,quay};
    for(int k=0;k<=4;k++){
        V p=corner+east*(k*1.337f);
        m.pipe(p,p+up*1.059f,.036f,galv);
        if(k<4)for(int j=0;j<6;j++)
            m.pipe(p+up*(.18f+.169f*j),p+east*1.337f+up*(.18f+.169f*j),.019f,galv,8);
    }
    for(int i=0;i<5;i++){
        V p{6.68f+1.871f*i,pierOfficeEnd+2.49f,quay};
        if(i==3)continue;
        m.pipe(p,p+up*.729f,.053f,grey,12);
        m.pipe(p+up*.701f,p+up*.739f,.059f,trim,12);
    }
}
