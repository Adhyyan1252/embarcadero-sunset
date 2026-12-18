#include "northern.hpp"

namespace port {
namespace {
// Double-sided ship's wheel on the northeast corner of Jefferson and Taylor.
const Mat enamel=mat(0xeee3c4,Enamel),rivets=mat(0x94948b,Metal);
const Mat patina=mat(0x4c685e,MarinePaint),oxide=mat(0x853121,Enamel);
const Mat lobster=mat(0xc3471b,Enamel),coral=mat(0xe46e28,Enamel);
const Mat ivory=mat(0xeae8db,MarinePaint),cobalt=mat(0x224884,MarinePaint);
constexpr float hubHeight=25.14f, carriageRadius=20.47f;
V radial(float a) {return V(sinf(a),0,cosf(a));}

void dungeness(Mesh &m) {
    // The thin darker lip below each section separates the leg joints
    // from the gold ground of the medallion.
    const Mat bronze=mat(0xa04e24,CastBronze);
    for(int d:{-1,1}){
        for(int j=0;j<4;j++){
            float a=j*.156f;
            V hip{d*.212f,-.048f,.066f-a*.626f};
            V elbow{d*(.633f-.047f*j),-.073f,.069f-a};
            V knee{d*(.758f-.067f*j),-.062f,.134f-a*1.328f};
            V toe{d*(.823f-.081f*j),-.039f,.269f-a*1.866f};
            m.cone(hip,elbow,.057f,.042f,j%2?coral:lobster,9);
            m.cone(elbow,knee,.045f,.032f,lobster,9);
            m.cone(knee,toe,.037f,.007f,bronze,10);
            m.ball(elbow,.046f,coral,9);
            m.ball(knee,.036f,lemon,8);
        }
        V joint{.641f*d,-.085f,.216f};
        m.cone({.292f*d,0,.118f},joint,.094f,.069f,lobster,12);
        m.cone(joint,{.49f*d,-.083f,.443f},.071f,.109f,coral);
        m.oval({.488f*d,-.092f,.455f},{.166f,.083f,.124f},lobster,14,9);
        m.cone({.418f*d,-.107f,.493f},{.189f*d,-.141f,.558f},.088f,.009f,coral);
        m.cone({.443f*d,-.096f,.419f},{.245f*d,-.104f,.374f},.061f,.008f,bronze);
        for(int i=0;i<6;i++){
            float z=.19f-.059f*i;
            m.cone({.368f*d,-.093f,z},{d*(.449f+.013f*i),-.082f,z+.054f},.058f,.009f,coral);
        }
    }
    m.oval({0,-.065f,-.009f},{.451f,.119f,.308f},bronze,28,13);
    m.oval({0,-.107f,.015f},{.441f,.114f,.287f},coral,28,13);
    for(int d:{-1,1}){
        m.oval({.131f*d,-.128f,.267f},{.051f,.05f,.056f},lobster,10);
        m.ball({.132f*d,-.178f,.282f},.029f,ink);
        m.cone({.103f*d,-.214f,.173f},{.32f*d,-.184f,.117f},.044f,.008f,lemon);
        for(int j=0;j<8;j++)m.ball({d*(.219f+.048f*sinf(j)), -.196f,.079f-.029f*j},.017f,lemon,7);
    }
    m.oval({0,-.19f,-.042f},{.192f,.046f,.136f},mat(0xe09235,Enamel),14);
}

void curvedName(Mesh &m,const string &name,bool top){
    auto advance=[](char c){
        if(c==' ')return .58f;
        if(c==39)return .31f;
        if(c=='I')return .471f;
        if(c=='M'||c=='W')return 1.273f;
        return 1.f;
    };
    float len=0;
    for(char c:name)len+=advance(c);
    float arc=(top?161.f:154.5f)*deg/len;
    float cursor=-len*.5f;
    for(char c:name){
        float width=advance(c);
        float a=(cursor+.5f*width)*arc;
        cursor+=width;
        if(c==' ')continue;
        float direction=top?1.f:-1.f;
        V vertical=radial(direction*a);
        V right=cross(north,vertical);
        V center=vertical*(direction*1.415f)-north*.073f;
        if(c==39)center+=vertical*.023f;
        lettering(m,center,right,vertical,string(1,c),.353f,oxide,1.817f,.709f,1.43f,.038f);
    }
}
void signFace(Mesh &m){
    m.pipe(north*.034f,-north*.019f,1.823f,enamel,108);
    m.ring({},north,1.814f,.053f,ivory,112,10);
    m.ring(-north*.025f,north,1.769f,.026f,mat(0xc2b799,Enamel),128);
    m.ring(-north*.028f,north,1.095f,.028f,oxide,112);
    m.ring(-north*.031f,north,1.048f,.017f,brass,108);
    m.pipe(-north*.021f,-north*.034f,1.021f,mat(0xe2cc96,Enamel),108);
    for(int d:{-1,1}){
        m.ball({1.427f*d,-.044f,-.034f},.052f,oxide);
        for(int j=-4;j<=4;j++){
            V p=radial(pi*.5f*d+j*.362f)*1.719f;
            m.pipe(p,p-north*.045f,.016f,rivets,6);
        }
    }
    curvedName(m,"FISHERMAN'S WHARF",true);
    curvedName(m,"OF SAN FRANCISCO",false);
    dungeness(m);
}
void crabWheel(Mesh &m){
    auto site=m.place(crabSign());
    Mat rope=mat(0x93836a,Twigs),timber=mat(0x58473a,Timber);
    m.lathe({},{{.985f,-.072f},{.985f,.128f},{.933f,.211f},{.92f,.65f},{.971f,.716f},
                {1.013f,.733f},{1.013f,.898f},{.93f,.955f},{.025f,.955f}},mat(0x968573,Granite),32);
    for(int k=0;k<7;k++){
        V p=.418f*bearing(k*tau/7.f);
        V q=p+up*(9.437f+.576f*cosf(3.14f*k/3.5f));
        m.pipe(p,q,.202f,timber,16);
        m.pipe(q,q+up*.084f,.21f,ink,16);
    }
    for(int k=0;k<141;k++){
        float z=.954f+.0543f*k;
        if(z>4.03f&&z<7.49f)continue;
        m.ring(up*z,up,.612f,.032f,tint(rope,1+.081f*cosf(k*1.65f)),28,6);
    }
    m.pipe(up*.932f,up*8.612f,.607f,rope,36);
    for(int d:{-1,1}){
        auto side=m.place(spin({},d>0?0:pi));
        m.bevel({0,-.639f,2.431f},{.482f,.082f,.76f},.022f,mat(0x684431,CastBronze));
        for(int j=0;j<9;j++){
            m.block({0,-.68f,2.661f-.057f*j},{.345f-.029f*(j%3),.015f,.017f},brass);
        }
        V post{0,-.655f,2.849f};
        m.ring(post+up*.588f,north,.079f,.023f,oxide);
        m.pipe(post,post+up*.56f,.025f,oxide);
        m.pipe(post+V(-.224f,0,.427f),post+V(.224f,0,.427f),.029f,oxide);
        for(int k:{-1,1})m.cone(post,post+V(.244f*k,0,.198f),.045f,.017f,oxide);
    }
    constexpr float centerZ=5.779f;
    for(int d:{-1,1}){
        auto face=m.place(spin({0,-d*.737f,centerZ},d>0?0:pi));
        m.pipe(north*.263f,{},1.795f,mat(0x554639,Timber),88);
        // Two channel rims, with through-bolts and turned spokes.
        for(int j=0;j<12;j++){
            V ray=radial(tau*j/12);
            V p=ray*1.628f+north*.156f;
            m.pipe(p,p+ray*.653f,.062f,ink,12);
            if(j%6!=0){
                V neck=p+ray*.692f;
                m.pipe(neck-ray*.128f,neck+ray*.169f,.076f,patina);
                m.cone(neck+ray*.133f,neck+ray*.236f,.078f,.04f,ink);
                m.cone(neck+ray*.212f,neck+ray*.401f,.041f,.076f,patina);
                m.ball(neck+ray*.406f,.078f,patina);
            }
            V bolt=ray*2.207f-north*.037f;
            m.pipe(bolt+up*.001f,bolt-north*.041f,.053f,rivets,6);
            m.pipe(bolt-north*.036f,bolt-north*.067f,.026f,steel,12);
        }
        for(int i=0;i<128;i++){
            V a=radial(i*tau/128),b=radial((i+1)*tau/128);
            m.face(a*2.081f,b*2.081f,b*2.327f,a*2.327f,patina);
            for(float r:{2.081f,2.327f}){
                V u=a*r,v=b*r;
                m.face(u,v,v+north*.29f,u+north*.29f,steel);
            }
        }
        m.ring({},north,2.321f,.028f,rivets,128);
        m.ring({},north,2.087f,.031f,salt,128);
        m.ring({},north,2.273f,.015f,iron,128);
        signFace(m);
    }
}

void station(Mesh &m){
    auto place=m.place(observationWheel());
    for(int d:{-1,1}){
        for(int s:{-1,1}){
            V toe{s*10.274f,d*5.633f,.154f},pivot{0,d*3.048f,hubHeight};
            m.bevel(toe,{3.78f,2.16f,.436f},.06f,iron);
            m.cone(toe,pivot,.576f,.317f,ivory,15);
            m.cone(toe,pivot*.371f+toe*.629f,.573f,.493f,cobalt,15);
            for(int j=0;j<7;j++){
                V a=mix(toe,pivot,(j+.4f)/7.58f);
                m.pipe(a,a+unit(pivot-toe)*.071f,.611f-.038f*j,steel);
            }
        }
        m.block({0,d*5.49f,.249f},{24.41f,1.337f,.651f},ivory);
        m.pipe({9.831f,d*5.31f,.431f},{-4.76f,d*4.068f,12.741f},.148f,ivory);
        m.pipe({-9.831f,d*5.31f,.431f},{4.76f,d*4.068f,12.741f},.148f,ivory);
        for(int k=-10;k<=10;k++){
            V p{k*1.021f,d*6.46f,.01f};
            m.pipe(p,p+up*1.71f,.054f,green);
            m.pipe(p+up*1.66f,p+V(1.022f,0,1.66f),.053f,green);
            for(int j=1;j<8;j++){
                V a=p+east*(.128f*j);
                m.pipe(a,a+up*1.65f,.015f,iron,5);
            }
        }
    }
    m.pipe({0,-3.58f,hubHeight},{0,3.58f,hubHeight},1.587f,ivory,36);
    m.pipe({0,-3.72f,hubHeight},{0,-3.56f,hubHeight},1.314f,cobalt,32);
    m.ring({0,-3.74f,hubHeight},north,1.229f,.058f,cream,36);
    lettering(m,{0,-3.764f,hubHeight},east,up,"SKYSTAR",.319f,cream);
    m.block(up*.81f,{16.841f,6.86f,1.673f},charcoal);
    m.block(up*1.641f,{17.08f,7.07f,.211f},steel);
    for(int k=0;k<10;k++){
        float a=4.225f-k*.335f;
        m.block({-6.426f,-3.34f-a,.077f*(k+1)},{2.743f,.349f,.155f*(k+1)},ivory);
    }
    m.block({5.263f,-6.391f,1.598f},{6.676f,3.572f,3.24f},navy);
    m.block({5.263f,-8.212f,1.77f},{6.573f,.213f,1.569f},seaglass);
    m.bevel({5.263f,-6.623f,3.129f},{7.134f,4.368f,.761f},.136f,ivory);
    lettering(m,{5.263f,-8.849f,3.149f},east,up,"SKYSTAR WHEEL",.367f,cobalt,1.517f,.838f,3.16f,.033f);
    lettering(m,{5.263f,-8.342f,.681f},east,up,"TICKETS",.324f,cream);
    for(int j=-2;j<=2;j++)m.block({5.263f+j*1.569f,-8.353f,1.71f},{.057f,.068f,1.526f},steel);
    for(int j=0;j<3;j++) {
        for(int k=0;k<8;k++){
            V p{.338f+1.62f*k,-9.434f-1.541f*j,0};
            bollard(m,p,steel,.956f);
            if(k)m.pipe(p+up*.867f,p+up*.867f-east*1.62f,.029f,cobalt);
        }
    }
}
void cabin(Mesh &m,V p,int i) {
    auto frame=m.place(Frame(p));
    Mat base=i==0?charcoal:ivory;
    Mat pane=mat(0x334754,VesselWindow);
    m.bevel({0,0,-.142f},{2.411f,2.222f,1.979f},.451f,pane,3);
    m.bevel({0,0,-.886f},{2.351f,2.185f,.733f},.261f,base,2);
    m.bevel({0,0,.751f},{2.343f,2.152f,.399f},.166f,base,2);
    m.bevel({0,0,1.027f},{1.41f,1.368f,.226f},.037f,iron);
    for(int d:{-1,1}){
        m.pipe({0,1.21f*d,.77f},{0,1.438f*d,1.628f},.093f,base);
        m.pipe({0,1.35f*d,1.628f},{0,2.21f*d,1.628f},.158f,steel,9);
        for(int s:{-1,1}){
            m.block({s*1.197f,d*.423f,.071f},{.033f,.057f,1.346f},base);
            m.block({s*.549f,d*1.105f,.071f},{.054f,.039f,1.414f},base);
        }
        m.block({0,d*1.116f,-.583f},{1.961f,.029f,.149f},cobalt);
        m.block({d*1.181f,0,-.583f},{.046f,1.744f,.149f},cobalt);
    }
}
}

void turnWheel(Mesh &m,float t){
    auto f=m.place(observationWheel().local(Frame(up*hubHeight)));
    // Thirty-six independently suspended cabins stay vertical as the
    // trusses pivot through about one revolution in three minutes.
    float phase=(t-583.f)*tau/184.f;
    for(int i=0;i<36;i++){
        float angle=i*tau/36+phase;
        V a=radial(angle),b=radial(angle+tau/36),mid=radial(angle+tau/72);
        cabin(m,a*carriageRadius-up*1.628f,i);
        for(int d:{-1,1}){
            V edge=north*(d*2.098f),p=a*carriageRadius+edge,q=b*carriageRadius+edge;
            V u=a*18.72f+edge,v=b*18.72f+edge,apex=mid*18.72f+edge;
            m.pipe(p,q,.129f,ivory,8);
            m.pipe(u,v,.095f,ivory,8);
            m.pipe(p,u,.087f,ivory,7);
            m.pipe(p,apex,.061f,ivory,7);
            m.pipe(q,apex,.061f,ivory,7);
            m.pipe(edge*.81f+a*1.164f,u,i%3==0?.086f:.034f,ivory,7);
            m.pipe(edge*.85f+b*1.461f,apex,.032f,steel,6);
            m.pipe(u,u-edge*2,.062f,ivory,6);
            m.pipe(u,v-edge*2,.041f,rivets,5);
            if(i%3==0)m.pipe(u,edge*.485f+radial(angle+.211f)*3,.043f,ivory,6);
        }
    }
}

void fishermansWharf(World &world){
    Mesh &m=world.set();
    jefferson(world);
    shops(world);
    crabWheel(m);
    station(m);
}
}
