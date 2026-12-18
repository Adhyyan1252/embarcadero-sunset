#include "mission.hpp"

namespace {
using namespace wharf;
constexpr float foot=.3048f;
constexpr V homePlate{-141.f,-609.4f,quay};
const V field=bearing(80.65f*deg);
const V backstop=homePlate+field*154.8f;
const Mat brick=mat(0x95492e,Brick),coping=mat(0xb6aa90,Aggregate);
const Mat pier=mat(0xa85a3f,Brick),rim=mat(0xe3d4bc,Aggregate);
const Mat steel=mat(0x314641,Enamel),fence=mat(0x233431,Enamel);
const Mat pane=mat(0x2d3739,SashGlass),soffit=mat(0x6d7167,Panel);
const Mat orange=mat(0xe9651b,Enamel),cream=mat(0xeeebda,Letter);
const Mat red=mat(0xd93a22,Letter),bronze=mat(0x6c4e31,Brass);
const Mat glass=mat(0x18302f,VehicleGlass),dark=mat(0x181c1a,Rubber);
const Mat chrome=mat(0xa8a797,Galvanized),lamp=mat(0xfff3cd,Light);
const Mat orangeSilk=mat(0xee6322,Fabric),blackSilk=mat(0x141311,Fabric);
constexpr float mainHeight=122*foot,shortHeight=47*foot;

void clockFace(Mesh &m,float radius) {
    m.pipe({},-north*.28f,radius*1.27f,rim,32);
    m.pipe(-north*.27f,-north*.36f,radius*1.143f,fence,32);
    m.pipe(-north*.34f,-north*.38f,radius,cream,32);
    for(int n=0;n<12;++n) {
        V dir{sinf(n*pi/6),0,cosf(n*pi/6)};
        m.beam(dir*(radius*.77f)-north*.39f,dir*(radius*.95f)-north*.39f,.05f,.068f,dark,north);
    }
    for(auto [angle,r]:vector<pair<float,float>>{{253*deg,.56f},{156*deg,.803f}}) {
        V end{sinf(angle),0,cosf(angle)};
        m.beam(-north*.416f,-north*.416f+end*(r*radius),.074f,.057f,dark,north);
    }
}
void tower(Mesh &m,V p,bool tall) {
    auto local=m.place(Frame(p));
    float h=tall?mainHeight:shortHeight;
    float side=tall?9.216f:5.029f;
    float roof=h-side*.446f;
    m.block({0,0,roof*.5f},{side,side,roof},brick);
    for(int i=0;i<4;i++){
        auto f=m.place(spin({},i*pi*.5f));
        V a{-side*.554f,-side*.554f,roof},b{side*.554f,-side*.554f,roof};
        m.triangle(a,b,up*h,steel);
        for(int n=0;n<=9;n++)m.pipe(mix(a,b,n/9.f),up*h,.069f,fence,5);
        m.beam(a,b,.712f,.419f,steel);
        auto g=m.place(Frame({0,-side*.5f,0}));
        for(int d:{-1,1}) {
            float x=d*side*.414f;
            m.block({x,0,roof*.497f},{.161f*side,.571f,roof},pier);
            m.block({x,-.17f,1.122f},{.174f*side,.551f,2.244f},coping);
        }
        for(float z:{roof-.417f,roof-side*.627f,roof-side*.702f})
            m.block({0,0,z},{side+.88f,.851f,.239f},rim);
        for(float z=4.36f;z<roof-side*.89f;z+=4.372f) {
            for(int k=-1;k<=1;k++)
                m.block({k*.163f*side,-.071f,z},{.138f*side,.236f,2.909f},pane);
            m.block({0,-.144f,z-1.462f},{side*.573f,.483f,.194f},coping);
        }
        auto c=m.place(Frame({0,0,roof-side*.319f}));
        clockFace(m,(tall?4:1.5f)*foot);
    }
    m.cone(up*h,up*(h+(tall?45:23)*foot),.136f,.079f,chrome,8);
    m.ball(up*(h+(tall?45:23)*foot),.169f,bronze,8);
}
void truss(Mesh &m,V a,V b,V height,float thickness,int n){
    for(V offset:{zero,height})m.beam(a+offset,b+offset,.23f,thickness,steel);
    for(int i=0;i<n;i++){
        V p=mix(a,b,float(i)/n),q=mix(a,b,(i+1.f)/n);
        m.beam(p,p+height,.16f,thickness*.61f,steel);
        m.beam(i%2?p:p+height,i%2?q+height:q,.131f,thickness*.472f,steel);
    }
}
void bank(Mesh &m,V base,float top,float yaw,int columns,bool freestanding) {
    auto f=m.place(spin(base,yaw));
    float width=columns*.938f;
    float depth=freestanding?4.216f:2.783f;
    float spread=freestanding?3.819f:width*.321f;
    int courses=max(2,int(top/4.2f));
    for(int d:{-1,1}){
        for(int s:{-1,1}){
            V p{spread*d,s*depth*.5f,0};
            m.block(p+up*top*.5f,{.42f,.389f,top},steel);
            m.block(p+up*(top-.42f),{.678f,.612f,.156f},chrome);
        }
        for(int i=0;i<courses;i++) {
            float step=top/courses;
            V a{-spread,d*depth*.5f,step*i},b{spread,d*depth*.5f,step*i};
            V c{d*spread,-depth*.5f,step*i},e{d*spread,depth*.5f,step*i};
            m.beam(a,b,.27f,.247f,steel);
            m.beam(c,e,.23f,.192f,steel);
            m.beam(a,b+up*step,.177f,.175f,steel);
            m.beam(a+up*step,b,.177f,.175f,steel);
            m.beam(c,e+up*step,.147f,.147f,steel);
            m.beam(c+up*step,e,.147f,.147f,steel);
            if(i%3==2) m.block({0,0,i*step},{2*spread,depth,.134f},soffit);
        }
        m.pipe({spread+.17f,d*.31f,0},{spread+.17f,d*.31f,top+1.1f},.048f,chrome,5);
    }
    for(int i=1;i<top/.393f;i++)
        m.pipe({spread+.17f,-.31f,.393f*i},{spread+.17f,.31f,.393f*i},.037f,chrome,4);
    int rows=freestanding?6:4;
    for(float x:{-spread,spread}) {
        m.block({x,0,top-.11f},{.831f,depth+.6f,.596f},steel);
        m.block({x,0,top+.64f},{.427f,.623f,1.66f},steel);
    }
    truss(m,{-width*.5f,0,top-.13f},{width*.5f,0,top-.13f},up*1.649f,.38f,columns);
    for(int i=0;i<rows;i++) {
        V p{0,-1.36f,top+1.42f+i*1.114f};
        m.block(p,{width+.27f,1.553f,.161f},steel);
        m.block(p+north*.78f+up*.87f,{width+.19f,.091f,.074f},chrome);
        for(int j=0;j<columns;j++){
            V q=p+east*((j+.5f)*.938f-width*.5f)+up*.557f;
            if(!i) m.pipe(q-up*.609f,q+up*(rows*1.114f),.109f,steel,6);
            V dir=unit(-north-up*(.56f-.062f*i)+east*((j+.5f)/columns-.5f)*.44f);
            m.block(q,{.588f,.476f,.421f},soffit);
            m.cone(q,q+dir*.714f,.239f,.432f,chrome,10);
            m.pipe(q+dir*.711f,q+dir*.747f,.397f,lamp,10);
        }
    }
    for(int i=0;i<4;i++){
        float x=(i/3.f-.5f)*width;
        V p{x,-1.21f,top+1.09f};
        m.beam(p,p+up*(rows*1.114f+.489f),.184f,.267f,steel);
        m.beam(p+up*(rows*1.114f),{x*.792f,1.62f,top},.198f,.217f,steel);
    }
}
void arch(Mesh &m,V p,float w,float h,bool entrance=false) {
    float r=w*.5f;
    if(!entrance) m.block(p+up*h*.5f,{w,.23f,h},pane);
    for(int i=0;i<22;i++){
        auto edge=[](float t){return V(cosf(t),0,sinf(t));};
        V a=edge(pi*i/22),b=edge(pi*(i+1)/22);
        V center=p+up*h;
        m.triangle(center,center+r*a,center+r*b,pane);
        m.beam(center+r*a,center+r*b,.462f,.334f,(i==10||i==11)?rim:pier,north);
        m.beam(center+(r-.081f)*a-north*.176f,center+(r-.081f)*b-north*.176f,.096f,.135f,steel,north);
        m.beam(center+(r+.239f)*a-north*.227f,center+(r+.239f)*b-north*.227f,.129f,.133f,coping,north);
        if(i%3==2)m.pipe(center-north*.121f,center+r*a-north*.121f,.047f,fence,5);
    }
    m.block(p+up*h-north*.182f,{w+.3f,.248f,.16f},fence);
    if(!entrance)for(int i=0;i<9;i++){
        V x=p+east*((i-4)*w/9)-north*.14f;
        m.block(x+up*(h/2),{.077f,.116f,h},steel);
        for(float z:{1.06f,2.27f,3.57f})
            m.block(x+up*z,{w/9+.004f,.082f,.071f},steel);
    }
}
void kingStand(Mesh &m) {
    auto local=m.place(kingFront());
    constexpr int bays=22;
    constexpr float pitch=ballparkBay;
    constexpr float width=bays*pitch;
    float start=14*pitch;
    float span=width-start;
    m.block({start+span*.5f,14,8.84f},{span,24.1f,17.68f},dark);
    m.block({start+span*.5f,15.1f,1.08f},{span,27.7f,2.16f},brick);
    for(float z:{.641f,8.913f,13.92f,18.59f,22.847f,28.181f}){
        m.block({start+span*.5f,.918f,z},{span,3.167f,.525f},rim);
        m.block({start+span*.5f,.887f,z+.388f},{span,2.698f,.302f},pier);
        m.block({start+span*.5f,-.519f,z-.265f},{span,.216f,.087f},coping);
    }
    for(int i=14;i<bays;i++) {
        auto section=m.place(Frame({(i+.5f)*pitch,0,0}));
        m.block({0,.672f,9.17f},{pitch,1.231f,18.34f},brick);
        arch(m,{0,-.164f,.524f},6.34f,4.812f);
        for(int sign:{-1,1}){
            float x=sign*.5f*pitch;
            m.block({x,.32f,11.45f},{1.327f,2.1f,22.9f},pier);
            m.block({x,-.733f,.387f},{1.41f,.281f,.774f},coping);
            m.block({x,-.741f,5.211f},{1.511f,.437f,.361f},rim);
            m.block({x,-.741f,5.491f},{1.627f,.447f,.231f},coping);
            m.block({x,.587f,24.44f},{.641f,1.774f,8.647f},steel);
        }
        for(float z:{11.736f,16.338f,20.974f}){
            for(int j=-2;j<=2;j++){
                float x=j*1.247f;
                m.block({x,-.083f,z},{1.114f,.37f,2.843f},tint(pane,.73f+.066f*((i*13+j+2)%11)));
                for(float y:{-.477f,.551f})m.block({x,-.281f,z+y},{1.14f,.081f,.062f},steel);
                m.block({x,-.283f,z},{.059f,.092f,2.834f},steel);
            }
            m.block({0,-.26f,z-1.5f},{6.593f,.398f,.176f},coping);
            m.block({0,-.27f,z+1.493f},{6.533f,.36f,.153f},pier);
        }
        m.block({0,1.03f,25.79f},{pitch,1.1f,5.56f},fence);
        m.beam({-pitch*.5f,-.19f,23.17f},{pitch*.5f,-.19f,28.23f},.39f,.38f,steel);
        m.beam({pitch*.5f,-.19f,23.17f},{-pitch*.5f,-.19f,28.23f},.39f,.38f,steel);
        truss(m,{0,-1.047f,30.1f},{0,18.692f,32.73f},up*1.981f,.4f,7);
        m.block({0,2.46f,27.44f},{.742f,.715f,10.28f},steel);
        m.beam({0,2.78f,24.32f},{0,12.861f,32.02f},.422f,.421f,steel);
        m.beam({0,-1.42f,32.186f},{0,18.978f,34.821f},pitch+.018f,.231f,soffit);
        if(i%3==1) m.pipe({0,2.22f,31.4f},{0,2.22f,38.968f},.066f,chrome,8);
    }
    truss(m,{start,18.74f,32.61f},{width,18.74f,32.61f},up*2.24f,.486f,56);
    tower(m,{177.37f,1.56f,0},true);
    for(float x:{36.f,104.f,174.f})
        bank(m,{x,x<start?9.419f:7.21f,32.42f},9.55f,pi,19,false);
    for(float x:{147.f}){
        m.block({x,-1.117f,9.773f},{30.423f,.583f,3.38f},steel);
        for(int d:{-1,1})m.block({x,-1.428f,9.773f+d*1.56f},{30.26f,.12f,.101f},rim);
        lettering(m,{x,-1.594f,9.773f},east,up,"ORACLE PARK",1.948f,cream,1.471f,1.129f,3.1f,.198f);
    }
}
void seating(World &world,Frame pose,float width,int rows,float rise) {
    Seed s(23726+rows);
    Mesh &m=world.set();
    auto f=m.place(pose);
    int n=int(width/.535f);
    const U shades[]={0x1c2022,0x342f28,0xe67333,0x171c1d,0xf2e9d6,0x383b3a,
                      0x252a32,0x943e20,0xdf4e1b,0xceceba,0x825d49,0x2f4146};
    vector<U> fans;
    for(U shade:shades) {
        U id=world.create();
        auto &g=world.parts[id];
        g.cone(up*.039f,up*.531f,.151f,.221f,mat(shade,Fabric),6);
        g.oval(up*.676f,{.11f,.112f,.131f},mat(s.choose<U>({0x74422b,0xb37952,0xce9271,0x4a2b1c}),Skin),6,4);
        g.oval(up*.767f,{.122f,.132f,.067f},mat(s.chance(.81f)?0x221d19:0xe15b19,Fabric),6,3);
        fans.push_back(id);
    }
    for(int row=0;row<rows;row++) {
        V p{0,-.833f*row,rise*row};
        m.block(p,{width,.828f,rise},coping);
        m.block(p+up*.511f,{width,.461f,.29f},steel);
        for(int j=0;j<n;j++) {
            if(j%29<2 || s.chance(.068f))continue;
            V q=p+east*((j+.5f)*.535f-.5f*width)+up*s.range(.43f,.697f);
            world.use(fans[s.index(fans.size())],pose.local(Frame(q)));
        }
    }
}
void scoreboard(Mesh &m) {
    // The 70 x 153 ft video board sits between the two banks in center field.
    constexpr float width=153*foot,h=70*foot;
    auto f=m.place(facing(backstop,field));
    m.block({0,0,7.21f},{width+25.1f,15.68f,14.42f},brick);
    m.block({0,0,14.47f},{width+25.94f,16.51f,.72f},coping);
    for(int j=-6;j<=6;++j) {
        V p{j*5.08f,7.961f,1.34f};
        arch(m,p,4.1f,7.74f);
        m.block(p+up*10.92f,{4.079f,.811f,1.276f},glass);
    }
    for(int s:{-1,1}){
        auto wall=m.place(spin({s*(width+25.1f)*.5f,0,0},s*pi*.5f));
        for(int j=-1;j<=1;j++){
            arch(m,{j*4.76f,-.18f,1.47f},3.721f,7.6f);
            m.block({j*4.76f,-.21f,12.417f},{3.56f,.387f,1.18f},pane);
        }
        m.block({0,-.03f,11.364f},{16.18f,.724f,.317f},rim);
        m.block({0,-.03f,.774f},{16.18f,.724f,1.548f},coping);
    }
    m.block({0,0,16.94f+h/2},{width+1.041f,2.862f,h+1.14f},steel);
    m.block({0,-1.425f,16.94f+h/2},{width,.164f,h},dark);
    lettering(m,{0,-1.532f,31.517f},east,up,"GIANTS",5.64f,orange,1.79f,.94f,3.372f);
    lettering(m,{0,-1.532f,22.031f},east,up,"SF   3     7TH",2.756f,cream);
    for(int side:{-1,1}) {
        bank(m,{side*(width*.5f+4.474f),0,0},42.83f,0,17,true);
        m.block({side*(width*.5f+4.525f),1.997f,25.916f},{8.017f,.76f,16.244f},steel);
    }
    for(int i=-5;i<=5;i++) {
        float x=i*width/10;
        m.block({x,1.579f,27.6f},{.461f,.468f,h+1.542f},fence);
        m.beam({x,6.48f,14.75f},{x,1.557f,35.68f},.328f,.451f,steel);
    }
    for(float z:{16.82f,22.18f,27.51f,32.916f,38.34f}){
        m.block({0,2.49f,z},{width,2.144f,.262f},fence);
        truss(m,{-width*.5f,3.5f,z},{width*.5f,3.5f,z},up*1.139f,.141f,20);
    }
    m.block({0,0,40.632f},{width-.72f,.703f,4.722f},steel);
    lettering(m,{0,-.58f,40.591f},east,up,"ORACLE PARK",3.298f,cream,1.476f,1.102f,2.87f,.459f);
    lettering(m,{0,.58f,40.591f},-east,up,"ORACLE PARK",3.298f,cream,1.476f,1.102f,2.87f,.459f);
    for(int i=-4;i<=4;i++){
        V p{i*5.091f,0,41.64f};
        m.pipe(p,p+up*(9.78f-.316f*i*i),.083f,chrome,7);
    }
}
void bottle(Mesh &m) {
    V base=survey(37.779041,-122.388503,quay+16.42f);
    V platform=base+V(.28f,-8.47f,-.971f);
    m.block(platform-up*7.92f,{52.24f,29.42f,15.66f},brick);
    m.block(platform,{53.42f,31.16f,.86f},coping);
    m.block(platform+up*.69f,{52.34f,30.6f,.87f},steel);
    for(int i=-4;i<=4;i++) {
        m.block(platform+V(6.022f*i,14.59f,-5.23f),{5.42f,1.22f,6.84f},glass);
        m.block(platform+V(6.022f*i,14.619f,-1.42f),{5.912f,1.317f,.43f},rim);
    }
    truss(m,base+V(-13.61f,0,.83f),base+V(10.922f,0,.83f),up*2.89f,.21f,9);
    for(float x:{-1.f,3.f,7.47f}) {
        float z=(x+10.52f)*.4476f;
        for(int j:{-1,1})
            m.beam(base+V(x,2.1f*j,0),base+V(x,2.48f,z),.31f,.289f,steel);
    }
    auto f=m.place(stand(base+V(-10.52f,0,0),unit(V(21.74f,3.672f,9.73f))));
    const vector<pair<float,float>> profile={{2.789f,0},{3.34f,.696f},{3.407f,1.894f},{3.121f,3.59f},
        {2.803f,6.24f},{3.242f,9.01f},{3.308f,12.17f},{3.135f,14.211f},{2.599f,15.799f},
        {1.438f,18.271f},{1.107f,19.758f},{.923f,22.352f},{1.023f,23.683f},{1.271f,24.032f}};
    const Mat green=mat(0x417456,Enamel);
    for(int j=0;j<26;j++) {
        V dir=bearing(tau*j/26);
        for(size_t i=1;i<profile.size();i++) {
            auto [r,z]=profile[i-1];
            auto [s,k]=profile[i];
            m.beam(dir*r+up*z,dir*s+up*k,.157f,.198f,green,dir);
        }
    }
    for(auto [r,z]:profile)m.ring(up*z,up,r,.139f,steel,26,5);
    m.pipe({},up*19,.82f,green,11);
    m.pipe(up*9,up*12.17f,3.322f,red,26);
    m.pipe(up*23.864f,up*24.326f,1.322f,red,16);
    for(int d:{-1,1})m.sweep(51,7,rim,[&](float t){
        return pair{bearing(t*17+d*pi*.5f)*1.641f+up*(t*17),.394f};
    });
}
void mitt(Mesh &m){
    // The sculpture sits on the left-field terrace beside the bottle.
    auto f=m.place(spin(survey(37.77882,-122.388128,quay+15.91f),2.261f));
    Mat hide=mat(0x724632,Leather),line=mat(0xac754b,Leather);
    m.oval({0,0,2.44f},{3.494f,1.697f,2.907f},hide,17,8);
    m.oval({-.306f,.023f,.208f},{2.724f,1.373f,.827f},hide,15,7);
    for(int i=0;i<4;i++) {
        V root{1.59f*(i-1.5f),.101f,2.916f};
        V tip{(i-1.5f)*2.423f,1.008f,7.246f-.539f*sqr(i-1.7f)};
        if(!i)tip+=V(-.42f,.981f,-.821f);
        V middle=mix(root,tip,.723f)-north*.847f;
        m.bend(root,middle,tip,1.19f,hide,8,9);
        m.ball(tip,1.19f,hide,9);
        m.bend(root-north*1.19f,middle-north*1.19f,tip-north*1.19f,.071f,line,8,5);
        for(int j=0;j<3;j++)m.ring(tip-up*(.198f+j*.33f),unit(tip-root),1.189f,.073f,line,9,4);
    }
}
void portwalkArch(Mesh &m,float step,int index){
    constexpr float spring=3.808f,crown=5.173f,parapet=6.633f;
    Mat castStone=mat(0xe4d5bf,Aggregate);
    Mat gate=mat(0x213433,Enamel);
    float half=.5f*(step-.882f);
    float radius=(half*half+(crown-spring)*(crown-spring))/(2*(crown-spring));
    auto height=[&](float x){
        return crown-radius+sqrtf(max(.01f,radius*radius-x*x));
    };
    m.block({-.5f*step,1.06f,parapet*.5f},{.896f,2.12f,parapet},castStone);
    m.block({-.5f*step,.021f,spring},{1.011f,.256f,.389f},rim);
    m.block({-.5f*step,.033f,.518f},{1.062f,.281f,1.067f},coping);
    bool viewing=index>=9&&index<=12;
    m.block({0,3.41f,2.838f},{step,1.31f,5.99f},viewing?soffit:dark);
    if(viewing){
        m.block({0,2.723f,1.49f},{step,.127f,1.041f},mat(0x618437,MownGrass));
        m.block({0,2.613f,2.14f},{step,.078f,.541f},steel);
        for(int j=0;j<4;j++)
            m.block({0,1.124f+j*.371f,.082f+j*.152f},{step,.397f,.186f},rim);
    }
    for(int j=0;j<4;j++){
        m.block({-.5f*step,-.004f,1.24f+.593f*j},{.904f,.023f,.013f},coping);
    }
    for(int k=0;k<18;k++){
        float u=mix(-half,half,k/18.f),v=mix(-half,half,(k+1)/18.f);
        V a{u,0,height(u)},b{v,0,height(v)};
        m.face(a,b,{v,0,parapet},{u,0,parapet},castStone);
        m.face(a,b,b+north*2.11f,a+north*2.11f,coping);
        m.beam(a,b,.238f,.18f,rim,north);
    }
    for(int d:{-1,1}){
        m.block({half*d,.061f,1.885f},{.211f,.216f,3.81f},rim);
        if(!viewing) {
            for(int j=0;j<18;j++){
                float x=d*(j+.5f)*half/18;
                m.block({x,.469f,.741f},{half/18-.006f,.086f,1.38f},gate);
                m.beam({x,.46f,1.362f},{x+d*.056f,.483f,2.52f},.119f,.051f,steel,north);
            }
        }
        m.block({d*.037f,.334f,1.352f},{.072f,.147f,2.65f},gate);
        m.beam({.031f*d,.301f,.09f},{d*half,.301f,1.148f},.061f,.095f,gate,north);
        m.block({.5f*half*d,.292f,.159f},{half,.132f,.151f},steel);
        m.block({d*.186f,.267f,.876f},{.331f,.083f,.324f},steel);
        m.ring({d*.155f,.181f,.876f},north,.076f,.013f,bronze);
        m.block({d*half*.5f,.359f,1.137f},{half,.082f,.144f},steel);
    }
    for(int i=-16;i<=16;i++)
        m.block({half*i/16,.354f,1.49f},{.043f,.063f,2.98f},steel);
    m.block({0,.272f,2.61f},{2*half,.114f,.161f},steel);
    m.block({0,.42f,5.98f},{step,1.128f,.376f},castStone);
    for(float z:{5.61f,6.581f})
        m.block({0,-.037f,z},{step,.354f,.242f},rim);
    V pier{-step*.5f,0,0};
    if(index%4==2 || index==9){
        V panel=pier+V(0,-.06f,1.734f);
        m.bevel(panel,{.503f,.067f,.687f},.029f,steel,2);
        lettering(m,panel-north*.038f+up*.216f,east,up,"GIANTS",.074f,cream);
        lettering(m,panel-north*.038f+up*.031f,east,up,index==9?"VIEWING":"ENTRY",.059f,cream);
        lettering(m,panel-north*.038f-up*.124f,east,up,index==9?"3 INNINGS":"GATE",.043f,cream);
        m.block(panel+V(0,-.038f,-.217f),{.367f,.007f,.011f},orange);
    }
    if(index%2==0){
        V anchor{-.5f*step,-.036f,3.93f};
        m.pipe(anchor,anchor-north*.61f+up*.231f,.052f,steel,7);
        m.cone(anchor-north*.61f,anchor-north*.61f+up*.21f,.326f,.119f,steel,11);
        m.oval(anchor-north*.61f-up*.052f,{.156f,.156f,.13f},cream,8,5);
        m.block(anchor,{.196f,.097f,.439f},steel);
        m.pipe(anchor+up*.172f,anchor+up*.221f-north*.465f,.027f,chrome,7);
        for(float h:{-.411f,.416f})
            m.pipe(anchor+east*h-up*.487f,anchor+east*h+up*.441f,.012f,chrome,7);
        Mat navy=mat(0x213451,Fabric);
        for(int band=0;band<5;band++){
            Mat cloth=band==2?navy:band%2==1?mat(0xeee6d6,Fabric):mat(0xb92720,Fabric);
            m.patch(42,3,cloth,[&](float u,float v){
                float theta=pi*u,r=.177f+.117f*(band+v);
                float fold=sinf(33*theta+.32f*v);
                return anchor+V(cosf(theta)*r,-.135f-r*.248f+.071f*fold*r,
                                .056f-sinf(theta)*r*(1+.062f*fold));
            });
        }
    }
    m.block({0,5.37f,6.34f},{step,11.08f,.611f},coping);
    for(float z:{6.918f,7.323f,7.714f})
        m.pipe({-.5f*step,-.081f,z},{.5f*step,-.081f,z},.054f,steel,6);
    for(int k=-3;k<3;k++){
        V p{step*k/6,-.081f,6.64f};
        m.pipe(p,p+up*1.108f,.042f,steel,6);
    }
}

void portwalkFurniture(Mesh &m){
    // Bronze roundels set into large cast bays commemorate home runs
    // and the franchise's record holders along the Portwalk.
    Mat joint=mat(0x878376,ConcreteCap);
    Mat pale=mat(0xe4dfce,Enamel);
    for(int i=0;i<63;i++){
        float x=12.83f+i*3.968f;
        m.plane({x,5.269f,.0109f},east*.018f,north*10.057f,joint);
        if(i%3==1){
            V p{x-1.68f,3.889f,.016f};
            m.pipe(p,p+up*.009f,.357f,bronze,28);
            m.ring(p+up*.013f,up,.36f,.02f,chrome,26);
            m.ring(p+up*.012f,up,.304f,.008f,fence,26);
            auto pose=m.place(spin(p+up*.017f,pi*.5f));
            lettering(m,{0,.074f,0},east,north,"GIANTS",.056f,steel);
            lettering(m,{0,-.052f,0},east,north,std::to_string(1958+i),.061f,steel);
        }
    }
    for(float y:{1.98f,4.44f,7.677f}){
        m.plane({134.5f,y,.011f},east*244.13f,north*.019f,joint);
    }
    for(float y:{8.197f,8.596f})
        m.plane({134.5f,y,.013f},east*244.13f,north*.247f,mat(0x9f5040,Brick));
    for(int i=0;i<16;i++){
        if(i==12)continue;
        V p{14.85f+16.057f*i,1.213f,.013f};
        m.bevel(p+up*.217f,{.414f,.429f,.434f},.065f,joint,2);
        m.cone(p+up*.426f,p+up*5.65f,.11f,.064f,chrome,10);
        for(float z:{.429f,.62f,.826f,4.719f,5.43f,5.56f})
            m.pipe(p+up*z,p+up*(z+.063f),.139f,steel,9);
        V tip=p+up*5.62f;
        m.cone(tip,tip+up*.27f,.107f,.026f,chrome,10);
        for(int side:{-1,1}){
            V dir=north*side;
            V prev=tip-up*.23f;
            for(int j=1;j<=9;j++){
                float a=j*pi/9.5f;
                V v=tip+dir*(.41f-.41f*cosf(a))+up*(.416f*sinf(a)-.23f);
                m.pipe(prev,v,.042f,chrome,7);
                prev=v;
            }
            m.pipe(prev,prev-up*.324f,.067f,steel,8);
            m.cone(prev-up*.431f,prev-up*.257f,.326f,.114f,chrome,13);
            m.ring(prev-up*.433f,up,.326f,.018f,steel,14);
            m.oval(prev-up*.424f,{.187f,.187f,.145f},pale,10,6);
        }
        if(i==1||i==5||i==9||i==13){
            trashCan(m,p+east*.737f,false);
            trashCan(m,p+east*1.489f,true);
        }
    }
    for(int i=0;i<4;i++){
        V p{22.8f,11.54f+i*2.666f,.01f};
        m.block(p+up*2.638f,{.696f,.826f,5.29f},rim);
        m.block(p+up*.436f,{.864f,.951f,.886f},coping);
        m.block(p+up*5.341f,{.858f,1.025f,.355f},rim);
        if(i<3){
            m.block(p+V(0,1.333f,1.44f),{.151f,2.615f,2.906f},steel);
            for(int j=1;j<=13;j++)
                m.block(p+V(-.074f,.193f*j,1.687f),{.046f,.042f,3.383f},fence);
        }
    }
    m.block({23.892f,15.531f,5.619f},{3.168f,8.956f,.927f},rim);
    m.block({22.165f,15.531f,5.674f},{.473f,8.998f,1.519f},steel);
    {
        auto plaque=m.place(Frame({21.815f,15.531f,5.674f},-north,east,up));
        for(int side:{-1,1}){
            m.block({0,.096f,side*.657f},{8.796f,.047f,.033f},bronze);
            m.block({side*4.376f,.096f,0},{.034f,.047f,1.31f},bronze);
        }
        oracleLetters(m,.909f,7.232f,0,false,cream);
    }
    // Wrap the upper glazing around the end of the right field arcade.
    for(int i=0;i<3;i++){
        float y=12.693f+i*2.838f;
        m.block({24.933f,y,9.119f},{.318f,2.642f,3.862f},pane);
        for(int j=-2;j<=2;j++){
            m.block({24.712f,y+j*.633f,9.119f},{.161f,.083f,3.851f},steel);
            m.block({24.711f,y,9.119f+j*.938f},{.137f,2.609f,.061f},steel);
        }
        m.block({24.572f,y-1.384f,9.349f},{.49f,.356f,5.912f},pier);
        V foot{22.009f,y,6.435f};
        m.beam(foot,foot+V(-.912f,0,.731f),.059f,.084f,steel);
        m.bevel(foot+V(-.914f,0,.73f),{.35f,.691f,.179f},.031f,steel);
        m.block(foot+V(-.914f,0,.638f),{.273f,.598f,.018f},lamp);
    }
    for(float z:{6.933f,11.301f,12.193f})
        m.block({24.455f,15.626f,z},{1.118f,9.547f,.334f},rim);
    for(float z:{11.686f,12.939f})
        m.block({24.081f,15.626f,z},{.156f,9.547f,.113f},steel);
    for(int i=0;i<=38;i++){
        V p{24.078f,10.931f+i*.247f,12.292f};
        m.block(p,{.052f,.045f,1.373f},steel);
    }
}
void centerFieldGate(Mesh &m) {
    // The angular gate sits between the back of the board and the pier.
    auto site=m.place(spin({22.137f,-561.821f,quay},1.109f));
    m.block({0,2.009f,6.587f},{25.14f,4.31f,2.626f},rim);
    m.block({0,1.969f,8.094f},{25.61f,4.821f,.372f},coping);
    m.block({0,0,3.284f},{23.86f,.427f,6.618f},dark);
    for(int i=-2;i<=2;i++){
        float x=i*5.37f;
        m.block({x,.492f,3.19f},{1.068f,2.981f,6.43f},rim);
        m.block({x,-.361f,.523f},{1.127f,1.478f,1.05f},coping);
        if(i==2)continue;
        V base{x+2.685f,-.366f,.078f};
        m.block(base+up*2.526f,{4.385f,.116f,5.126f},fence);
        for(int j=-12;j<=12;j++)m.block(base+V(.167f*j,-.082f,2.624f),{.051f,.046f,5.26f},steel);
        for(float z:{.28f,2.609f,4.923f})m.block(base+V(0,-.119f,z),{4.302f,.062f,.201f},steel);
        m.pipe(base+V(0,-.268f,1.12f),base+V(0,-.268f,1.21f),.294f,orange,18);
    }
    m.block({0,-.429f,6.117f},{9.112f,.986f,3.064f},steel);
    m.block({0,-.974f,6.117f},{8.816f,.129f,2.767f},dark);
    {
        auto sign=m.place(Frame({0,-1.113f,6.677f}));
        oracleLetters(m,1.089f,7.842f,0,true);
    }
    lettering(m,{0,-1.073f,5.491f},east,up,"CENTER FIELD GATE",.351f,cream);
    for(int i=-2;i<=2;i++){
        V p{4.691f*i,1.42f,8.117f};
        m.pipe(p,p+up*2.014f,.069f,steel,9);
        m.beam(p+up*1.986f,p+up*2.391f-north*3.346f,.107f,.13f,steel);
        m.bevel(p+V(0,-1.99f,2.269f),{.481f,.471f,.264f},.074f,steel);
    }
    auto corner=m.place(Frame({12.884f,1.931f,0}));
    m.block({0,0,6.287f},{4.627f,4.672f,12.574f},rim);
    for(int i=0;i<4;i++){
        auto face=m.place(spin({},i*pi/2));
        for(int side:{-1,1})m.block({side*2.05f,-2.358f,6.281f},{.439f,.312f,12.577f},coping);
        m.block({0,-2.297f,1.403f},{1.647f,.273f,2.818f},steel);
        m.block({0,-2.312f,12.376f},{5.163f,.743f,.481f},coping);
        m.block({0,-2.261f,8.886f},{5.113f,.571f,.286f},coping);
        auto time=m.place(Frame({0,-2.334f,10.83f}));
        clockFace(m,.799f);
    }
    for(int i=0;i<6;i++)
        m.block({0,0,12.59f+.22f*i},{4.94f-.493f*i,4.94f-.493f*i,.252f},steel);
    m.pipe(up*13.74f,up*22.63f,.069f,chrome,9);
}

// The elevated light rack is carried by three open steel bents on the
// cove elevation. The lower levels are behind the brick Portwalk arches.
void coveGrandstand(Mesh &m){
    constexpr float pitch=8.42f,first=30.99f;
    const Mat verdigris=mat(0x496762,Panel),iron=mat(0x263c38,Enamel);
    const Mat lining=mat(0xb4b4a7,Panel),window=mat(0x40535f,CurtainWall);
    Seed finish(83725);
    for(int bay=0;bay<9;bay++){
        float x=first+(bay+.5f)*pitch;
        m.block({x,21.18f,7.43f},{pitch+.002f,15.17f,14.88f},brick);
        m.block({x,12.79f,11.32f},{pitch,.79f,7.11f},verdigris);
        for(int level=0;level<2;level++){
            float z=9.74f+level*3.24f;
            m.block({x,12.34f,z},{7.42f,.154f,2.41f},tint(window,finish.range(.79f,1.26f)));
            for(int k=-4;k<=4;k++)
                m.block({x+k*.921f,12.19f,z},{.081f,.191f,2.47f},iron);
            for(float h:{-1.2f,.47f,1.2f})
                m.block({x,12.18f,z+h},{7.51f,.163f,.093f},iron);
            m.block({x,12.19f,z-1.27f},{7.67f,.41f,.128f},verdigris);
        }
        m.block({x,12.66f,14.98f},{pitch,3.04f,.365f},steel);
        for(int k=0;k<7;k++){
            V p{x+(k-3.5f)*pitch/7,11.24f,15.13f};
            m.pipe(p,p+up*1.18f,.035f,iron,6);
            for(float h:{.39f,.78f,1.16f})
                m.pipe(p+up*h,p+up*h+east*(pitch/7),.026f,iron,6);
        }
        // Sky is visible between the back of the deck and the suites.
        V a{x,11.83f,25.31f},b{x,36.91f,20.17f};
        m.beam(a,b,pitch+.021f,.422f,lining);
        m.block(a+up*.788f,{pitch,.271f,1.91f},verdigris);
        for(int k=0;k<6;k++){
            float offset=(k-2.5f)*pitch/6;
            m.beam(a+V(offset,0,-.286f),b+V(offset,0,-.286f),.113f,.184f,iron);
            m.block(a+V(offset,-.202f,.741f),{.068f,.142f,1.87f},iron);
        }
        for(int j=0;j<12;j++)
            m.block(mix(a,b,j/12.f)-up*.446f,{pitch,.163f,.141f},soffit);
    }
    for(int i=0;i<=9;i++){
        float x=first+i*pitch;
        bool mast=i==3||i==5||i==7;
        int courses=mast?10:5;
        V a{x,11.26f,15.1f};
        for(int d:{-1,1}){
            V p=a+east*(d*1.086f);
            m.block(p+up*(1.131f*courses),{.261f,.395f,2.262f*courses},iron);
            m.block(p-north*.218f+up*(1.131f*courses),{.359f,.071f,2.262f*courses},steel);
            m.block(p+up*.194f,{.512f,.61f,.38f},chrome);
        }
        for(int k=0;k<courses;k++){
            V p=a+up*(k*2.262f);
            m.block(p,{2.212f,.237f,.132f},steel);
            for(int d:{-1,1})
                m.beam(p+east*(1.066f*d),p+up*2.262f,.119f,.143f,steel);
        }
        m.beam(a+up*9.57f,{x,36.76f,19.33f},.357f,.571f,iron);
        m.beam(a+up*2.57f,{x,24.37f,21.51f},.263f,.318f,steel);
    }
    V left{first+1.91f*pitch,11.24f,37.21f},right=left+east*(6.17f*pitch);
    for(float y:{0.f,1.622f})
        truss(m,left+north*y,right+north*y,up*2.47f,.266f,22);
    m.block(mix(left,right,.5f)+north*.811f,{right.x-left.x,1.87f,.137f},iron);
    for(int i=0;i<40;i++){
        V p=mix(left,right,(i+.5f)/40)+north*.821f;
        m.beam(p-north*.84f,p+north*.84f,.104f,.141f,steel);
        for(int k=0;k<2;k++){
            V q=p+up*(.69f+1.089f*k);
            m.block(q,{.734f,.702f,.524f},soffit);
            m.cone(q,q+V(0,.69f,-.23f),.247f,.436f,chrome,8);
        }
    }
    // Cantilevered terraces and the player banner at the end of the suites.
    for(int j=0;j<3;j++){
        V p{92.24f,10.16f,8.38f+j*3.22f};
        m.block(p,{9.58f,4.55f,.292f},steel);
        for(int k=-6;k<=6;k++){
            V a=p+V(k*.769f,-2.19f,.12f);
            m.pipe(a,a+up*1.187f,.041f,iron,6);
        }
        for(int k=1;k<6;k++)
            m.block(p+V(0,-2.19f,k*.249f),{9.47f,.076f,.047f},iron);
        for(int d:{-1,1})m.beam(p+V(d*3.74f,-2.04f,0),p+V(d*3.74f,2.05f,-1.74f),.19f,.194f,steel);
    }
    V banner{102.6f,11.06f,12.59f};
    m.block(banner,{7.69f,.134f,9.61f},dark);
    for(int d:{-1,1}){
        m.block(banner+east*(d*3.68f)-north*.087f,{.223f,.073f,9.55f},orange);
        m.block(banner+up*(d*4.63f)-north*.088f,{7.43f,.071f,.152f},orange);
    }
    lettering(m,banner+V(0,-.126f,3.17f),east,up,"SAN FRANCISCO",.576f,cream,1.4f,.85f);
    lettering(m,banner+V(-.34f,-.154f,.58f),east,up,"S",3.97f,orange);
    lettering(m,banner+V(.4f,-.189f,-.64f),east,up,"F",3.67f,orange);
    lettering(m,banner+V(0,-.126f,-3.47f),east,up,"GIANTS",1.017f,cream);
}

void rightField(World &world) {
    Mesh &m=world.set();
    Frame right=creek::portwalk();
    constexpr float start=25.27f,pitch=6.589f;
    constexpr int count=30;
    constexpr float length=count*pitch;
    {
        auto f=m.place(right);
        portwalkFurniture(m);
        for(int i=0;i<count;i++){
            auto bay=m.place(Frame({start+(i+.5f)*pitch,10.64f,0}));
            portwalkArch(m,pitch,i);
        }
        m.block({start+length,11.7f,3.3f},{1.087f,2.121f,6.611f},rim);
        // Tall yellow right-field line, live screens and steel light tower.
        V foul{119.92f,21.326f,6.61f};
        Mat yellow=mat(0xf0ac12,Enamel);
        m.pipe(foul,foul+up*26.1f,.172f,yellow,12);
        for(float x:{0.f,.987f})
            m.pipe(foul+east*x+up*1.671f,foul+east*x+up*26.058f,.055f,yellow,6);
        for(int i=0;i<72;i++){
            V p=foul+up*(1.73f+i*.34f);
            m.pipe(p,p+east*.987f,.027f,yellow,5);
        }
        m.block({137.3f,17.7f,5.842f},{153.61f,12.2f,8.81f},brick);
        m.block({161.31f,17.22f,10.19f},{113.571f,13.28f,.39f},coping);
        for(int i=0;i<16;i++){
            float x=120.47f+6.365f*i;
            m.block({x,11.96f,9.717f},{.23f,.184f,6.136f},steel);
            m.beam({x-6.365f,11.96f,12.796f},{x,11.96f,12.796f},.223f,.231f,steel);
            if(i%2==1)m.pipe({x,12,12.68f},{x,12,18.81f},.049f,chrome,7);
            m.block({x-3.16f,11.731f,8.688f},{6.08f,.389f,2.31f},i%4==0?steel:brick);
        }
        m.block({175.457f,22,10.34f},{111.f,1.129f,1.831f},steel);
        bank(m,{193.41f,13.88f,10.431f},32.29f,2.791f,16,true);
        coveGrandstand(m);
        // The ferry landing projects into McCovey Cove beside the marina.
        for(int i=0;i<6;i++){
            V p{219.51f+12.036f*i,-12.871f,-2.022f};
            m.block(p-up*.32f,{12.08f,4.329f,.658f},mat(0x665242,Timber));
            for(int d:{-1,1}){
                V q=p+V(-5.61f,2.076f*d,0);
                m.pipe(q-up*2.593f,q+up*1.167f,.253f,fence,9);
                m.pipe(q+up*1.158f,q+up*1.276f,.246f,rim,8);
            }
        }
        for(int i:{0,1}){
            V a{221.72f+37.07f*i,.248f,.18f};
            V b=a+V(8.2f,-11.81f,-2.131f);
            m.beam(a,b,3.113f,.281f,chrome);
            V side=unit(cross(b-a,up))*1.442f;
            for(int d:{-1,1}){
                m.pipe(a+up+side*d,b+up+side*d,.061f,steel,6);
                for(int j=0;j<=9;j++){
                    V pt=mix(a,b,j/9.f)+side*d;
                    m.pipe(pt,pt+up,.051f,steel,5);
                }
            }
        }
    }
    centerFieldGate(m);
    seating(world,right.local(Frame({162.891f,23.29f,10.533f})),97.f,11,.284f);
    seating(world,right.local(Frame({80.47f,50.13f,1.78f})),63.f,38,.349f);
}
void outerWall(Mesh &m) {
    V start=kingFront().point({.8f,secondDepth,0}),e=leftFieldCorner;
    V end=backstop-facing({},field).x*32.f;
    for(auto [a,b]:vector<pair<V,V>>{{start,e},{e,end}}) {
        float len=length(b-a);
        auto f=m.place(Frame(a,unit(b-a),unit(cross(up,b-a)),up));
        m.block({len*.5f,0,5.334f},{len,2.372f,10.668f},brick);
        m.block({len*.5f,0,10.676f},{len+1.11f,3.314f,.416f},rim);
        m.block({len*.5f,-5.6f,10.74f},{len,11.03f,.61f},coping);
        m.block({len*.5f,-5.6f,14.47f},{len,11.831f,.36f},steel);
        int count=roundf(len/6.45f);
        float step=len/count;
        for(int j=0;j<count;j++){
            V p{(j+.5f)*step,1.31f,0};
            m.block(p+V(-step*.5f,0,5.44f),{.92f,1.1f,10.88f},pier);
            m.block(p+up*5.77f,{step-1.39f,.371f,3.946f},glass);
            m.block(p+up*7.87f,{step-1.09f,.68f,.27f},rim);
            for(int k=-2;k<=2;k++)
                m.block(p+V(.83f*k,.21f,5.71f),{.137f,.231f,4.123f},steel);
            m.block(p+V(-step*.5f,-1.38f,12.671f),{.379f,.43f,3.872f},steel);
            m.beam(p+V(-step*.5f,-1.38f,14.34f),p+V(step*.5f,-1.38f,10.82f),.162f,.16f,fence);
            m.beam(p+V(-step*.5f,-1.38f,10.82f),p+V(step*.5f,-1.38f,14.34f),.162f,.16f,fence);
        }
    }
    tower(m,e,false);
}
void flag(Mesh &m,V top,float t,float length,int i) {
    float phase=i*2.417f;
    float wind=1.071f+.121f*sinf(t*1.3f+.07f*top.x);
    V drift=unit(east+north*.193f);
    V across=unit(cross(up,drift));
    m.patch(18,4,i%2?blackSilk:orangeSilk,[&](float u,float v){
        float wave=.078f*sinf(9.43f*u-7*t+phase+v*.61f)+.037f*sinf(13*u-10.21f*t+phase);
        float height=v*.551f*(1-.776f*u)+.211f*u+.06f*u*u*sinf(9*t-8*u+phase);
        return top+length*(drift*(u*wind*.893f)+across*wave*sqrtf(u)-up*height);
    });
}
}
void ballpark(World &world){
    Mesh &m=world.set();
    kingStand(m);
    secondStreetGate(m);
    outerWall(m);
    rightField(world);
    scoreboard(m);
    bottle(m);
    mitt(m);
    // The straight rows turn in behind the chamfer of Willie Mays Gate.
    seating(world,kingFront().local(Frame({104.68f,29.36f,21.3f})),150.84f,23,.431f);
    seating(world,kingFront().local(Frame({104.43f,47.22f,2.01f})),155.19f,41,.386f);
    seating(world,spin({-52.71f,-546.61f,quay+1.47f},3.06f),53.f,30,.391f);
    kingPlaza(world);
}
void pennants(Mesh &m,float t){
    Frame front=kingFront();
    for(int i=16;i<22;i+=3) {
        V p=front.point({(i+.5f)*8.323f,2.22f,38.97f});
        flag(m,p,t,3.48f,i);
    }
    flag(m,front.point({177.37f,1.56f,mainHeight+45*foot}),t,4.51f,177);
    flag(m,front.point({cornerAxis,cornerDepth,mainHeight+45*foot}),t,4.51f,21);
    for(int i=1;i<=15;i+=2){
        V p=creek::portwalk().point({120.47f+6.365f*i,12,18.81f});
        flag(m,p,t,3.23f,i);
    }
    for(int i=-4;i<=4;i++){
        V p=facing(backstop,field).point({i*5.091f,0,51.42f-.316f*i*i});
        flag(m,p,t,4.373f,i+4);
    }
}
