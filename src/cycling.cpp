#include "pedestrian.hpp"
#include "bikeroutes.hpp"

namespace {
using namespace wharf;
using namespace passersby;
constexpr float radius=.344f;
constexpr V bottom{0,0,.278f},front{0,.624f,radius},back{0,-.437f,radius};
constexpr V crown{0,.519f,.726f},bar{0,.569f,1.008f};
constexpr V saddle{0,-.194f,.967f},jointTop{0,-.149f,.809f};
const Mat tire=mat(0x202227,Rubber),rim=mat(0x424342,Metal),spoke=mat(0x9a9c9a,Chrome);
const Mat leather=mat(0x252426,Leather),silver=mat(0xb5b9bc,Metal),chain=mat(0x615f58,Metal);
const Mat reflective=mat(0xd7d5c6,Enamel),reflector=mat(0xae221c,TaillightLens);

V crank(int d,float angle){
    return bottom+V(.101f*d,.172f*d*sinf(angle),.172f*d*cosf(angle));
}
void wheel(Mesh &m,V hub,float angle,bool close,bool road) {
    auto spin=m.place(pitch(hub,-angle));
    float tube=road?.016f:.022f;
    int n=close?68:32;
    m.ring({},east,radius-tube,tube,tire,n,close?11:7);
    m.ring({},east,radius-2*tube,.009f,rim,n,6);
    m.pipe({-.051f,0,0},{.051f,0,0},.014f,silver,9);
    for(int d:{-1,1}){
        V flange{d*.033f,0,0};
        m.pipe(flange,flange+east*(d*.004f),.023f,rim,10);
        if(close){
            m.ring(east*(d*.011f),east,radius-2*tube+.004f,.0021f,silver,n,4);
            m.ring(east*(d*tube*.91f),east,radius-tube*1.314f,.0014f,reflective,n,4);
            m.pipe(east*(.051f*d),east*(.058f*d),.008f,chain,6);
        }
        for(int i=0;i<14;i++){
            float a=(i+.25f*d)*tau/14;
            V q{0,cosf(a),sinf(a)};
            float b=a+(i%2?1.141f:-1.141f);
            V start=flange+V(0,.02f*cosf(b),.02f*sinf(b));
            V end=q*(radius-2*tube);
            m.pipe(start,end,.00116f,spoke,4,false);
            if(close)m.pipe(end-.021f*q,end,.00231f,chain,5,false);
        }
    }
    m.pipe({0,0,.285f},{0,0,.326f},.0031f,chain,6);
    if(!road) m.oval({0,.238f,0},{.008f,.016f,.061f},mat(0xe29a32,Enamel),8,4,.64f);
    if(!close)return;
    V center=-east*.043f;
    for(int k=0;k<6;k++){
        float a=tau*k/6;
        m.beam(center+V(0,.014f*cosf(a),.014f*sinf(a)),
               center+V(0,.078f*cosf(a+.3f),.078f*sinf(a+.3f)),.01f,.004f,silver,east);
    }
    m.ring(center,east,.078f,.0064f,silver,26,5);
}

void drive(Mesh &m,float phase,bool near) {
    m.pipe(bottom-east*.059f,bottom+east*.059f,.028f,chain);
    V ring=bottom+east*.061f,hub=back+east*.046f;
    m.ring(ring,east,.093f,.0081f,rim,near?44:24,5);
    m.pipe(hub,hub+east*.012f,.042f,chain,near?17:8);
    m.pipe(ring+up*.096f,hub+up*.042f,.0049f,chain,5,false);
    V tension=hub+V(.001f,-.048f,-.106f);
    m.pipe(ring-up*.096f,tension-up*.019f,.0049f,chain,5,false);
    m.beam(hub,tension,.017f,.016f,rim);
    m.pipe(tension-east*.006f,tension+east*.006f,.019f,tire);
    m.pipe(tension-north*.017f,hub-north*.042f,.0045f,chain,5,false);
    for(int i=0;i<5;i++){
        float angle=phase+i*tau/5;
        m.beam(ring,ring+V(0,.094f*sinf(angle),.094f*cosf(angle)),.019f,.009f,rim,east);
    }
    for(int d:{-1,1}){
        V center=crank(d,phase);
        V delta=east*(.035f*d);
        m.beam(bottom+east*(d*.066f),center-delta,.029f,.014f,rim,east,.004f);
        m.pipe(center-delta,center+delta,.008f,silver,6);
        m.block(center,{.084f,.067f,.017f},rim);
        if(near)for(int e:{-1,1})m.block(center+north*(.034f*e),{.054f,.002f,.011f},mat(0xe9882a,Enamel));
    }
}

void shareBike(Mesh &m,Mat frame,Mat panel) {
    // Shield over the spokes and the high rear fender of the docked bikes.
    auto arch=[](float a,float r){return V(0,r*cosf(a),r*sinf(a));};
    for(int d:{-1,1}){
        V side=back+east*(.046f*d);
        m.patch(36,3,panel,[&](float u,float v){
            return side+arch(mix(.739f,3.138f,u),mix(.136f,.369f,v));
        });
        for(float r:{.139f,.368f}){
            m.sweep(36,6,rim,[&](float u){
                return pair{side+arch(mix(.739f,3.138f,u),r),.007f};
            },east);
        }
        V p=side+V(d*.009f,-.079f,.241f);
        lettering(m,p,north*d,up,"BAY",.066f,reflective,1.36f,.794f);
        lettering(m,p-up*.063f,north*d,up,"WHEELS",.042f,reflective);
        for(V hub:{front,back}) {
            m.ring(hub+east*(.025f*d),east,.306f,.0037f,reflective,48,5);
            m.pipe(hub,hub+east*(.073f*d),.064f,rim,16);
            m.pipe(hub+east*(.073f*d),hub+east*(.077f*d),.042f,silver,16);
        }
    }
    for(V hub:{front,back}){
        m.patch(40,5,rim,[&](float u,float v){
            float end=hub.y>0?2.851f:3.32f;
            return hub+arch(mix(.817f,end,u),.373f-.012f*sqr(2*v-1))+east*(.092f*v-.046f);
        });
    }
    m.bevel({0,-.794f,.482f},{.121f,.039f,.091f},.016f,tire);
    m.bevel({0,-.817f,.49f},{.091f,.019f,.04f},.008f,reflector);
    m.beam(bottom,crown,.079f,.114f,frame,east,.019f);
    m.pipe(bottom,jointTop,.036f,frame,16);
    m.bevel({.074f,-.211f,.318f},{.047f,.519f,.114f},.018f,rim);
    m.pipe({0,.513f,.841f},{0,.721f,.841f},.039f,rim,14);
    m.bevel({0,.71f,.795f},{.382f,.294f,.193f},.029f,rim);
    m.bevel({0,.699f,.846f},{.327f,.244f,.151f},.024f,tire);
    for(int d:{-1,1}) {
        V c{.192f*d,.713f,.814f};
        m.bevel(c,{.009f,.213f,.116f},.004f,panel);
        for(int i=0;i<3;i++)
            m.bevel(c+V(.005f*d,0,.031f*(i-1)),{.008f,.165f,.016f},.003f,tire);
    }
    m.bevel({0,.831f,.936f},{.278f,.051f,.069f},.009f,tire);
    m.bevel({0,.881f,.562f},{.094f,.17f,.073f},.021f,silver);
}

void bicycle(Mesh &m,float dist,float phase,Mat frame,bool road,bool close,Mat rentalPanel=0) {
    for(V p:{front,back})wheel(m,p,dist/radius,close,road);
    V head{0,.477f,.87f},neck{0,.44f,.981f};
    drive(m,phase,close);
    m.pipe(bottom,jointTop,.021f,frame,11);
    m.pipe(jointTop,saddle,.014f,rim);
    m.pipe(bottom,crown,.027f,frame,11);
    m.pipe(crown,head,.024f,frame,11);
    m.pipe(head,neck,.017f,rim,9);
    if(!rentalPanel)m.pipe(jointTop-up*(road?0:.184f),head-up*.031f,.019f,frame,10);
    m.pipe(neck,bar,.017f,rim);
    m.pipe(bar-east*.29f,bar+east*.29f,.012f,rim);
    m.oval(saddle+V(0,-.036f,-.015f),{.074f,.102f,.031f},leather,14,7,.791f);
    m.oval(saddle+V(0,.053f,-.016f),{.039f,.083f,.023f},leather,11,6,.84f);
    for(int d:{-1,1}){
        V offset=east*(.05f*d),rear=back+offset*1.212f,grip=bar+offset*5.11f;
        m.cone(bottom+offset*.64f,rear,.016f,.01f,frame,8);
        m.cone(rear,jointTop-east*(d*-.013f),.009f,.012f,frame,8);
        m.cone(front+offset,crown+offset*.72f,.012f,.018f,road?rim:frame,8);
        m.pipe(crown+offset*.72f,crown,.021f,road?rim:frame,7);
        m.pipe(grip-offset*1.39f,grip+offset*.791f,.019f,leather);
        m.beam(grip-offset*1.37f,grip-offset*1.53f+V(0,.064f,-.033f),.017f,.021f,rim);
        m.bend(grip-offset*1.53f+V(0,.064f,-.033f),grip+V(0,.056f,-.024f),grip+offset*.69f+V(0,.058f,-.039f),
               .008f,rim,6,6);
        m.bend(grip-offset*1.36f,bar+V(0,.271f,-.128f),crown+offset*.42f,.0036f,tire,11,5);
        if(close && !rentalPanel){
            m.bend(saddle+offset*.7f-up*.021f,saddle-up*.08f,saddle+north*.072f-up*.02f,.0034f,silver,7,5);
            V center=mix(bottom,crown,.471f)+offset*.51f;
            V axis=unit(crown-bottom);
            lettering(m,center,axis*d,cross(east,axis),"PACIFIC",.028f,reflective,1.39f,.72f);
        }
    }
    m.oval(saddle+V(0,-.046f,-.086f),{.032f,.019f,.018f},reflector,9,5,.614f);
    m.pipe(bar,bar+north*.044f,.033f,rim);
    m.pipe(bar+north*.043f,bar+north*.047f,.028f,reflective);
    if(rentalPanel){
        shareBike(m,frame,rentalPanel);
        return;
    }
    if(!road){
        V carrier=back+up*.405f;
        for(int d:{-1,1}){
            V a=carrier+east*(d*.078f);
            m.pipe(a+north*.201f,a-north*.191f,.007f,rim,7);
            for(int e:{-1,1})m.pipe(a+north*(e*.141f),back+east*(d*.069f),.006f,rim,7);
            m.pipe(a+north*.201f,jointTop,.007f,rim,6);
        }
        for(int i=-3;i<=3;i++){
            V rail=carrier+north*(i*.063f);
            m.pipe(rail-east*.078f,rail+east*.078f,.007f,rim,7);
        }
    }
    if(!close)return;
    V pos=mix(bottom,crown,.426f)+unit(cross(east,crown-bottom))*.064f;
    auto bottle=m.place(stand(pos,unit(crown-bottom)));
    m.lathe({},{{.031f,-.091f},{.035f,-.085f},{.035f,.033f},{.031f,.044f},
                  {.034f,.081f},{.029f,.085f},{0,.085f}},reflective,12);
    m.pipe(up*.085f,up*.101f,.028f,tire,12);
    m.pipe(up*.093f,up*.112f,.0091f,tire,9);
    m.ring({},up,.035f,.003f,rim,16,6);
}

void helmet(Mesh &m,Mat paint) {
    m.oval({0,-.021f,.119f},{.104f,.154f,.089f},tire,18,9,.831f);
    for(int k=-3;k<=3;k++){
        float x=k*.0292f;
        m.oval({x,-.021f,.156f-.0063f*k*k},
               {.0168f,.16f-.0046f*k*k,.058f},paint,13,7,.834f);
    }
    m.oval({0,.114f,.101f},{.087f,.068f,.011f},paint,17,6);
    for(int d:{-1,1}){
        V lock{d*.052f,.04f,-.056f};
        for(int j:{-1,1})m.beam({.083f*d,.061f*j,.089f},lock,.0037f,.014f,tire,east);
        m.pipe(lock,{0,.066f,-.051f},.006f,tire,6);
    }
}

void rider(Mesh &m,float t,U id,float dist,bool close){
    float angle=dist*tau/(id%2?5.18f:4.57f)+.13f*id;
    bool sport=id%2;
    Style style(id,Local);
    style.cap=false;
    style.shades=true;
    style.pack=!sport;
    style.hairdo=style.woman?Pony:Crop;
    style.shorts=sport;
    style.longSleeve=!sport;
    style.trousers=cotton(sport?0x1e2128:0x313b45);
    style.shirt=style.sleeve=cotton(sport?0x8b3524:0x526883);
    style.scale=1;
    style.hood=false;
    bicycle(m,dist,angle,mat(sport?0x46615f:0x3c464f,CarPaint),sport,close);
    Pose pose(style,Stroll,0,.11f,t);
    pose.hips=saddle+V(.017f*cosf(angle),.018f,.082f+.008f*cosf(angle*2));
    pose.bend=sport?.633f:.487f;
    pose.upper=pitch(pose.hips,-pose.bend).local(spin({},.041f*sinf(angle)));
    pose.step=angle;
    pose.head=pose.upper.local(pitch({0,.051f,.629f},pose.bend*.86f));
    for(int d:{-1,1}){
        Limb &leg=d>0?pose.right:pose.left;
        leg.hip=pose.hips+east*(d*.084f);
        V pedal=crank(d,angle);
        Frame shoe=pitch({},-.11f+.237f*d*cosf(angle-.461f));
        shoe.p=pedal+up*.009f-shoe.dir({0,.091f,0});
        leg.foot=shoe;
        leg.ankle=shoe.point({0,0,.091f});
        leg.knee=passersby::joint(leg.hip,leg.ankle,.446f,.435f,V(.063f*d,1,.15f));
        leg.shoulder=pose.upper.point({.193f*d,.008f,.462f});
        leg.wrist=bar+V(.247f*d,-.044f,.055f);
        leg.elbow=passersby::joint(leg.shoulder,leg.wrist,.312f,.263f,V(d*.34f,-.38f,-1));
        leg.hand=stand(leg.wrist,unit(V(0,.619f,-.786f)),east);
    }
    Figure{m,style,pose,close?3:1}.render();
    auto face=m.place(pose.head);
    helmet(m,mat(sport?0xd7d5c2:0x373f49,Enamel));
}
}

void parkedBikes(World &world){
    Mesh &m=world.set();
    for(int i:{7,16,21,26}){
        V base{1.568f,dockY(i),quay-.002f};
        auto rack=m.place(spin(base,.5f*pi+.017f*sinf(i*9.1f)));
        Mat frame=mat(i%3?0x333a45:0x2e6895,CarPaint);
        Mat panel=mat(i%3?0x3b385b:0x265382,Enamel);
        bicycle(m,i*.731f,2.034f*i,frame,false,true,panel);
    }
}

void cyclists(Mesh &m,Params &params,float t){
    for(const auto &trip:waterfront::riders){
        if(!trip.active(params.t))continue;
        float range=length(trip.point(trip.station(params.t))-params.open.pos);
        if(range>(trip.bridge?118:143))continue;
        auto placement=m.place(trip.pose(t));
        rider(m,t,trip.id,trip.travel(t),range<34);
    }
    for(const Ride &trip:rides){
        float distance=length(trip.position(params.t).p-params.open.pos);
        if(distance>147)continue;
        float dist=trip.travel(t);
        auto local=m.place(trip.position(t).local(turn({},north,.024f*sinf(dist*1.39f))));
        rider(m,t,trip.id,dist,distance<32);
    }
}
