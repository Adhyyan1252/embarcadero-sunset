#include "market.hpp"

namespace waterfront {
namespace {
constexpr float lintel=5.756f;
constexpr float wingHead=14.62f;
constexpr float pavilionHeight=18.56f;
const Mat oldBrass=mat(0x8f734a,Brass);
const Mat door=mat(0x344047,EntranceGlass);
const Mat galleryPane=mat(0x424e51,StopGlass);
const Mat lamp=mat(0xffcf87,Light);
const Mat patina=mat(0x455656,Metal);
const Mat dark=mat(0x1c2021,Panel);

// Iron glazing bars are clipped to the head instead of ending in the masonry.
void fanlight(Mesh &m,V p,float r,bool lattice){
    auto f=m.place(Frame(p));
    constexpr int n=32;
    for(int i=0;i<n;i++){
        V a{r*cosf(i*pi/n),0,r*sinf(i*pi/n)};
        V b{r*cosf((i+1)*pi/n),0,r*sinf((i+1)*pi/n)};
        m.triangle({},a,b,p.z>10.f&&p.z<11.f?galleryPane:glass);
        m.beam(a,b,.069f,.177f,transom,north);
    }
    if(lattice){
        int cols=r>2.85f?5:3;
        float dx=r/(.5f+cols);
        for(int j=-cols;j<=cols;j++){
            float x=dx*j;
            float height=sqrtf(r*r-x*x);
            m.block({x,-.036f,height*.5f},{.049f,.086f,height},sash);
        }
        for(int j=1;j<=cols;j++){
            float z=dx*j;
            m.block({0,-.031f,z},{2*sqrtf(r*r-z*z),.074f,.046f},sash);
        }
        for(int s:{-1,1})for(int j=-cols;j<=2*cols;j++){
            // In the plane of the glass z = s*x + b.
            float b=dx*j;
            if(abs(b)>1.414f*r)continue;
            float disc=.5f*sqrtf(max(0.f,2*r*r-b*b));
            float mid=-.5f*b*s;
            float lo=mid-disc,hi=mid+disc;
            if(s>0)lo=max(lo,-b);else hi=min(hi,b);
            if(hi<=lo)continue;
            m.beam({lo,-.064f,lo*s+b},{hi,-.064f,hi*s+b},.024f,.018f,sash,north);
        }
    } else {
        // The three broad fanlights at the south end have a second,
        // smaller semicircle over the double doors and five radial bars.
        float inner=r*.438f;
        for(int i=0;i<n;i++){
            auto edge=[&](int j){return V(inner*cosf(j*pi/n),-.081f,inner*sinf(j*pi/n));};
            m.beam(edge(i),edge(i+1),.111f,.16f,sash,north);
        }
        for(int j=1;j<6;j++){
            float a=pi*j/6;
            V d{cosf(a),0,sinf(a)};
            m.beam(d*inner-north*.071f,d*r-north*.071f,.116f,.174f,sash,north);
        }
        m.block({0,-.053f,.5f*inner},{.049f,.106f,inner},transom);
    }
    m.block({0,-.038f,0},{r*2,.193f,.119f},sash);
}

void triplet(Mesh &m,float r,float sill,float spring,float y,bool wide) {
    float span=spring-sill;
    bool upstairs=spring>10 && spring<11 && y<.6f;
    int count=wide?7:3;
    float w=2*r/count;
    for(int i=0;i<count;i++){
        float x=(i+.5f-count/2.f)*w;
        auto frame=m.place(Frame({x,y,sill}));
        float clear=wide?span:span*.648f;
        m.plane(up*clear*.5f,east*w,up*clear,upstairs?galleryPane:glass);
        m.block({0,-.016f,clear*.55f},{w,.088f,.039f},transom);
        m.block({0,-.034f,clear},{w,.18f,.119f},sash);
        if(!wide){
            m.plane({0,-.009f,(span+clear)/2},east*w,up*(span-clear),spandrel);
            m.block({0,-.073f,clear-.491f},{w,.041f,.024f},transom);
            for(int k:{-1,1})
                m.block({k*w*.423f,-.039f,clear*.5f},{.038f,.054f,clear},transom);
        }
        m.block({w*.5f,-.055f,span*.5f},{.094f,.169f,span},sash);
        if(upstairs){
            m.block({w*.5f,-.151f,span*.5f},{.047f,.064f,span},trim);
            m.block({w*.5f,-.14f,span-.13f},{.162f,.226f,.17f},sash);
            m.block({w*.5f,-.14f,.113f},{.168f,.244f,.229f},sash);
            m.block({0,-.091f,clear-.111f},{w,.131f,.071f},bronze);
            m.block({0,-.134f,clear+.081f},{w,.158f,.046f},trim);
        }
    }
    m.block({-r,y-.055f,(spring+sill)/2},{.093f,.172f,span},sash);
    m.block({0,-.053f,sill-.026f},{r*2+.195f,.299f,.162f},trim);
}

void cornice(Mesh &m,float w,float z,float depth){
    auto local=m.place(Frame({0,0,z}));
    auto band=[&](float y,float h,float d,Mat material) {
        m.block({0,.5f*(depth-y),h},{w,depth+y,d},material);
    };
    band(.076f,-.656f,.733f,sandstone);
    band(.208f,-.384f,.097f,trim);
    band(.423f,-.16f,.121f,ashlar);
    band(.603f,-.063f,.103f,trim);
    band(.681f,.037f,.098f,ashlar);
    int n=roundf(w/.198f);
    for(int i=0;i<n;i++)
        m.block({(i+.5f)*w/n-w*.5f,-.226f,-.265f},{.107f,.228f,.147f},trim);
}

void shopfront(Mesh &m,float w,bool entrance) {
    m.block({0,.091f,2.22f},{w,.175f,4.44f},dark);
    int n=2*int(w/1.84f);
    float span=(w-.306f)/n;
    for(int i=0;i<n;i++){
        float x=span*(i+.5f-n*.5f);
        bool leaf=entrance&&abs(x)<span;
        m.plane({x,-.098f,1.42f},east*span,up*2.664f,door);
        m.block({x+span*.5f,-.11f,1.53f},{.073f,.131f,2.845f},bronze);
        m.plane({x,-.097f,3.415f},east*span,up*1.236f,glass);
        m.block({x+span*.5f,-.101f,3.43f},{.039f,.153f,1.26f},bronze);
        if(leaf){
            V p{.13f*(x<0?-1.f:1.f),-.241f,.946f};
            m.pipe(p,p+up*.739f,.026f,oldBrass);
            m.block({x,-.16f,.16f},{span,.112f,.24f},bronze);
        }
    }
    for(float z:{.048f,2.781f,4.018f})m.block({0,-.108f,z},{w,.14f,.12f},bronze);
    for(int s:{-1,1})m.block({s*w*.485f,-.253f,2.31f},{.217f,.767f,4.62f},base);
    m.block({0,.116f,4.83f},{w,1.184f,1.55f},sandstone);
}
void pendant(Mesh &m,V ceiling,float drop){
    V bottom=ceiling-up*drop;
    m.pipe(ceiling,bottom,.014f,bronze,6);
    m.lathe(bottom,{{.112f,.027f},{.241f,-.061f},{.231f,-.104f},{.149f,-.151f}},bronze,14);
    m.oval(bottom-up*.222f,{.162f,.162f,.206f},lamp,14);
}

// Structure behind the upstairs gallery glazing. The trusses and pendant
// fixtures move relative to the glazing bars as the view becomes oblique.
void gallery(Mesh &m,float width,float height,Seed &r){
    constexpr float depth=3.85f;
    const Mat timber=mat(0x644635,Wood);
    const Mat iron=mat(0x454949,Metal);
    float half=.5f*width;
    m.block({0,depth,9.13f},{width,.126f,8.26f},tint(timber,r.range(.69f,1.21f)));
    m.block({0,2.12f,height},{width,3.77f,.124f},timber);
    m.block({half-.112f,1.839f,9.372f},{.188f,2.569f,7.654f},iron);
    for(int i=0;i<6;i++){
        float x=width*((i+.5f)/6-.5f);
        m.block({x,3.718f,8.49f},{.086f,.16f,6.47f},iron);
        m.block({x,2.154f,height-.108f},{.119f,3.47f,.173f},tint(timber,1.74f));
    }
    for(float y:{1.079f,3.16f}){
        float base=height-1.12f;
        m.block({0,y,base},{width,.114f,.114f},iron);
        for(int i=0;i<8;i++){
            V a{-half+width*i/8,y,base+(i%2)*.963f};
            V b{-half+width*(i+1)/8,y,base+(1-i%2)*.963f};
            m.beam(a,b,.051f,.063f,iron,north);
        }
    }
    if(r.chance(.72f)){
        int n=r.chance(.42f)?2:1;
        float drop=r.range(2.66f,4.31f);
        for(int i=0;i<n;i++){
            float x=width*((i+.5f)/n-.5f)+r.around(.367f);
            pendant(m,{x,r.range(1.57f,2.96f),height-.112f},drop);
        }
        m.block({r.around(.621f),2.89f,height-.297f},
                {r.range(1.33f,2.74f),.112f,.079f},mat(0xffbf79,Light));
    }
}

void wingBay(Mesh &m,bool open,bool south,bool glazed=false) {
    float w=arcadePitch;
    if(open) {
        archBay(m,w,1.815f,glazed?0:-1,3.136f,lintel,1.166f,sandstone,false);
        if(glazed) {
            for(int j=-1;j<2;j++)
                m.block({j*1.204f,.786f,1.116f},{1.077f,.069f,2.187f},mat(0x59666b,StoreGlass));
            for(float y:{.664f,.804f}){
                m.block({0,y,.172f},{3.62f,.137f,.346f},bronze);
                m.block({0,y,2.251f},{3.624f,.156f,.09f},bronze);
                for(float x:{-1.735f,-.596f,.596f,1.735f})
                    m.block({x,y,1.573f},{.085f,.105f,3.14f},bronze);
            }
        }
        for(int s:{-1,1}){
            float x=s*(w*.25f+.906f);
            m.block({x,.49f,.22f},{w*.5f-1.728f,1.301f,.464f},base);
            m.block({x,.491f,3.13f},{w*.5f-1.692f,1.347f,.134f},trim);
            for(int j=0;j<5;j++)
                m.plane({x,-.004f,.521f+j*.523f},east*(w/2-1.819f),up*.011f,base);
        }
    } else {
        for(int s:{-1,1})m.block({s*(w*.5f-.15f),.594f,2.87f},{.31f,1.195f,5.76f},ashlar);
        m.block({0,.517f,5.211f},{w,1.131f,1.106f},sandstone);
    }
    m.block({0,4.207f,5.63f},{w,6.591f,.249f},ashlar);
    m.block({0,-.031f,lintel-.059f},{w,.406f,.206f},trim);
    m.block({0,.052f,6.081f},{w,1.044f,.683f},sandstone);
    archBay(m,w,1.823f,6.429f,10.681f,13.695f,.482f,sandstone,south);
    m.block({0,.104f,10.677f},{w,.493f,.146f},trim);
    // Caps on the piers continue across the blind panel below each fanlight.
    for(int side:{-1,1}){
        float x=side*(w*.25f+.919f);
        m.block({x,-.041f,10.553f},{w*.5f-1.741f,.397f,.091f},ashlar);
        m.block({x,-.109f,10.632f},{w*.5f-1.667f,.418f,.117f},trim);
        m.block({x,-.041f,6.498f},{w*.5f-1.721f,.343f,.159f},trim);
        for(int j=1;j<=6;j++)
            m.block({x,-.01f,6.549f+.557f*j},{w*.5f-1.854f,.029f,.012f},base);
    }
    m.block({0,-.446f,6.286f},{w,.149f,.134f},ashlar);
    m.block({0,-.458f,6.394f},{w,.219f,.089f},trim);
    cornice(m,w,wingHead,1.93f);
    {
        auto frame=m.place(Frame({0,7.394f,0}));
        shopfront(m,w,open);
    }
    pendant(m,{0,3.974f,5.519f},1.741f);
    for(int s:{-1,1})m.block({s*(w*.5f-.188f),6.176f,2.78f},{.369f,1.59f,5.519f},ashlar);
}

// A pair of freestanding Corinthian columns over a rusticated plinth.
void pairOfColumns(Mesh &m,int corner){
    m.block({0,-.231f,.242f},{2.526f,2.377f,.564f},base);
    m.bevel({0,-.204f,2.05f},{2.317f,2.198f,3.119f},.033f,ashlar);
    m.block({0,-.229f,.591f},{2.407f,2.286f,.146f},trim);
    m.block({0,-.21f,.697f},{2.357f,2.221f,.072f},sandstone);
    m.block({0,-.22f,3.299f},{2.396f,2.283f,.139f},sandstone);
    m.block({0,-.25f,3.904f},{2.61f,2.71f,.147f},sandstone);
    for(int sign:{-1,1}){
        V p{.993f*sign,-1.368f,3.879f};
        m.pipe(p,p+V(0,-.218f,.077f),.042f,black,10);
        m.bevel(p+V(0,-.219f,.095f),{.144f,.162f,.09f},.019f,bronze);
    }
    m.block({0,-.239f,3.65f},{2.436f,2.347f,.184f},trim);
    m.block({0,-.186f,3.807f},{2.533f,2.564f,.136f},sandstone);
    m.block({0,-.172f,4.058f},{2.772f,2.858f,.214f},trim);
    for(int s:{-1,1}){
        V basePosition{s*.637f,-.897f,4.11f};
        m.block(basePosition+up*.13f,{1.195f,1.193f,.29f},sandstone);
        if(s==corner) {
            m.block(basePosition+up*5.989f,{.993f,1.021f,11.696f},sandstone);
            for(float z:{.372f,10.912f,11.18f,11.691f})
                m.block(basePosition+up*z,{1.16f,1.273f,.142f},trim);
            m.block(basePosition+up*11.911f,{1.373f,1.497f,.26f},trim);
            continue;
        }
        m.lathe(basePosition,{{.57f,.228f},{.578f,.328f},{.492f,.354f},{.521f,.442f},
                        {.496f,.527f},{.463f,.558f},{.446f,2.462f},{.393f,10.816f},
                        {.441f,10.887f},{.45f,11.05f},{.578f,11.673f},
                        {.721f,11.781f},{.733f,11.857f}},trim,28,true);
        for(int j=1;j<8;j++)
            m.ring(basePosition+up*(.71f+j*1.26f),up,.46f-j*.0082f,.0051f,ashlar,28,5);
        for(int i=0;i<12;i++){
            auto leaf=m.place(spin(basePosition,i*tau/12));
            float h=11.184f+.229f*(i%2);
            m.oval({0,-.472f,h},{.108f,.196f,.304f},sandstone,8);
            m.oval({0,-.581f,h+.199f},{.16f,.161f,.147f},trim,8);
        }
        m.block(basePosition+up*11.941f,{1.364f,1.427f,.211f},sandstone);
    }
    // Carved tablets in the die blocks at pedestrian height.
    if(corner){
        m.bevel({0,-1.309f,1.907f},{1.983f,.049f,1.837f},.019f,trim);
        m.block({0,-1.337f,1.907f},{1.91f,.021f,1.76f},sandstone);
        lettering(m,{0,-1.355f,2.624f},east,up,"FERRY BUILDING",.126f,ashlar,1.262f,.792f,3.3f,.009f);
        for(int j=0;j<18;j++)
            m.plane({0,-1.349f,2.32f-.059f*j},east*(1.499f-.127f*cosf(j*5.62f)),up*.014f,tint(ashlar,1.049f));
    }else{
        m.bevel({0,-1.329f,1.835f},{.626f,.077f,.392f},.027f,bronze);
        m.block({0,-1.372f,1.835f},{.576f,.012f,.349f},patina);
        lettering(m,{0,-1.381f,1.926f},east,up,"SAN FRANCISCO",.033f,oldBrass,1.36f);
        lettering(m,{0,-1.381f,1.842f},east,up,"FERRY BUILDING",.04f,oldBrass);
        lettering(m,{0,-1.381f,1.762f},east,up,"1898",.038f,oldBrass);
    }
    m.block({0,-.635f,16.696f},{2.707f,2.441f,1.225f},sandstone);
    m.block({0,-.582f,17.406f},{2.811f,2.694f,.256f},trim);
    m.block({0,-.502f,17.952f},{2.936f,3.05f,.872f},sandstone);
    m.block({0,-.536f,18.499f},{3.177f,3.358f,.237f},trim);
}
void marketDirectory(Mesh &m,V p) {
    auto local=m.place(Frame(p));
    m.bevel({},{.826f,.118f,1.437f},.032f,bronze);
    m.block(-north*.062f,{.752f,.014f,1.374f},trim);
    lettering(m,{0,-.079f,.563f},east,up,"MARKETPLACE",.064f,patina);
    m.block({-.255f,-.084f,-.026f},{.072f,.016f,.961f},mat(0x457277,Matte));
    for(int j=0;j<15;j++) {
        float w=.273f+.128f*random01(j*279);
        m.plane({-.161f+w*.5f,-.089f,.396f-j*.061f},east*w,up*.018f,bronze);
    }
}
// The opening under the tower looks along a short tiled vestibule, then
// across the main concourse. The camera sees the same aisle through the
// fixed sidelights as through the two open door leaves.
void marketAisle(Mesh &m){
    const Mat oak=mat(0x956039,Timber), walnut=mat(0x563c2c,Timber);
    const Mat terrazzo=mat(0xae9e87,Granite),border=mat(0x474542,Granite);
    const Mat chalk=mat(0xdfd6be,Panel),enamel=mat(0x304544,Enamel);
    const Mat shade=mat(0x234743,Metal),milkGlass=mat(0xffefd1,Light);
    Seed seed(47177);
    m.block({0,7.37f,.012f},{8.4f,15.21f,.062f},terrazzo);
    for(float y:{.341f,7.454f,7.649f,10.939f})
        m.plane({0,y,.045f},east*8.36f,north*.096f,border);
    for(int s:{-1,1}) {
        for(float x:{1.485f,1.699f})
            m.plane({x*s,3.843f,.044f},east*.069f,north*7.25f,border);
        // Oak-faced pastry case with three differently stocked shelves.
        float x=2.094f*s;
        m.bevel({x,4.94f,.457f},{1.044f,4.6f,.84f},.028f,walnut);
        for(int j=0;j<5;j++){
            m.block({x-s*.524f,3.11f+j*.91f,.449f},{.062f,.828f,.648f},oak);
        }
        m.bevel({x,4.94f,.883f},{1.122f,4.699f,.085f},.019f,trim);
        for(int k=0;k<3;k++){
            float z=.951f+.34f*k;
            m.block({x,4.94f,z},{.841f,4.46f,.039f},oldBrass);
            m.block({x-.34f*s,4.94f,z+.277f},{.024f,4.43f,.027f},lamp);
            for(int j=0;j<24;j++){
                Mat crust=seed.choose<Mat>({mat(0xc87e33,Matte),mat(0xe1b770,Matte),mat(0x834420,Matte)});
                V p{x-s*.196f,2.883f+.176f*j,z+.105f};
                m.oval(p,{.16f,.077f,.085f},crust,7);
                if(j%4==2)m.plane(p-s*east*.177f,north*.127f,up*.091f,chalk);
            }
        }
        for(int k=0;k<6;k++){
            float y=2.695f+k*.896f;
            m.block({x-s*.45f,y,1.39f},{.032f,.029f,.971f},transom);
        }
        m.block({x,4.94f,1.925f},{1.013f,4.607f,.091f},walnut);
        m.block({s*2.671f,4.97f,2.089f},{.213f,5.044f,4.12f},ashlar);
        for(int k=0;k<4;k++){
            float y=1.27f+1.948f*k;
            m.block({s*2.376f,y,1.836f},{.202f,.228f,3.64f},sash);
            m.block({s*2.376f,y,.222f},{.289f,.319f,.431f},patina);
            m.block({s*2.376f,y,3.451f},{.334f,.36f,.237f},trim);
            if(s>0)m.block({0,y,3.54f},{4.89f,.156f,.232f},transom);
            pendant(m,{s*1.062f,y,3.43f},.28f);
        }
    }
    // A bright counter across the transverse passage makes the change in
    // depth legible even at the oblique view from the sidewalk.
    m.block({0,12.29f,2.13f},{8.589f,.281f,4.27f},oak);
    m.block({0,11.488f,.587f},{8.59f,1.35f,1.149f},enamel);
    m.block({0,11.37f,1.183f},{8.62f,1.735f,.082f},trim);
    m.block({0,11.945f,2.834f},{8.72f,.531f,.494f},shade);
    for(int j=-3;j<=3;j++){
        float x=1.22f*j;
        m.block({x,12.035f,1.984f},{1.141f,.063f,1.277f},j==0?milkGlass:chalk);
        if(j%2==0){
            m.block({x,11.959f,2.069f},{.879f,.071f,.853f},dark);
            for(int i=0;i<7;i++)
                m.plane({x-.047f,11.912f,2.371f-i*.108f},east*seed.range(.32f,.671f),up*.027f,chalk);
        }
        for(int i=-3;i<=3;i++){
            float h=seed.range(.149f,.317f);
            Mat jar=seed.choose<Mat>({shade,oldBrass,mat(0x834533,Ceramic),chalk});
            V bottom{x+i*.147f,11.15f,1.224f};
            m.lathe(bottom,{{.048f,0},{.05f,h*.71f},{.028f,h*.84f},{.026f,h}},jar,7);
            m.pipe(bottom+up*(.27f*h),bottom+up*(.62f*h),.051f,trim,7);
        }
        m.block({x,11.59f,2.519f},{1.134f,.072f,.039f},milkGlass);
        pendant(m,{x,10.33f,4.824f},1.73f+seed.around(.151f));
    }
    lettering(m,{0,11.669f,2.841f},east,up,"COFFEE",.225f,trim,1.63f,1.03f,4.02f,.024f);
}
void marketEntry(Mesh &m,float w){
    marketAisle(m);
    for(int sign:{-1,1}){
        m.block({sign*w*.399f,1.121f,1.979f},{w*.219f,2.24f,4.048f},sandstone);
        marketDirectory(m,{sign*w*.388f,-.037f,1.853f});
        m.block({sign*w*.295f,-.037f,1.801f},{.121f,.25f,3.649f},sash);
        m.block({sign*w*.21f,-.067f,1.77f},{w*.16f,.045f,3.534f},door);
        m.block({sign*w*.13f,-.125f,1.77f},{.107f,.109f,3.534f},transom);
        for(float h:{.136f,2.609f,3.52f})
            m.block({sign*w*.21f,-.13f,h},{w*.186f,.109f,.103f},sash);
        {
            auto leaf=m.place(spin({sign*w*.133f,-.132f,0},sign*1.387f));
            float x=-sign*.542f;
            m.block({x,0,1.294f},{1.067f,.062f,2.592f},door);
            for(float dx:{0.f,x*1.946f})
                m.block({dx,-.011f,1.282f},{.083f,.088f,2.564f},sash);
            for(float z:{.147f,1.137f,2.538f})
                m.block({x,-.058f,z},{1.09f,.113f,z<.2f?.277f:.074f},transom);
            m.pipe({x*1.73f,-.156f,.889f},{x*1.73f,-.156f,1.473f},.024f,oldBrass);
        }
        for(int i=0;i<2;i++){
            auto bin=m.place(Frame({sign*(3.072f+i*.694f),-1.139f,0}));
            m.bevel(up*.516f,{.634f,.629f,1.102f},.063f,patina,2);
            m.bevel({0,-.152f,1.011f},{.566f,.349f,.194f},.052f,black);
            m.block({0,-.329f,.521f},{.394f,.022f,.513f},i?mat(0x466584,Panel):mat(0x598061,Panel));
            lettering(m,{0,-.345f,.592f},east,up,i?"RECYCLE":"COMPOST",.045f,trim);
        }
    }
    m.block({0,.519f,4.517f},{w,1.19f,1.848f},sandstone);
    m.block({0,-.124f,3.594f},{w,.294f,.196f},trim);
    m.block({0,3.977f,3.74f},{w,7.917f,.197f},ashlar);
    m.block({0,-.091f,3.086f},{w*.253f,.048f,.917f},glass);
    m.block({0,-.039f,2.618f},{w*.253f,.224f,.142f},sash);
    m.block({0,-.152f,3.979f},{5.371f,.116f,.035f},dark);
    lettering(m,{0,-.217f,4.198f},east,up,"MARKETPLACE & FERRIES",.256f,dark,1.503f,1.f,3.661f,.064f);
    m.block({0,-.294f,4.846f},{5.712f,.123f,.088f},patina);
    for(int j=-2;j<=2;j++){
        m.pipe({j*1.244f,-.283f,4.82f},{j*1.244f,-.61f,4.763f},.033f,transom);
        m.block({j*1.244f,-.638f,4.748f},{.139f,.126f,.066f},bronze);
        m.block({j*1.244f,-.629f,4.709f},{.119f,.101f,.023f},lamp);
    }
    m.block({0,-1.14f,.012f},{4.623f,2.23f,.042f},mat(0x303031,Rubber));
}
void stairHall(Mesh &m) {
    for(int j=0;j<19;j++){
        float y=1.437f+j*.291f,z=.168f*(j+1);
        m.block({0,y,z*.5f},{4.877f,.308f,z},ashlar);
        m.block({0,y-.121f,z},{4.897f,.109f,.029f},trim);
    }
    for(int k=-1;k<=1;k++){
        float x=k*2.293f;
        V edge{x,1.437f,.168f};
        V slope{0,.291f,.168f};
        for(int j:{0,4,8,12,16})m.pipe(edge+slope*j,edge+slope*j+up*.953f,.028f,bronze);
        m.pipe(edge+up*.948f-slope*.436f,edge+slope*18+up*.948f,.037f,bronze);
    }
    m.block({0,7.613f,2.477f},{7.49f,.39f,5.36f},dark);
    for(int sign:{-1,1})m.block({sign*2.655f,3.703f,1.616f},{.519f,5.254f,3.234f},sandstone);
}
void principalBay(Mesh &m,bool outer,int i){
    float w=outer?8.18f:9.46f;
    float radius=outer?2.73f:3.664f;
    float sill=outer?6.61f:7.04f,spring=outer?6.91f:10.382f;
    float top=outer?10.709f:16.292f;
    m.block({0,.769f,(sill+5.12f)/2},{w,1.53f,sill-5.12f},sandstone);
    for(float h:{5.27f,5.842f,sill-.149f})m.block({0,.149f,h},{w,.675f,.161f},trim);
    for(int sign:{-1,1}){
        float width=w/2-radius;
        m.block({sign*(w*.5f-width*.5f),.574f,2.603f},{width,1.287f,5.206f},sandstone);
        m.block({sign*(w*.5f-.508f),6.45f,2.78f},{1.088f,5.08f,5.78f},ashlar);
    }
    archBay(m,w,radius,sill,spring,top,.93f,sandstone,true);
    if(outer){
        m.block({0,.67f,11.156f},{w,1.319f,.937f},sandstone);
        m.block({0,.1f,11.209f},{w,.688f,.169f},trim);
        for(int k=-1;k<=1;k++){
            m.plane({k*1.518f,.794f,12.979f},east*1.494f,up*2.913f,glass);
            m.block({k*1.518f,.761f,12.979f},{1.443f,.107f,.079f},transom);
            m.block({k*1.518f+.751f,.432f,12.979f},{.293f,.912f,3.03f},trim);
        }
        for(int sign:{-1,1})m.block({sign*3.123f,.532f,13.144f},{1.991f,1.159f,3.555f},sandstone);
        m.block({0,.66f,15.32f},{w,1.392f,1.754f},sandstone);
        m.block({0,-.027f,14.564f},{w,.349f,.21f},trim);
    }
    m.block({0,.591f,17.022f},{w,1.349f,1.552f},sandstone);
    m.block({0,-.039f,16.37f},{w,.406f,.184f},trim);
    m.block({0,5.57f,5.351f},{w,8.683f,.458f},ashlar);
    if(i!=0){
        for(int sign:{-1,1})pendant(m,{sign*1.471f,2.91f,5.197f},1.523f);
    }else{
        for(int j=0;j<6;j++){
            float y=.77f+j*.804f;
            m.block({0,y,5.066f},{7.64f,.138f,.16f},tint(ashlar,.74f));
        }
        for(int sign:{-1,1})pendant(m,{sign*2.823f,2.78f,5.106f},.744f);
    }
    m.block({0,2.849f,.013f},{w,8.718f,.058f},mat(0x706e68,PlazaSlab));
    if(i==1)stairHall(m);
    else {
        auto front=m.place(Frame({0,i==0?5.66f:7.122f,0}));
        if(!i)marketEntry(m,w-.99f);
        else {
            shopfront(m,w-.997f,true);
            lettering(m,{0,-.556f,4.45f},east,up,"MARKETPLACE",.248f,bronze,1.459f,.908f,4,.039f);
        }
    }
}
constexpr float pillarX[]={-22.37f,-14.19f,-4.73f,4.73f,14.19f,22.37f};
void pavilionFront(World &world) {
    Frame f=marketFront();
    Mesh &m=world.set();
    auto frame=m.place(f);
    for(int side:{-1,0,1}){
        U columns=world.create();
        pairOfColumns(world.parts[columns],side);
        for(float x:pillarX){
            int end=x<-19?-1:x>19?1:0;
            if(end==side)world.use(columns,f.local(Frame({x,0,0})));
        }
    }
    for(int i=-2;i<=2;i++){
        float x=(pillarX[i+2]+pillarX[i+3])*.5f;
        auto bay=m.place(Frame({x,0,0}));
        principalBay(m,abs(i)==2,i);
    }
    for(int sign:{-1,1}){
        {
            auto returnFace=m.place(spin({sign*(pavilion*.5f+.164f),4.271f,0},sign*.5f*pi));
            archBay(m,7.32f,2.251f,6.611f,7.362f,10.64f,.139f,sandstone,true);
            archBay(m,7.32f,2.14f,0,2.264f,6.605f,.138f,sandstone,false);
            for(float h:{.387f,5.191f,5.42f,6.62f,10.524f,14.457f,16.442f,17.827f})
                m.block({0,-.144f,h},{7.619f,.538f,.201f},trim);
            for(int k=-1;k<=1;k++){
                m.block({k*1.45f,.079f,12.657f},{1.194f,.096f,3.183f},glass);
                m.block({k*1.45f,.011f,12.657f},{1.218f,.057f,.067f},transom);
                for(int sign:{-1,1}){
                    m.block({k*1.45f+sign*.659f,-.108f,12.635f},{.17f,.414f,3.438f},sandstone);
                    m.beam({k*1.45f-.572f,.011f,12.628f-sign*1.543f},
                           {k*1.45f+.572f,.011f,12.628f+sign*1.543f},.031f,.047f,sash,north);
                }
            }
        }
        m.block({sign*(pavilion*.5f-1.053f),4.282f,8.898f},{2.106f,8.719f,17.996f},sandstone);
        m.block({sign*(pavilion*.5f-.25f),4.282f,.434f},{.662f,8.751f,.92f},base);
    }
    cornice(m,pavilion,pavilionHeight,9.643f);
    m.block({0,6.236f,19.352f},{pavilion-.591f,10.942f,1.533f},sandstone);
    m.block({0,6.185f,20.069f},{pavilion-.288f,11.314f,.151f},trim);
    m.block({0,6.783f,11.523f},{pavilion-.01f,9.53f,12.33f},ashlar);
    for(float x:pillarX){
        m.block({x,.818f,19.409f},{2.081f,.683f,1.712f},sandstone);
        m.block({x,.736f,20.304f},{2.314f,.99f,.152f},trim);
    }
}
// Seen in profile from the foot of Mission Street. The four stepped
// gables follow the end of the arcades and the raised nave of the market.
void gableEnd(Mesh &m,int side){
    struct Gable{float center,width,eave,ridge,radius;};
    Gable end[]={{3.812f,7.624f,14.61f,14.61f,1.627f},
                 {12.47f,9.692f,15.766f,17.14f,3.31f},
                 {23.234f,11.836f,14.613f,18.003f,3.366f},
                 {33.921f,9.538f,15.496f,16.847f,2.991f}};
    Seed lighting(6153);
    for(auto g:end){
        auto segment=m.place(Frame({side*g.center,0,0}));
        float w=g.width,r=g.radius;
        bool arcade=g.center<4;
        float sill=arcade?6.361f:5.494f;
        archBay(m,w,r,sill,arcade?10.517f:10.309f,g.eave,.511f,sandstone,arcade);
        gallery(m,w,arcade?12.589f:13.93f,lighting);
        for(int j:{-1,1}){
            V eave{j*w/2,0,g.eave},ridge{0,0,g.ridge};
            if(g.ridge>g.eave)m.triangle(eave,{0,0,g.eave},ridge,sandstone);
            m.beam(eave,ridge,.371f,.607f,trim,north);
            m.beam(eave+up*.138f,ridge+up*.138f,.098f,.836f,ashlar,north);
            m.block({j*(w*.5f-.277f),-.071f,g.eave*.5f},{.578f,.333f,g.eave},sandstone);
            if(!arcade){
                m.block({j*(w*.25f+r*.5f),.408f,sill*.5f},{w*.5f-r,.889f,sill},sandstone);
                m.block({j*r*.439f,.24f,7.913f},{.148f,.243f,4.84f},sash);
            }
        }
        if(arcade){
            archBay(m,w,r,-1,3.055f,sill,.61f,sandstone,false);
            auto shop=m.place(Frame({0,.731f,0}));
            shopfront(m,r*2+.361f,false);
        }else{
            m.block({0,.159f,4.881f},{r*2,.666f,1.311f},sandstone);
            m.block({0,.186f,8.152f},{r*2,.607f,.218f},sash);
            m.block({0,.354f,8.482f},{r*2,.08f,.451f},mat(0xb4b3a2,Panel));
            for(float z:{5.82f,8.04f,8.733f,10.316f})
                m.block({0,.253f,z},{r*2,.227f,.082f},trim);
            for(int j=-2;j<=2;j++){
                float x=j*1.148f;
                m.block({x,-.198f,5.272f},{.391f,.311f,.072f},bronze);
                m.block({x,-.313f,5.23f},{.329f,.093f,.031f},lamp);
            }
            auto shop=m.place(Frame({0,.554f,0}));
            shopfront(m,r*2+.218f,g.center<23);
        }
        m.block({0,.085f,.312f},{w,.686f,.659f},base);
        m.block({0,-.139f,sill-.014f},{w,.437f,.177f},trim);
        if(g.center>8&&g.center<17)
            lettering(m,{0,-.259f,4.87f},east,up,"MARKETPLACE",.341f,bronze,1.675f,.947f,4.587f,.068f);
    }
}
void halls(World &world){
    Frame root=marketFront().local(Frame({0,arcadeDepth,0}));
    Mesh &m=world.set();
    auto frame=m.place(root);
    auto bay=[&](bool open,bool south,bool glazed=false){
        U id=world.create();
        wingBay(world.parts[id],open,south,glazed);
        return id;
    };
    U entrance=bay(false,true),southern=bay(true,true),northern=bay(true,false);
    U enclosed=bay(true,true,true);
    Seed lighting(309931);
    for(int sign:{-1,1}){
        for(int i=0;i<15;i++){
            float x=sign*(pavilion*.5f+arcadePitch*(i+.5f));
            bool gate=i==0||i==1||i==8||i==9;
            U form=sign<0?northern:southern;
            if(gate)form=entrance;
            if(i>=10)form=enclosed;
            world.use(form,root.local(Frame({x,0,0})));
            if(i<14){
                auto upper=m.place(Frame({x,0,0}));
                gallery(m,arcadePitch,12.768f,lighting);
            }
            if(i>=2&&i<8&&sign>0){
                static const U hues[]={0x23665d,0x478c83,0x205973,0x9c442a,0x943332,0x234d58};
                static const char *captions[]={"FRESH","LOCAL","MARKET","EAT WELL","GROW","TOGETHER"};
                m.plane({x,6.827f,1.764f},east*(arcadePitch-.391f),up*2.527f,mat(hues[i-2],Panel));
                for(int j=-1;j<=1;j++){
                    V center{x+j*1.65f,6.803f,1.309f+.437f*cosf(j+i)};
                    m.oval(center,{1.158f,.026f,.784f},tint(mat(hues[(i+1)%6],Panel),.74f),14);
                }
                lettering(m,{x,6.746f,1.721f},east,up,captions[i-2],.438f,trim,2.341f);
            }
            if(i==1||i==9)lettering(m,{x-sign*arcadePitch*.5f,-.117f,5.264f},east,up,
                "MARKETPLACE ENTRANCE",.26f,bronze,1.67f,.997f,4.75f,.056f);
        }
        auto side=m.place(spin({sign*(depotLength*.5f+.117f),0,0},sign*pi*.5f));
        gableEnd(m,sign);
    }
    m.block({0,21.258f,9.38f},{depotLength-8.23f,34.25f,7.776f},ashlar);
    m.block({0,25.67f,2.911f},{depotLength-2.73f,25.96f,5.876f},ashlar);
    for(int s:{-1,1}){
        V peak{0,17.379f,17.605f},eave{0,17.379f+s*16.64f,13.91f};
        m.face(peak-east*100.31f,eave-east*100.31f,eave+east*100.31f,peak+east*100.31f,patina);
        for(int j=-96;j<=96;j++)
            m.beam(peak+east*j,eave+east*j,.057f,.127f,transom);
        m.block({0,17.379f+s*2.53f,17.954f},{196.53f,.095f,1.532f},glass);
    }
    m.block({0,17.379f,18.714f},{197,5.464f,.277f},patina);
    m.block({0,24.571f,-1.493f},{depotLength+13.1f,48.54f,2.959f},base);
    m.block({0,13.369f,5.514f},{depotLength-.87f,13.956f,.211f},ashlar);
    for(int i=-14;i<=14;i++){
        if(i==0)continue;
        float x=6.623f*i;
        float depth=abs(x)<24?6.77f:8.635f;
        m.block({x,depth,2.6f},{.397f,1.238f,5.441f},ashlar);
    }
}
struct Flag {float x,y,z;int color;};
constexpr Flag mast[]={{0,9.544f,80.425f,0},{-11.62f,2.1f,28.18f,1},
           {11.62f,2.1f,28.18f,2},{-31.44f,8.84f,22.713f,3},{31.44f,8.84f,22.713f,4},
           {-56.432f,8.84f,22.713f,5},{56.432f,8.84f,22.713f,6},
           {-81.976f,8.84f,22.713f,6},{81.976f,8.84f,22.713f,3}};
}

// Fill the spandrel with a real recessed semicircular soffit. Segment
// boundaries are shared by the reveal, carved mouldings and keystone.
void archBay(Mesh &m,float pitch,float r,float sill,float spring,
             float crown,float depth,Mat surface,bool lattice){
    float foot=max(0.f,sill),top=spring+r;
    float height=spring-foot,width=pitch*.5f-r;
    for(int sign:{-1,1}){
        float x=sign*(r+width*.5f);
        m.block({x,depth*.5f,(crown+foot)/2},{width,depth,crown-foot},surface);
        m.block({x,.147f,spring-.057f},{width+.162f,.574f,.145f},trim);
        if(sill>=0)m.block({sign*(r+.108f),-.049f,foot+height*.5f},{.141f,.189f,height},surface);
    }
    V head{0,0,spring};
    V back=north*depth;
    constexpr int n=32;
    for(int i=0;i<n;i++){
        auto ray=[](int j){return V(cosf(pi*j/n),0,sinf(pi*j/n));};
        V a=ray(i),b=ray(i+1);
        V p=head+r*a,q=head+r*b;
        V x{p.x,0,top},y{q.x,0,top};
        m.face(p,q,y,x,surface);
        m.face(x+back,y+back,q+back,p+back,surface);
        m.face(p,p+back,q+back,q,ashlar);
        float extra=sill<0?.291f:.231f;
        Mat voussoir=i==15||i==16?trim:surface;
        m.face(p-north*.039f,q-north*.039f,q+extra*b-north*.039f,p+extra*a-north*.039f,voussoir);
        m.beam(p-north*.069f,q-north*.069f,.067f,.138f,trim,north);
        m.beam(p+extra*a-north*.031f,q+extra*b-north*.031f,.051f,.071f,surface,north);
        if(i%2==1)m.beam(p-north*.041f,p+extra*a-north*.041f,.009f,.01f,base,north);
    }
    if(crown>top)m.block({0,depth/2,(crown+top)*.5f},{r*2,depth,crown-top},surface);
    if(sill<0)return;
    fanlight(m,head+back*.939f,r,lattice);
    if(height>.09f)triplet(m,r,sill,spring,depth*.93f,r>2.51f);
}
void ferryBuilding(World &world){
    halls(world);
    pavilionFront(world);
    belfry(world);
    Mesh &m=world.set();
    auto local=m.place(marketFront());
    for(auto [x,y,z,id]:mast){
        if(!id)continue;
        m.pipe({x,y,z-8.81f},{x,y,z+.061f},.041f,trim);
        m.ball({x,y,z+.066f},.092f,oldBrass);
    }
}
void ferryFlags(Mesh &m,float t){
    Frame root=marketFront();
    constexpr U palette[]={0xa22f31,0xf1e9d7,0xf2e7d1,0xab4041,0x225598,0x38468c,0x528671};
    const Mat white=mat(0xfaf4e6,Fabric);
    for(auto [x,y,z,id]:mast){
        V origin=root.point({x,y,z});
        float size=id?3.202f:5.699f;
        float phase=2.396f*id-.017f*x;
        auto sheet=[&](float u,float v){
            float swell=.089f*sinf(8.94f*u-6.324f*t+phase+1.46f*v);
            float flutter=.028f*sinf(17.94f*u-12.35f*t+phase-1.19f*v);
            float lift=.05f*sinf(4.659f*t+phase-.75f*u);
            return origin+size*(east*(u*.892f)+north*(.22f*u+sqrtf(u)*(swell+flutter))-
                           up*(v*.526f+.129f*u+lift*u*u+.018f*u*sinf(8*u-7.7f*t)));
        };
        auto cloth=[&](float x0,float y0,float x1,float y1,Mat tone){
            m.patch(19,4,tone,[&](float u,float v){return sheet(mix(x0,x1,u),mix(y0,y1,v));});
        };
        if(id==0){
            cloth(0,0,.404f,7.f/13,mat(0x293d74,Fabric));
            for(int i=0;i<13;i++)cloth(i<7?.404f:0,i/13.f,1,(i+1)/13.f,i%2?white:mat(palette[0],Fabric));
        }else{
            Mat edge=mat(id==1?0xb03731:id==2?0xea912d:0xf1e1bc,Fabric);
            cloth(0,0,1,.843f,mat(palette[id],Fabric));
            cloth(0,.843f,1,1,edge);
        }
    }
}
}
