#include "mission.hpp"

namespace {
using namespace creek;
const Mat warehouse=mat(0xbfb6a7,Stucco),cap=mat(0xc8c0b1,ConcreteCap),beam=mat(0x454444,Panel);
const Mat white=mat(0xebe6d8,Enamel),steel=mat(0xa3aba7,Galvanized),rail=mat(0x313434,Handrail);
const Mat pane=mat(0x374a54,CurtainWall),smoke=mat(0x233138,Office),blue=mat(0x375365,Office);
const Mat terra=mat(0xa24d32,Brick),wood=mat(0x987552,Plank),silver=mat(0xa7aba7,Panel);
const Mat stone=mat(0xa09a88,Aggregate),coast=mat(0x786d5d,Caisson),paving=mat(0xccc2b1,PlazaSlab);
const Mat asphalt=mat(0x56544e,Bitumen),paint=mat(0xefebe0,Striping),soil=mat(0x807555,Earth);
const Mat lime=mat(0xc7c6ba,Panel),light=mat(0xfff9e3,Light),dark=mat(0x252622,Enamel);

void glazing(Mesh &m,V p,float w,float h,Mat glass,int count,Mat trim){
    m.block(p,{w,.133f,h},glass);
    for(int j=0;j<=count;j++){
        float x=w*(float(j)/count-.5f);
        m.block(p+V(x,-.093f,0),{.063f,.095f,h+.062f},trim);
    }
    for(float off:{-.5f,.288f,.5f})
        m.block(p+V(0,-.101f,off*h),{w+.093f,.131f,.068f},trim);
}

// Berry Street warehouse. Independent narrow side lights, a band of
// clerestory panes and deep concrete reveals catch the sun across the cove.
void industrialSash(Mesh &m,Seed &s,V origin,float pitch,bool ground){
    auto frame=m.place(Frame(origin));
    float w=pitch-(ground?1.79f:1.16f),h=ground?2.13f:2.72f;
    Mat concrete=mat(0xc9bfad,Aggregate);
    Mat trim=mat(0xbcc3c0,Enamel);
    Mat glass=tint(mat(0x223541,SashGlass),s.range(.73f,1.29f));
    float story=ground?5.23f:4.233f;
    float reveal=(story-h)*.5f;
    for(int d:{-1,1}){
        m.block({d*(w+pitch)*.25f,-.185f,0},{(pitch-w)*.5f,.63f,story-.009f},concrete);
        m.block({0,-.18f,d*(h+reveal)*.5f},{w,.624f,reveal},concrete);
        m.block({d*(w*.5f+.014f),-.256f,0},{.116f,.147f,h+.088f},trim);
    }
    m.block({0,-.151f,0},{w,.093f,h},glass);
    m.block({0,-.393f,-h/2-.031f},{w+.08f,.352f,.086f},cap);
    float transom=h*.5f-.553f;
    for(float z:{-.5f*h,transom,.5f*h})
        m.block({0,-.252f,z},{w,.091f,.076f},trim);
    for(int i=1;i<=5;i++){
        float x=w*(i-3)/6;
        bool full=i==1 || i==3 || i==5;
        float height=full?h:.551f;
        m.block({x,-.239f,(h-height)*.5f},{.071f,.081f,height},trim);
        if((i==1||i==5) && !ground){
            float side=x+(i==1?-1:1)*w/12;
            m.block({side,-.233f,-.281f},{w/6,.089f,.069f},trim);
        }
    }
    // Roller shades stop at different heights on the occupied floors.
    if(!ground && s.chance(.366f)){
        int side=s.sign();
        float shade=s.range(.183f,1.578f);
        m.block({side*w/6,-.203f,transom-shade*.5f},{w/3-.068f,.009f,shade},
                tint(mat(0x7b817e,Panel),s.range(.69f,1.071f)));
    }
}

void chinaBasin(Mesh &m){
    // The long pale warehouse at Berry and the glazed addition behind it.
    auto place=m.place(third(93.17f).local(spin({14.264f,0,0},pi*.495f)));
    Seed s(3364);
    constexpr float length=47.73f;
    m.block({length/2,-64.27f,13.58f},{length,127.76f,27.16f},warehouse);
    for(int face=0;face<3;face++){
        Frame orientation=face==0?spin({length,0,0},pi):
                    spin({face==1?0:length,face==1?0:-128.11f,0},face==1?-pi*.5f:pi*.5f);
        auto corner=m.place(orientation);
        int count=face==0?8:19;
        float pitch=face==0?length/8:128.11f/19;
        for(int j=0;j<count;j++){
            float x=pitch*(j+.5f);
            bool ladder=face==0 && j==2;
            m.block({x,.361f,13.557f},{pitch-.018f,.55f,27.114f},warehouse);
            m.block({x,.128f,2.557f},{pitch,.434f,5.114f},mat(0x958d80,Panel));
            m.block({x,.007f,.32f},{pitch,.391f,.64f},stone);
            if(ladder){
                for(int k=0;k<5;k++){
                    V a{x-2.43f,-.82f,5.256f+4.281f*k},b=a+V(4.81f,0,4.281f);
                    for(int d:{-1,1}){
                        m.beam(a+north*(.482f*d),b+north*(.482f*d),.287f,.223f,beam);
                        m.beam(a+north*(.482f*d)+up,b+north*(.482f*d)+up,.063f,.081f,beam);
                    }
                    for(int i=0;i<18;i++){
                        V p=mix(a,b,(i+.5f)/18);
                        m.block(p,{.369f,1.067f,.069f},beam);
                        m.pipe(p-north*.478f,p-north*.478f+up,.026f,beam,6);
                    }
                    m.block(a+east*2.419f,{6.37f,1.654f,.231f},beam);
                }
                for(float x1:{x-2.828f,x+2.828f})m.block({x1,-1.419f,14.17f},{.28f,.312f,24.92f},beam);
            }
            for(int k=0;k<6;k++){
                float z=k==0?2.615f:3.1135f+k*4.233f;
                industrialSash(m,s,{x,0,z},pitch,k==0);
            }
            if(!ladder && j%4==1){
                V p{x+pitch*.475f,-.594f,.36f};
                m.pipe(p,p+up*26.6f,.077f,steel,8);
                for(int k=1;k<=6;k++)m.block(p+up*(4.222f*k),{.209f,.217f,.114f},beam);
            }
            for(float z:{5.138f,26.86f,27.21f})
                m.block({x,-.357f,z},{pitch+.022f,.694f,.148f},cap);
        }
    }
    // Roof parapet, penthouse screens and a recessed upper office level.
    for(int d:{-1,1}){
        m.block({length*.5f+d*(length*.5f-.02f),-64.055f,27.34f},{.73f,129.12f,.58f},cap);
        m.block({length*.5f,-64.055f+d*64.16f,27.34f},{length,.72f,.58f},cap);
    }
    for(int j=0;j<12;j++){
        auto bay=m.place(spin({42.56f,-23.73f-j*5.712f,29.014f},pi*.5f));
        glazing(m,{0,0,1.224f},5.12f,1.967f,tint(pane,s.range(.73f,1.21f)),4,rail);
        m.block({0,5.664f,1.146f},{5.712f,11.18f,2.308f},silver);
        m.block({0,5.29f,2.419f},{5.718f,11.61f,.267f},beam);
    }
    m.block({30.167f,-55.035f,28.08f},{24.37f,77.25f,1.932f},silver);
    m.block({27.53f,-36.22f,30.37f},{16.81f,11.51f,3.846f},steel);
    for(int k=0;k<12;k++){
        V p{24.771f,-25.f-7.3f*k,28.81f};
        m.pipe(p,p+up*1.271f,1.631f,beam,14);
        m.ring(p+up*1.271f,up,1.614f,.131f,steel,14,5);
    }
    m.block({10.07f,.146f,2.59f},{5.124f,.969f,5.18f},beam);
    lettering(m,{10.07f,.641f,3.72f},-east,up,"UCSF",.938f,mat(0x3562ac,Letter));
    for(int dir:{-1,1}){
        for(int k=0;k<2;k++){
            V p{10.07f+dir*(.614f+1.171f*k),.652f,1.439f};
            m.block(p,{1.124f,.102f,2.891f},smoke);
            m.pipe(p+V(dir*.34f,.079f,-.439f),p+V(dir*.34f,.079f,.164f),.024f,silver,7);
        }
    }
    {
        auto annex=m.place(spin({2.86f,-135.4f,0},pi));
        m.block({-23.627f,22.298f,17.473f},{53.83f,44.742f,34.946f},blue);
        for(int j=0;j<=8;j++)
            m.block({-23.627f,22.298f,2.11f+j*4.098f},{54.12f,45.082f,.71f},steel);
        for(int j=0;j<33;j++)
            m.block({3.336f,1.39f*j,17.519f},{.188f,.116f,35.05f},steel);
        for(int i=0;i<=38;i++){
            V jamb{3.242f-i*1.411f,-.271f,17.496f};
            m.block(jamb,{.114f,.211f,35.03f},silver);
            if(i%5==3) m.block(jamb-north*.438f,{.288f,.914f,35.41f},cap);
        }
    }
    m.block({-1.92f,-8.66f,.829f},{1.017f,15.434f,1.658f},beam);
    lettering(m,{-2.448f,-8.661f,1.337f},-north,up,"CHINA BASIN",.613f,light,1.437f,1.132f,4.f,.034f);
}

void cornerLofts(Mesh &m){
    auto f=m.place(third(4.13f).local(spin({14.58f,0,0},-pi*.5f)));
    Seed s(741);
    for(int side=0;side<2;side++){
        auto local=m.place(side?spin({},pi*.5f):Frame{});
        int bays=side?15:10;
        constexpr float bay=6.538f;
        for(int j=0;j<bays;j++) {
            float x=bay*(j+.5f)*(side?1:-1);
            int floors=j<3?6:5;
            float h=4.682f+floors*3.437f;
            Mat wall=j<3?terra:j<6?silver:mat(0x955740,Brick);
            m.block({x,11.214f,h/2},{bay-.013f,21.511f,h},wall);
            m.block({x,11.341f,h+.426f},{bay,21.784f,1.116f},wall);
            m.block({x,11.211f,h+1.019f},{bay,22.193f,.162f},stone);
            m.block({x,.324f,2.428f},{bay,.439f,4.856f},beam);
            m.block({x-(bay-.326f)/2,.142f,h/2},{.569f,.746f,h},wall);
            glazing(m,{x,.009f,2.342f},bay-.784f,4.09f,smoke,5,beam);
            for(int k=1;k<=floors;k++){
                bool corner=j<3;
                float z=2.958f+3.435f*k;
                float w=corner?6.004f:5.388f;
                glazing(m,{x,.261f,z},w,corner?3.333f:2.838f,tint(pane,s.range(.712f,1.286f)),5,steel);
                m.block({x,.222f,z-1.592f},{w+.068f,.374f,.262f},corner?silver:stone);
                if(j>6 && k<5 && j%3==0){
                    m.block({x,-.38f,z-1.556f},{w,1.439f,.223f},stone);
                    m.block({x,-.989f,z-.936f},{w,.095f,1.102f},pane);
                    m.block({x,-.989f,z-.363f},{w,.092f,.074f},silver);
                }
            }
            if(j<2||j%4==0){
                m.beam({x,-.026f,3.936f},{x,-1.699f,3.432f},bay,.121f,dark);
                m.block({x,-1.631f,3.263f},{bay,.129f,.388f},beam);
            }
        }
    }
}

void northBank(Mesh &m){
    // Floodwall under the promenade. Run it towards the right-field arcade
    // on one side of the bridge and the warehousing on Berry on the other.
    auto frame=m.place(third(156.27f));
    for(int d:{-1,1}){
        auto turn=m.place(spin({d*10.77f,0,0},d<0?-.1774f:-.204f));
        float width=d<0?portwalkLength:284.f;
        // Leave the road bed below Third and the side street free of fill.
        m.block({d*width/2,-64.222f,-2.683f},{width,128.444f,4.877f},coast);
        m.block({d*width/2,-5.216f,-.149f},{width,10.432f,.309f},paving);
        m.block({d*width/2,-.146f,.147f},{width,.42f,.294f},cap);
        m.block({d*width/2,-.247f,-1.651f},{width,.478f,.616f},coast);
        if(d<0){
            // White painted top rail with narrow horizontal bars over
            // McCovey Cove. Leave the two gangways open to the dock.
            constexpr float bay=2.142f;
            Mat railWhite=mat(0xe7e5d8,Handrail);
            for(int i=0;i<129;i++){
                float u=bay*(i+.5f);
                V foot{-bay*i,-.238f,.198f};
                if(i%3==0){
                    m.block(foot+V(0,.36f,-2.458f),{.51f,.509f,4.381f},coast);
                    m.block(foot+V(0,.38f,-.391f),{.558f,.648f,.097f},beam);
                }
                if(abs(u-221.72f)<2.14f||abs(u-258.79f)<2.14f)continue;
                m.block(foot+up*.565f,{.085f,.092f,1.131f},railWhite);
                m.bevel(foot+up*.137f,{.173f,.208f,.119f},.017f,steel);
                for(float z:{.156f,.32f,.48f,.64f,.799f,1.067f}){
                    m.block(foot+V(-bay*.5f,0,z),{bay+.004f,.046f,z<1?.028f:.081f},railWhite);
                }
                m.pipe(foot+up*1.12f,foot+up*1.12f-east*bay,.055f,railWhite,9);
            }
        }
        for(int i=0;d>0&&i<width/1.934f;i++){
            V p{1.934f*d*i,-.213f,.287f};
            m.pipe(p,p+up*.969f,.059f,rail,8);
            for(float z:{.163f,.41f,.681f,.949f})
                m.pipe(p+up*z,p+up*z+east*(1.934f*d),.035f,rail,8);
            if(i%2==0){
                m.block(p+V(0,.347f,-2.744f),{.45f,.432f,4.781f},mat(0x57473b,Timber));
                m.block(p+V(0,.334f,-.412f),{.5f,.481f,.083f},beam);
            }
            if(i%9==5){
                V lamp=p+V(0,-1.369f,-.287f);
                m.cone(lamp,lamp+up*4.82f,.094f,.054f,rail);
                m.ring(lamp+up*4.723f,up,.407f,.04f,beam);
                m.cone(lamp+up*4.773f,lamp+up*5.216f,.125f,.218f,light,10);
                m.cone(lamp+up*5.21f,lamp+up*5.331f,.341f,.046f,beam,10);
                m.block(lamp+V(0,-1.424f,.234f),{3.514f,1.113f,.471f},stone);
            }
        }
        if(d<0){
            m.block({-43.72f,-54.11f,-.197f},{80.81f,88.83f,.368f},stone);
            for(int i=0;i<5;i++){
                V p{-31.274f-4.221f*i,-19.343f,-.014f};
                m.block(p+up*.281f,{3.868f,2.27f,.562f},cap);
                m.block(p+up*.56f,{3.538f,2.02f,.096f},soil);
                for(int j=0;j<6;j++)m.oval(p+V(-1.421f+.56f*j,0,.761f),{.56f,1.09f,.571f},mat(0x5b6928,Hedge),9,6);
            }
        }
    }
    m.block({0,-4.015f,-1.312f},{21.687f,8.03f,1.014f},coast);
    // The sidewalk meets the angled seawall before it reaches the
    // bridge tender's foundation. Close both narrow triangular gaps.
    for(int side:{-1,1}){
        float edge=side*10.79f;
        float outside=side*18.83f;
        float inland=bendEnd-156.27f-.011f;
        m.face({edge,inland,deck-.002f},{outside,inland,deck-.002f},
               {outside,-.53f,.002f},{edge,-.53f,deck-.002f},paving);
        m.block({side*12.18f,-5.842f,deck-.144f},{2.842f,4.48f,.282f},paving);
        for(float y:{-7.85f,-5.72f,-3.78f})
            m.block({side*11.856f,y,deck-.002f},{2.201f,.013f,.004f},coast);
    }
    {
        auto farEnd=m.place(spin({-10.77f,0,0},pi-.1774f));
        m.block({176.f,28.f,-.183f},{184.7f,43.471f,.33f},paving);
        m.block({266.431f,27.26f,-.166f},{20.f,37.8f,.32f},paving);
    }
}

struct Style {
    float bay,level;
    Mat front,shadow,glass;
    bool framed;
};

void tower(Mesh &m,Seed &s,Frame site,Style look,int nx,int ny,int floors){
    auto f=m.place(site);
    float w=look.bay*nx,d=look.bay*ny,h=look.level*floors;
    m.block({0,0,h/2},{w-.068f,d-.068f,h},look.shadow);
    m.block({0,0,h+.441f},{w+.08f,d+.084f,.882f},look.front);
    m.block({0,0,h+1.703f},{w*.627f,d*.63f,3.406f},look.shadow);
    m.block({0,0,h+3.464f},{w*.621f,d*.62f,.161f},steel);
    for(int side=0;side<4;side++){
        int count=side%2?ny:nx;
        auto face=m.place(spin({},side*pi/2).local(Frame({0,-(side%2?w:d)/2,0})));
        float width=count*look.bay;
        for(int j=0;j<=count;j++) {
            float x=j*look.bay-width/2;
            m.block({x,-.131f,h/2},{look.framed?.17f:.489f,.583f,h},look.front);
        }
        for(int k=0;k<floors;k++){
            float z=look.level*k;
            bool cornice=k==0 || k==5 || k==floors-1;
            m.block({0,-.126f,z+.263f},{width+.139f,.511f,look.framed?.566f:1.051f},look.front);
            if(cornice)
                m.block({0,-.226f,z-.067f},{width+.412f,.71f,.208f},look.framed?silver:look.shadow);
            for(int j=0;j<count;j++){
                float mid=(j+.5f)*look.bay-width*.5f;
                float base=z+(look.framed?.59f:.979f);
                V p{mid,-.094f,(base+z+look.level-.291f)/2};
                float span=look.bay-(look.framed?.179f:.54f);
                Mat glass=tint(look.glass,s.range(.631f,1.57f));
                m.block(p,{span,.182f,z+look.level-base-.252f},glass);
                m.block(p+V(.204f*span,-.11f,0),{.072f,.122f,look.level-.28f},beam);
                if(s.chance(.331f)){
                    float blind=s.range(.376f,1.742f);
                    m.block({mid,-.187f,z+look.level-.298f-blind*.5f},
                          {span,.038f,blind},tint(look.glass,s.range(1.55f,2.29f)));
                }
                if(!look.framed && j%3==2 && k>0){
                    m.block({mid,-.216f,base-.126f},{span+.09f,.367f,.222f},beam);
                }
            }
        }
        if(look.framed){
            for(int i=0;i<count;i+=3){
                int floor=2+s.index(4);
                V p{(i+.5f)*look.bay-width/2,-.42f,floor*look.level+.17f};
                m.block(p,{look.bay*3.01f,.76f,.384f},white);
                m.block(p+V(0,0,look.level*.5f),{.419f,.45f,look.level+.26f},white);
            }
        }
    }
}

// Looking upriver under the Fourth Street bridge. The opposite pier and
// the promenade bend away from Third at the same angle as the north bank.
void missionCreek(Mesh &m) {
    auto bank=m.place(third(landing).local(spin({14.52f,-8.73f,0},-.204f)));
    Seed s(15478);
    const Style brick={3.813f,3.219f,mat(0x975443,Brick),beam,pane,false};
    const Style gray={2.364f,3.422f,steel,rail,blue,true};
    m.block({197,68,-2.91f},{394,136,5.44f},coast);
    m.block({213,3.11f,-.134f},{385,6.2f,.237f},paving);
    for(int j=0;j<8;j++){
        float x=81.49f+43.15f*j;
        bool glassBay=j%3==1;
        tower(m,s,Frame({x,s.range(34,41),-.28f}),glassBay?gray:brick,
              glassBay?17:10,glassBay?14:8,j==0?9:5+s.index(3));
    }
    for(int j=0;j<6;j++)
        tower(m,s,Frame({344.11f+j*36.72f,-102.75f+12.83f*j,-.33f}),
              j%2?gray:brick,10,10,5+s.index(5));
    // Short draw span, concrete abutments and the counterweight above
    // the far bank. Leave the dark opening underneath visible downriver.
    m.block({307,-39.72f,.217f},{20.7f,88.09f,1.67f},stone);
    for(float y:{-75.f,-6.f}){
        m.block({307,y,-2.97f},{22,11.6f,5.99f},coast);
        m.block({307,y,.682f},{23.2f,12.32f,1.344f},cap);
    }
    for(float x:{297.5f,316.5f}){
        m.block({x,-40.1f,1.59f},{.71f,81.6f,.99f},steel);
        m.block({x,-56,3.263f},{.828f,42.f,.49f},beam);
        m.beam({x,-71,1.22f},{x,-64,10.63f},.624f,.66f,beam);
        m.beam({x,-57,1.22f},{x,-64,10.63f},.624f,.66f,beam);
    }
    m.block({307,-64,9.46f},{20.41f,4.128f,3.645f},stone);
    for(int j=0;j<73;j++){
        float x=9.f+j*4.2f;
        m.block({x,-.158f,-1.778f},{.46f,.519f,3.42f},coast);
        m.block({x,-.107f,.53f},{.078f,.078f,1.149f},rail);
        for(float z:{.31f,.689f,1.083f})m.block({x+2.1f,-.107f,z},{4.21f,.072f,.076f},rail);
        m.oval({x,s.range(.83f,1.31f),.19f},{s.range(2.17f,3.61f),1.45f,s.range(.41f,1.16f)},
               tint(mat(0x4a612b,Hedge),s.range(.74f,1.2f)),9,5);
    }
}

void missionRock(Mesh &m){
    auto frame=m.place(southBank());
    Seed s(78977);
    missionRockBuildings(m);
    const Style open={2.716f,3.788f,lime,mat(0x41515a,Panel),pane,true};
    const Style pale={3.727f,3.73f,warehouse,mat(0x6e685a,Panel),blue,false};
    const Style glassWall={2.114f,3.621f,steel,beam,pane,true};
    tower(m,s,Frame({-41.81f,157.41f,-.4f}),pale,13,14,9);
    tower(m,s,Frame({43.161f,83.83f,-.09f}),open,21,17,9);
    tower(m,s,Frame({42.878f,88.14f,33.98f}),glassWall,18,16,9);
    tower(m,s,Frame({114.43f,151.21f,-.37f}),pale,17,14,10);
    tower(m,s,Frame({43.92f,177.22f,-.218f}),pale,14,19,11);
    // Lower Mission Bay blocks close the view down Third.
    tower(m,s,Frame({-39.89f,241.91f,-.22f}),open,21,19,8);
    tower(m,s,Frame({33.41f,266.2f,-.12f}),pale,12,21,8);
    tower(m,s,Frame({-32.41f,339.6f,-.16f}),pale,11,16,12);
    tower(m,s,Frame({49.32f,394.81f,-.21f}),glassWall,27,28,14);
    // Pier 48 beyond China Basin Park, with its paired barrel roofs.
    for(int i=0;i<2;i++){
        V p{-317.29f,80.2f+38.66f*i,-.19f};
        m.block(p+up*4.31f,{131.1f,35.87f,8.62f},lime);
        for(int j=0;j<18;j++){
            float a=j*pi/18,b=(j+1)*pi/18;
            V first=p+V(0,18.33f*cosf(a),8.23f+5.06f*sinf(a));
            V last=p+V(0,18.33f*cosf(b),8.23f+5.06f*sinf(b));
            m.face(first-east*66,first+east*66,last+east*66,last-east*66,cap);
            m.triangle(first+east*65.67f,last+east*65.67f,p+up*8.32f+east*65.67f,lime);
        }
        for(int j=0;j<16;j++){
            V q=p+V(61-j*8.32f,-18.03f,4.02f);
            m.block(q,{4.92f,.23f,6.71f},beam);
            m.block(q+up*2.18f,{4.38f,.32f,1.403f},pane);
        }
    }
    for(int d:{-1,1}){
        constexpr float start=apron;
        constexpr float end=318.215f;
        m.block({5.511f*d,(start+end)/2,-.259f},{11.171f,end-start,.264f},asphalt);
        m.block({d*12.96f,(start+end)/2,-.153f},{4.156f,end-start,.306f},stone);
        m.block({d*.097f,178.11f,-.122f},{.11f,280.1f,.013f},paint);
        for(int i=0;i<8;i++){
            V p{d*11.37f,12.416f+28.31f*i,0};
            m.cone(p,p+up*8.671f,.147f,.08f,beam,8);
            m.beam(p+up*8.041f,p+V(-d*2.742f,0,8.964f),.124f,.101f,beam);
            m.oval(p+V(-d*2.69f,0,8.97f),{.531f,.137f,.082f},light,7,4);
        }
    }
    m.block({-24.327f,241.39f,-2.172f},{338.13f,407.42f,3.914f},paving);
    m.block({-314.61f,139.17f,-2.41f},{176.5f,171.32f,4.328f},coast);
    m.block({-122.99f,64.51f,-2.728f},{224.32f,97.7f,5.27f},paving);
    m.block({-131.212f,113.16f,-2.77f},{240.591f,118.f,5.456f},stone);
}

void embankment(Mesh &m,V a,V b){
    V dir=unit(b-a),out=cross(up,dir);
    V shore=out*5.814f-up*4.26f;
    m.face(a,b,b+shore,a+shore,coast);
    m.face(a,b,b-out*8.3f,a-out*8.3f,stone);
    Seed s(U((a.x+321.474f)*17321));
    for(int j=0;j<length(b-a)*24.34f;j++) {
        V p=a+(b-a)*s()+shore*s()+up*.084f;
        float size=s.range(.089f,.347f);
        auto rock=m.place(spin(p,s.around(pi)).local(pitch({},s.around(.394f))));
        Mat tint=mat(s.choose<U>({0x665d4c,0x615948,0x928573,0x4a4340,0x797063,0x8f7966}),Rock);
        // Fractured faces and a raked crown break up the repeated round
        // highlights that smooth stones give at this scale.
        float h=size*s.range(.63f,1.328f);
        V top{size*.177f,-size*.233f,h},bottom{-.361f*size,.173f*size,-h};
        V ring[6];
        for(int i=0;i<6;i++){
            float angle=tau*i/6+s.around(.219f);
            ring[i]={size*cosf(angle)*s.range(1.19f,1.873f),size*sinf(angle),s.around(h*.419f)};
        }
        for(int i=0;i<6;i++){
            V left=ring[i],right=ring[(i+1)%6];
            m.triangle(top,left,right,tint);
            m.triangle(bottom,right,left,tint);
        }
    }
    for(float dist=7.16f;dist<length(b-a);dist+=21.14f){
        V p=a+dir*dist-out*1.47f;
        m.pipe(p,p+up*4.66f,.081f,rail,7);
        m.beam(p+up*4.66f,p+up*4.519f-out*.677f,.145f,.219f,beam);
        m.oval(p+up*4.487f-out*.497f,{.311f,.219f,.051f},light,7,4);
        m.beam(p-out*1.457f-dir*1.578f,p-out*1.457f+dir*1.578f,.614f,.717f,stone);
    }
}

void bridgeLanding(Mesh &m){
    auto frame=m.place(third(landing));
    m.block({0,-4.51f,-2.721f},{21.66f,15.8f,5.046f},coast);
    {
        auto south=m.place(spin({},-29.25f*deg));
        m.block({0,9.71f,-2.796f},{24.28f,23.489f,5.046f},coast);
    }
    // Narrow triangular infill alongside the angled abutment.
    m.face({-10.95f,-8.51f,-.025f},{-10.825f,.72f,-.058f},
           {-13.06f,5.232f,-.059f},{-17.544f,-3.09f,-.061f},paving);
    m.face({10.875f,-7.623f,-.033f},{14.623f,-8.116f,-.064f},
           {19.08f,3.521f,-.031f},{10.017f,3.537f,-.071f},stone);
    embankment(m,{124.52f,-4.18f,-.069f},{14.16f,-8.83f,-.069f});
    m.block({91.311f,44.639f,-2.511f},{154.824f,102.82f,4.746f},stone);
}
}

void missionBay(World &world){
    Mesh &m=world.set();
    cornerLofts(m);
    chinaBasin(m);
    northBank(m);
    missionRock(m);
    missionCreek(m);
    bridgeLanding(m);
    chinaBasinPark(world);
}
