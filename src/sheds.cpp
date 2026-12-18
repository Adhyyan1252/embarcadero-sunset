#include "quayside.hpp"
#include "vehicles.hpp"

namespace waterfront {
namespace {
using namespace wharf;
const Mat plaster=mat(0xcfc8b6,Limewash),coping=mat(0xdad3c0,Stucco);
const Mat cement=mat(0x938575,Concrete),dock=mat(0x665f56,Concrete);
const Mat steel=mat(0x8e8c82,Galvanized),wood=mat(0x705b40,Timber);
const Mat dark=mat(0x464334,Enamel),mullion=mat(0x94836b,Enamel);
const Mat pane=mat(0x4d5351,SashGlass),notice=mat(0xf4eee1,Enamel);
const Mat fire=mat(0x982d18,Enamel),rail=mat(0x434747,Metal);
constexpr float mastBase=13.926f;
void pediment(Mesh &m){
    // The stepped shoulders and curved top are lower than the flagstaff.
    auto contour=[](float u){
        if(u<3.647f)return 11.746f+sqrtf(4.182f*4.182f-u*u);
        if(u<4.331f)return 13.754f;
        if(u<5.221f)return 13.342f;
        return 12.337f+.89f*smooth(6.82f,5.222f,u);
    };
    for(int sign:{-1,1}){
        for(int j=0;j<48;j++){
            float a=7.58f*j/48,b=7.58f*(j+1)/48;
            V p{a*sign,-.181f,contour(a)},q{b*sign,-.181f,contour(b)};
            m.polygon({{p.x,p.y,10.95f},{q.x,q.y,10.95f},q,p},north*.647f,plaster,plaster);
            m.beam(p+up*.084f,q+up*.084f,.812f,.168f,coping);
            m.beam(p-up*.151f,q-up*.151f,.171f,.076f,coping);
        }
    }
    m.pipe({0,.48f,13.341f},{0,.48f,mastBase+6.689f},.049f,steel);
    m.ball({0,.48f,mastBase+6.689f},.087f,mat(0xb49f52,Brass));
}
void sideOpening(Mesh &m,float pitch,bool gates){
    float r=min(2.997f,pitch*.374f);
    float sill=gates?0:1.262f,spring=4.84f;
    archBay(m,pitch,r,-1,spring,10.879f,.63f,plaster,false);
    for(int sign:{-1,1}){
        float w=pitch/2-r;
        V foot{sign*(r+w/2),-.019f,.629f};
        m.block(foot,{w,.232f,1.26f},plaster);
        m.block(foot+up*.637f,{w+.063f,.448f,.146f},cement);
    }
    if(gates) {
        m.block({0,.729f,2.644f},{2*r,.228f,5.29f},rail);
        for(int j=-14;j<=14;j++)m.pipe({.197f*j,.412f,.042f},{.197f*j,.412f,5.632f},.032f,steel,7);
        for(int j=0;j<3;j++)m.block({0,.379f,1.17f+2.021f*j},{2*r,.11f,.092f},steel);
        return;
    }
    m.block({0,.224f,sill/2},{2*r,.647f,sill},plaster);
    m.block({0,.139f,sill},{2*r,.799f,.178f},cement);
    m.block({0,.352f,.5f*(sill+spring)},{2*r,.127f,spring-sill},pane);
    m.block({0,.172f,spring},{2*r+.217f,.312f,.234f},mullion);
    for(int j=-1;j<=1;j++){
        float x=j*1.23f;
        m.block({x,.248f,(sill+spring)/2},{.063f,.112f,spring-sill},wood);
        if(!j)continue;
        m.block({x,.119f,(sill+spring)/2},{.239f,.36f,spring-sill},mullion);
        m.block({x,.083f,4.63f},{.319f,.419f,.133f},cement);
    }
    m.block({0,.271f,3.859f},{r*2,.121f,.067f},wood);
    m.block({0,.247f,3.707f},{2.294f,.155f,1.723f},mat(0x968566,Panel));
    auto ray=[](float t){return V{cosf(t*pi),0,sinf(t*pi)};};
    V center{0,.288f,spring};
    for(int i=0;i<24;i++){
        V a=ray(i/24.f),b=ray((i+1)/24.f);
        m.triangle(center,center+a*r,center+b*r,pane);
        m.beam(center+a*1.236f-north*.217f,center+b*1.236f-north*.217f,.254f,.153f,mullion,north);
        if(i%4==0)m.beam(center+a*1.232f-north*.193f,center+a*r-north*.193f,.257f,.181f,mullion,north);
        if(i%2==0)m.pipe(center+a*1.236f-north*.043f,center+a*r-north*.043f,.023f,wood,6);
    }
}
void clayCanopy(Mesh &m,float width){
    V top{0,-.121f,9.14f},lip{0,-1.56f,8.597f};
    m.beam(top,lip,width,.169f,mat(0xa05c36,ClayRoof));
    m.block(lip-up*.024f,{width+.093f,.165f,.167f},wood);
    m.block(lip-up*.168f,{width,.044f,.146f},mullion);
    Seed s(83826);
    int n=ceilf(width/.181f);
    for(int j=0;j<n;j++){
        V shift=east*(width*((j+.5f)/n-.5f))+up*.087f;
        m.pipe(top+shift,lip+shift-north*.058f,.074f,tint(mat(0x8f6546,Ceramic),s.range(.69f,1.187f)),8);
    }
    for(int k=0;k<8;k++){
        V p=east*(width-.867f)*(k/7.f-.5f);
        m.beam(top+p-up*.197f,lip+p-up*.227f,.127f,.161f,wood);
        m.beam(top+p-up*1.182f,lip+p-up*.209f+north*.373f,.132f,.134f,wood);
    }
}
void door(Mesh &m,int sign){
    auto local=m.place(Frame({sign*5.854f,-.206f,0}));
    m.block({0,0,1.277f},{1.206f,.212f,2.554f},mullion);
    m.block({0,-.097f,1.631f},{.811f,.093f,1.287f},pane);
    for(int j=-2;j<=2;j++)m.block({j*.162f,-.171f,1.631f},{.017f,.021f,1.286f},rail);
    for(float z:{2.796f,2.582f})m.block({0,-.012f,z},{1.562f,.761f,.141f},coping);
    for(int side:{-1,1})m.block({side*.581f,-.081f,1.293f},{.137f,.212f,2.591f},coping);
    m.ball({.331f,-.229f,.945f},.056f,steel);
    m.block({-.892f,-.016f,1.948f},{.346f,.047f,.547f},notice);
    m.block({-.892f,-.048f,2.13f},{.344f,.022f,.107f},fire);
    lettering(m,{-.891f,-.061f,1.914f},east,up,"PORT",.043f,rail);
}
void inside(Mesh &m,int number){
    // Upper doors on 26 stop at a shallow segmental lintel.
    if(number==26){
        for(int j=-16;j<16;j++){
            auto edge=[](int i,float z){return V{4.1f*i/16,.481f,z};};
            auto crown=[&](int i){return edge(i,5.776f+sqrtf(max(0.f,4.101f*4.101f-edge(i,0).x*edge(i,0).x)));};
            auto lintel=[&](int i){return edge(i,6.387f-1.093f*i*i/256);};
            V a=crown(j),b=crown(j+1);
            m.face(lintel(j),lintel(j+1),b,a,pane);
            m.beam(lintel(j),lintel(j+1),.711f,.242f,plaster,north);
            m.beam(lintel(j),a,.107f,j%4?.036f:.224f,j%4?rail:coping,north);
        }
        m.block({0,.626f,5.741f},{8.127f,.12f,2.617f},mullion);
        for(int j=0;j<16;j++)m.block({0,.533f,4.481f+.087f*j},{8.13f,.049f,.022f},wood);
    }
    for(float z:{4.64f,5.718f})m.block({0,3.627f,z},{10.182f,.131f,.119f},steel);
    for(int j=0;j<10;j++){
        V p{-5.12f+1.023f*j,3.627f,4.674f};
        m.beam(p,p+up*1.048f,.038f,.072f,steel);
        m.beam(p+up*(j%2?1.05f:0.f),p+east*1.023f+up*(j%2?0.f:1.05f),.068f,.059f,steel);
    }
    m.block({0,4.16f,4.492f},{10.179f,1.309f,.206f},wood);
    for(int j:{-1,1}){
        auto car=m.place(spin({j*1.977f,7.3f+2.7f*j,.053f},pi-.028f*j));
        motors::Car(118244+j+number,true).model(m,0,1);
    }
}
void whiteArch(Mesh &m,int number){
    auto local=m.place(pierPortal(number));
    constexpr float gate=15.16f;
    float span=number==28?37.831f:45.116f;
    float width=(span-gate)*.5f;
    int n=number==28?1:2;
    archBay(m,gate,4.104f,-1,5.777f,11.125f,1.231f,plaster,false);
    m.block({0,3.671f,10.389f},{gate,6.979f,.842f},plaster);
    pediment(m);
    lettering(m,{0,-.322f,10.789f},east,up,number==28?"PIER 28":"PIER 26",.803f,dark,1.63f,1.067f,3.62f,.139f);
    for(int sign:{-1,1}){
        auto wing=m.place(Frame({sign*(gate+width)*.5f,.028f,0}));
        for(int i=0;i<n;i++){
            auto bay=m.place(Frame({(i-(n-1)*.5f)*width/n,0,0}));
            sideOpening(m,width/n,n==1&&sign==-1);
        }
        m.block({0,.285f,10.937f},{width+.189f,.872f,.239f},coping);
        m.block({0,.231f,10.709f},{width+.04f,.741f,.093f},coping);
        m.block({sign*(width*.5f-.387f),.32f,11.176f},{.929f,.741f,.584f},coping);
        m.block({0,2.724f,10.262f},{width,5.162f,.299f},plaster);
        m.block({sign*(width*.5f-.19f),2.854f,5.118f},{.411f,5.69f,10.22f},plaster);
        m.pipe({sign*(width*.5f-.081f),-.107f,.081f},{sign*(width*.5f-.081f),-.107f,9.211f},.083f,steel,9);
        clayCanopy(m,width+.623f);
    }
    for(int d:{-1,1}){
        door(m,d);
        m.block({d*7.409f,-.05f,6.035f},{.391f,.342f,12.07f},plaster);
        m.block({d*7.409f,-.135f,1.203f},{.591f,.503f,.196f},cement);
        m.block({d*7.409f,-.171f,9.908f},{.483f,.472f,.237f},plaster);
    }
    inside(m,number);
    m.block({4.56f,-.286f,.424f},{.572f,.579f,.824f},mat(0xba5e1b,Enamel));
    m.block({4.56f,-.286f,.847f},{.618f,.621f,.119f},black);
    m.block({-4.424f,-.417f,.431f},{.609f,.654f,.839f},mat(0x215978,Enamel));
    for(float x:{-7.491f,7.413f}){
        V p{x,-.493f,2.608f};
        m.pipe(p,p+up*.559f,.079f,rail);
        m.cone(p+up*.188f,p+up*.636f,.128f,.207f,mat(0xd8cfa9,Light),6);
        m.cone(p+up*.636f,p+up*.812f,.239f,.04f,rail,6);
    }
}
void shutterCell(Mesh &m,float span,Mat paint,bool raised){
    m.block({0,3.73f,3.552f},{span,7.153f,7.121f},plaster);
    m.block({0,.34f,7.087f},{span,.951f,.212f},coping);
    m.block({0,.096f,3.667f},{span-.737f,.156f,4.199f},paint);
    m.block({0,.047f,1.415f},{span-.737f,.143f,1.36f},paint);
    for(int i=0;i<43;i++)m.block({0,.006f,1.113f+.0887f*i},{span-.785f,.055f,.022f},tint(paint,.681f));
    m.block({-span/2,.12f,3.162f},{.642f,.769f,6.298f},coping);
    for(int sign:{-1,1})
        m.block({sign*(span/2-.373f),-.112f,2.674f},{.114f,.277f,4.396f},mullion);
    m.block({0,.077f,5.938f},{span-1.34f,.267f,1.082f},pane);
    for(int j=-4;j<=4;j++)m.block({(span-1.46f)*j/8,-.116f,5.954f},{.076f,.136f,1.108f},mullion);
    m.block({0,-.092f,5.946f},{span-1.369f,.143f,.067f},steel);
    m.block({0,-1.122f,4.966f},{span+.07f,2.793f,.113f},rail);
    m.block({0,-2.542f,4.894f},{span+.044f,.126f,.216f},steel);
    m.block({0,-2.631f,4.968f},{span+.068f,.064f,.072f},rail);
    V top{-span*.421f,-.093f,6.423f};
    m.block(top,{.182f,.138f,.292f},rail);
    m.pipe(top,top+V(0,-2.324f,-1.467f),.023f,rail,7);
    m.block({0,-1.139f,4.839f},{1.419f,.119f,.083f},mat(0xe1dbca,Light));
    float h=raised?1.029f:.612f;
    m.block({0,-.904f,h/2},{span+.076f,2.226f,h},dock);
    m.block({0,-1.073f,h},{span+.061f,2.042f,.132f},rail);
    m.block({0,-.636f,(h+.971f)*.5f},{span,1.367f,1.038f-h},dock);
    for(int j=-1;j<=1;j++){
        m.block({j*(span*.334f),-2.013f,h*.5f},{.207f,.228f,h},rail);
        m.ball({j*(span*.334f),-2.127f,h*.567f},.038f,steel,6);
    }
}
void freightHouse(World &world,float begin,float end,int n,bool raised) {
    float ds=(end-begin)/n;
    U types[4];
    for(int j=0;j<4;j++){
        types[j]=world.create();
        shutterCell(world.parts[types[j]],ds*1.049f,tint(mat(0x70614f,Enamel),.912f+j*.076f),raised);
    }
    Seed selection(2487+int(begin));
    for(int j=0;j<n;j++)
        world.use(types[selection.index(4)],frontage(begin+(j+.5f)*ds,11.63f));
    Mesh &m=world.set();
    for(int j=0;j<=n*3;j++){
        float s=begin+(end-begin)*j/(3*n);
        V post=roadPoint(8.736f,s,quay);
        if(!raised&&j<n*3-7)continue;
        m.pipe(post,post+up*1.091f,.028f,steel,8);
        V next=roadPoint(8.736f,min(end,s+ds/3),quay);
        for(float z:{.546f,1.048f})m.pipe(post+up*z,next+up*z,.028f,steel,8);
    }
}
}
void pierBulkheads(World &world){
    Mesh &m=world.set();
    whiteArch(m,28);
    whiteArch(m,26);
    freightHouse(world,476.128f,531.888f,7,false);
    freightHouse(world,573.108f,630.431f,8,true);
    {
        auto frame=m.place(frontage(576.16f,23.641f));
        m.block({0,18.784f,4.112f},{37.619f,47.511f,8.34f},plaster);
        m.block({0,18.784f,8.251f},{38.107f,47.569f,.299f},cement);
    }
    for(float s:{442.561f,446.881f,473.631f,540.47f,541.423f,567.411f}){
        V p=roadPoint(9.013f,s,quay);
        m.pipe(p,p+up*.08f,.212f,rail);
        m.cone(p,p+up*.762f,.189f,.052f,mat(0xdb5816,Enamel));
        for(float z:{.378f,.559f})m.cone(p+up*z,p+up*(z+.112f),.202f-z*.18f,.181f-z*.18f,notice,10);
    }
}
void portFlags(Mesh &m,float t){
    for(int number:{26,28}){
        Frame frame=pierPortal(number);
        V p=frame.point({0,.48f,mastBase+6.677f});
        auto wave=[&](float u,float v){
            float amplitude=sqrtf(u);
            float twist=.183f*sinf(11.41f*u-5.71f*t+number)+.067f*sinf(20.4f*u-9.88f*t+v);
            return p+east*(u*2.043f)+north*(.684f*u+amplitude*twist)
                -up*(v*1.19f+.216f*u+.093f*u*cosf(4*t+u*5.861f));
        };
        m.patch(17,5,notice,[&](float u,float v){return wave(u,.916f*v);});
        m.patch(17,1,mat(0xa73423,Fabric),[&](float u,float v){return wave(u,.916f+.084f*v);});
    }
}
}
