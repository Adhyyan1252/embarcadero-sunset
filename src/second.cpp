#include "wharf.hpp"

namespace {
using namespace wharf;
const Mat commonBrick=mat(0xad6b53,Brick), russet=mat(0x8f5346,Brick);
const Mat burnt=mat(0x683f38,Brick), ochre=mat(0xab674f,Brick);
const Mat limestone=mat(0xe2d4ba,Aggregate), trim=mat(0xd5bf9b,Aggregate);
const Mat beam=mat(0x313d3c,Enamel), fascia=mat(0x43504f,Enamel);
const Mat shadow=mat(0x1c2223,Matte), roof=mat(0x425b55,MarinePaint);
const Mat railing=mat(0x242f2c,CarTrim), brass=mat(0xb6976f,Brass);
const Mat clear=mat(0x363b36,EntranceGlass), skyGlass=mat(0x474c4b,EntranceGlass);
const Mat ivory=mat(0xfff7da,Letter), red=mat(0xe44e29,Letter), iron=mat(0x463932,CarTrim);
const Mat white=mat(0xf9f5eb,Ceramic);
const Mat bulb=mat(0xffe5b3,Light);
constexpr float towerWidth=10.35f, eaves=32.896f, apex=122*.3048f;
constexpr float portalWidth=4.998f;


void clock(Mesh &m,int number){
    auto mount=m.place(Frame({0,-.026f,28.472f}));
    m.pipe({},-north*.272f,1.596f,trim,60);
    m.pipe(-north*.27f,-north*.335f,1.433f,brass,64);
    m.pipe(-north*.33f,-north*.35f,1.36f,beam,64);
    m.pipe(-north*.351f,-north*.38f,1.303f,white,64);
    m.ring(-north*.397f,north,1.312f,.033f,brass,64,8);
    for(int i=0;i<60;i++){
        float a=i*tau/60;
        V d{sinf(a),0,cosf(a)};
        V tip=d*1.265f-north*.391f;
        m.beam(tip,tip-d*(i%5?.039f:.083f),.014f,.011f,shadow,north);
        if(i%5==0)lettering(m,d*1.028f-north*.4f,east,up,
                            std::to_string(i?i/5:12),.216f,shadow,1.763f,.847f,2.68f,.012f);
    }
    for(auto [angle,r]:vector<pair<float,float>>{{253*deg,.719f},{156*deg,1.047f}}){
        V dir{sinf(angle),0,cosf(angle)};
        m.beam(-north*.44f-dir*.124f,-north*.44f+dir*r,.068f,.051f,shadow,north);
    }
    m.pipe(-north*.386f,-north*.487f,.087f,brass,18);
    lettering(m,{0,-.304f,-2.881f},east,up,std::to_string(number),.831f,beam,1.995f,1.17f,3.642f,.279f);
    lettering(m,{0,-.317f,-2.881f},east,up,std::to_string(number),.831f,mat(0xa6a799,Enamel),1.42f,1.17f,3.642f,.017f);
    auto title=m.place(Frame({0,-.342f,2.159f}));
    oracleLetters(m,.594f,6.452f,0,false);
}

// A corner soldier course and a vertical chain of recessed dark headers.
void headers(Mesh &m,float x,float start,float end) {
    constexpr float course=1/14.06f;
    for(float z=(floorf(start/course)+.5f)*course;z<end;z+=4*course) {
        for(int j=-1;j<=1;j++) {
            Mat shade=tint(burnt,1.141f+.317f*random01(U(z*7341)+U(j)));
            m.bevel({x+j*.141f,-.009f,z},{.136f,.029f,.057f},.003f,shade);
        }
    }
    for(float z:{start-.213f,end+.092f})
        m.bevel({x,-.009f,z},{.644f,.034f,.083f},.004f,burnt);
}

void grid(Mesh &m,V foot,float w,float h,int across,int rows,bool glazed) {
    auto frame=m.place(Frame(foot));
    if(glazed) {
        Seed seed(33862+int(w*100));
        for(int col=0;col<across;col++){
            for(int row=0;row<rows;row++) {
                V p{w*((col+.5f)/across-.5f),.059f,(row+.5f)*h/rows};
                m.plane(p,east*w/across,up*h/rows,tint(row>1?skyGlass:clear,seed.range(.643f,1.116f)));
            }
        }
    }
    for(int i=0;i<=across;i++) {
        float x=w*(float(i)/across-.5f);
        m.block({x,0,.5f*h},{i==0||i==across?.104f:.062f,.158f,h},beam);
        m.block({x,-.088f,.5f*h},{.024f,.027f,h},railing);
    }
    for(int i=0;i<=rows;i++){
        float z=float(i)/rows*h;
        m.block({0,-.012f,z},{w,.162f,i==0||i==rows?.107f:.061f},beam);
    }
}
void doubleDoor(Mesh &m,float w) {
    Mat silver=mat(0xb7b8aa,Metal);
    for(int side:{-1,1}) {
        auto mount=m.place(Frame({w*.25f*side,-.122f,0}));
        m.plane({0,.018f,1.29f},east*(w*.5f),up*2.58f,mat(0x222827,EntranceGlass));
        for(float x:{-.245f*w,.245f*w}){
            m.bevel({x,0,1.29f},{.067f,.126f,2.58f},.005f,beam);
            for(float z:{.214f,1.327f,2.337f})
                m.pipe({x,-.061f,z-.061f},{x,-.061f,z+.061f},.011f,railing,8);
        }
        for(float z:{.084f,.186f,1.018f,2.547f})
            m.bevel({0,-.017f,z},{w*.498f,.127f,.076f},.006f,beam);
        m.block({0,-.075f,.137f},{w*.424f,.024f,.196f},railing);
        m.block({0,-.094f,.056f},{w*.422f,.017f,.08f},silver);
        V p{-.194f*w*side,-.157f,.882f};
        m.pipe(p,p+up*.422f,.016f,silver,10);
        for(float z:{0.f,.422f})m.pipe(p+up*z,p+up*z+north*.13f,.016f,silver,10);
        m.bevel({0,-.087f,1.018f},{w*.431f,.067f,.052f},.008f,silver);
        m.bevel({side*.283f,-.092f,2.452f},{.437f,.071f,.074f},.012f,railing);
        m.pipe({side*.17f,-.132f,2.478f},{side*.477f,-.16f,2.547f},.012f,beam);
        lettering(m,{0,-.019f,1.564f},east,up,"ORACLE PARK",.064f,trim,1.327f,.798f);
    }
}

// Bronze plates, hose connections and the capstones beside the landing.
void entryHardware(Mesh &m) {
    Mat bronze=mat(0x695341,CastBronze);
    Mat enamel=mat(0x315477,Enamel);
    Mat nickel=mat(0xb9bcad,Metal);
    for(int i=0;i<4;i++){
        V p{2.732f+.143f*i,-.245f,1.291f};
        m.pipe(p,p-north*.117f,.058f,bronze,12);
        m.pipe(p-north*.114f,p-north*.141f,.045f,nickel,6);
    }
    m.bevel({2.946f,-.22f,1.291f},{.791f,.079f,.213f},.011f,bronze);
    V disk{2.814f,-.069f,2.534f};
    m.pipe(disk,disk-north*.073f,.239f,enamel,36);
    m.ring(disk-north*.078f,north,.221f,.009f,trim,36,5);
    lettering(m,disk+V(0,-.084f,.039f),east,up,"CITY OF",.042f,white,1.713f,1.038f);
    lettering(m,disk+V(0,-.084f,-.033f),east,up,"SAN FRANCISCO",.028f,white,1.827f,.974f);
    V plaque{-2.659f,-.037f,2.946f};
    m.bevel(plaque,{.589f,.076f,.841f},.017f,brass);
    m.bevel(plaque-north*.037f,{.543f,.02f,.806f},.009f,bronze);
    m.ring(plaque+V(0,-.051f,.166f),north,.141f,.011f,brass,26,6);
    lettering(m,plaque+V(0,-.062f,.166f),east,up,"SF",.103f,brass,1.87f,.907f);
    for(int i=0;i<8;i++){
        float length=i==0?.336f:i==7?.245f:.441f;
        m.block(plaque+V(0,-.05f,-.043f-.034f*i),{length,.011f,.009f},brass);
    }
    for(int d:{-1,1}){
        // A low granite apron returns into the two plinths, flush with the landing.
        m.bevel({d*2.893f,-1.351f,.202f},{2.312f,2.659f,.407f},.012f,mat(0xb7b2ab,Granite));
        m.block({d*2.883f,-1.371f,.412f},{.011f,2.63f,.002f},trim);
        for(int i=0;i<4;i++){
            float x=(1.782f+(i+.5f)*.842f)*d;
            m.bevel({x,-.207f,1.268f},{.834f,.071f,1.227f},.006f,tint(trim,1.021f-.016f*(i%3)));
        }
        m.block({d*3.48f,-.211f,.682f},{3.41f,.079f,.097f},mat(0xa1968b,Aggregate));
        m.block({d*3.463f,-.196f,1.938f},{3.402f,.131f,.089f},burnt);
        for(float h:{2.019f,7.782f,13.92f})
            m.block({d*3.382f,-.009f,h},{3.188f,.022f,.022f},burnt);
    }
    V light{3.482f,-.14f,6.031f};
    m.bevel(light,{.341f,.278f,.098f},.016f,fascia);
    m.bevel(light-up*.045f,{.285f,.232f,.043f},.008f,trim);
}
// The stair hall is visible through the glass between the two gates.
// Its levels have separate sight lines as the camera rounds the corner.
void stairHall(Mesh &m) {
    const Mat wall=mat(0xb3a28b,Matte), panel=mat(0x76523c,Plank);
    const Mat floor=mat(0x7d7866,Aggregate);
    const Mat bronze=mat(0x625143,Enamel);
    m.block({0,5.63f,6.62f},{5.4f,.24f,13.24f},wall);
    for(int d:{-1,1}){
        m.block({d*1.528f,-.087f,6.453f},{.213f,.41f,12.906f},beam);
        m.block({d*2.68f,2.861f,6.621f},{.19f,5.381f,13.242f},wall);
        m.block({d*2.451f,2.721f,1.212f},{.273f,5.441f,1.631f},panel);
        m.block({d*2.45f,2.721f,2.027f},{.31f,5.452f,.055f},bronze);
        // Deep reveals, vertical stops and jamb edging.
        m.block({d*1.412f,-.338f,6.387f},{.043f,.351f,12.761f},railing);
        for(int j=0;j<2;j++) {
            V p{d*2.546f,1.488f+2.257f*j,2.79f};
            m.block(p,{.119f,.987f,1.302f},bronze);
            m.block(p-east*(d*.073f),{.039f,.922f,1.24f},ivory);
            m.block(p-east*(d*.096f),{.014f,.813f,1.118f},j?red:shadow);
        }
    }
    for(float level:{.39f,5.21f,9.46f,13.096f}){
        m.block({0,2.881f,level-.09f},{5.16f,5.514f,.19f},floor);
        if(level<.8f)continue;
        for(int i=0;i<3;i++){
            float y=1.914f+1.23f*i;
            m.block({0,y,level-.256f},{5.11f,.143f,.174f},beam);
            for(int d:{-1,1}) {
                V pos{d*.82f,y,level-.41f};
                m.cone(pos+up*.082f,pos,.087f,.092f,bronze,16);
                m.pipe(pos,pos-up*.021f,.067f,mat(0xc9b28b,Light),16);
            }
        }
        for(float q:{-.77f,.77f}){
            m.bevel({q,5.452f,level-2.238f},{1.497f,.163f,3.42f},.016f,beam);
            m.block({q,5.347f,level-2.12f},{1.342f,.103f,2.863f},wall);
            m.block({q,5.259f,level-1.919f},{1.19f,.047f,1.149f},panel);
            m.block({q,5.198f,level-2.364f},{1.238f,.086f,.076f},bronze);
        }
        // Handrails and the balustrade interrupt long reflections in the glass.
        if(level>6){
            float z=level-3.22f;
            for(int j=-11;j<=11;j++)m.pipe({.222f*j,2.613f,z-1.15f},{.222f*j,2.613f,z},.014f,beam,6);
            m.pipe({-2.53f,2.613f,z},{2.53f,2.613f,z},.033f,brass);
        }
    }
    // Pendant with an opal diffuser above the landing.
    for(int floorIndex=0;floorIndex<3;floorIndex++){
        V center{-.177f,1.911f,3.642f+4.137f*floorIndex};
        for(int d:{-1,1})m.pipe(center+east*(d*.397f),center+east*(d*.397f)+up*1.45f,.008f,beam,6);
        m.bevel(center,{1.283f,.297f,.084f},.017f,bronze);
        m.bevel(center-up*.084f,{1.179f,.269f,.091f},.021f,mat(0xc9b897,Light));
    }
    m.block({0,-.188f,5.161f},{2.972f,.262f,1.964f},shadow);
}
void towerEntry(Mesh &m){
    stairHall(m);
    for(int d:{-1,1}){
        m.bevel({d*1.593f,-.189f,6.415f},{.369f,.541f,12.83f},.017f,limestone);
        for(float z=1.22f;z<12.75f;z+=1.22f)
            m.block({d*1.593f,-.461f,z},{.367f,.006f,.013f},trim);
        headers(m,d*3.899f,2.063f,9.131f);
    }
    m.bevel({0,-.18f,12.82f},{3.53f,.57f,.326f},.027f,limestone);
    m.block({0,-.351f,5.19f},{2.898f,.147f,1.862f},beam);
    for(int i=0;i<4;i++){
        float x=(i-1.5f)*.701f;
        m.block({x,-.426f,5.331f},{.693f,.018f,1.421f},tint(fascia,.88f+.018f*i));
    }
    grid(m,{0,-.342f,6.08f},2.83f,6.603f,4,7,true);
    grid(m,{0,-.351f,2.982f},2.83f,1.253f,4,2,true);
    for(int i=0;i<5;i++)m.block({0,-.45f,4.232f+.104f*i},{2.818f,.16f,.049f},shadow);
    {
        auto f=m.place(Frame({0,-.357f,.402f}));
        doubleDoor(m,2.764f);
    }
    entryHardware(m);
    for(int j=0;j<3;j++){
        float top=.134f*(3-j);
        float y=-1.88f-.366f*j;
        m.bevel({0,y+.94f,top*.5f-.006f},{3.46f,1.88f,top},.008f,trim);
        m.block({0,y+.042f,top-.002f},{3.462f,.107f,.014f},mat(0xafa28b,Granite));
        m.block({0,y-.011f,top-.025f},{3.46f,.012f,.027f},mat(0x867d6c,Aggregate));
        for(int k=-1;k<=1;k++)
            m.block({1.043f*k,y+.176f,top-.002f},{.008f,.22f,.007f},mat(0x8b8278,Aggregate));
    }
    for(int d:{-1,1}){
        V bottom{1.651f*d,-2.713f,0};
        V top{1.651f*d,-1.709f,.396f};
        V a=bottom+up*.882f,b=top+up*.882f;
        m.pipe(bottom,a,.019f,beam);
        m.pipe(top,b,.019f,beam);
        m.pipe(bottom,bottom+up*.034f,.052f,railing);
        m.pipe(top,top+up*.029f,.052f,railing);
        m.bend(a-up*.01f,a+up*.067f,a+V(0,.074f,.091f),.019f,beam);
        m.pipe(a+V(0,.074f,.091f),b+V(0,-.074f,.061f),.019f,beam);
        m.bend(b+V(0,-.074f,.061f),b+up*.079f,b,.019f,beam);
    }
    // Original fabric pennant across the tower in team colors.
    V center{0,-.21f,18.56f};
    m.block(center,{7.249f,.132f,10.748f},mat(0xa64226,Fabric));
    for(int i=0;i<21;i++){
        float z=5.29f-i*.528f;
        m.plane(center+V(0,-.074f,z),east*7.139f,up*.151f,mat(0xc85732,Fabric));
    }
    m.pipe(center-north*.083f,center-north*.118f,3.078f,ivory,40);
    m.pipe(center-north*.114f,center-north*.141f,2.965f,shadow,40);
    m.ring(center-north*.151f,north,2.681f,.051f,red,48,6);
    lettering(m,center+V(0,-.201f,.265f),east,up,"SF",2.854f,red,2.153f,.86f,2.573f,.057f);
    lettering(m,center+V(0,-.174f,-1.629f),east,up,"GIANTS",.526f,ivory,1.731f,.913f);
    lettering(m,center+V(0,-.149f,3.961f),east,up,"SAN FRANCISCO",.487f,ivory,1.718f,.912f);
    lettering(m,center+V(0,-.149f,-4.165f),east,up,"GAME DAY",.676f,ivory,1.817f,1.03f);
}
void corner(Mesh &m) {
    auto frame=m.place(Frame({cornerAxis,cornerDepth,0}));
    constexpr float half=towerWidth*.5f;
    m.block({0,0,(eaves+13.f)*.5f},{towerWidth,towerWidth,eaves-13.f},commonBrick);
    m.block({0,half-1.947f,6.5f},{towerWidth,3.894f,13.f},commonBrick);
    for(int d:{-1,1}){
        m.block({d*(half+2.6f)*.5f,-1.947f,6.5f},{half-2.6f,towerWidth-3.894f,13.f},commonBrick);
        m.block({d*2.078f,-half+.075f,6.5f},{1.164f,.15f,13.f},commonBrick);
    }
    m.block({0,-half+.063f,12.91f},{3.11f,.126f,.18f},commonBrick);
    for(int k=0;k<4;k++){
        auto side=m.place(spin({},-k*pi*.5f));
        auto face=m.place(Frame({0,-half,0}));
        for(int d:{-1,1}){
            float x=d*(half-.371f);
            m.block({x,-.041f,eaves*.5f},{.697f,.193f,eaves},russet);
            m.block({d*(half-1.176f),-.027f,26.12f},{.137f,.14f,11.184f},ochre);
            m.bevel({d*(half+1.74f)*.5f,-.071f,.984f},{half-1.72f,.241f,1.903f},.017f,trim);
            m.block({d*(half+1.74f)*.5f,-.149f,1.984f},{half-1.71f,.149f,.119f},burnt);
        }
        for(auto [h,w,depth]:vector<std::tuple<float,float,float>>{
                {31.641f,.132f,.281f},{32.25f,.891f,.441f},{32.78f,.184f,.612f}}) {
            m.block({0,-depth*.5f,h},{towerWidth+2*depth,depth,w},limestone);
        }
        V a{-half-.08f,.10f,eaves},b{half+.08f,.10f,eaves},peak{0,half,apex};
        m.triangle(a,b,peak,roof);
        for(int i=0;i<=14;i++)m.pipe(mix(a,b,i/14.f),peak,.034f,fascia,5);
        if(k<2)clock(m,k==0?30:36);
        if(k==0)towerEntry(m);
    }
    m.cone(up*apex,up*(apex+13.716f),.113f,.067f,trim,10);
    m.ball(up*(apex+13.716f),.148f,brass);
}
}

namespace {
void deckGuard(Mesh &m,V center,float width){
    for(float z:{.157f,.84f,1.106f})
        m.block(center+up*z,{width,.061f,.072f},railing);
    int count=roundf(width/.14f);
    for(int i=0;i<=count;i++) {
        V p=center+east*width*(float(i)/count-.5f);
        m.block(p+up*.562f,{i%7?.019f:.058f,.048f,1.124f},beam);
    }
}
void bunting(Mesh &m,V center,float r) {
    // Pleated red, white and blue half-rosettes on the top rail.
    Mat fabric[]={mat(0x27374c,Fabric),mat(0xf4ece3,Fabric),mat(0xb82b23,Fabric),
                  mat(0xeedfcf,Fabric),mat(0x244263,Fabric)};
    for(int i=0;i<5;i++){
        m.patch(36,2,fabric[i],[&](float x,float y) {
            float a=x*pi;
            float radius=r*(i+y+.015f)/5.015f;
            float fold=radius*.043f*cosf(30*a);
            return center+V(radius*cosf(a),fold,-.783f*radius*sinf(a));
        });
    }
    m.pipe(center+north*.079f,center-north*.063f,.087f,brass,8);
}

void sidePortal(Mesh &m,int which){
    auto frame=m.place(Frame({gateCenter(which),0,0}));
    for(int d:{-1,1}){
        float x=d*(portalWidth*.5f+.333f);
        m.block({x,.685f,6.27f},{.726f,1.41f,12.54f},commonBrick);
        m.bevel({x,.589f,.819f},{.778f,1.423f,1.638f},.012f,trim);
        m.block({x,-.067f,1.711f},{.777f,.107f,.137f},burnt);
        headers(m,x,2.48f,10.84f);
        m.block({d*2.42f,.207f,5.44f},{.154f,.361f,10.88f},russet);
        // Wall plaques, entry lights and their brackets.
        for(int i=0;i<2;i++) {
            V p{x+.207f*(i-.5f),-.134f,1.942f};
            m.bevel(p,{.168f,.051f,.16f},.012f,beam);
            m.oval(p-north*.029f,{.047f,.016f,.059f},brass,10);
        }
        V light{x,-.172f,3.591f};
        m.pipe(light,light-north*.24f,.048f,beam);
        m.cone(light-north*.223f,light-north*.396f,.076f,.126f,fascia);
        m.pipe(light-north*.397f,light-north*.402f,.107f,trim,10);
    }
    m.block({0,.681f,11.715f},{6.31f,1.42f,1.751f},commonBrick);
    m.block({0,.633f,12.349f},{6.416f,1.896f,.672f},limestone);
    m.block({0,.037f,10.733f},{5.03f,.42f,.242f},russet);
    m.block({0,.093f,10.424f},{4.921f,.175f,.072f},burnt);
    grid(m,{0,.296f,6.059f},4.713f,4.574f,6,6,which==1);
    for(int d:{-1,1}){
        float x=d*2.225f;
        m.bevel({x,.166f,5.293f},{.349f,.23f,2.184f},.012f,beam);
        m.block({x,-.008f,5.113f},{.298f,.121f,2.202f},railing);
        m.bevel({d*2.124f,-.107f,5.123f},{.086f,.18f,2.249f},.005f,beam);
        for(int i=0;i<3;i++){
            float z=4.138f+i*.984f;
            m.beam({x,-.088f,z},{d*1.923f,-.18f,z},.061f,.066f,beam);
        }
    }
    for(int side:{-1,1})
        m.block({2.285f*side,-.007f,5.265f},{.127f,.219f,2.462f},railing);
    m.block({0,6.342f,8.12f},{5.26f,1.762f,6.21f},shadow);
    m.block({0,3.241f,7.668f},{5.041f,4.541f,.324f},fascia);
    deckGuard(m,{0,.983f,7.832f},4.947f);
    for(int d:{-1,1}){
        // Fluted pilasters and the cast wall brackets at the base of the sign.
        float x=d*2.243f;
        m.bevel({x,-.134f,5.264f},{.093f,.229f,2.443f},.009f,beam);
        m.bevel({x,-.232f,4.113f},{.146f,.294f,.167f},.016f,railing);
        m.beam({x,-.361f,4.125f},{d*2.607f,-.079f,3.861f},.049f,.054f,fascia);
        m.bevel({d*2.674f,-.086f,1.953f},{.531f,.087f,.374f},.014f,beam);
        for(int j=-1;j<=1;j++)
            m.block({d*2.674f,-.134f,1.953f+j*.071f},{j?.333f:.454f,.009f,.019f},trim);
    }
    m.block({0,3.77f,10.767f},{5.091f,6.858f,.337f},beam);
    for(float x:{-1.42f,1.42f})
        m.pipe({x,1.318f,10.62f},{x,1.318f,10.54f},.088f,trim,12);
}
// The corner passage opens onto a lower retail block. The steelwork of
// the upper seating tier and light banks rises behind the brick parapet.
enum ShopUse { Dugout, Ticket, Display, Doors, Service, Screen };

void shopOpening(Mesh &m,ShopUse use,int number,float w) {
    const Mat ticketRed=mat(0xad3423,Enamel),gold=mat(0xe5b16b,Letter);
    const Mat dark=mat(0x191d20,CarTrim),grille=mat(0x31403b,Grating);
    Seed s(50237+number*1293+int(w*171));
    Mat spandrel=tint(beam,s.range(.513f,.921f));
    float upper=use==Display?4.138f:use==Screen?6.112f:5.497f;
    int across=max(3,int(w/.797f+.5f));
    m.block({0,.676f,5.59f},{w+.084f,.156f,10.71f},shadow);
    if(use==Service || use==Screen) {
        float base=use==Screen?.287f:upper;
        m.bevel({0,.107f,(base+10.715f)*.5f},{w,.159f,10.72f-base},.021f,grille);
        for(float h=base+.06f;h<10.722f;h+=.128f)
            m.block({0,.019f,h},{w,.075f,.052f},spandrel);
        for(int i=-1;i<=1;i++)
            m.block({w*.36f*i,-.023f,(base+10.714f)*.5f},{.063f,.132f,10.71f-base},beam);
        if(use==Screen)return;
    } else {
        grid(m,{0,s.range(.067f,.237f),upper},w,10.71f-upper,across,upper<4.5f?8:6,true);
    }
    if(use==Display){
        grid(m,{0,.032f,.695f},w,3.407f,across,4,true);
        m.bevel({0,.025f,.49f},{w,.307f,.393f},.009f,trim);
        m.block({0,-.102f,4.131f},{w,.251f,.287f},spandrel);
        if(number%2){
            Mat canvas=mat(0x253b32,Fabric);
            m.face({-w*.5f,-.218f,4.185f},{w*.5f,-.218f,4.185f},
                   {w*.5f,-1.17f,3.527f},{-w*.5f,-1.17f,3.527f},canvas);
            m.block({0,-1.174f,3.431f},{w,.042f,.199f},canvas);
            for(int d:{-1,1}){
                V a{d*(w*.5f-.051f),-.073f,3.486f};
                m.pipe(a,a-north*1.103f,.026f,railing);
                m.pipe(a-up*.645f,a-north*.963f,.021f,beam);
            }
        }
        return;
    }
    m.block({0,.014f,(4.014f+upper)*.5f},{w,.163f,upper-4.014f},spandrel);
    for(int j=0;j<5;j++)
        m.block({0,-.097f,4.024f+j*.09f},{w,.131f,.041f},railing);
    grid(m,{0,.061f,2.936f},w,1.111f,across,2,true);
    if(use==Ticket) {
        const float pane=(w-.115f)/3;
        m.block({0,.093f,.692f},{w,.304f,1.014f},beam);
        for(int j=-1;j<=1;j++){
            float x=pane*j;
            m.block({x,-.069f,.718f},{pane-.072f,.043f,.759f},fascia);
            m.block({x,-.098f,.719f},{pane-.14f,.016f,.691f},beam);
            m.plane({x,.207f,2.106f},east*pane,up*1.812f,tint(mat(0x455558,StoreGlass),s.range(.69f,1.04f)));
            for(int d:{-1,1})m.block({x+d*pane*.5f,.073f,2.104f},{.046f,.34f,1.817f},beam);
            m.pipe({x,.192f,1.956f},{x,.108f,1.956f},.093f,brass,18);
            m.pipe({x,.099f,1.956f},{x,.117f,1.956f},.071f,railing,18);
            m.block({x,-.14f,1.318f},{.419f,.21f,.037f},brass);
            m.bevel({x,.068f,2.641f},{.552f,.151f,.201f},.012f,beam);
            lettering(m,{x,-.024f,2.642f},east,up,std::to_string(number+j),.124f,gold);
        }
        m.bevel({0,.052f,1.245f},{w,.507f,.096f},.019f,brass);
    } else {
        int pairs=w>4.317f?2:1;
        for(int d=0;d<pairs;d++){
            auto threshold=m.place(Frame({(d-(pairs-1)*.5f)*w/pairs,.339f,.311f}));
            doubleDoor(m,w/pairs-.066f);
        }
    }
    if(use==Dugout) {
        m.bevel({0,-.245f,4.732f},{2.493f,.527f,1.496f},.034f,dark);
        m.block({0,-.514f,4.733f},{2.341f,.038f,1.341f},ivory);
        m.block({-.559f,-.549f,4.731f},{1.173f,.043f,1.279f},dark);
        for(int k=0;k<3;k++){
            V a{-.989f,-.583f,4.976f-.143f*k};
            m.beam(a,a+V(.771f,0,.153f),.035f,.082f,white);
            m.beam(a,a-up*.253f,.035f,.077f,white);
        }
        lettering(m,{.568f,-.569f,4.976f},east,up,"NEW",.343f,dark,2.09f,.891f,4.24f);
        lettering(m,{.568f,-.569f,4.488f},east,up,"ERA",.343f,dark,2.09f,.931f,4.24f);
        m.block({0,-.254f,3.687f},{2.761f,.531f,.533f},dark);
        lettering(m,{0,-.532f,3.685f},east,up,"DUGOUT STORE",.239f,white,1.744f,.877f,4.367f,.056f);
    } else if(use==Ticket) {
        m.bevel({0,-.137f,3.551f},{w+.137f,.67f,.526f},.024f,beam);
        m.block({0,-.482f,3.551f},{w,.028f,.403f},ticketRed);
        for(int d:{-1,1})
            lettering(m,{d*.862f,-.51f,3.551f},east,up,"TICKETS",.146f,white,1.825f,.92f,3.774f,.022f);
        m.pipe({0,-.503f,3.551f},{0,-.558f,3.551f},.31f,railing,30);
        m.ring({0,-.563f,3.551f},north,.288f,.016f,gold,30,5);
        lettering(m,{0,-.568f,3.551f},east,up,"SF",.194f,red,1.83f,.922f);
    }
}


void sidewalkKiosk(Mesh &m) {
    Mat shell=mat(0xb94536,Enamel),panel=mat(0x8b8d84,Metal);
    m.bevel({0,.069f,1.16f},{1.106f,.49f,2.32f},.042f,shell);
    m.bevel({0,-.184f,1.213f},{.973f,.071f,1.953f},.009f,panel);
    m.block({0,-.23f,1.39f},{.733f,.089f,.787f},shadow);
    m.plane({0,-.283f,1.456f},east*.614f,up*.49f,mat(0x3a484a,StoreGlass));
    m.bevel({0,-.346f,1.106f},{.847f,.284f,.146f},.014f,beam);
    m.block({0,-.225f,1.947f},{.901f,.056f,.281f},trim);
    lettering(m,{0,-.258f,1.947f},east,up,"TICKETS",.111f,shadow);
    for(float x:{-.231f,.201f}){
        m.block({x,-.248f,.87f},{.217f,.055f,.067f},shadow);
        m.block({x,-.283f,.901f},{.219f,.026f,.008f},brass);
    }
}

void kingRetail(Mesh &m) {
    constexpr float start=gateCenter(1)+3.172f;
    constexpr float end=14*ballparkBay;
    constexpr float span=end-start;
    constexpr float mid=.5f*(start+end);
    // The projecting corner returns toward the ticket windows. The
    // doorway and adjacent teller share a flight of steps, with a broad
    // pier between them and the next group of openings.
    struct Bay { float center,width; ShopUse use; int number; };
    constexpr Bay bays[]={
        {27.24f,3.32f,Dugout,0},{31.95f,3.66f,Ticket,2},
        {39.66f,4.26f,Display,0},{45.04f,4.27f,Ticket,5},
        {50.21f,3.31f,Ticket,8},{56.72f,2.674f,Service,0},
        {63.91f,5.402f,Doors,0},{70.33f,5.41f,Display,1},
        {76.56f,5.012f,Display,2},{83.24f,2.84f,Screen,0},
        {87.27f,2.84f,Screen,1},{94.36f,5.26f,Doors,0},
        {101.93f,4.106f,Display,3},{107.31f,4.103f,Display,4},
        {112.86f,3.271f,Service,0}
    };
    constexpr float face=-1.638f;
    m.block({mid,7.391f,6.128f},{span,13.63f,12.256f},commonBrick);
    m.block({mid,face+.619f,11.689f},{span,2.097f,1.703f},commonBrick);
    m.block({mid,face+.823f,12.446f},{span+.18f,3.042f,.663f},limestone);
    m.block({mid,face+.816f,12.829f},{span+.29f,3.199f,.131f},trim);
    m.block({mid,6.617f,12.241f},{span,15.745f,.479f},trim);
    m.block({mid,-1.199f,.141f},{span,3.776f,.324f},trim);
    m.block({mid,-3.091f,.124f},{span,.073f,.267f},russet);
    auto pier=[&](float left,float right) {
        float w=right-left;
        auto frame=m.place(Frame({.5f*(left+right),face,0}));
        m.block({0,1.136f,5.599f},{w,2.662f,11.204f},commonBrick);
        m.bevel({0,1.075f,1.073f},{w,2.685f,1.956f},.008f,trim);
        m.block({0,-.276f,2.059f},{w,.149f,.093f},burnt);
        if(w>2.2f){
            {
                auto brickFace=m.place(Frame({0,-.195f,0}));
                for(int side:{-1,1})headers(m,side*(.5f*w-.552f),2.47f,10.67f);
            }
            V plaque{0,-.276f,2.91f};
            m.bevel(plaque,{.661f,.085f,.759f},.021f,beam);
            m.ring(plaque+V(0,-.073f,.175f),north,.119f,.009f,brass,20,4);
            for(int j=0;j<5;j++)m.block(plaque+V(0,-.06f,.024f-.076f*j),{j%2?.511f:.378f,.018f,.019f},ivory);
        }
    };
    float previous=start;
    for(auto bay:bays) {
        float half=bay.width*.5f;
        pier(previous,bay.center-half-.045f);
        previous=bay.center+half+.045f;
        auto local=m.place(Frame({bay.center,face,0}));
        for(int d:{-1,1}){
            m.block({d*(half+.031f),-.112f,5.632f},{.132f,.379f,10.806f},russet);
            m.block({d*(half-.027f),.249f,5.427f},{.073f,.462f,10.446f},railing);
        }
        m.block({0,-.226f,10.781f},{bay.width+.237f,.238f,.219f},russet);
        m.block({0,-.235f,10.922f},{bay.width+.338f,.251f,.062f},burnt);
        float setback=bay.use==Ticket?.167f:bay.use==Doors?.406f:.024f;
        auto window=m.place(Frame({0,setback,0}));
        shopOpening(m,bay.use,bay.number,bay.width);
    }
    pier(previous,end);
    for(float x=start+1.476f;x<end;x+=1.823f)
        m.block({x,face-.711f,12.447f},{.016f,.033f,.659f},trim);
    {
        auto kiosk=m.place(Frame({38.88f,face-.699f,.308f}));
        sidewalkKiosk(m);
    }
    for(auto [x,width]:vector<pair<float,float>>{{29.61f,8.422f},{47.82f,8.577f},{63.91f,5.773f},{94.36f,5.761f}}){
        for(int k=0;k<3;k++){
            float h=.101f*(3-k);
            m.bevel({x,-3.057f-k*.331f,.5f*h},{width,.354f,h},.006f,trim);
        }
        for(float dx:{-.489f*width,.489f*width}){
            V p{x+dx,-3.894f,.01f},q{x+dx,-2.847f,.307f};
            m.pipe(p,p+up*.934f,.021f,beam);
            m.pipe(p+up*.934f,q+up*.933f,.021f,beam);
            m.pipe(q,q+up*.933f,.021f,beam);
        }
    }
    // Recessed upper tier and underside of the rakers. The two open
    // stories between the parapet and the stands are visible from King.
    constexpr int frames=13;
    constexpr float pitch=span/frames;
    m.block({mid,11.79f,17.28f},{span,14.55f,.53f},trim);
    m.block({mid,16.07f,16.941f},{span,4.41f,8.91f},shadow);
    // Stepped concrete undercroft below the upper seating. From the
    // sidewalk, the beams project beyond it and daylight passes between floors.
    for(int row=0;row<21;row++){
        float y=5.51f+.847f*row;
        float top=30.91f-.536f*row;
        m.block({mid,y,top-.319f},{span,.859f,.64f},tint(trim,.59f+.141f*(row%3)));
        m.block({mid,y-.412f,top-.516f},{span,.107f,.236f},fascia);
    }
    m.block({mid,12.94f,31.189f},{span,12.517f,.368f},beam);
    for(float z:{17.76f,18.463f}){
        m.block({mid,4.105f,z},{span,.082f,.068f},fascia);
        m.block({mid,8.722f,z+.388f},{span,.261f,.183f},beam);
    }
    for(int j=0;j<=frames;j++) {
        float x=start+j*pitch;
        float depth=4.175f;
        V toe{x,depth,12.38f};
        for(float y:{depth,9.42f}){
            m.block({x,y,22.47f},{.288f,.522f,20.18f},beam);
            for(int d:{-1,1})m.block({x,y+d*.257f,22.467f},{.574f,.064f,20.184f},fascia);
            for(float z:{13.065f,17.442f,19.731f,28.497f,32.481f}){
                m.block({x,y,z},{.645f,.673f,.15f},beam);
                m.block({x,y-.312f,z-.296f},{.469f,.051f,.594f},fascia);
                for(int d:{-1,1})for(int k=0;k<3;k++)
                    m.pipe({x+.156f*d,y-.329f,z-.19f*k-.102f},{x+.156f*d,y-.38f,z-.19f*k-.102f},.04f,beam,6);
            }
        }
        m.beam(toe+up*.356f,{x,9.398f,17.217f},.18f,.23f,beam);
        m.beam({x,depth,17.682f},{x,9.426f,13.068f},.169f,.21f,beam);
        V high{x,4.377f,30.611f},low{x,22.47f,19.19f};
        m.beam(high,low,.441f,.554f,beam);
        for(float side:{-.298f,.298f})m.beam(high+up*side,low+up*side,.612f,.096f,fascia);
        for(int level=0;level<=2;level++){
            float a=19.631f+2.911f*level;
            m.beam({x,4.393f,a},{x,9.337f,a+2.869f},.179f,.212f,beam);
            m.beam({x,4.393f,a+2.869f},{x,9.337f,a},.154f,.237f,fascia);
        }
        m.pipe({x-.34f,4.184f,12.81f},{x-.34f,4.184f,30.88f},.076f,fascia,9);
        m.beam({x,4.097f,31.556f},{x,20.041f,33.874f},.571f,.694f,fascia);
        if(j==frames)continue;
        m.beam({x,4.017f,31.805f},{x,20.091f,34.155f},.339f,.212f,beam);
        m.beam({x+pitch*.5f,4.146f,32.032f},{x+pitch*.5f,20.121f,34.437f},pitch,.14f,roof);
        for(float z:{16.914f,19.611f,28.098f,31.119f,32.474f})
            m.block({x+pitch*.5f,depth-.035f,z},{pitch,.298f,.217f},beam);
        for(int k=0;k<7;k++){
            V a{x+pitch*k/7,depth,31.114f};
            m.beam(a,a+up*1.348f,.081f,.081f,fascia);
            m.beam(a+up*(k%2?1.348f:0),a+V(pitch/7,0,k%2?0:1.348f),.103f,.097f,beam);
        }
        for(int d:{-1,1}){
            if(j%3!=2) {
                V base{x+pitch*.5f,depth+.222f,19.607f};
                m.beam(base+east*(d*pitch*.5f),base+V(-d*pitch*.5f,0,8.373f),.174f,.213f,beam);
            }
            V a{x+pitch*.5f,depth+.124f,13.18f};
            m.beam(a+east*(d*pitch*.5f),a+V(-d*pitch*.5f,0,3.612f),.093f,.137f,fascia);
        }
        deckGuard(m,{x+pitch*.5f,4.392f,17.36f},pitch);
        for(float top:{13.442f,17.869f,20.032f,23.091f,26.117f})
            m.pipe({x,5.671f,top},{x+pitch,5.671f,top},.082f,fascia,8);
    }
}

void superstructure(Mesh &m) {
    // The top floor steps back and meets the open steel roof. The large
    // lettering faces up the Embarcadero, perpendicular to the King entrances.
    auto local=m.place(Frame({-28.36f,4.18f,0}));
    float width=35.61f;
    for(int j=-3;j<=3;j++){
        float x=width*j/6;
        m.block({x,1.469f,28.194f},{.313f,.386f,9.982f},beam);
        m.block({x,6.81f,28.411f},{.414f,.48f,10.227f},beam);
        for(int i=0;i<3;i++){
            float h=23.42f+3.154f*i;
            m.beam({x,1.514f,h},{x,6.721f,h+3.128f},.217f,.145f,beam);
            m.beam({x,6.721f,h},{x,1.514f,h+3.128f},.217f,.145f,beam);
        }
        m.beam({x,1.41f,32.847f},{x,20.57f,35.02f},.463f,.555f,fascia);
        if(j<3) {
            float next=width*(j+1)/6;
            m.beam({x,1.402f,23.732f},{next,1.402f,32.678f},.224f,.197f,beam);
            m.beam({x,1.402f,32.678f},{next,1.402f,23.732f},.224f,.197f,beam);
            for(int k=0;k<=6;k++){
                float z=23.68f+k*1.508f;
                m.block({(x+next)*.5f,2.93f,z},{next-x-.01f,.106f,.049f},fascia);
            }
        }
    }
    for(float z:{24.39f,25.56f,27.84f,29.678f,32.918f})
        m.block({0,1.371f,z},{width+.437f,.312f,.214f},beam);
    for(int i=-26;i<=26;i++){
        float x=i*width/53;
        m.beam({x,1.216f,33.024f},{x,20.682f,35.271f},.683f,.171f,
               i%2?fascia:mat(0x6b7470,Enamel));
    }
    // Recess the dark windscreen behind the open lattice on Second.
    for(int row=0;row<21;row++){
        m.block({0,7.819f,23.928f+.42f*row},{width,.114f,.348f},mat(0x5e6c67,Grating));
    }
    m.block({0,1.321f,31.798f},{width+.522f,.312f,2.315f},beam);
    for(int j=-3;j<=3;j++){
        m.block({j*width/6,1.113f,31.782f},{.113f,.17f,2.41f},fascia);
    }
    m.block({0,1.073f,32.931f},{width+.56f,.289f,.128f},fascia);
    m.block({0,.74f,24.956f},{30.671f,.337f,.872f},shadow);
    homeLetters(m,{0,.394f,24.976f},.666f,28.315f);
    {
        auto title=m.place(Frame({0,.122f,27.666f}));
        oracleLetters(m,2.662f,26.874f,0,true);
    }
    for(float x:{-19.162f,19.162f}){
        m.block({x,4.461f,24.19f},{3.237f,9.357f,4.727f},russet);
        m.block({x,4.461f,26.58f},{3.287f,9.651f,.554f},limestone);
    }
}

void secondFront(Mesh &m) {
    auto frame=m.place(spin({},-pi*.5f));
    // Equal-height pairs of recessed openings, separated by narrower
    // brick piers within a bay and by broad brick walls between bays.
    constexpr float first=5.912f, pitch=11.881f;
    constexpr float last=first+pitch*4;
    constexpr float span=last-first, center=-(first+last)*.5f;
    m.block({center,11.64f,11.791f},{span,1.53f,23.582f},shadow);
    for(int k=0;k<2;k++) {
        float base=k?12.422f:0.f;
        float h=k?10.613f:12.422f;
        float back=k?3.62f:0.f;
        float z=base+h*.5f;
        for(int i=0;i<4;i++){
            auto f=m.place(Frame({-(first+pitch*(i+.5f)),back,base}));
            m.block({0,.738f,h*.5f},{1.027f,1.579f,h},commonBrick);
            for(int d:{-1,1}){
                float x=d*4.967f;
                m.block({x,.738f,h*.5f},{1.947f,1.579f,h},commonBrick);
                if(k==0){
                    m.block({x,.679f,.856f},{1.95f,1.736f,1.711f},trim);
                    m.block({x,-.123f,1.77f},{1.94f,.148f,.117f},burnt);
                }
                headers(m,x,2.139f,h-1.44f);
            }
            m.block({0,.68f,h-.638f},{pitch,1.72f,1.275f},commonBrick);
            for(int d:{-1,1}) {
                auto opening=m.place(Frame({d*2.236f,0,0}));
                if(!k) {
                    if(i==0||i==3)grid(m,{0,.354f,.035f},3.368f,h-1.18f,5,13,false);
                    else {
                        grid(m,{0,.535f,.03f},3.447f,3.671f,4,4,true);
                        for(int j=-12;j<=12;j++){
                            float x=j*.136f;
                            m.pipe({x,.184f,.069f},{x,.184f,3.832f},.019f,railing,5);
                        }
                    }
                }
                m.block({0,4.025f,5.05f},{3.729f,7.221f,1.136f},fascia);
                m.block({0,.308f,5.067f},{3.626f,.19f,1.218f},mat(0x656b65,Enamel));
                deckGuard(m,{0,.422f,5.642f},3.659f);
                for(float edge:{-1.781f,1.781f}){
                    m.block({edge,.033f,h*.5f},{.137f,.413f,h},russet);
                    m.block({edge,.041f,h-1.542f},{.129f,.246f,.134f},burnt);
                }
                if(k){
                    deckGuard(m,{0,.457f,.242f},3.662f);
                    bunting(m,{0,.116f,1.137f},1.729f);
                    bunting(m,{0,.217f,6.756f},1.736f);
                } else {
                    m.beam({0,.281f,5.07f},{0,-.679f,4.922f},.056f,.091f,beam);
                    m.block({0,-.65f,4.904f},{.453f,.453f,.166f},fascia);
                    m.block({0,-.72f,4.816f},{.331f,.322f,.029f},trim);
                }
            }
            for(int row=0;row<2;row++){
                float drop=row?h-1.301f:4.481f;
                m.block({0,5.302f,drop},{pitch,9.85f,.123f},trim);
                for(float x:{-2.291f,2.291f})
                    m.pipe({x,2.735f,drop-.037f},{x,2.735f,drop-.124f},.148f,bulb);
            }
            if(!k) m.block({0,-.103f,.83f},{1.007f,.212f,1.66f},trim);
        }
        m.block({center,back-.008f,z+h*.5f-.094f},{span+.213f,.592f,.943f},limestone);
        m.block({center,back-.127f,base+h+.379f},{span+.341f,.451f,.123f},trim);
        m.block({center,back+4.92f,base+h-.102f},{span,10.f,.439f},trim);
        for(int j=0;j<32;j++)
            m.block({-first-1.488f*j,back-.308f,base+h-.089f},{.021f,.019f,.942f},trim);
    }
    m.block({-last-.563f,3.399f,11.513f},{1.137f,6.846f,23.026f},russet);
    m.block({-last-.563f,3.399f,23.058f},{1.437f,7.196f,.647f},limestone);
    // Second Street has a barred leaf on the short return of the same
    // entrance. Above it daylight reaches the gallery from both streets.
    m.block({-3.116f,.327f,11.641f},{6.106f,.664f,1.771f},commonBrick);
    m.block({-3.116f,.501f,12.272f},{6.32f,1.497f,.776f},limestone);
    grid(m,{-3.116f,.087f,6.162f},4.523f,4.593f,6,5,false);
    for(int d:{-1,1}) {
        float x=-3.116f+2.604f*d;
        m.block({x,.318f,5.471f},{.718f,.821f,10.942f},commonBrick);
        m.block({x,.28f,.821f},{.737f,.889f,1.642f},trim);
        m.block({x,-.162f,1.692f},{.76f,.144f,.095f},burnt);
        m.bevel({x,-.182f,2.09f},{.687f,.082f,.448f},.022f,beam);
        lettering(m,{x,-.237f,2.128f},east,up,"2ND STREET",.056f,white,1.641f);
        lettering(m,{x,-.237f,2.019f},east,up,"GATE",.062f,white,1.712f);
        V arm{x,-.073f,4.113f};
        m.pipe(arm,arm-north*.519f,.042f,beam);
        m.cone(arm-north*.519f,arm-north*.535f-up*.117f,.075f,.184f,fascia);
        m.pipe(arm-north*.536f-up*.117f,arm-north*.536f-up*.141f,.153f,trim);
        float center=-3.116f+d*1.127f;
        for(int j=-8;j<=8;j++){
            float u=center+.128f*j;
            m.pipe({u,.023f,.069f},{u,.023f,4.112f},.021f,railing,7);
        }
        for(int k:{-1,1})
            m.bevel({center+k*1.091f,-.017f,2.077f},{.062f,.179f,4.153f},.007f,beam);
        for(float z:{.172f,1.021f,3.368f,3.98f})
            m.bevel({center,-.034f,z},{2.242f,.113f,.083f},.009f,beam);
        m.bevel({center,-.131f,1.473f},{.711f,.053f,.616f},.021f,beam);
        m.ring({center,-.162f,1.578f},north,.127f,.011f,trim,18,4);
        lettering(m,{center,-.164f,1.577f},east,up,"SF",.103f,trim);
        lettering(m,{center,-.164f,1.319f},east,up,"EXIT ONLY",.062f,white);
    }
    m.pipe({-3.116f,-.109f,1.021f},{-3.116f,-.2f,1.021f},.289f,brass,32);
    m.ring({-3.116f,-.211f,1.021f},north,.254f,.013f,trim,32,6);
    lettering(m,{-3.116f,-.219f,1.021f},east,up,"SF",.164f,iron);
    for(int i=0;i<28;i++){
        float x=-first-(i+.5f)*span/28;
        bunting(m,{x,3.011f,23.431f},.83f);
        if(i<8 || i>19)bunting(m,{x,-.428f,12.687f},.83f);
    }
    superstructure(m);
}
}
void secondStreetGate(Mesh &m) {
    auto f=m.place(kingFront());
    sidePortal(m,0);
    sidePortal(m,1);
    kingRetail(m);
    corner(m);
    secondFront(m);
}
