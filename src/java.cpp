#include "pier40.hpp"

void octopus(Mesh &m);
void cafePatio(Mesh &m);

namespace {
using namespace pier40;
const Mat clapboard=mat(0xf1f0ec,PaintedSiding),white=mat(0xf3f2ea,Enamel);
const Mat blue=mat(0x254886,Enamel),cobalt=mat(0x24427a,Enamel);
const Mat ink=mat(0x191b20),ivory=mat(0xede7d7,Letter),sign=mat(0x203768,Letter);
const Mat steel=mat(0x9098a5,Galvanized),zinc=mat(0xb9bec0,Metal),brass=mat(0xc1a15a,Brass);
const Mat shade=mat(0x46443f,CarTrim),light=mat(0xe4d6b5,Glass),tin=mat(0xacb1b5,Galvanized);
const Mat green=mat(0x588336,Foliage),red=mat(0xb5292a,Enamel),orange=mat(0xe56329,Enamel);
const Mat granite=mat(0x959493,Aggregate),rubber=mat(0x323337,Rubber);

void siding(Mesh &m,float start,float end,float height){
    float width=end-start,x=.5f*(end+start);
    m.block({x,.097f,height*.5f},{width,.156f,height},shade);
    Seed s(U(169374+start*13));
    int rows=roundf(height/.178f);
    float step=height/rows;
    for(int i=0;i<rows;i++){
        float z=i*step;
        Mat paint=tint(clapboard,s.range(.96f,1.025f)*(i==0?.73f:1.f));
        m.bevel({x,.013f,z+step*.5f},{width,.025f,step-.0025f},.0031f,paint);
        m.plane({x,.006f,z},east*width,up*.007f,mat(0xbdb5ac));
    }
    m.block({x,-.008f,.081f},{width,.063f,.16f},tint(granite,.76f));
    m.bevel({x,-.012f,.174f},{width,.061f,.022f},.004f,zinc);
}

// Two white double-hung sashes in a single dark blue casing.
void sash(Mesh &m,float x,float width){
    auto window=m.place(Frame({x,0,1.816f}));
    m.block({0,-.043f,0},{width,.125f,1.656f},shade);
    for(int i:{-1,1}){
        m.bevel({i*(width*.5f-.079f),-.084f,0},{.158f,.16f,1.732f},.007f,cobalt);
        float lintel=i*.804f;
        m.bevel({0,-.114f,lintel},{width+.019f,.139f,.164f},.006f,blue);
        float middle=(width-.228f)*.25f*i;
        for(int part:{-1,1}){
            float depth=part>0?-.137f:-.113f;
            V pane{middle,depth,part*.343f};
            m.plane(pane,east*(width*.5f-.245f),up*.614f,part<0?mat(0x26372a,CafeGlass):mat(0x111c1e,CafeGlass));
            for(int k:{-1,1}){
                m.block(pane+V(k*(width*.25f-.113f),-.009f,0),{.053f,.061f,.694f},white);
                m.block(pane+V(0,-.009f,k*.322f),{width*.5f-.196f,.062f,.053f},white);
            }
        }
    }
    // Small vinyl decals on the inside of the two panes. Leave the
    // upper part of each light clear for the reflections of the trees.
    if(x>7) {
        Mat vinyl=mat(0xe4c581,Letter);
        for(int side:{-1,1}){
            V badge{side*(width-.228f)*.25f,-.146f,.31f};
            m.ring(badge,north,.147f,.005f,vinyl,34,4);
            lettering(m,badge-north*.007f,east,up,side>0?"SF":"40",.094f,ivory,1.42f);
            lettering(m,badge+V(0,-.007f,-.248f),east,up,side>0?"BALL CLUB":"PIER",.049f,ivory,1.26f);
        }
    }
    m.bevel({0,-.095f,0},{.105f,.167f,1.496f},.004f,cobalt);
    m.bevel({0,-.142f,-.889f},{width+.071f,.201f,.054f},.006f,blue);
    m.plane({0,-.177f,-.001f},east*.054f,up*1.417f,tint(blue,.87f));
}

void cage(Mesh &m,V p) {
    m.pipe(p,p-north*.108f,.091f,steel,16);
    V cap=p-north*.116f;
    m.lathe(cap,{{.101f,.006f},{.091f,.043f},{.059f,.051f},{0,.058f}},zinc,16);
    m.oval(cap-up*.079f,{.069f,.069f,.094f},light,12);
    for(float d:{.05f,.129f})m.ring(cap-up*d,up,.077f,.006f,shade,14,5);
    for(int k=0;k<7;k++){
        V a=cap+bearing(k*tau/7)*.079f;
        m.bend(a,a-up*.247f,cap-up*.183f,.0041f,shade,7,4);
    }
}

void menu(Mesh &m) {
    V p{5.816f,-.052f,1.756f};
    m.bevel(p,{3.143f,.14f,1.825f},.009f,blue);
    m.bevel(p-north*.083f,{2.912f,.077f,1.612f},.014f,white);
    m.bevel(p-north*.146f,{2.828f,.073f,1.528f},.006f,ink);
    const char *title[]={"$10 HOT DOG & BEER","WELL SHOT $5","ORDER TO GO"};
    for(int j=0;j<3;j++){
        V center=p+V(j==1?.686f:-.689f,-.152f,j<2?.35f:-.357f);
        m.block(center,{1.31f,.071f,.619f},j?cobalt:orange);
        lettering(m,center+V(0,-.054f,.06f),east,up,title[j],j==0?.101f:.128f,ivory,1.551f,.686f,2.27f);
        lettering(m,center+V(.066f,-.054f,-.162f),east,up,j==2?"BURGERS  FRIES  DRINKS":"PLUS TAX / TIP",
                  .054f,j==0?blue:orange,1.53f,.881f);
        for(int d:{-1,1})for(int e:{-1,1})
            m.pipe(center+V(.607f*d,-.036f,.268f*e),center+V(.607f*d,-.048f,.268f*e),.021f,zinc,7);
    }
    for(float x:{4.788f,6.857f}) {
        V base{x,0,2.936f};
        m.pipe(base,base-north*.061f,.081f,tin);
        V cap=base+V(0,-.426f,.018f);
        m.bend(base-north*.039f,base+V(0,-.162f,.428f),cap,.021f,steel,13,6);
        m.lathe(cap,{{.166f,-.157f},{.162f,-.128f},{.066f,-.037f},
                     {.052f,.016f},{.044f,.041f},{0,.043f}},tin,21,true);
        m.oval(cap-up*.147f,{.118f,.118f,.031f},light);
    }
}

void tub(Mesh &m,float x,float length,Seed &s){
    auto base=m.place(Frame({x,-.482f,0}));
    float a=length*.5f-.242f;
    auto outline=[&](float t,float r,float h){
        float angle=t*tau;
        return V(cosf(angle)*r+(cosf(angle)>0?a:-a),sinf(angle)*r,h);
    };
    m.patch(40,5,tin,[&](float u,float v){return outline(u,.218f+.027f*v,.054f+v*.46f);});
    for(float z:{.058f,.161f,.449f,.515f}){
        float radius=.218f+.061f*z;
        for(int j=0;j<40;j++)
            m.pipe(outline(j/40.f,radius,z),outline((j+1)/40.f,radius,z),z>.5f?.018f:.012f,zinc,6,false);
    }
    for(int d:{-1,1}){
        m.block({a*d,0,.029f},{.156f,.334f,.061f},shade);
        m.pipe({a*d,0,.364f},{a*d,0,.486f},.231f,mat(0x3d3528,Earth),18);
        m.bend({d*(a+.219f),-.08f,.384f},{d*(a+.37f),0,.345f},{d*(a+.219f),.08f,.384f},.01f,steel,8,5);
    }
    m.block({0,0,.313f},{a*2,.416f,.344f},mat(0x453831,Earth));
    for(int i=0;i<5;i++){
        V crown{mix(-a,a,i*.25f),s.around(.131f),s.range(.483f,.598f)};
        Mat col=tint(green,s.range(.53f,1.18f));
        m.oval(crown,{.129f,.123f,.109f},col,9,5);
        for(int k=0;k<38;k++){
            V stem=crown+up*s.around(.047f);
            V tip=stem+s.circle()*s.range(.082f,.219f)+up*s.range(-.061f,.233f);
            V side=unit(cross(tip-stem,up))*s.range(.021f,.053f);
            V mid=mix(stem,tip,.576f)+up*.033f;
            m.face(stem,mid+side,tip,mid-side,tint(col,s.range(.7f,1.47f)));
        }
    }
}

void door(Mesh &m){
    auto frame=m.place(Frame({2.873f,0,0}));
    for(int d:{-1,1}){
        m.block({.577f*d,.186f,1.131f},{.126f,.673f,2.334f},blue);
        m.bevel({.603f*d,-.139f,1.13f},{.157f,.076f,2.281f},.008f,cobalt);
    }
    m.bevel({0,.232f,2.279f},{1.351f,.729f,.123f},.006f,cobalt);
    m.block({0,.55f,1.102f},{1.13f,.105f,2.203f},shade);
    m.plane({0,.492f,1.311f},east*.91f,up*1.656f,mat(0x172529,StoreGlass));
    m.bevel({0,.459f,.287f},{1,.064f,.367f},.009f,steel);
    m.pipe({.327f,.411f,.981f},{.327f,.411f,1.398f},.029f,zinc);
    for(float z:{1.009f,1.374f})m.pipe({.327f,.411f,z},{.327f,.504f,z},.019f,zinc);
    m.block({0,.147f,.056f},{1.379f,1.287f,.109f},granite);
    m.beam({0,-1.268f,.02f},{0,-.387f,.093f},1.344f,.044f,granite);
    m.beam({-.894f,-.855f,2.332f},{.885f,-.855f,2.332f},.126f,.239f,blue);
    m.beam({0,-.878f,2.445f},{0,.086f,2.721f},1.814f,.059f,cobalt);
    for(int d:{-1,1})
        m.triangle({.891f*d,-.908f,2.417f},{.891f*d,.039f,2.228f},{.891f*d,.039f,2.737f},blue);
    lettering(m,{0,-.926f,2.347f},east,up,"FRANKIE'S",.128f,ivory,1.711f,1.158f);
    m.bevel({.91f,-.033f,1.518f},{.383f,.076f,.202f},.011f,brass);
    lettering(m,{.91f,-.075f,1.521f},east,up,"OPEN",.056f,ink);
}

void fascia(Mesh &m){
    m.block({entryLength*.5f,-.082f,3.554f},{entryLength+.16f,.251f,.739f},clapboard);
    for(float z:{3.178f,3.938f})m.bevel({entryLength*.5f,-.109f,z},{entryLength+.178f,.269f,.039f},.006f,white);
    auto frame=m.place(Frame({3.661f,-.218f,3.561f}));
    m.bevel({0,-.008f,0},{3.226f,.053f,.732f},.022f,clapboard);
    for(int d:{-1,1}){
        m.block({0,-.044f,d*.329f},{2.938f,.012f,.017f},sign);
        m.block({d*1.553f,-.044f,0},{.017f,.012f,.447f},sign);
        for(int e:{-1,1})m.beam({1.463f*d,-.044f,.329f*e},{d*1.553f,-.044f,.219f*e},.012f,.018f,sign);
    }
    lettering(m,{0,-.057f,.242f},east,up,"SAN FRANCISCO",.059f,sign,1.26f,.825f);
    lettering(m,{0,-.104f,.016f},east,up,"FRANKIE'S",.285f,sign,1.43f,1.158f,3.271f,.026f);
    lettering(m,{0,-.065f,-.221f},east,up,"JAVA HOUSE",.126f,sign,1.578f,1.227f);
}

void bar(Mesh &m,Seed &s){
    auto face=m.place(barWall());
    siding(m,0,barLength,3.317f);
    m.block({barLength*.5f,-.053f,3.334f},{barLength+.207f,.201f,.174f},cobalt);
    m.bevel({barLength*.5f,-.065f,3.441f},{barLength+.229f,.242f,.043f},.009f,blue);
    for(float x:{.036f,barLength-.028f})m.block({x,-.05f,1.682f},{.146f,.163f,3.39f},cobalt);
    for(int j=0;j<=16;j++) {
        V p{j*barLength/16,-.15f,3.337f};
        m.pipe(p,p-north*.015f,.019f,tint(steel,.788f),7);
    }
    octopus(m);
    sash(m,5.778f,1.846f);
    sash(m,8.071f,1.849f);
    for(float x:{4.082f,6.949f,9.82f})cage(m,{x,-.015f,2.918f});
    lettering(m,{9.577f,-.127f,2.123f},east,up,"BAR",.461f,shade,2.051f,.83f,2.241f,.121f);
    lettering(m,{9.577f,-.147f,2.123f},east,up,"BAR",.461f,mat(0xad9f79,Galvanized),1.894f,.83f,2.241f,.037f);
    m.bevel({9.986f,-.094f,1.312f},{.399f,.177f,.619f},.012f,tin);
    m.pipe({10,-.13f,1.341f},{10,-.263f,1.341f},.109f,zinc);
    m.pipe({10,-.263f,1.341f},{10,-.28f,1.341f},.087f,ivory);
    m.pipe({10.041f,-.079f,.111f},{10.041f,-.079f,1.261f},.031f,steel);
    tub(m,9.419f,1.361f,s);
    // Service wall and kitchen hatch on the north patio.
    auto side=m.place(spin({0,7.43f,0},-pi*.5f));
    siding(m,.023f,7.43f,2.997f);
    m.block({3.698f,-.041f,3.034f},{7.558f,.166f,.171f},cobalt);
    m.bevel({6.314f,-.052f,1.111f},{1.134f,.107f,2.227f},.009f,cobalt);
    m.bevel({6.314f,-.115f,1.124f},{.958f,.036f,2.145f},.005f,blue);
    m.ball({5.945f,-.19f,1.077f},.044f,brass,9);
    // The north wall steps out around the shuttered kitchen pass.
    m.block({3.363f,-.21f,1.443f},{3.395f,.423f,2.889f},clapboard);
    m.bevel({3.363f,-.215f,2.91f},{3.496f,.528f,.112f},.012f,blue);
    for(int side:{-1,1}){
        float edge=3.363f+side*1.661f;
        m.bevel({edge,-.424f,1.43f},{.099f,.107f,2.863f},.008f,cobalt);
    }
    m.block({3.344f,-.432f,1.766f},{2.018f,.063f,1.276f},shade);
    for(int side:{-1,1}){
        float center=3.344f+side*.501f;
        m.bevel({center,-.476f,1.766f},{.992f,.068f,1.249f},.009f,clapboard);
        m.bevel({center,-.519f,1.766f},{.89f,.022f,1.152f},.006f,tint(clapboard,.952f));
        for(int h:{-1,1}){
            V hinge{center+side*.487f,-.541f,1.766f+.396f*h};
            m.block(hinge,{.108f,.021f,.046f},steel);
            m.pipe(hinge-up*.041f,hinge+up*.041f,.012f,tin);
        }
    }
    m.bevel({3.327f,-.539f,1.698f},{.131f,.041f,.074f},.007f,shade);
    m.bevel({3.341f,-.569f,1.644f},{.057f,.044f,.092f},.008f,brass);
    m.bevel({3.344f,-.618f,1.063f},{2.562f,.468f,.082f},.013f,mat(0x64442e,WeatheredBench));
    m.bend({5.371f,-.041f,.112f},{5.371f,-.061f,2.787f},{5.332f,-.478f,2.783f},.019f,tin,16);
    cage(m,{1.92f,-.462f,2.706f});
    cage(m,{6.314f,-.019f,2.63f});
    for(float x:{.097f,7.395f})m.block({x,-.029f,1.535f},{.142f,.195f,3.03f},blue);
}

void entry(Mesh &m,Seed &s){
    auto face=m.place(entryWall());
    siding(m,0,2.293f,3.292f);
    siding(m,3.451f,entryLength,3.292f);
    m.block({2.873f,.069f,2.763f},{1.178f,.141f,.974f},clapboard);
    m.block({entryLength-.036f,-.054f,1.661f},{.153f,.16f,3.402f},cobalt);
    sash(m,1.069f,1.844f);
    door(m);
    fascia(m);
    menu(m);
    for(float x:{.543f,1.926f,3.834f})cage(m,{x,-.024f,2.865f});
    tub(m,.517f,1.002f,s);
    tub(m,1.692f,1.018f,s);
    tub(m,4.223f,1.146f,s);
    tub(m,5.941f,1.627f,s);
    auto corner=m.place(spin({entryLength,0,0},pi*.5f));
    siding(m,.018f,5.798f,3.298f);
    for(float x:{1.353f,3.52f})sash(m,x,1.839f);
    m.block({2.885f,-.051f,3.564f},{5.99f,.276f,.757f},clapboard);
    lettering(m,{2.88f,-.205f,3.567f},east,up,"JAVA HOUSE",.289f,sign,1.901f,1.097f,2.67f,.026f);
}

void roof(Mesh &m){
    Frame front=barWall(),end=entryWall();
    V a=front.p,b=end.p,c=end.point({entryLength,0,0});
    V d=end.point({entryLength,5.772f,0}),e=end.point({-.79f,6.34f,0}),f=front.point({0,7.397f,0});
    m.polygon({a+front.x*.146f+front.y*.143f,b+front.y*.124f,e,f+front.x*.111f},up*3.014f,clapboard,steel);
    m.polygon({b+end.y*.884f,c+end.y*.884f-end.x*.14f,d-end.x*.14f,e},up*3.197f,clapboard,steel);
    m.beam(f+up*3.049f,e+up*3.049f,.215f,.181f,blue);
    m.beam(e+up*3.107f,d+up*3.107f,.218f,.216f,cobalt);
    // Exhaust cowl, tank and service conduits just above the parapet.
    auto top=m.place(front);
    for(float x:{.946f,4.074f,5.42f}){
        V p{x,4.154f,2.974f};
        m.lathe(p,{{.126f,.001f},{.126f,.434f},{.176f,.487f},{.197f,.577f},{.128f,.586f},{0,.591f}},tin,16);
    }
    m.bevel({2.918f,4.948f,3.267f},{1.739f,1.517f,.486f},.029f,steel);
    for(int i=0;i<8;i++)m.block({2.047f,4.949f,3.12f+i*.043f},{.025f,1.341f,.017f},shade);
    // The cylindrical exhaust is over the kitchen behind the menu sign.
    V relative=end.point({5.436f,1.418f,3.174f})-front.p;
    V p{dot(relative,front.x),dot(relative,front.y),relative.z};
    m.pipe(p,p+up*1.657f,.558f,tin,36);
    for(int i=0;i<12;i++) {
        V seam=p+bearing(tau*i/12)*.556f;
        m.pipe(seam+up*.775f,seam+up*1.628f,.006f,steel,5);
        for(float z:{.846f,1.544f})m.ball(seam+up*z,.014f,shade,6);
    }
    for(float z:{.79f,1.397f,1.612f,1.65f})m.ring(p+up*z,up,.563f,.021f,zinc,32,5);
    m.cone(p+up*1.65f,p+up*1.715f,.566f,.419f,steel,24);
    m.pipe(p+up*1.715f,p+up*1.74f,.434f,tin,24);
    m.pipe({2.578f,5.176f,2.89f},{2.578f,5.176f,6.08f},.024f,zinc);
    m.ball({2.578f,5.176f,6.08f},.047f,brass,10);
}
}

void javaHouse(Mesh &m){
    Seed s(241435);
    roof(m);
    bar(m,s);
    entry(m,s);
    cafePatio(m);
}
