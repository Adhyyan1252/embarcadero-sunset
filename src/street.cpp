#include "northern.hpp"

namespace {
using namespace wharf;
const Mat tarmac=mat(0x65615b,Bitumen),tar=mat(0x302d29,Bitumen);
const Mat thermoplastic=mat(0xeee8d5,Striping),yellow=mat(0xd7a42a,Striping);
const Mat green=mat(0x758c4e,Striping),gutter=mat(0x9c9588,Aggregate);
const Mat castIron=mat(0x574d40,WearPlate),vent=mat(0x201f1c,Rubber);
const Mat flare=mat(0xfbefe0,Enamel),tactile=mat(0xebbf36,WarningTile);
const Mat black=mat(0x252421,Enamel),grey=mat(0x98978d,Galvanized),enamel=mat(0x313d37,Enamel);
const Mat safety=mat(0xd49119,Enamel),pedestal=mat(0x9d988d,Granite),curbRed=mat(0xb93226,Aggregate);
const Mat white=mat(0xeeeae0,Letter),red=mat(0xb6362a,Enamel),blue=mat(0x364d60,Enamel);
const Mat housings=mat(0xf4ba23,Enamel),leads=mat(0x252828,Rubber);
constexpr float low=-852,high=powell;

// The arc length parameter continues around the waterfront bend into King.
// All curb faces and paint use congruent stations across the turn.
void band(Mesh &m,float x0,float x1,float start,float end,float z,Mat color) {
    auto section=[&](float a,float b) {
        m.face(roadPoint(x0,a,z),roadPoint(x1,a,z),
               roadPoint(x1,b,z),roadPoint(x0,b,z),color);
    };
    if(start<curveEnd) section(start,min(end,curveEnd));
    float from=max(start,curveEnd),to=min(end,kingBend);
    const float pitch=(kingBend-curveEnd)/76;
    for(int i=0;i<76;i++){
        float a=curveEnd+i*pitch,b=curveEnd+(i+1)*pitch;
        if(b<=from || a>=to) continue;
        section(max(from,a),min(to,b));
    }
    if(end>kingBend && start<northBend)
        section(max(start,kingBend),min(end,northBend));
    for(float a=max(start,northBend);a<end;a+=1.5f)
        section(a,min(a+1.5f,end));
}
void edge(Mesh &m,float x,float start,float end,float top,float bottom,Mat color){
    int n=(end>curveEnd && start<kingBend)||end>northBend?int(ceil((end-start)/1.4f)):1;
    for(int k=0;k<n;k++){
        float a=mix(start,end,float(k)/n),b=mix(start,end,float(k+1)/n);
        m.face(roadPoint(x,a,top),roadPoint(x,a,bottom),roadPoint(x,b,bottom),roadPoint(x,b,top),color);
    }
}
vector<pair<float,float>> blocks(float gap) {
    vector<pair<float,float>> spans;
    float start=brannan+gap;
    for(auto crossing:northCrossings) {
        spans.emplace_back(start,crossing.station-gap);
        start=crossing.station+gap;
    }
    spans.emplace_back(start,high);
    return spans;
}
void roadBase(Mesh &m) {
    // Land beneath the inland streets. The seawall stays outside the finger piers.
    // Cut the bulkhead back along the north bank of Mission Creek.
    m.polygon({{-2094.5f,-839.5f,-4.85f},{-296.2f,-839.5f,-4.85f},
               {-186.3f,-731.16f,-4.85f},{-37.5f,-669.8f,-4.85f},
               {-37.5f,360,-4.85f},{-2094.5f,360,-4.85f}},up*7.73f,gutter,gutter);
    band(m,westCurb-.6f,.18f,low,high,streetLevel-.007f,tarmac);
    band(m,-.446f,.025f,low,high,streetLevel-.004f,gutter);
    band(m,westCurb,westCurb+.414f,low,high,streetLevel-.004f,gutter);
    band(m,-103.4f,westCurb,low,high,streetLevel-.014f,gutter);
    band(m,-.011f,10.41f,thirdCrossing+11.f,-273.41f,quay-.003f,gutter);
    band(m,-.011f,10.41f,low,thirdCrossing-10.4f,quay-.003f,gutter);
    band(m,0,9.34f,188,high,quay-.031f,gutter);
    // Scored sidewalk panels turn with the curb and meet the crosswalk.
    Mat joint=mat(0x675d52,Aggregate);
    for(float station=-273.51f;station>secondStreet+6.1f;station-=2.4384f){
        float width=station<-399?8.553f:10.37f;
        float size=fmodf(-station-273.47f,12.192f)<1?.018f:.011f;
        band(m,.096f,width,station-size,station,quay-.001f,joint);
    }
    for(float x:{.41f,2.84f,5.28f,7.72f})
        band(m,x,x+.012f,secondStreet+7.f,-273.41f,quay-.001f,joint);
    edge(m,0,thirdCrossing+11.f,-273.41f,quay,streetLevel-.025f,gutter);
    edge(m,0,low,thirdCrossing-10.4f,quay,streetLevel-.025f,gutter);
    edge(m,0,188,high,quay,streetLevel-.025f,gutter);
    m.block({9.97f,257.39f,quay-.67f},{10,191,1.25f},gutter);
    auto sidewalk=blocks(11.2f);
    for(auto span:vector<pair<float,float>>{{low,thirdCrossing-11.9f},{thirdCrossing+11.9f,secondStreet-11.9f},{secondStreet+12.6f,townsend-11.6f},
              {townsend+11.6f,brannan-11.2f}})sidewalk.push_back(span);
    for(auto [a,b]:sidewalk){
        band(m,westCurb-7.76f,westCurb,a,b,quay-.002f,gutter);
        edge(m,westCurb,a,b,quay,streetLevel-.11f,gutter);
        for(float y:{a,b})
            m.beam(roadPoint(westCurb,y,quay-.09f),roadPoint(westCurb-7.76f,y,quay-.09f),.11f,.174f,gutter);
    }
    for(int i=-68;i<=54;i++){
        float y=i*3.048f;
        if(atCrossing(y,1)) continue;
        m.plane({-.199f,y,streetLevel-.002f},east*.429f,north*.019f,tar);
        m.plane({westCurb-3.9f,y,quay-.001f},east*7.77f,north*.016f,tar);
        m.bevel({westCurb-.11f,y,quay-.092f},{.244f,3.04f,.194f},.008f,gutter);
    }
}
void outlineBike(Mesh &m,Frame decal){
    auto f=m.place(decal);
    auto line=[&](V a,V b,float w){m.plane((a+b)*.5f,b-a,unit(cross(b-a,up))*w,thermoplastic);};
    for(int d:{-1,1}) {
        V hub{0,.606f*d,0};
        for(int k=0;k<27;k++){
            V a=bearing(tau*k/27),b=bearing(tau*(k+1)/27);
            m.face(hub+a*.279f,hub+b*.279f,hub+b*.365f,hub+a*.365f,thermoplastic);
        }
        line({0,2,0},{d*.382f,1.48f,0},.126f);
    }
    V a{0,-.606f,0},b{-.217f,-.158f,0},c{.091f,-.071f,0},e{-.171f,.429f,0},g{0,.606f,0};
    line(a,b,.074f);
    line(a,c,.079f);
    line(c,{-.328f,-.187f,0},.083f);
    line({-.329f,-.342f,0},{-.329f,-.06f,0},.104f);
    line(b,e,.086f);
    line(c,e,.082f);
    line(g,{-.352f,.329f,0},.084f);
    line({-.352f,.329f,0},{-.352f,.175f,0},.074f);
    line({0,1.142f,0},{0,1.931f,0},.131f);
}
void striping(Mesh &m) {
    Seed s(260826);
    const float z=streetLevel-.003f;
    for(float x:{-5.282f,-26.225f}){
        for(float y=low;y<high-3.048f;y+=12.192f){
            if(atCrossing(y,5)||abs(y-crossingY)<5.2f)continue;
            band(m,x-.067f,x+.067f,y,y+3.048f,z,tint(thermoplastic,s.range(.84f,1.026f)));
            auto f=m.place(roadFrame(y).local(Frame({x,-.44f,z})));
            m.bevel({0,0,.006f},{.098f,.117f,.023f},.008f,flare);
            m.block({0,-.056f,.009f},{.064f,.006f,.012f},white);
        }
    }
    for(float s=1598;s<powell;s+=64.63f) {
        if(!atCrossing(s,12))
            outlineBike(m,roadFrame(s).local(Frame({cycleLane,0,z+.0009f})));
    }
    auto lanes=blocks(14.5f);
    for(auto span:vector<pair<float,float>>{{low,thirdCrossing-14.84f},{thirdCrossing+14.84f,secondStreet-14.84f},{secondStreet+14.84f,townsend-15.5f},
                 {townsend+15.5f,brannan-14.5f}})lanes.push_back(span);
    for(auto [a,b]:lanes) {
        for(float x:{-1.968f,-32.47f,-34.72f})
            band(m,x-.069f,x+.069f,a,b,z,thermoplastic);
        for(float x:{eastMedian+.197f,westMedian-.197f})
            band(m,x-.066f,x+.066f,a,b,z,yellow);
        if(a>=howard && b<=mission){
            band(m,-1.923f,-.131f,a,b,z+.00013f,tint(tarmac,.81f));
        }else{
            band(m,-1.923f,-.131f,a,b,z+.00013f,green);
        }
        band(m,-34.61f,-32.55f,a,b,z-.001f,green);
        band(m,-29.73f,-29.626f,a,b,z,thermoplastic);
    }
    for(float y:{-476.86f,-423.f,-275.9f,-205.2f,-108.1f,-67.77f,33.2f,95.62f,
                 162.2f,226.57f,317.2f,380.7f,462.f,539.87f,626.2f,687.6f,740.8f,804.5f,
                 908.f,990.f,1049.f,1113.f,1208.f,1262.f,1305.f,1361.f,1414.f,1473.f,1521.f}) {
        outlineBike(m,roadFrame(y).local(Frame({cycleLane,0,z+.0009f})));
        outlineBike(m,roadFrame(y+1.02f).local(spin({-33.58f,0,z+.0009f},pi)));
    }
}
void drain(Mesh &m,V p){
    auto f=m.place(Frame(p));
    m.block({0,0,-.016f},{.57f,1.018f,.034f},castIron);
    m.block({0,0,.002f},{.505f,.941f,.009f},vent);
    for(int j=-8;j<=8;j++) {
        m.block({.001f,.0524f*j,.006f},{.508f,.022f,.008f},castIron);
    }
    for(float x:{-.204f,-.033f,.18f})
        m.block({x,0,.006f},{.021f,.941f,.01f},castIron);
    m.bevel({.274f,0,.039f},{.044f,1.04f,.077f},.007f,vent);
    m.bevel({.274f,0,.085f},{.051f,1.04f,.027f},.006f,castIron);
    for(int d:{-1,1})
        m.bevel({.271f,.51f*d,.051f},{.046f,.076f,.089f},.009f,castIron);
}
void repairs(Mesh &m) {
    Seed s(37689);
    for(float y=-222.35f;y<110;y+=24.384f)
        drain(m,{-.311f,y,streetLevel-.004f});
    for(int i=0;i<172;i++){
        V p{s.range(-8.36f,-.46f),s.range(-201,78),streetLevel-.0026f};
        V advance=bearing(s.chance(.76f)?s.around(.25f):s.around(pi));
        int size=s.index(19)+4;
        float thickness=s.range(.005f,.021f);
        Mat color=s.chance(.94f)?tint(tar,s.range(.84f,1.52f)):tint(gutter,.548f);
        for(int k=0;k<size;k++){
            V q=p+advance*s.range(.092f,.31f)+s.circle()*.061f;
            if(q.x>-.08f || q.x<-8.51f)break;
            m.plane((p+q)*.5f,(q-p)*1.11f,unit(cross(q-p,up))*thickness,color);
            p=q;
        }
    }
    for(int j=0;j<37;j++){
        float y=s.range(-267,87);
        if(atCrossing(y,3))continue;
        V p{s.choose<float>({-1.38f,-6.018f,-9.64f,-31.42f}),y,streetLevel-.003f};
        m.pipe(p-up*.042f,p,.381f,tar,34);
        m.pipe(p,p+up*.001f,.324f,castIron,36);
        m.ring(p,up,.289f,.008f,vent,33,4);
        for(int i=-5;i<=5;i++)for(int axis=0;axis<2;axis++){
            float x=i*.0427f;
            float span=2*sqrtf(.066f-x*x);
            V v=axis?east:north,w=axis?north:east;
            m.plane(p+up*.0019f+v*x,w*span,v*.009f,vent);
        }
    }
    for(int i=0;i<2868;i++){
        V p{-s.range(.019f,.201f)-sqr(s())*.812f,s.range(-165,-16),streetLevel-.003f};
        float k=s.range(.003f,.026f);
        Mat gravel=tint(gutter,s.range(.312f,1.094f));
        if(i%17) m.oval(p,{k,.69f*k,.41f*k},gravel,6,3);
        else {
            V a=s.circle()*k*2.42f,b=cross(up,a)*.51f;
            m.face(p-a,p+b,p+a+up*.019f,p-b,tint(mat(0x956333,Leaf),s.range(.86f,1.133f)));
        }
    }
}
void signalHead(Mesh &m,V origin,bool through) {
    auto f=m.place(Frame(origin));
    m.bevel({0,.05f,0},{.52f,.104f,1.398f},.061f,black);
    m.bevel({0,-.11f,0},{.371f,.285f,1.182f},.029f,housings);
    for(int i=0;i<3;i++){
        bool on=through?i==2:i==0;
        V center{0,-.276f,.388f*(1-i)};
        m.pipe(center,center+north*.099f,.177f,black,18);
        Mat lamp=on?mat(through?0x4ee5aa:0xff3b1b,Beacon):mat(i==0?0x661412:i==1?0x4b3a15:0x163e34,Glass);
        m.oval(center,{.149f,.061f,.149f},lamp,19,12);
        for(int k=-7;k<7;k++){
            auto rim=[&](int step,float dist) {
                float angle=step*.287f;
                return center+V(.17f*sinf(angle),-dist*(.29f+.087f*cosf(angle)),.17f*cosf(angle));
            };
            m.face(rim(k,0),rim(k+1,0),rim(k+1,1),rim(k,1),black);
        }
    }
}
void crossingSignal(Mesh &m,V origin,int dir,const string &name) {
    auto f=m.place(spin(origin,dir==1?0:pi));
    m.bevel({0,0,.21f},{.446f,.459f,.423f},.04f,pedestal);
    m.cone(up*.38f,up*6.976f,.133f,.079f,grey,14);
    for(float z:{.446f,1.122f,2.85f,4.242f,6.122f,6.71f})
        m.pipe(up*z,up*(z+.087f),.138f,grey,13);
    m.cone({0,0,6.59f},{-9.62f,0,7.094f},.138f,.064f,grey,12);
    m.pipe({0,0,6.033f},{-2.47f,0,6.689f},.056f,grey);
    for(float x:{-6.24f,-9.267f}){
        m.pipe({x,0,5.609f},{x,0,7.06f},.044f,housings,8);
        signalHead(m,{x,-.131f,6.11f},true);
    }
    m.pipe({-.359f,0,3.29f},{.062f,0,3.29f},.036f,housings);
    signalHead(m,{-.391f,-.027f,3.74f},true);
    for(int d:{-1,1}){
        auto g=m.place(spin({.019f,.314f*d,3.163f},d*pi*.5f));
        signalHead(m,{},false);
    }
    m.bevel({-3.07f,-.06f,6.226f},{3.672f,.096f,.762f},.052f,white);
    m.bevel({-3.07f,-.113f,6.226f},{3.599f,.037f,.699f},.016f,mat(0x34684d,Enamel));
    lettering(m,{-3.218f,-.135f,6.24f},east,up,name,.299f,white,1.81f,.906f,3.01f,.008f);
    lettering(m,{-1.794f,-.136f,6.341f},east,up,"ST",.147f,white);
    for(float x:{-4.41f,-1.71f}){
        m.block({x,.031f,6.56f},{.047f,.193f,.708f},grey);
    }
    m.block({.282f,.097f,2.428f},{.281f,.547f,.524f},safety);
    m.block({.426f,.097f,2.428f},{.013f,.507f,.485f},black);
    for(int k=-2;k<=2;k++){
        float x=k*.042f;
        m.beam({.44f,.076f+x,2.401f},{.44f,.076f+x,2.592f-.033f*abs(k)},.033f,.028f,mat(0xe95522,Beacon));
    }
    m.oval({.441f,.079f,2.374f},{.011f,.121f,.099f},mat(0xf56c22,Beacon));
    m.bevel({.117f,-.128f,1.296f},{.163f,.116f,.337f},.013f,safety);
    m.pipe({.119f,-.174f,1.289f},{.119f,-.202f,1.289f},.056f,black,12);
}
void intersection(Mesh &m,float y,const string &name){
    auto f=m.place(roadFrame(y));
    const float z=streetLevel;
    m.plane({-95,0,z},east*115.9f,north*22.68f,tarmac);
    for(int d:{-1,1}) {
        float center=d*11.77f;
        for(int i=0;i<35;i++){
            float x=-.57f-1.056f*i;
            m.plane({x,center,z+.004f},east*.623f,north*4.13f,thermoplastic);
        }
        m.plane({d<0?-5.28f:-26.23f,d*15.5f,z+.004f},east*6.36f,north*.391f,thermoplastic);
        for(int i=0;i<3;i++){
            m.plane({d<0?cycleLane:-33.56f,d*(i*3.4f+1.4f),z+.003f},east*1.76f,north*1.73f,green);
        }
        for(float x:{.66f,westCurb-.641f})
            m.bevel({x,center,quay},{1.099f,3.48f,.019f},.004f,tactile);
        for(float x:{.088f,westCurb-.081f})
            m.block({x,d*19.104f,quay-.062f},{.196f,9.688f,.14f},curbRed);
        crossingSignal(m,{d>0?.93f:westCurb-.95f,15.06f*d,quay},d,name);
    }
    for(int j=-10;j<=10;j++){
        m.plane({-40.24f,1.029f*j,z+.004f},east*4.36f,north*.59f,thermoplastic);
    }
    for(int d:{-1,1}) {
        m.plane({-98,.131f*d,z+.009f},east*109.f,north*.104f,yellow);
        m.plane({-98,6.79f*d,z+.009f},east*109.f,north*.137f,thermoplastic);
    }
    m.plane({-43.516f,-3.329f,z+.009f},north*6.57f,east*.413f,thermoplastic);
}
// The pedestrian signal by the south end of Brannan is separate from the
// Brannan Street intersection. The mast arm overhangs the northbound lanes.
void wharfCrossing(Mesh &m) {
    auto local=m.place(Frame({0,crossingY,streetLevel}));
    const Mat steelBlue=mat(0x456a83,Enamel), housing=mat(0x363b3d,Enamel);
    for(float x:{-.981f,-2.761f,-4.54f,-6.32f,-8.08f,-23.71f,-25.49f,
                 -27.27f,-29.05f,-30.83f,-32.61f,-34.39f,-36.17f}){
        m.plane({x,0,.005f},east*.713f,north*3.13f,thermoplastic);
    }
    m.plane({-4.28f,-3.499f,.006f},east*8.22f,north*.343f,thermoplastic);
    m.plane({-29.96f,3.499f,.006f},east*13.761f,north*.343f,thermoplastic);
    for(int side:{1,-1}){
        auto facingRoad=m.place(spin({side>0?.474f:westCurb-.543f,2.79f*side,.155f},side>0?0:pi));
        m.lathe({},{{.225f,0},{.223f,.127f},{.171f,.164f},{.131f,2.11f},
                    {.107f,5.66f},{.139f,5.71f},{0,5.83f}},steelBlue,20,true);
        m.bend({0,0,4.32f},{-.897f,0,6.612f},{-2.827f,0,6.613f},.08f,steelBlue,18,10);
        m.pipe({-2.82f,0,6.613f},{-6.371f,0,6.613f},.075f,steelBlue);
        m.pipe({-6.11f,0,6.68f},{-6.11f,0,6.119f},.043f,housing);
        m.pipe({0,0,3.441f},{-.406f,0,3.441f},.041f,steelBlue);
        m.pipe({-.406f,0,3.441f},{-.406f,0,3.781f},.037f,steelBlue);
        signalHead(m,{-.406f,0,4.16f},true);
        signalHead(m,{-6.11f,0,5.693f},true);
        m.bevel({-.132f,-.395f,2.719f},{.343f,.544f,.592f},.038f,housing);
        m.bevel({-.311f,-.395f,2.719f},{.047f,.491f,.55f},.023f,black);
        auto hand=mat(0xff5726,Beacon);
        for(int i=-2;i<=2;i++) {
            V base{-.342f,-.395f+.045f*i,2.713f};
            m.pipe(base,base+up*(.163f-.017f*abs(i)),.016f,hand,7);
        }
        m.oval({-.341f,-.396f,2.666f},{.014f,.112f,.076f},hand,14);
        m.bevel({-.061f,-.132f,1.122f},{.177f,.122f,.346f},.017f,black);
        m.pipe({-.061f,-.201f,1.07f},{-.061f,-.223f,1.07f},.058f,grey);
        m.plane({-.061f,-.197f,1.215f},east*.118f,up*.093f,white);
        m.bevel({.33f,-2.83f,.011f},{1.19f,3.1f,.027f},.007f,mat(0xe4a248,WarningTile));
    }
    for(float x:{eastMedian-.345f,westMedian+.346f}){
        m.pipe({x,-2.04f,.111f},{x,-2.04f,4.261f},.084f,steelBlue);
        m.pipe({x,-2.04f,4.259f},{x,-2.04f,4.344f},.123f,steelBlue);
        m.bevel({x,-1.714f,2.77f},{.35f,.472f,.571f},.023f,housing);
    }
    V marker{.583f,5.66f,.155f};
    m.pipe(marker,marker+up*1.31f,.064f,red);
    m.pipe(marker+up*1.28f,marker+up*1.43f,.082f,red);
    m.ball(marker+up*1.412f,.079f,red);
    m.pipe(marker+up*.939f,marker+up*1.071f,.066f,white);
}
void parkingSign(Mesh &m,V p,bool limit) {
    auto f=m.place(spin(p,pi*.5f+.132f));
    m.pipe({},up*3.132f,.032f,grey,9);
    m.pipe({},up*.142f,.067f,castIron);
    auto plate=m.place(Frame(-north*.047f));
    m.bevel({0,0,2.736f},{.528f,.028f,.749f},.011f,grey);
    m.bevel({0,-.015f,2.736f},{.51f,.01f,.731f},.004f,white);
    if(limit) {
        lettering(m,{0,-.022f,2.984f},east,up,"SPEED",.076f,black);
        lettering(m,{0,-.022f,2.846f},east,up,"LIMIT",.073f,black);
        lettering(m,{0,-.022f,2.603f},east,up,"25",.222f,black,2.f);
    }else{
        m.plane({0,-.021f,2.948f},east*.486f,up*.262f,red);
        lettering(m,{0,-.022f,2.999f},east,up,"NO",.069f,white);
        lettering(m,{0,-.022f,2.887f},east,up,"PARKING",.063f,white);
        lettering(m,{0,-.022f,2.7f},east,up,"ANY TIME",.059f,red);
        m.block({0,-.021f,2.563f},{.363f,.004f,.031f},red);
        m.triangle({.207f,-.024f,2.563f},{.134f,-.024f,2.62f},{.134f,-.024f,2.51f},red);
    }
}
}
void port::signals(Mesh &m,const Frame &f,const string &name){
    auto pole=m.place(f);
    m.bevel(up*.188f,{.387f,.397f,.376f},.039f,pedestal);
    m.cone(up*.322f,up*5.527f,.118f,.068f,grey,14);
    for(float z:{.44f,2.322f,3.96f,5.077f,5.49f})m.pipe(up*z,up*(z+.066f),.129f,housings);
    m.pipe({-.408f,0,3.461f},{.334f,0,3.461f},.051f,black);
    signalHead(m,{-.389f,-.041f,3.381f},true);
    {
        auto cross=m.place(spin({.106f,.391f,3.39f},-pi*.5f));
        signalHead(m,{},false);
        m.bevel({0,-.089f,-1.053f},{.493f,.282f,.544f},.027f,black);
        V palm{0,-.239f,-1.097f};
        auto hand=mat(0xed521e,Beacon);
        m.oval(palm,{.096f,.018f,.089f},hand);
        for(int j=-2;j<=2;j++){
            V p=palm+east*(.041f*j);
            m.pipe(p,p+up*(.204f-.037f*abs(j)),.015f,hand,6);
        }
    }
    m.bevel({-.94f,-.028f,4.853f},{2.122f,.082f,.466f},.032f,white);
    m.bevel({-.94f,-.083f,4.853f},{2.067f,.061f,.413f},.027f,mat(0x20604b,Enamel));
    lettering(m,{-1.098f,-.12f,4.855f},east,up,name,.18f,cream,1.44f,.77f,2.46f,.006f);
    lettering(m,{-.241f,-.121f,4.927f},east,up,"ST",.083f,cream);
    m.bevel({0,-.117f,1.113f},{.128f,.136f,.313f},.014f,safety);
    m.pipe({0,-.178f,1.168f},{0,-.202f,1.168f},.046f,black);
}
void street(World &world){
    Mesh &m=world.set();
    roadBase(m);
    repairs(m);
    striping(m);
    intersection(m,brannan,"BRANNAN");
    for(auto cross:northCrossings)intersection(m,cross.station,cross.name);
    intersection(m,townsend,"TOWNSEND");
    intersection(m,secondStreet,"SECOND");
    intersection(m,thirdCrossing,"THIRD");
    wharfCrossing(m);
    for(float y:{-211.11f,-149.3f,-107.91f,32.611f,92.61f}){
        parkingSign(m,{.65f,y,quay},y<-200 || y==32.611f);
    }
}
