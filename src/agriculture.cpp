#include "quayside.hpp"
#include "vehicles.hpp"

namespace waterfront {
namespace {
using namespace wharf;

// The 1915 Ferry Station Post Office, later the Agriculture Building.
// A low hip roof runs along the street. The postal loading hall projects
// out over the water, leaving a covered passage under the second floor.
constexpr float halfFront=25.83f,halfWing=6.697f;
const Mat clinker=mat(0x99553d,Brick),header=mat(0x7e4732,Brick);
const Mat castStone=mat(0xd49860,CutStone),buff=mat(0xdca368,CutStone);
const Mat plinth=mat(0xaca79e,Granite),copper=mat(0x394d42,Metal);
const Mat roofing=mat(0x894628,ClayRoof),bronzed=mat(0x685f4c,Metal);
const Mat glassPane=mat(0x475153,SashGlass),linen=mat(0xc2b7a8,Fabric);
const Mat transomMetal=mat(0x858373,Metal),brassKnob=mat(0xaf9355,Brass);
const Mat lattice=mat(0x918878,Enamel),soot=mat(0x232421,WearPlate);

void sashWindow(Mesh &m,float w,float lower,float h,Seed &r,bool transom){
    float top=lower+h;
    float cut=lower+(transom?.707f:.494f)*h;
    Seed interior(r.state+9387);
    bool light=interior.chance(transom?.253f:.283f);
    Mat pane=light?roomGlass(interior):tint(glassPane,r.range(.523f,1.085f));
    Mat frame=tint(lattice,r.range(.81f,1.174f));
    m.block({0,.249f,lower+h/2},{w+.04f,.031f,h+.014f},soot);
    for(int d:{-1,1}){
        m.block({d*w*.5f,.086f,lower+h*.5f},{.091f,.282f,h+.069f},bronzed);
        m.block({d*(w*.5f-.046f),.094f,lower+h*.5f},{.046f,.221f,h+.01f},lattice);
    }
    for(int j=0;j<2;j++){
        float left=w*(j*.5f-.5f);
        float mid=left+w*.25f;
        m.plane({mid,.228f,lower+h*.5f},east*(w*.499f),up*h,tint(pane,r.range(.93f,1.034f)));
        for(int i=0;i<3;i++)m.block({left+i*w*.25f,.158f,lower+h*.5f},
                                         {i==1?.031f:.063f,.076f,h},frame);
        if(!light&&r.chance(transom?.597f:.317f)){
            float shade=h*(transom?r.range(.247f,.769f):r.range(.131f,.945f));
            m.plane({mid,.211f,top-.5f*shade},east*(w*.477f),up*shade,tint(linen,r.range(.76f,1.076f)));
            for(float z=top-.039f;z>top-shade;z-=.048f)
                m.block({mid,.203f,z},{w*.476f,.013f,.009f},transomMetal);
            m.block({mid,.199f,top-shade},{w*.479f,.024f,.03f},frame);
        }
    }
    for(float z:{lower,cut,top})m.block({0,.136f,z},{w,.144f,.091f},frame);
    for(int j=0;j<2;j++){
        float a=j?cut:lower,b=j?top:cut;
        int count=roundf((b-a)/.427f);
        for(int k=1;k<count;k++)m.block({0,.161f,mix(a,b,float(k)/count)},{w,.056f,.031f},frame);
    }
    m.bevel({0,-.057f,lower-.062f},{w+.154f,.338f,.124f},.013f,castStone);
    m.block({0,-.103f,lower-.146f},{w+.079f,.205f,.043f},header);
    m.block({0,.039f,top-.076f},{w,.218f,.109f},bronzed);
    if(!transom)return;
    int count=ceilf((w+.374f)/.084f);
    float brick=(w+.374f)/count;
    for(int j=0;j<count;j++){
        float x=(j-(count-1)*.5f)*brick;
        m.block({x,-.018f,top+.124f},{brick-.005f,.124f,.262f},tint(header,r.range(.76f,1.22f)));
    }
    if(r.chance(.35f)){
        V unit{.47f,-.144f,lower+.207f};
        m.bevel(unit,{.61f,.474f,.428f},.013f,trim);
        for(int j=-6;j<=6;j++)m.block(unit+V(0,-.239f,.025f*j),{.51f,.016f,.011f},transomMetal);
        for(int side:{-1,1})m.beam(unit+V(.242f*side,-.207f,-.211f),
                                    unit+V(.242f*side,.15f,-.62f),.024f,.026f,bronzed);
    }
}

void corner(Mesh &m,float x,float width){
    for(int i=0;i<21;i++){
        float w=width+(i%2?.12f:0);
        auto block=m.place(Frame({x,-.038f,.946f+.371f*i}));
        m.bevel({},{w,.236f,.367f},.026f,tint(i%4==2?buff:castStone,.972f+.036f*cosf(i*1.2f)));
        if(i%3==1)m.block({(i%2?-.16f:.18f),-.156f,0},{.012f,.006f,.348f},bronzed);
    }
}

void entry(Mesh &m,float width,bool main){
    float w=width*.5f;
    const Mat door=mat(0x494539,Enamel);
    m.block({0,.26f,2.437f},{width+.021f,.112f,4.926f},door);
    m.plane({0,.174f,4.14f},east*width,up*1.054f,soot);
    for(int i=-12;i<=12;i++){
        float x=i*.17f;
        float left=max(-w,x-.31f),right=min(w,x+.31f);
        if(left>=right)continue;
        for(float k:{-1.f,1.f}){
            m.beam({left,.146f,4.14f+k*(left-x)*1.66f},
                   {right,.146f,4.14f+k*(right-x)*1.66f},.017f,.021f,bronzed);
        }
    }
    for(int side:{-1,1}){
        m.block({side*(w+.387f),-.092f,2.581f},{.794f,.453f,4.975f},castStone);
        m.block({side*(w+.043f),-.273f,2.459f},{.114f,.217f,4.814f},buff);
        m.bevel({side*(w+.435f),-.104f,.438f},{.896f,.562f,.924f},.024f,plinth);
        for(int i=0;i<9;i++)
            m.bevel({side*(w+.427f),-.297f,1.151f+i*.415f},{.668f,.218f,.393f},.043f,buff);
        m.block({side*(w-.087f),.047f,1.797f},{.174f,.353f,3.597f},lattice);
        m.block({side*(w*.5f-.046f),.189f,1.858f},{w-.171f,.081f,3.447f},bronzed);
        m.plane({side*(w*.5f-.048f),.14f,2.167f},east*(w-.234f),up*2.359f,
                main?mat(0x2b302f,StoreGlass):lattice);
        m.pipe({side*.135f,.086f,1.22f},{side*.135f,.086f,1.75f},.023f,brassKnob);
        m.block({side*.421f,.122f,.438f},{w-.312f,.036f,.507f},door);
    }
    m.block({0,-.018f,3.367f},{width,.307f,.636f},plinth);
    if(main)lettering(m,{0,-.18f,3.392f},east,up,"101",.182f,bronze);
    m.block({0,-.095f,5.267f},{width+1.574f,.547f,1.018f},castStone);
    for(int i=-4;i<=4;i++){
        float a=i*(w+.737f)/4.5f;
        float b=a*(w+.234f)/(w+.737f);
        float h=i?.876f:1.116f;
        m.beam({a,-.399f,5.704f},{b,-.399f,5.704f-h},(width+1.09f)/9,.28f,buff,north,.021f);
    }
    if(main){
        m.bevel({0,-.291f,4.769f},{width+.28f,.318f,.158f},.031f,buff);
        m.oval({0,-.633f,5.461f},{.183f,.231f,.369f},trim,15);
        for(int d:{-1,1})for(int i=0;i<6;i++){
            V root{0,-.621f,5.336f};
            m.beam(root,{d*(.636f-.057f*i),-.727f,5.811f-.105f*i},.113f,.081f,trim,north,.014f);
        }
        m.pipe({0,-.63f,5.46f},postOfficeFinial,.047f,trim,14);
        m.ball(postOfficeFinial,.092f,bronze,14);
    }
}

void frieze(Mesh &m,float x,bool eagle){
    auto local=m.place(Frame({x,-.033f,7.669f}));
    Mat stone=eagle?buff:tint(clinker,1.111f);
    m.block({},{2.037f,.088f,1.403f},stone);
    for(int side:{-1,1}){
        m.block({0,-.051f,.691f*side},{2.156f,.114f,.104f},stone);
        m.block({1.017f*side,-.051f,0},{.117f,.114f,1.442f},stone);
    }
    if(eagle){
        m.oval({0,-.169f,0},{.169f,.11f,.521f},castStone);
        for(int d:{-1,1})for(int i=0;i<6;i++)
            m.beam({0,-.161f,.044f},{d*(.894f-.091f*i),-.177f,.487f-.162f*i},
                   .098f,.077f,castStone,north,.014f);
    }else{
        for(int j:{-1,1})for(float h:{-.164f,.164f})
            m.beam({-.824f,-.063f,.569f*j+h},{.824f,-.063f,-.569f*j+h},.049f,.045f,header,north);
        m.face({-.25f,-.096f,0},{0,-.096f,.197f},{.25f,-.096f,0},{0,-.096f,-.197f},buff);
    }
}

void wallLamp(Mesh &m,V root){
    auto local=m.place(Frame(root));
    m.bevel({0,-.081f,0},{.242f,.175f,.364f},.022f,bronzed);
    m.pipe({0,-.154f,.094f},{0,-.656f,.257f},.031f,copper,10);
    m.pipe({0,-.656f,.25f},{0,-.656f,-.019f},.044f,copper,10);
    m.lathe({0,-.656f,0},{{.062f,.077f},{.114f,.017f},{.16f,-.087f},
                            {.258f,-.144f},{.257f,-.178f}},copper,16);
    m.oval({0,-.656f,-.192f},{.169f,.169f,.091f},mat(0xffd18a,Neon),14);
}

void loadingDoor(Mesh &m,float width,Seed &r){
    m.bevel({0,.114f,1.977f},{width,.126f,3.93f},.016f,bronzed);
    for(int i=0;i<35;i++){
        float z=.071f+i*.111f;
        m.block({0,.038f,z},{width,.042f,.091f},tint(lattice,r.range(.831f,1.097f)));
        m.block({0,.014f,z-.043f},{width,.043f,.017f},transomMetal);
    }
    m.block({0,-.153f,4.419f},{width+.177f,.447f,.946f},plinth);
    m.block({0,-.359f,4.843f},{width+.366f,.181f,.134f},buff);
    m.block({0,-.314f,3.906f},{width+.242f,.167f,.113f},copper);
    m.block({0,-.058f,.078f},{width,.259f,.111f},soot);
    for(int side:{-1,1}){
        float x=side*width*.5f;
        m.block({x,-.087f,1.98f},{.163f,.213f,3.974f},transomMetal);
        for(int i=0;i<5;i++)m.ball({x,-.194f,.293f+.819f*i},.024f,bronzed,6);
        m.pipe({x+side*.17f,-.541f,.018f},{x+side*.17f,-.541f,.91f},.076f,bronzed);
        m.pipe({x+side*.17f,-.541f,.696f},{x+side*.17f,-.541f,.812f},.079f,buff);
    }
    m.block({.372f,-.117f,1.481f},{.57f,.064f,.391f},trim);
    m.block({.372f,-.152f,1.599f},{.523f,.011f,.105f},mat(0x943e30,Enamel));
    lettering(m,{.372f,-.156f,1.423f},east,up,"LOADING",.074f,soot);
}

void elevation(Mesh &m,float w,int bays,Seed &r,bool main,bool service=false){
    float span=w/bays;
    // Recesses are cut in both storeys, with continuous granite and
    // ochre bands between the glazed openings and at the eaves.
    m.block({0,.301f,4.446f},{w,.081f,8.932f},soot);
    m.block({0,.092f,8.823f},{w,.434f,.312f},castStone);
    m.block({0,-.022f,6.246f},{w,.462f,.301f},buff);
    m.block({0,-.041f,6.082f},{w,.384f,.087f},castStone);
    for(int j=0;j<bays;j++){
        int pos=j-bays/2;
        bool inlet=main&&(pos==0||abs(pos)==4);
        bool door=service&&j%3==1;
        auto at=m.place(Frame({(j-(bays-1)*.5f)*span,0,0}));
        float width=inlet?(pos==0?2.375f:1.927f):door?2.7f:1.819f;
        float upper=1.786f;
        auto frame=[&](float gap,float bottom,float top){
            float side=(span-gap)*.5f;
            for(int d:{-1,1})m.block({d*(side+gap)*.5f,.119f,(top+bottom)*.5f},
                                    {side,.301f,top-bottom},clinker);
        };
        frame(width,0,6.21f);
        frame(upper,6.27f,8.732f);
        if(inlet){
            entry(m,width,pos==0);
        }else{
            if(door){
                loadingDoor(m,width,r);
            }else{
                m.block({0,.012f,.422f},{span,.479f,.882f},plinth);
                m.block({0,.057f,.954f},{span,.444f,.193f},buff);
                sashWindow(m,width,1.065f,3.743f,r,true);
                for(int d:{-1,1}){
                    float x=d*(width*.5f+.133f);
                    m.block({x,-.034f,2.928f},{.221f,.147f,3.762f},header);
                    for(int i=0;i<25;i++)
                        m.block({x,-.113f,1.131f+.148f*i},{.209f,.059f,.137f},tint(clinker,r.range(.84f,1.144f)));
                }
            }
            m.block({0,.107f,5.48f},{width,.27f,1.369f},clinker);
        }
        sashWindow(m,upper,6.407f,2.279f,r,false);
        if(j>0)frieze(m,-.5f*span,main&&(pos==0||pos==1));
    }
    for(int sign:{-1,1}){
        corner(m,sign*(w*.5f-.431f),.879f);
        if(main)corner(m,sign*span*3.5f,1.013f);
    }
    m.block({0,-.149f,8.937f},{w+.312f,.385f,.114f},copper);
    for(float x=-w*.5f+.16f;x<w*.5f-.012f;x+=.303f)
        m.block({x,-.279f,9.081f},{.135f,.354f,.196f},copper);
    m.block({0,-.211f,9.232f},{w+.626f,.624f,.16f},copper);
    // Copper drip edge with separate brackets, tiled soffit and rain leaders.
    m.block({0,-.242f,9.309f},{w+1.14f,.861f,.112f},tint(copper,.671f));
    m.pipe({-w*.5f-.47f,-.641f,9.384f},{w*.5f+.47f,-.641f,9.384f},.103f,copper,12);
    for(float x=-w*.5f+.32f;x<w*.5f;x+=.907f)
        m.beam({x,-.161f,8.953f},{x,-.571f,9.31f},.089f,.086f,bronzed,north);
    for(int d:{-1,1}){
        float x=d*(w*.5f-1.161f);
        m.pipe({x,-.641f,9.384f},{x,-.183f,8.711f},.076f,copper);
        m.pipe({x,-.183f,8.711f},{x,-.183f,.271f},.076f,copper);
        m.pipe({x,-.183f,1.12f},{x,-.183f,-.031f},.105f,bronzed);
        for(int j=1;j<=4;j++)
            m.block({x,-.162f,j*1.769f},{.236f,.224f,.047f},bronzed);
    }
    if(main){
        for(int d:{-1,1}){
            wallLamp(m,{d*2.092f,-.086f,4.491f});
            m.bevel({d*1.677f,-.437f,1.556f},{.451f,.072f,.681f},.019f,bronzed);
            m.block({d*1.677f,-.481f,1.556f},{.386f,.023f,.594f},copper);
            for(int j=-4;j<=4;j++)
                m.block({d*1.677f,-.495f,1.554f+j*.052f},{j==4?.208f:.317f,.012f,.013f},buff);
        }
        for(int i:{-3,-1,1,3}){
            float x=i*span;
            m.beam({x,-.08f,5.9f},{x,-.842f,5.9f},.097f,.063f,copper);
            m.block({x,-.839f,5.877f},{.818f,.207f,.151f},bronzed);
            m.block({x,-.829f,5.794f},{.781f,.161f,.046f},mat(0xffd399,Light));
        }
    }
}

void hipRoof(Mesh &m,float w,float d,float lift,Seed &r){
    m.block({0,0,9.353f},{w*2,d*2,.164f},copper);
    m.block({0,0,9.463f},{w*2+.081f,d*2+.081f,.081f},bronzed);
    V crest{w-d,0,9.53f+lift};
    for(int side:{-1,1}){
        V a{side*w,-d,9.53f},b{side*w,d,9.53f};
        V top{side*crest.x,0,crest.z};
        m.triangle(a,b,top,roofing);
        m.face({-w,side*d,9.53f},{w,side*d,9.53f},crest,{-crest.x,0,crest.z},roofing);
        for(V x:{a,b})m.pipe(x,top,.128f,roofing,12);
        for(float x=-w+.153f;x<w;x+=.233f){
            float fall=min(1.f,(w-abs(x))/d);
            m.pipe({x,side*d,9.525f},{x,side*d*(1-fall),9.527f+fall*lift},.063f,
                   tint(roofing,r.range(.743f,1.28f)),8);
        }
        for(float y=-d+.122f;y<d;y+=.233f){
            float fall=1-abs(y)/d;
            m.pipe({side*w,y,9.531f},{side*(w-fall*d),y,9.531f+fall*lift},
                   .062f,tint(roofing,r.range(.741f,1.19f)),8);
        }
    }
    m.pipe(crest,{-crest.x,0,crest.z},.142f,roofing,13);
}
void loadingHall(Mesh &m,Seed &r){
    auto right=m.place(spin({halfFront,0,0},pi*.5f));
    {
        auto front=m.place(Frame({halfWing,0,0}));
        elevation(m,2*halfWing,3,r,false);
    }
    {
        auto side=m.place(Frame({halfWing*2+9.76f,.314f,0}));
        elevation(m,19.52f,5,r,false,true);
        m.block({0,4.61f,4.6f},{19.51f,8.59f,9.04f},clinker);
    }
    wallLamp(m,{halfWing,0,5.551f});
    for(float x:{18.9f,27.172f})wallLamp(m,{x,.29f,5.551f});
    constexpr float depth=37.47f;
    m.block({(halfWing*2+depth)*.5f,4.76f,7.581f},{depth-2*halfWing,8.91f,3.463f},clinker);
    m.block({35.13f,.31f,5.155f},{4.613f,.591f,1.481f},plinth);
    for(int j=0;j<2;j++){
        auto bay=m.place(Frame({34.13f+2.131f*j,.286f,0}));
        sashWindow(m,1.68f,6.407f,2.279f,r,false);
    }
    for(float x:{33.13f,37.17f}){
        m.beam({x,.65f,0},{x,.65f,5.36f},.287f,.307f,bronzed);
        m.beam({x,.65f,2.934f},{x-1.397f,.65f,4.944f},.172f,.182f,bronzed);
    }
    {
        auto roof=m.place(Frame({24.497f,4.697f,0}));
        hipRoof(m,13.573f,4.89f,1.183f,r);
    }
    for(float x:{14.65f,16.97f,22.31f,26.85f,31.939f}){
        m.bevel({x,.108f,.617f},{.349f,.449f,1.234f},.071f,plinth);
        m.block({x,-.128f,.841f},{.261f,.047f,.446f},soot);
    }
    for(float y:{16.6f,21.2f,25.86f,30.19f}){
        V p{y,.254f,6.147f};
        m.pipe(p,p+V(0,-.123f,-.23f),.053f,bronzed);
        m.pipe(p+V(0,-.123f,-.23f),p+V(0,-.123f,-5.89f),.055f,bronzed);
    }
}
}

void agricultureBuilding(World &world){
    Seed r(34082);
    Mesh &m=world.set();
    auto postal=m.place(postOffice());
    m.block({0,halfWing,4.611f},{2*halfFront-.568f,halfWing*2-.583f,9.277f},clinker);
    elevation(m,2*halfFront,9,r,true);
    loadingHall(m,r);
    {
        auto roof=m.place(Frame({0,halfWing,0}));
        hipRoof(m,halfFront+.764f,halfWing+.765f,2.338f,r);
    }
    {
        auto end=m.place(spin({-halfFront,halfWing,0},-pi*.5f));
        elevation(m,2*halfWing,3,r,false);
        auto wing=m.place(Frame({-18.52f,4.682f,0}));
        m.block({0,0,4.517f},{24.054f,9.487f,9.109f},clinker);
        hipRoof(m,12.51f,5.381f,1.167f,r);
    }
    for(float y:{9.14f,19.32f,28.42f,35.53f}){
        m.block({0,y,-.463f},{54.06f,1.095f,.826f},base);
        for(int j=-3;j<=3;j++)
            m.pipe({j*8.619f,y,-5.42f},{j*8.619f,y,-.67f},.351f,base);
    }
    for(float x:{-23.54f,-20.61f,-16.76f,-13.12f,-9.634f,-5.724f,5.854f,9.96f,13.819f,16.261f,20.751f,23.67f}){
        m.block({x,-.077f,.39f},{.018f,.533f,.765f},bronzed);
    }
    // Passenger access is on the street. The van is in the south service court.
    U vehicleId=1465;
    while(motors::Car(vehicleId,true).style!=motors::Van)++vehicleId;
    motors::Car van(vehicleId,true);
    {
        auto stop=m.place(spin({28.913f,6.239f,0},.092f));
        van.color=mat(0xe3dfd6,CarPaint);
        van.model(m,0,2);
    }
    for(int j=0;j<3;j++)trashCan(m,{28.929f,11.65f+j*.968f,0},j==0);
}
}
