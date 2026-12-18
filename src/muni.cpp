#include "pedestrian.hpp"
#include <tuple>

namespace {
using namespace wharf;
constexpr float carLength=22.86f;
constexpr float halfWidth=1.325f;
// Distances from the articulation of a 75 ft S200, measured to the door
// centerlines. Use the same positions for the sill and the passenger path.
constexpr float endEntry=9.065f, endWidth=1.09f;
constexpr float centerEntry=3.18f, centerWidth=1.51f;
constexpr float cabStart=endEntry+.5f*endWidth;
constexpr float bogieStation=7.196f;
constexpr float beltBottom=.793f, beltTop=1.043f;
constexpr float sill=1.524f, header=2.785f;
const Mat shell=mat(0xd9dadd,TransitPanel);
const Mat skirt=mat(0x949da3,TransitPanel);
const Mat body=mat(0xb6bec0,TransitPanel),red=mat(0xcf1e19,CarPaint),bead=mat(0xe5e3da,Enamel);
const Mat paint=mat(0x20252a,CarPaint),black=mat(0x191c1d,CarTrim),rubber=mat(0x252627,Rubber);
const Mat boot=mat(0x383839,Rubber),steel=mat(0x73746e,Metal),alloy=mat(0xb8b6ae,Galvanized);
const Mat window=mat(0x2b3435,SafetyGlass),lens=mat(0x2e3131,VehicleGlass);
const Mat amber=mat(0xffb136,Neon),white=mat(0xf6faf4,Headlamp),rear=mat(0xed2520,TailLamp);
const Mat inside=mat(0xbcb6a8,Panel),flooring=mat(0x635d52,Rubber),seat=mat(0x9b3424,Fabric);
const Mat handhold=mat(0xe3ab2e,Enamel),blue=mat(0x16538f,Enamel),green=mat(0x26774d,Enamel);
const Mat silver=mat(0xadb2b1,Metal),gasket=mat(0x0e1111,Rubber);
const Mat transit=mat(0x588cba,Neon),led=mat(0xffa017,Neon),paper=mat(0xe8e7de,Letter);

// Individual emitters behind the dot-matrix destination glass.
array<int,7> routeLetter(char c) {
    switch(c){
        case 'A':return {14,17,17,31,17,17,17};
        case 'B':return {30,17,17,30,17,17,30};
        case 'C':return {14,17,16,16,16,17,14};
        case 'E':return {31,16,16,30,16,16,31};
        case 'H':return {17,17,17,31,17,17,17};
        case 'I':return {14,4,4,4,4,4,14};
        case 'L':return {16,16,16,16,16,16,31};
        case 'N':return {17,25,25,21,19,19,17};
        case 'O':return {14,17,17,17,17,17,14};
        case 'R':return {30,17,17,30,20,18,17};
        case 'T':return {31,4,4,4,4,4,4};
        default:return {};
    }
}
void destination(Mesh &m,bool south,float scale){
    auto local=m.place(scaled({},V(scale)));
    string name=south?"CALTRAIN":"OCEAN BEACH";
    m.pipe({-.668f,0,0},{-.668f,-.007f,0},.104f,transit,24);
    lettering(m,{-.668f,-.01f,0},east,up,"N",.123f,mat(0xf8fcfb,Neon),1.842f);
    float spacing=south?.0227f:.0185f;
    Seed brightness(6341);
    for(int k=0;k<int(name.size());k++) {
        auto rows=routeLetter(name[k]);
        float x=.153f+(k-.5f*(int(name.size())-1))*6*spacing;
        for(int row=0;row<7;row++)for(int col=0;col<5;col++){
            if(!(rows[row]&(16>>col)))continue;
            V p{x+spacing*(col-2),0,spacing*(3-row)};
            for(int a:{-1,1})for(int b:{-1,1}){
                V diode=p+V(a*.00584f,0,b*.00584f);
                m.plane(diode,east*.0097f,up*.0097f,tint(led,brightness.range(.846f,1.13f)));
            }
        }
    }
}

void wheelchair(Mesh &m,V center,int d,float width) {
    auto decal=m.place(Frame(center,north*d,up,east*d).local(scaled({},V(width))));
    m.plane({},east, north,blue);
    auto line=[&](float x,float y,float u,float v){
        m.beam({x,y,.007f},{u,v,.007f},.073f,.009f,paper,up);
    };
    m.pipe({-.113f,.303f,.007f},{-.113f,.303f,.018f},.093f,paper,18);
    line(-.109f,.201f,-.062f,-.049f);
    line(-.08f,.098f,.156f,.098f);
    line(-.096f,-.047f,.148f,-.047f);
    line(.117f,-.026f,.235f,-.266f);
    line(.206f,-.251f,.341f,-.207f);
    for(int i=0;i<19;i++){
        auto arc=[](int j) {
            float a=2.012f+4.091f*j/19;
            return V(-.117f+.221f*cosf(a),-.118f+.221f*sinf(a),.007f);
        };
        m.beam(arc(i),arc(i+1),.068f,.011f,paper);
    }
}

void metroMark(Mesh &m,V center,V right) {
    // Staggered stems and folded strokes on the brushed side panel.
    auto place=m.place(Frame(center,right,up,cross(right,up)));
    auto stroke=[&](V a,V b) {
        m.beam(a,b,.059f,.012f,red,up);
    };
    auto loop=[&](float x,float y,float r,bool top) {
        V last;
        for(int k=0;k<=16;k++){
            float theta=k*pi/16;
            V p{x-r*cosf(theta),y+(top?1:-1)*r*sinf(theta),0};
            if(k)stroke(last,p);
            last=p;
        }
    };
    for(float x:{-.548f,-.413f,-.278f})stroke({x,-.142f,0},{x,.082f,0});
    loop(-.4805f,.082f,.0675f,true);
    loop(-.3455f,.082f,.0675f,true);
    stroke({-.153f,.145f,0},{-.153f,-.046f,0});
    stroke({.051f,.145f,0},{.051f,-.046f,0});
    loop(-.051f,-.046f,.102f,false);
    stroke({.172f,-.142f,0},{.172f,.046f,0});
    stroke({.376f,-.142f,0},{.376f,.046f,0});
    loop(.274f,.046f,.102f,true);
    stroke({.507f,-.142f,0},{.507f,.147f,0});
    stroke({-.607f,-.142f,0},{-.518f,-.142f,0});
    stroke({.477f,.147f,0},{.609f,.147f,0});
}

void truck(Mesh &m) {
    m.block({0,0,.474f},{1.43f,2.019f,.412f},rubber);
    for(int d:{-1,1}) {
        float y=d*.95f;
        m.pipe({-1.091f,y,.334f},{1.091f,y,.334f},.133f,black,8);
        for(int sign:{-1,1}){
            float x=sign*.755f;
            auto frame=m.place(Frame({x,y,.334f},east*sign,north,up));
            m.pipe(-east*.081f,east*.044f,.334f,steel,19);
            m.pipe(-east*.081f,-east*.058f,.357f,steel,19);
            m.pipe(east*.044f,east*.113f,.302f,black,18);
            m.pipe(east*.109f,east*.24f,.146f,steel,12);
            m.block({.232f,0,.034f},{.157f,.42f,.287f},rubber);
            m.pipe(east*.289f,east*.349f,.121f,steel,10);
        }
    }
    for(int d:{-1,1}) {
        m.block({d*.984f,0,.533f},{.221f,2.427f,.192f},boot);
        for(int t:{-1,1}){
            V a{d*.986f,t*.473f,.353f};
            m.pipe(a,a+up*.414f,.213f,rubber,11);
            for(int k=0;k<4;k++)m.pipe(a+up*(k*.08f),a+up*(.039f+k*.08f),.217f,steel,10);
        }
    }
}
void collector(Mesh &m){
    for(int d:{-1,1})for(int s:{-1,1}){
        V a{.503f*d,.631f*s,3.251f};
        m.pipe(a,a+up*.237f,.064f,rubber,7);
        for(int i=0;i<3;i++)m.pipe(a+up*(i*.062f),a+up*(i*.062f+.029f),.119f,inside,8);
    }
    m.block({0,0,3.482f},{1.27f,1.63f,.13f},steel);
    V a{0,.417f,3.61f},elbow{0,-1.07f,4.621f},shoe{0,.078f,5.617f};
    m.beam(a,elbow,.185f,.163f,black);
    m.pipe(elbow-east*.461f,elbow+east*.461f,.082f,steel,8);
    for(int d:{-1,1}) {
        V offset=east*(.408f*d);
        m.beam(a+offset,elbow+offset+up*.027f,.049f,.047f,steel);
        m.pipe(elbow+offset,shoe+offset*.6f,.043f,black,8);
        m.pipe(elbow+offset-up*.097f,shoe+offset*.6f-up*.096f,.027f,black,7);
        V top=shoe+north*(d*.176f);
        m.beam(top-east*.814f+up*.046f,top+east*.814f+up*.046f,.065f,.062f,rubber);
        m.beam(shoe+offset-north*.227f,shoe+offset+north*.227f,.058f,.052f,steel);
        for(int h:{-1,1})m.bend(top+east*(h*.743f)+up*.044f,top+east*(h*.94f),top+east*(1.049f*h)-up*.173f,.021f,steel,5,6);
    }
    m.pipe(a+east*.181f,mix(elbow,shoe,.39f),.04f,steel,6);
}
void rooftop(Mesh &m,bool mast) {
    m.bevel({0,4.992f,3.18f},{2.602f,9.262f,.217f},.085f,shell);
    for(int i=0;i<(mast?1:2);++i) {
        float y=i?7.142f:2.214f;
        m.bevel({0,y,3.393f},{2.24f,3.069f,.234f},.043f,steel);
        for(int d:{-1,1}) {
            V pos{d*.536f,y,3.506f};
            m.pipe(pos,pos+up*.019f,.461f,boot,15);
            m.ring(pos,up,.476f,.027f,alloy,14,4);
            for(int n=-3;n<=3;n++)
                m.block({d*1.125f,y+n*.344f,3.384f},{.043f,.189f,.174f},boot);
        }
    }
    for(int d:{-1,1}){
        m.bevel({d*1.205f,4.993f,3.322f},{.157f,9.213f,.248f},.059f,body,3);
        m.pipe({d*.718f,.363f,3.327f},{d*.718f,9.314f,3.327f},.057f,black,7);
    }
    if(mast) {
        auto f=m.place(Frame({0,6.034f,0}));
        collector(m);
    }
    m.pipe({0,8.7f,3.31f},{0,8.7f,3.479f},.034f,steel,6);
}
void interior(Mesh &m,Seed &s,bool nearCab,float t) {
    m.block({0,5.017f,.789f},{2.593f,9.274f,.149f},flooring);
    for(int d:{-1,1}){
        m.block({d*.647f,4.81f,3.072f},{.173f,8.69f,.063f},mat(0xf4ebd9,Light));
        m.pipe({.698f*d,.433f,2.814f},{.698f*d,8.862f,2.814f},.029f,handhold,7);
        for(float y:{.481f,2.39f,3.987f,5.514f,8.415f,9.591f}){
            m.pipe({.698f*d,y,.871f},{.698f*d,y,3.051f},.029f,handhold,7);
        }
        for(int i=0;i<13;i++) {
            float y=.875f+i*.62f;
            if(abs(y-centerEntry)<1.071f || y>endEntry-.838f)continue;
            Mat fabric=i==6 || i==7?blue:seat;
            m.bevel({d*1.254f,y,1.639f},{.102f,.611f,.787f},.041f,inside);
            m.bevel({d*.97f,y,1.219f},{.482f,.607f,.075f},.031f,alloy);
            m.bevel({d*.964f,y,1.292f},{.496f,.586f,.139f},.043f,fabric);
            m.bevel({d*1.223f,y,1.624f},{.097f,.587f,.723f},.039f,fabric);
            if(!s.chance(.773f))continue;
            if(nearCab) {
                // Retain the same rider for every shutter sample, with
                // independent breathing and head motion behind the glass.
                auto local=m.place(facing({d*.979f,y,.885f},east*(-d)));
                passersby::Style rider(s.next(),s.choose<passersby::Outfit>({
                    passersby::Local,passersby::Supporter,passersby::Business,passersby::Local}));
                rider.pack=false;
                rider.shades=false;
                passersby::Pose pose(rider,passersby::Seated,0,s.around(.77f),t);
                passersby::Figure{m,rider,pose,2}.render();
                continue;
            }
            Mat shirt=mat(s.choose<U>({0x3b4965,0x22312b,0xede5d7,0x574338,0xe46319,0x414345}),Jersey);
            Mat skin=mat(s.choose<U>({0x956346,0xe6b48a,0x63412d,0xd0986f}),Skin);
            V p{d*.954f,y,1.327f};
            float height=s.range(.569f,.727f);
            m.oval(p+up*(height*.47f),{.168f,.213f,.345f},shirt,10,8,.74f);
            m.pipe(p+up*(height-.127f),p+up*(height+.111f),.068f,skin,7);
            m.oval(p+up*(height+.131f),{.103f,.082f,.129f},skin,10,7);
            m.oval(p+up*(height+.191f)+east*.03f*d,{.119f,.091f,.089f},black,9,6);
            for(int k:{-1,1}){
                V elbow=p+V(-.109f*d,.207f*k,.211f),wrist=elbow+V(-.191f*d,-.094f*k,-.105f);
                m.pipe(p+V(0,.165f*k,height*.773f),elbow,.072f,shirt,7);
                m.cone(elbow,wrist,.05f,.041f,skin,7);
                V knee=p+V(-.344f*d,.132f*k,.045f);
                m.pipe(p+V(0,.086f*k,.073f),knee,.094f,paint,8);
                m.pipe(knee,knee-up*.438f,.072f,paint,8);
                m.oval(knee-up*.452f-east*d*.047f,{.146f,.061f,.058f},black,8,5);
            }
        }
        for(int k=0;k<8;k++){
            float y=.859f+1.033f*k;
            V p{d*.697f,y,2.808f};
            m.pipe(p,p-up*.171f,.016f,black,6);
            m.ring(p-up*.236f,east,.071f,.012f,handhold,12,5);
        }
        m.block({.947f*d,4.8f,2.962f},{.166f,8.622f,.156f},inside);
        for(float y:{.58f,4.072f,8.329f}){
            V p{.985f*d,y,1.199f};
            m.bend(p,p+up*.876f,p+up*.876f-east*(d*.261f),.025f,handhold,10,7);
            m.pipe(p+up*.876f-east*(d*.261f),p+up*1.597f-east*(d*.261f),.025f,handhold,7);
        }
    }
    auto partition=m.place(Frame({0,.325f,0}));
    m.block({0,9.271f,1.277f},{2.51f,.085f,.872f},inside);
    m.plane({0,9.271f,2.378f},east*2.489f,up*1.361f,window);
    for(float x:{-.382f,.382f,-1.211f,1.211f})
        m.block({x,9.27f,2.356f},{.046f,.076f,1.44f},silver);
    m.bevel({0,9.212f,1.878f},{.745f,.052f,2.012f},.025f,steel);
    m.block({0,9.176f,1.878f},{.702f,.051f,1.955f},inside);
    m.bevel({0,9.137f,2.299f},{.573f,.033f,.68f},.016f,rubber);
    m.bevel({0,9.116f,2.299f},{.519f,.013f,.627f},.006f,lens);
    m.pipe({.231f,9.098f,1.717f},{.298f,9.098f,1.717f},.021f,alloy);
    lettering(m,{0,9.137f,1.854f},east,up,"OPERATOR",.059f,paint,1.67f);
    for(int d:{-1,1}){
        V stop{d*.693f,9.191f,2.11f};
        m.bevel(stop,{.219f,.139f,.471f},.047f,paint);
        m.block(stop-north*.072f+up*.081f,{.174f,.012f,.184f},black);
        m.block(stop-north*.081f+up*.075f,{.124f,.012f,.101f},mat(0x74b1c5,Light));
        m.ring(stop-north*.073f-up*.1f,north,.058f,.006f,handhold,20,5);
        for(int i=0;i<8;i++){
            V slit=stop+V(0,-.041f,.483f+.026f*i);
            m.block(slit,{.211f,.023f,.009f},rubber);
        }
    }
}
// Each front section is swept across the centerline, then wrapped back
// to the door jamb. The same curve carries the glass, seal and raised trim.
V windscreen(float u,float z) {
    float top=smooth(1.31f,3.278f,z);
    float rim=smooth(3.032f,3.264f,z);
    float w=.739f+.147f*top-.079f*rim*powf(abs(u),8.f);
    float nose=10.991f-.076f*u*u-.028f*powf(abs(u),8.f);
    nose-=.173f*top+.122f*max(0.f,z-1.484f)+.032f*rim;
    return {w*u,nose,z+rim*(-.021f-.069f*u*u-.061f*powf(abs(u),12.f))};
}

V cheek(int d,float u,float z){
    V a{d*(halfWidth-.087f*smooth(3.162f,3.41f,z)),cabStart,z};
    V b=windscreen(d,z);
    V handle=a+V(0,(b.y-a.y)*.66f,0);
    V tip=b+V(d*.278f,.022f,0);
    return bezier(a,handle,tip,b,u);
}

void cabShell(Mesh &m,bool south,int number,bool lead){
    for(auto [z0,z1,finish]:vector<std::tuple<float,float,Mat>>{
        {.615f,.788f,rubber},{.788f,1.406f,paint},{1.406f,1.491f,gasket},
        {1.491f,2.721f,window},{2.721f,2.757f,black},{2.757f,3.217f,lens},
        {3.217f,3.318f,red}}){
        m.patch(28,7,finish,[&](float x,float y){return windscreen(2*x-1,mix(z0,z1,y));});
    }
    // The base stripe rises into the slanted red surround at both corners.
    for(int d:{-1,1}){
        auto band=[&](Mat surface,float start,float end,auto bottom,auto top){
            m.patch(19,8,surface,[&](float a,float b){
                float u=mix(start,end,a);
                return cheek(d,u,mix(bottom(u),top(u),b));
            });
        };
        auto level=[](float h){return [h](float){return h;};};
        constexpr float edge=.846f;
        auto flash=[](float u){return beltTop+.447f*sat((u-.468f)/.378f);};
        auto base=[](float u){return sill-.034f*u;};
        auto roof=[](float u){return header-.095f*u;};
        band(skirt,0,1,level(.618f),level(beltBottom));
        band(red,0,edge,level(beltBottom),flash);
        band(shell,0,edge,flash,base);
        auto bottomSeal=[&](float u){return base(u)+.048f;};
        auto topSeal=[&](float u){return roof(u)-.046f;};
        band(gasket,0,edge,base,bottomSeal);
        band(gasket,0,edge,topSeal,roof);
        band(gasket,0,.019f,bottomSeal,topSeal);
        m.patch(6,15,gasket,[&](float u,float v){
            float s=mix(.819f-.081f*powf(2*v-1,12.f),edge,u);
            return cheek(d,s,mix(bottomSeal(s),topSeal(s),v));
        });
        band(shell,0,edge,roof,level(3.318f));
        band(red,edge,1,level(beltBottom),level(3.318f));
        m.patch(13,8,window,[&](float u,float v){
            float s=mix(.019f,.819f-.081f*powf(2*v-1,12.f),u);
            return cheek(d,s,mix(base(s)+.048f,roof(s)-.046f,v));
        });
        for(int j=0;j<17;j++){
            float a=j/17.f,b=(j+1)/17.f;
            m.beam(cheek(d,a,beltBottom),cheek(d,b,beltBottom),.014f,.017f,black);
            m.beam(cheek(d,a*edge,header+.013f-.095f*a*edge),
                   cheek(d,b*edge,header+.013f-.095f*b*edge),.019f,.025f,black);
            float lo=mix(beltBottom,3.214f,a),hi=mix(beltBottom,3.214f,b);
            m.pipe(windscreen(d,lo),windscreen(d,hi),.017f,gasket,7,false);
            m.pipe(cheek(d,.935f,lo),cheek(d,.935f,hi),.042f,red,10,false);
            m.pipe(cheek(d,edge,a*2.522f+beltBottom),cheek(d,edge,b*2.522f+beltBottom),.016f,red,9,false);
        }
        // Recessed service covers and the camera pods beside the operator.
        V lug=cheek(d,.144f,1.242f);
        auto flat=m.place(spin(lug,.071f*d));
        m.bevel({.023f*d,.038f,-.075f},{.102f,.222f,.119f},.021f,rubber);
        m.bevel({.024f*d,.051f,-.288f},{.095f,.218f,.107f},.019f,paint);
        m.bevel({d*.023f,.061f,.143f},{.043f,.106f,.092f},.013f,steel);
        lettering(m,{.03f*d,.039f,.041f},north*d,up,"SFMTA.COM",.037f,black,1.44f);


        m.bevel({.032f*d,-.048f,1.367f},{.082f,.281f,.251f},.028f,black);
        m.bevel({.128f*d,-.026f,1.449f},{.146f,.217f,.093f},.039f,paint,2);
        m.pipe({d*.129f,-.134f,1.45f},{d*.129f,-.146f,1.45f},.033f,lens);
        m.beam({.035f*d,-.111f,.418f},{.035f*d,.326f,.411f},.021f,.031f,paint);
    }
    for(int d:{-1,1}){
        m.patch(17,22,shell,[&](float s,float u){
            V p=cheek(d,u,3.318f);
            V center=bezier({0,cabStart,3.43f},{0,10.523f,3.469f},windscreen(0,3.318f),u);
            V bow=windscreen(d*s,3.318f)-mix(windscreen(0,3.318f),windscreen(d,3.318f),s);
            return mix(center,p,s)+bow*u+up*(s*(1-s)*(1-u)*.354f);
        });
        m.beam(cheek(d,0,.632f),cheek(d,0,3.215f),.023f,.025f,black);
        m.beam({1.29f*d,cabStart,.206f},cheek(d,.51f,.62f),.136f,.102f,skirt);
        m.face({1.32f*d,cabStart,.195f},cheek(d,0,.639f),cheek(d,.521f,.633f),
               {d*1.25f,10.153f,.195f},skirt);
    }
    // Display LEDs sit behind the visor. Apply the bow to decals in cab
    // coordinates so their spacing follows the glass around the nose.
    Mesh panel;
    destination(panel,south,.765f);
    for(float x:{-.682f,.682f}){
        panel.plane({x,-.002f,0},east*.074f,up*.128f,amber);
    }
    lettering(panel,{0,0,.225f},east,up,std::to_string(number)+(lead?"A":"B"),.104f,bead,1.67f);
    for(auto &v:panel.v)v.pos=windscreen(-v.pos.x/.861f,2.917f+v.pos.z)+north*(.026f-v.pos.y);
    m.append(panel);
    m.bevel({0,11.009f,1.385f},{.531f,.078f,.241f},.061f,paint,3);
    lettering(m,{0,11.051f,1.375f},-east,up,"SIEMENS",.049f,mat(0x408996,Letter),1.43f);
    {
        auto mark=m.place(scaled({0,11.007f,.953f},V(.371f,.614f,.541f)));
        metroMark(m,{},-east);
    }
    m.bevel({.374f,10.586f,1.648f},{.326f,.155f,.194f},.032f,rubber);
    lettering(m,{.374f,10.667f,1.645f},-east,up,"819",.103f,led,1.353f);
    // The sun blind sits behind the raked screen. A slim rail catches the
    // sky reflection along the lower reveal of the window.
    m.plane({0,10.436f,2.534f},east*1.62f,up*.352f,mat(0x716f6a,Fabric));
    for(int i=-16;i<16;i++){
        auto trim=[](float u){return windscreen(u,1.458f+.027f*u*u)+north*.016f;};
        m.pipe(trim(i/16.f),trim((i+1)/16.f),.014f,alloy,6,false);
    }
    V pivot{-.159f,11.056f,1.426f};
    V joint=windscreen(-.56f,2.092f)+north*.09f;
    for(int d:{-1,1}){
        m.pipe(pivot+east*(d*.026f),joint+east*(d*.019f),.012f,gasket,6);
        m.beam(windscreen(.98f*d,1.474f),windscreen(.98f*d,2.739f),.034f,.034f,black);
    }
    m.pipe(windscreen(-.56f,1.569f)+north*.031f,windscreen(-.536f,2.626f)+north*.046f,.013f,gasket,7);
    m.pipe(joint,joint-north*.065f,.023f,paint);
}

void markerLights(Mesh &m,bool active,bool rearEnd){
    for(int d:{-1,1}){
        V p=windscreen(.671f*d,1.062f);
        auto housing=m.place(spin(p,-d*.161f));
        m.bevel({0,.018f,0},{.378f,.073f,.157f},.032f,gasket,3);
        m.bevel({0,.058f,0},{.348f,.037f,.141f},.013f,lens);
        for(int i=0;i<8;i++)for(int j=0;j<3;j++){
            V bulb{.0412f*(i-3.5f),.076f,.045f*(j-1)};
            Mat light=active&&j==0?white:rearEnd&&j==1?rear:steel;
            m.ring(bulb,north,.016f,.002f,alloy,9,4);
            m.pipe(bulb,bulb+north*.007f,.013f,light,9);
        }
    }
    m.bevel({0,10.848f,.689f},{1.443f,.289f,.184f},.049f,black);
    for(float h:{.641f,.703f,.764f})
        m.bevel({0,11.009f,h},{1.261f,.047f,.024f},.009f,boot);
    m.bevel({0,10.736f,.387f},{.486f,1.082f,.252f},.067f,rubber);
    m.bevel({0,11.231f,.367f},{.936f,.371f,.337f},.034f,steel);
    m.bevel({0,11.221f,.523f},{.961f,.36f,.046f},.017f,alloy);
    for(int d:{-1,1}){
        V stud{d*.174f,11.421f,.384f};
        m.pipe(stud-north*.031f,stud+north*.007f,.122f,d>0?rubber:steel,18);
        m.pipe(stud,stud+north*.009f,.09f,d>0?gasket:alloy,18);
        for(int i=0;i<8;i++)
            m.block({d*.391f,11.418f,.262f+.032f*i},{.133f,.017f,.022f},black);
    }
}

void cab(Mesh &m,bool active,bool south,int number,bool lead,bool outer,float t) {
    cabShell(m,south,number,lead);
    markerLights(m,active,outer&&!lead);
    m.block({0,10.181f,1.233f},{2.25f,1.112f,.484f},rubber);
    m.bevel({0,10.397f,1.472f},{2.026f,.547f,.202f},.046f,black);
    m.bevel({0,10.151f,1.608f},{1.424f,.241f,.181f},.052f,boot);
    // Instrument binnacle, tablet, and the divided ledge below the windscreen.
    for(int d:{-1,1}){
        V side{.876f*d,10.218f,1.545f};
        m.bevel(side,{.421f,.741f,.21f},.047f,paint);
        m.bevel(side+up*.097f,{.392f,.688f,.034f},.011f,steel);
        for(int i=0;i<7;i++)
            m.block(side+V(0,.123f+.026f*i,.116f),{.273f,.013f,.01f},gasket);
        m.pipe({d*1.144f,9.642f,1.645f},{d*1.144f,10.171f,1.645f},.022f,alloy);

    }
    {
        auto panel=m.place(pitch({0,10.368f,1.625f},.419f));
        m.bevel({},{1.032f,.182f,.316f},.031f,black);
        m.bevel({-.091f,-.098f,0},{.47f,.016f,.261f},.008f,steel);
        m.plane({-.091f,-.109f,0},east*.443f,up*.234f,mat(0x446774,Light));
        for(int i=-2;i<=2;i++)
            m.block({-.091f,-.111f,i*.037f},{.357f,.005f,.021f},i==0?green:black);
        for(int col=0;col<4;col++)for(int row=0;row<3;row++){
            V knob{.224f+.069f*col,-.1f,.066f*row-.066f};
            m.pipe(knob,knob-north*.026f,.021f,row==1?green:rubber);
        }
    }
    m.bevel({0,9.741f,2.736f},{2.407f,.477f,.14f},.042f,inside);
    m.pipe({-.942f,10.513f,2.686f},{.942f,10.513f,2.686f},.037f,black,10);
    m.block({0,9.98f,1.265f},{2.411f,.747f,.105f},flooring);
    m.bevel({0,9.68f,1.946f},{.54f,.2f,.704f},.087f,paint);
    m.bevel({0,9.707f,2.263f},{.386f,.185f,.218f},.077f,black);
    if(active) {
        auto driver=m.place(Frame({0,9.911f,1.132f}));
        passersby::Style style(241687,passersby::Business);
        style.hat=passersby::cotton(0x242735);
        style.shirt=style.sleeve=passersby::cotton(0x42536d);
        style.cap=true;
        style.shades=true;
        style.scale=1;
        float glance=.73f*smooth(arrival+.28f,arrival+1.33f,t)*(1-smooth(departure-1.21f,departure-.381f,t));
        passersby::Pose pose(style,passersby::Seated,0,.13f+glance,t);
        passersby::Figure{m,style,pose,2}.render();
    }
}
void door(Mesh &m,float y,int d,float width,float fraction){
    const bool single=y==endEntry;
    float plug=smooth(0,.212f,fraction);
    float slide=smooth(.08f,1.f,fraction);
    float span=single?width:width*.5f;
    for(int sign:{-1,1}){
        if(single && sign==1)continue;
        float pos=single?y-slide*width:y+sign*span*(.5f+slide);
        float x=d*(halfWidth+.018f+.099f*plug);
        auto leaf=m.place(Frame({x,pos,0},east*d,north,up));
        auto panel=[&](float z0,float z1,Mat finish){
            m.block({0,0,(z0+z1)*.5f},{.043f,span-.016f,z1-z0},finish);
        };
        panel(.219f,beltBottom,skirt);
        panel(beltBottom,beltTop,red);
        panel(beltTop,1.144f,shell);
        panel(2.768f,2.976f,shell);
        float glass=span*(single?.491f:.752f);
        for(int j:{-1,1}){
            m.block({0,j*.25f*(glass+span),1.956f},{.043f,(span-glass)*.5f-.014f,1.624f},shell);
            m.block({0,j*(span*.5f-.016f),1.594f},{.057f,.031f,2.767f},black);
            m.block({.013f,j*(glass*.5f-.016f),1.951f},{.044f,.061f,1.673f},black);
            m.bevel({.032f,j*(glass*.5f-.039f),1.946f},{.015f,.053f,.143f},.006f,mat(0xebad35,Letter));
            for(int k=0;k<5;k++)
                m.block({.041f,j*(glass*.5f-.039f),1.906f+.019f*k},{.003f,.046f,.006f},black);
        }
        m.plane({.017f,0,1.954f},north*(glass-.029f),up*1.636f,window);
        for(float z:{1.154f,2.751f})
            m.block({.023f,0,z},{.025f,glass+.012f,.061f},black);
        V marker{.038f,single?.081f:0,1.616f};
        m.pipe(marker,marker+east*.014f,.052f,steel,22);
        m.pipe(marker+east*.014f,marker+east*.021f,.045f,handhold,22);
        m.pipe(marker+east*.021f,marker+east*.026f,.032f,green,18);
        for(int s:{-1,1}){
            V a=marker+V(.028f,s*.019f,0);
            m.beam(a,a+V(0,-s*.014f,.012f),.003f,.005f,paper,east);
            m.beam(a,a+V(0,-s*.014f,-.012f),.003f,.005f,paper,east);
        }
        m.block({.025f,0,.241f},{.018f,span-.022f,.052f},steel);
        if(single){
            lettering(m,{.026f,0,.923f},north*d,up,"WATCH YOUR STEP",.038f,paper);
            wheelchair(m,{.027f,-.369f,1.327f},d,.142f);
            m.bevel({.029f,0,1.423f},{.012f,.342f,.101f},.004f,paper);
            lettering(m,{.037f,0,1.428f},north*d,up,"OPEN",.048f,black);
        }
    }
    m.block({d*(halfWidth-.052f),y,.831f},{.222f,width,.049f},steel);
    m.block({d*(halfWidth-.037f),y,.861f},{.093f,width-.018f,.012f},handhold);
    for(int s:{-1,1}){
        float edge=y+width*.5f*s;
        m.block({d*(halfWidth-.043f),edge,1.916f},{.132f,.055f,2.138f},gasket);
        m.pipe({d*1.159f,edge,1.183f},{d*1.159f,edge,2.381f},.021f,handhold);
        for(float h:{1.174f,2.364f})m.pipe({d*1.159f,edge,h},{d*1.29f,edge,h},.022f,handhold);
    }
    for(int i=0;i<3;i++)
        m.block({d*(halfWidth-.111f),y,.732f-i*.207f},{.233f,width-.01f,.186f},rubber);
    m.bevel({d*halfWidth,y,2.987f},{.122f,width+.063f,.073f},.011f,black);
    m.block({d*(halfWidth+.05f),y,2.996f},{.044f,width-.051f,.023f},silver);
    m.bevel({d*(halfWidth+.014f),y,3.087f},{.073f,.187f,.068f},.016f,
            fraction>.012f?rear:mat(0x6d221e,VehicleGlass));
}

// White aluminum panels enclose a continuous three-pane window in front
// of the double doors and one shorter opening beside the articulation.
void saloon(Mesh &m,int d,float a,float b,bool longBay,bool south){
    float length=b-a,mid=(a+b)*.5f;
    auto side=m.place(Frame({d*halfWidth,mid,0},east*d,north,up));
    auto panel=[&](float z0,float z1,Mat color){
        m.block({-.047f,0,(z0+z1)*.5f},{.096f,length,z1-z0},color);
    };
    panel(.719f,beltBottom,skirt);
    panel(beltBottom,beltTop,red);
    panel(beltTop,sill,shell);
    panel(header,2.986f,shell);
    // Leave the bogies exposed underneath the trapezoidal wheel cutouts.
    auto bodywork=[&](float from,float to,bool left){
        if(to<=from)return;
        float bevel=min((to-from)*.37f,.221f);
        float lo=from-mid,hi=to-mid;
        m.polygon({{0,lo,.218f},{0,hi,.218f},{0,hi+(left?bevel:0),.714f},
                   {0,lo-(left?0:bevel),.714f}},-east*.071f,skirt,skirt);
    };
    if(longBay){
        bodywork(a,bogieStation-1.514f,true);
        bodywork(bogieStation+1.514f,b,false);
    }else bodywork(1.523f,b,false);
    int count=longBay?3:1;
    float opening=length-.164f;
    m.plane({-.011f,0,(sill+header)*.5f},north*opening,up*(header-sill),window);
    for(int j=0;j<=count;j++){
        bool end=j==0||j==count;
        float y=opening*(j/float(count)-.5f);
        if(end)m.block({-.037f,y+(j?.039f:-.039f),2.155f},{.076f,.086f,header-sill},shell);
        m.block({-.004f,y,2.154f},{.032f,end?.041f:.027f,header-sill},gasket);
        if(!end)m.block({.012f,y,2.154f},{.006f,.006f,header-sill},steel);
    }
    for(float z:{sill+.014f,header-.017f}){
        m.block({-.004f,0,z},{.036f,opening,.037f},black);
        m.block({.01f,0,z+.013f},{.009f,opening,.006f},steel);
    }
    if(longBay){
        float display=.331f;
        m.bevel({.003f,display,2.614f},{.063f,1.568f,.271f},.027f,gasket);
        {
            auto sign=m.place(Frame({.037f,display,2.62f},north*(.821f*d),-east,up*.811f));
            destination(m,south,1);
        }
        {
            auto sign=m.place(scaled({.011f,.532f,1.277f},V(.69f,.732f,.716f)));
            metroMark(m,{},north*d);
        }
        for(int k=0;k<4;k++)
            m.block({.005f,-.196f,1.114f+.016f*k},{.008f,.163f,.008f},black);
    }else{
        wheelchair(m,{.007f,.734f,1.304f},1,.155f);
    }
    for(float off:{-.39f,.39f}){
        m.block({.003f,length*off,1.276f},{.005f,.007f,.454f},alloy);
        for(float h:{.751f,1.112f,1.434f})
            m.pipe({.003f,length*off,h},{.012f,length*off,h},.011f,steel,8);
    }
}

void module(Mesh &m,bool lead,bool south,int number,float open,bool outer,Seed &s,float t) {
    rooftop(m,lead);
    interior(m,s,lead&&outer,t);
    for(int d:{-1,1}){
        float x=d*halfWidth;
        saloon(m,d,.408f,centerEntry-centerWidth*.5f,false,south);
        saloon(m,d,centerEntry+centerWidth*.5f,endEntry-endWidth*.5f,true,south);
        float length=cabStart-.408f,mid=cabStart-length*.5f;
        m.block({x-.046f*d,mid,3.08f},{.094f,length,.191f},shell);
        m.bevel({x-.092f*d,mid,3.261f},{.17f,length,.226f},.057f,shell,3);
        m.block({x-.011f*d,mid,3.174f},{.024f,length,.012f},steel);
        for(float y:{.809f,5.784f,7.984f}){
            m.bevel({x+.014f*d,y,3.054f},{.071f,.167f,.064f},.017f,alloy);
            m.bevel({x+.051f*d,y,3.054f},{.019f,.093f,.041f},.008f,amber);
        }
        string id=std::to_string(number)+(lead?"A":"B");
        lettering(m,{x+.006f*d,8.464f,3.082f},north*d,up,id,.098f,black,1.67f);
        float slide=d==(lead?-1:1)?open:0;
        door(m,centerEntry,d,centerWidth,slide);
        door(m,endEntry,d,endWidth,slide);
    }
    cab(m,outer&&lead,south,number,lead,outer,t);
    auto bogie=m.place(Frame({0,bogieStation,0}));
    truck(m);
}
void unitCar(Mesh &m,bool south,float y,int index,float open,float t) {
    float x=south?southTrack:northTrack;
    float direction=south?-1:1;
    V joint=roadPoint(x,y,trackage);
    Seed s(index+(south?29812:3471));
    {
        auto f=m.place(roadFrame(y).local(Frame({x,0,trackage})));
        truck(m);
        m.block({0,0,1.913f},{2.402f,.848f,2.654f},boot);
        for(int i=-5;i<=5;i++)
            m.bevel({0,.079f*i,1.954f},{2.552f,.037f,2.774f},.014f,rubber);
    }
    for(int sign:{-1,1}){
        V end=roadPoint(x,y+direction*sign*bogieStation,trackage);
        auto f=m.place(facing(joint,end-joint));
        module(m,sign==1,south,(south?2086:2121)+index,open,index==(sign==1?0:1),s,t);
    }
}

void boarding(Mesh &m,float t,float platform) {
    // Keep the alighting and boarding passengers aligned with the front door,
    // anchored to the car until they cross the sill, then to the platform.
    constexpr float endDoor=carLength*.5f-endEntry;
    float stop=platform+brannanTrain(t)+endDoor;
    float leave=arrival+1,enter=arrival+2.39f,seated=arrival+5.49f;
    for(int passenger=0;passenger<2;passenger++){
        bool on=passenger==1;
        auto route=[&](float time){
            if(on) {
                float f=smooth(enter,seated,time);
                V line=bezier({-.392f,-1.491f,0},{.25f,-.152f,0},{1.57f,.097f,0},{2.914f,.029f,0},f);
                line.y+=(brannanTrain(time)-brannanStop)*(1-smooth(.76f,1.f,f));
                return line;
            }
            float distance=min(5.36f,trainTravel(time-leave,.611f,1.237f));
            float turn=sat((distance-1.443f)/1.403f);
            float x=2.82f-min(distance,1.443f)-1.403f*(turn-.5f*turn*turn);
            float y=.702f*turn*turn+max(0.f,distance-2.846f);
            y+=(brannanTrain(time)-brannanStop)*smooth(1,2.8f,distance);
            return V(x,y,0);
        };
        V position=route(t);
        float z=stationLevel-.037f*smooth(1.511f,1.87f,position.x);
        V foot=roadPoint(median-position.x,stop-position.y,z);
        V delta=route(t+.07f)-route(t-.07f);
        // Use the motion relative to the door. Off-platform passengers move
        // with the train but their stride phase should stay at rest.
        float velocity=on ? (t>enter && t<seated?length(delta)/.14f:0)
                          : 1.237f*smooth(leave,leave+.611f,t)*smooth(leave+4.64f,leave+4.03f,t);
        V heading;
        if(on) {
            heading=bearing(deg*(47.f+43.f*smooth(enter+.29f,enter+2.06f,t)+69.f*smooth(seated-.42f,seated+.33f,t)));
        }else{
            heading=bearing(deg*(-90.f+90.f*smooth(leave+1.45f,leave+2.62f,t)));
        }
        if(length2(delta)>.0001f)
            heading=unit(mix(heading,unit(delta),.67f*smooth(.07f,.65f,velocity)));
        auto local=m.place(facing(foot,roadFrame(stop-position.y).dir(-heading)));
        U id=(on?41037:74688)+(platform>0?540:0);
        passersby::Style outfit(id,on?passersby::Local:passersby::HomeJersey);
        outfit.shades=true;
        outfit.cap=true;
        outfit.shorts=false;
        outfit.pack=on;
        outfit.hat=passersby::cotton(on?0x565450:0x1f1c18);
        if(on) {
            outfit.shirt=outfit.sleeve=passersby::cotton(0x435570);
            outfit.bag=passersby::cotton(0x292e2e);
            outfit.scale=.954f;
        }
        float distance=min(5.36f,trainTravel(t-leave,.611f,1.237f));
        if(on){
            distance=0;
            V last=route(enter);
            for(int k=1;k<=16;k++){
                V next=route(mix(enter,clamp(t,enter,seated),k/16.f));
                distance+=length(next-last);
                last=next;
            }
        }
        passersby::Pose pose(outfit,passersby::Stroll,velocity,on?.22f:-.26f,t,distance);
        passersby::Figure{m,outfit,pose,2}.render();
    }
}
}
void lightRail(Mesh &m,Params &p,float t){
    float station=trainNose(p.t);
    if(station>broadway || station<-940)return;
    bool folsom=atFolsom(p.t);
    float platform=folsom?folsomPlatform:0.f;
    float localTime=folsom?t-folsomDwell:t;
    float outbound=platform+brannanTrain(localTime);
    for(int j=0;j<2;j++){
        float offset=carLength*(j+.5f);
        unitCar(m,true,outbound+offset,j,doorOpening(localTime),t);
    }
    boarding(m,localTime,platform);
}
