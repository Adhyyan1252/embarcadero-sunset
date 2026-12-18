#include "mesh.hpp"

// Western crossing, HAER CA-32. Stations in metres eastbound along the centreline.
// Survey origin (37.78373 N, 122.387921 W) is at the eastern curb by Brannan.
// The span passes directly over Pier 26. Its first tower is about
// 270 m along the deck from the crossing of the northbound curb.
namespace {
constexpr float ft=.3048f;
constexpr float side=1160*ft, mainSpan=2310*ft;
constexpr float W2=side,W3=side+mainSpan,W4=W3+side+21.55f;
constexpr float W5=2*W4-W3,W6=2*W4-W2,YBI=2*W4;
constexpr float halfRoad=33*ft,depth=35*ft,lowDeck=7.26f;
// HAER CA-32, sheets 7 and 10. Both dimensions are between centerlines:
// 83'-1 1/2" at the bearing seats and 66' at the cable saddles.
constexpr float tide=.75f,plateLevel=40*ft-tide;
constexpr float footLength=30*ft,footWidth=20*ft,footAxis=(83+1.5f/12)*ft*.5f;
constexpr float bearingHeight=6.5f*ft;
constexpr float saddleRise=4*ft;
constexpr float cableRadius=14.375f*ft/12,ropeRadius=1.125f*ft/12;
constexpr float az=38.76f*deg;
const V along=bearing(az),across=cross(up,along);
const V origin=V(134.6f,747.3f,0)-along*W2;
const Frame reference(origin,along,across,up);
const Mat steel=mat(0xacb0b1,BridgePaint),edge=mat(0xc0c2c2,BridgePaint);
const Mat channel=mat(0x8d9192,BridgePaint),join=mat(0x989b9c,BridgePaint);
const Mat shadow=mat(0x6c7070,BridgePaint),seat=mat(0x787b79,BridgePaint);
const Mat cap=mat(0xb8b6af,Caisson),stone=mat(0xa29d90,Caisson);
const Mat timber=mat(0x493e31,Wood), tar=mat(0x352f27,Wood);
const Mat wrapping=mat(0x878988,Cable),cables=mat(0x464847,Cable);
const Mat marker=mat(0xff4d26,Beacon);
float deck(float s) {
    float u=abs(s-W4);
    return 77.9f-14.36f*powf(min(1.f,u/(W4-W2)),2.75f)-max(0.f,u-(W4-W2))*.0362f;
}
float saddle(float s){
    return plateLevel+(abs(s-W4)>650?414:458)*ft+saddleRise;
}

// HAER CA-32 pp. 19 and 178 and the section on sheet 9. The hammerhead
// derrick ran inside a constant core. Only the external cells shrink. The
// upper sizes are estimates from the proportions of the isometric drawing.
constexpr V shaftCore{8*ft,7*ft,0};
V shaftSize(float z,float road,float crown) {
    V foot{footLength,footWidth,0};
    V waist{20.5f*ft,13.25f*ft,0};
    V crest{14.5f*ft,11.5f*ft,0};
    if(z<road)return mix(foot,waist,sat((z-plateLevel)/(road-plateLevel)));
    return mix(waist,crest,sat((z-road)/(crown-road)));
}

void clipped(Mesh &m,float z,float height,float width,float length,float trim,Mat material) {
    float a=width*.5f,b=length*.5f;
    vector<V> points={{a-trim,b,z},{-a+trim,b,z},{-a,b-trim,z},{-a,-b+trim,z},
                      {-a+trim,-b,z},{a-trim,-b,z},{a,-b+trim,z},{a,b-trim,z}};
    m.polygon(points,up*height,material,material);
}
// Cantilevered concrete fender, wood rubbing strakes, and the tide-stained footing.
void foundation(Mesh &m,float width,float length,float top){
    Seed s(62534);
    clipped(m,-2.1f,3.15f,width-.7f,length-.7f,4.1f,stone);
    clipped(m,.32f,1.99f,width,length,4,tar);
    clipped(m,2.25f,.37f,width-.44f,length-.44f,3.86f,cap);
    clipped(m,2.61f,.69f,width-2.1f,length-2.4f,3.3f,stone);
    clipped(m,3.3f,.45f,width-2.5f,length-2.8f,3.4f,cap);
    for(int i=0;i<2;i++){
        float a=i?length:width,b=i?width:length;
        auto rot=m.place(spin({},i*pi*.5f));
        for(int sign:{-1,1}){
            for(float u=4-b/2;u<=b/2-4;u+=.66f) {
                Mat timberColor=tint(timber,s.range(.75f,1.16f));
                m.block({sign*(a/2+.105f),u,1.26f},{.24f,.594f,1.99f+s.around(.17f)},timberColor);
            }
            for(float z:{.65f,1.78f}) m.block({sign*(a/2+.24f),0,z},{.16f,b-8.02f,.27f},tar);
            int count=(b-7)/3.4f;
            for(int j=0;j<=count;j++) {
                float u=(b-8.4f)*(float(j)/count-.5f);
                m.beam({sign*(a/2+.64f),u,-.46f},{sign*(a/2+.35f),u,2.55f},.44f,.33f,tar);
            }
        }
    }
    for(int sx:{-1,1}) for(int sy:{-1,1}) {
        V center=V(sx*(width/2-1.93f),sy*(length/2-1.93f),1.29f);
        V dir=unit(V(sx,-sy,0));
        for(int k=-4;k<=4;k++) m.beam(center+dir*k*.65f-up,center+dir*k*.65f+up,.54f,.38f,tint(timber,s.range(.7f,1)),dir);
    }
    float a=width-9.8f,b=length-8.35f;
    clipped(m,3.7f,top-4.27f,a,b,1.12f,stone);
    clipped(m,top-.59f,.49f,a+.28f,b+.28f,1.16f,cap);
    clipped(m,top-.10f,.10f,a,b,1.12f,seat);
    for(int side:{-1,1}){
        float x=side*(a*.5f+.08f);
        for(int i=0;i<2;i++) m.pipe({x,-6+.66f*i,2.7f},{x,-6+.66f*i,top+1.24f},.083f,seat,6);
        for(float h=3.01f;h<top+.86f;h+=.4f) m.block({x,-5.67f,h},{.084f,.65f,.072f},seat);
        for(int i=0;i<16;i++){
            float y=(b-2)*(float(i)/15-.5f);
            m.pipe({x,y,top-.34f},{x,y,top+1.06f},.044f,steel,5,false);
        }
        for(float h:{.56f,1.04f}) m.pipe({x,-b/2+1,top+h},{x,b/2-1,top+h},.047f,steel,6,false);
    }
}

// Pier W2 was cast in a cofferdam at the end of Pier 24. Its exposed faces,
// waterline and landing have a different profile from the deep-water caissons.
const Mat pedestal=mat(0xaaa798,Caisson);
const Mat galvanized=mat(0x717475,Galvanized),darkIron=mat(0x393b37,Metal);
const Mat brightSteel=mat(0xb6b7b2,BridgePaint);
const Mat riser=mat(0x978d77,Foundation);
const Mat oldOak=mat(0x594c3d,Timber),piling=mat(0x3f342a,Timber);

void safety(Mesh &m,V left,V right,float height,int n) {
    for(int i=0;i<=n;i++){
        V a=mix(left,right,float(i)/n);
        m.pipe(a,a+up*height,.039f,galvanized,7);
        m.block(a+up*.048f,{.19f,.19f,.1f},shadow);
    }
    m.beam(left+up*.088f,right+up*.088f,.054f,.16f,channel);
    for(float k:{.54f,1.f}) m.pipe(left+up*(height*k),right+up*(height*k),.035f,join,6);
}
void access(Mesh &m,V foot,float height,bool cage) {
    auto frame=m.place(Frame(foot));
    for(int d:{-1,1}){
        float y=d*.32f;
        m.block({0,y,height*.5f},{.084f,.056f,height},galvanized);
        for(float z=.3f;z<height;z+=1.8f)
            m.block({-.122f,y,z},{.275f,.057f,.068f},darkIron);
        m.bend({0,y,height-.21f},{0,y,height+1.48f},{-.49f,y,height+1.13f},.039f,steel,7);
        m.pipe({-.49f,y,height+1.13f},{-.49f,y,height},.039f,steel,7);
    }
    int n=ceilf(height/.307f);
    for(int i=0;i<n;i++) m.pipe({0,-.31f,(i+.6f)*height/n},{0,.31f,(i+.6f)*height/n},.024f,edge,7);
    if(cage){
        auto rail=[&](float f,float z){return V(.253f+.465f*cosf(f*2.18f),.464f*sinf(f*2.18f),z);};
        for(int i=-2;i<=2;i++) m.beam(rail(.38f*i,2.26f),rail(.38f*i,height+.39f),.049f,.041f,join);
        for(float z=2.26f;z<height+.48f;z+=.91f)
            m.sweep(17,5,join,[&](float u){return pair{rail(2*u-1,z),.033f};},up);
    }
}
void landing(Mesh &m,V anchor,float width) {
    auto frame=m.place(Frame(anchor));
    m.block({.715f,0,-.083f},{1.53f,width,.163f},shadow);
    m.block({1.46f,0,-.103f},{.193f,width+.17f,.31f},join);
    safety(m,{1.49f,-width*.5f,0},{1.49f,width*.5f,0},1.08f,int(width/1.28f));
    int n=round(width/1.49f);
    for(int i=0;i<=n;i++){
        float a=width*(float(i)/n-.5f);
        m.beam({0,a,-.21f},{1.52f,a,-.21f},.146f,.23f,shadow);
        m.beam({0,a,-1.46f},{1.46f,a,-.26f},.11f,.127f,join);
        m.block({.036f,a,-.971f},{.08f,.24f,1.34f},channel);
    }
    for(int d:{-1,1}) safety(m,{0,d*width*.5f,0},{1.47f,d*width*.5f,0},1.08f,1);
}

void westernFoundation(Mesh &m,float top){
    Seed s(10163);
    constexpr float caissonX=52*ft*.5f,caissonY=(121+4.f/12)*ft*.5f;
    constexpr float half=6.87f,end=17.26f;
    // The stepped toe, irregular sheet pile curtain and projecting cap break
    // the silhouette at the water. Vertical marine stains are evaluated in metres.
    clipped(m,-2.9f,4.04f,2*caissonX,2*caissonY,.14f,riser);
    clipped(m,1.08f,.13f,2*caissonX+.08f,2*caissonY+.08f,.16f,stone);
    clipped(m,1.2f,.082f,15.31f,36.38f,1.57f,shadow);
    clipped(m,1.28f,.47f,15.42f,36.46f,1.61f,cap);
    clipped(m,1.73f,.33f,14.98f,35.94f,1.67f,stone);
    clipped(m,2.05f,.113f,15.02f,36.03f,1.69f,cap);
    // Pour lifts with recessed horizontal construction joints and rusting weeps.
    const int courses=5;
    float shoulder=top-.47f;
    for(int j=0;j<courses;j++){
        float z=mix(2.16f,shoulder,float(j)/courses);
        float h=(shoulder-2.16f)/courses;
        float a=half+(j<3?.428f:0),b=end+(j<3?.413f:0);
        clipped(m,z-.015f,h+.025f,2*a-.081f,2*b-.081f,1.67f,mat(0x766c5c,Caisson));
        clipped(m,z+.006f,h-.021f,2*a,2*b,1.69f,tint(pedestal,s.range(.977f,1.025f)));
        for(int d:{-1,1}){
            for(int i=-10;i<=10;i++){
                float y=(i+(j&1)*.41f)*1.456f;
                for(float dz:{.244f,h-.28f}){
                    V p{d*(a+.003f),y,z+dz};
                    m.pipe(p,p+east*(d*.017f),s.range(.024f,.041f),mat(0x70695c,Caisson),6);
                }
            }
            for(int i=-2;i<=2;i++){
                float x=(i+(j&1)*.33f)*1.76f;
                V p{x,d*(b+.003f),z+.431f};
                m.pipe(p,p+north*(d*.017f),.044f,mat(0x746f64,Caisson),6);
            }
        }
    }
    clipped(m,shoulder-.039f,.156f,2*half+.143f,2*end+.147f,1.73f,mat(0x79786e,Caisson));
    clipped(m,top-.364f,.318f,2*half+.271f,2*end+.261f,1.78f,cap);
    clipped(m,top-.053f,.059f,2*half+.215f,2*end+.23f,1.77f,pedestal);
    // Wide load-bearing plinth below each leg leaves a visible gap between the feet.
    for(int d:{-1,1}){
        {
            auto move=m.place(Frame({0,d*footAxis,top-.012f}));
            clipped(m,0,.157f,12.49f,8.49f,1.751f,stone);
            clipped(m,.15f,bearingHeight-.33f,40*ft,27*ft,1.79f,pedestal);
            clipped(m,bearingHeight-.19f,.202f,12.11f,8.18f,1.79f,cap);
        }
        float x=half*d,y=end*d;
        safety(m,{x,-15.55f,top},{x,15.55f,top},1.1f,22);
        safety(m,{-5.16f,y,top},{5.16f,y,top},1.1f,8);
        for(int e:{-1,1}) safety(m,{x,15.55f*e,top},{5.16f*d,end*e,top},1.1f,2);
    }
    for(int i=0;i<4;i++){
        auto rot=m.place(spin({},i*pi*.5f));
        float a=i%2?caissonY:caissonX,b=i%2?caissonX:caissonY;
        // Remains of the sheet piling and timber wales, with a marine-growth zone.
        int n=roundf((b-.14f)*2/.573f);
        for(int j=0;j<n;j++){
            float y=(2*(j+.5f)/n-1)*(b-.14f);
            float height=s.range(.29f,.68f);
            m.block({a+.013f+.085f*(j%2),y,height/2-.392f},{.18f,.568f,height+.86f},
                tint(mat(0x524533,Foundation),s.range(.62f,1.22f)));
            if(j%4!=1 && j>0 && j<n-1) continue;
            V toe{a+.44f,y,-.67f},head{a+.35f,y,s.range(.95f,1.56f)};
            m.beam(toe,head,.41f,.373f,tint(oldOak,s.range(.64f,1.11f)),north);
            for(float z:{.362f,.85f}) m.pipe({a+.44f,y,z},{a+.61f,y,z},.071f,darkIron,7);
        }
        for(float h:{.35f,.86f}) m.block({a+.127f,0,h},{.31f,(b-.18f)*2,.317f},piling);
        int count=i%2?4:9;
        for(int j=0;j<count;j++){
            float y0=mix(.51f-b,b-.51f,float(j)/count);
            float y1=mix(.51f-b,b-.51f,float(j+1)/count);
            float sag=s.range(.24f,.62f);
            m.sweep(13,5,darkIron,[&](float u){
                return pair{V(a+.36f,mix(y0,y1,u),1.16f-4*u*(1-u)*sag),.038f};
            },east);
            m.block({a+.21f,y0,1.17f},{.437f,.135f,.22f},galvanized);
        }
        // Downpipes, utility boxes, service conduits and a small navigation light.
        float wall=i%2?end:half;
        float span=i%2?half:end;
        float center=i%2?3.98f:13.63f;
        for(int d:{-1,1}){
            float y=d*center;
            V axis{wall+.317f,y,0};
            m.pipe(axis+up*5.84f,axis+up*top,.084f,join,9);
            for(int j=0;j<3;j++){
                V pos=axis+up*(6.14f+1.439f*j);
                m.pipe(pos,pos+up*.13f,.118f,seat,9);
                m.block(pos-east*.139f,{.29f,.28f,.141f},galvanized);
            }
            m.pipe(axis+up*5.86f,axis+up*5.61f+east*.33f,.097f,steel);
            m.pipe(axis+up*5.61f+east*.33f,axis+up*2.91f+east*.33f,.084f,join,9);
            m.block(axis+up*(top+.25f),{.37f,.42f,.61f},channel);
            if(i%2==1) continue;
            V post{wall-.52f,(span-1.49f)*d,top};
            m.pipe(post,post+up*1.62f,.059f,join);
            m.pipe(post+up*1.47f,post+up*1.59f,.16f,shadow);
            m.pipe(post+up*1.58f,post+up*1.81f,.11f,marker);
            m.pipe(post+up*1.8f,post+up*1.85f,.134f,shadow);
        }
        if(i==1 || i==2) {
            float y=i==2?4.33f:1.34f;
            landing(m,{wall+.03f,y,5.39f},4.19f);
            access(m,{wall+.61f,y+.74f,2.17f},3.22f,false);
            access(m,{wall+.47f,y-.77f,5.39f},top-5.39f,true);
            V panel{wall+1.56f,y,5.93f};
            m.block(panel,{.063f,.88f,.78f},mat(0xdddacf,Enamel));
            m.ring(panel+east*.099f,east,.342f,.094f,mat(0xdb5725,Enamel),23,7);
        }
    }
    for(int d:{-1,1}){
        V pos{-half-.38f,d*9.57f,top};
        m.block(pos+up*.26f,{.42f,.75f,.91f},join);
        m.block(pos+V(-.215f,0,.26f),{.077f,.68f,.84f},steel);
        for(int k=0;k<2;k++){
            V head=pos+V(-.04f,k*.191f,-.1f);
            m.pipe(head,head-up*(top-3.42f),.046f,seat);
        }
    }
    // Truncated piles on the old wharf side of W2.
    for(int j=0;j<3;j++) for(int i=0;i<14;i++){
        float x=-11.66f-3.07f*i,y=9.72f+3.27f*j;
        float height=s.range(.36f,2.48f);
        if(s.chance(.19f)) continue;
        for(int k=0;k<2;k++){
            V a{x+k*.51f,y,-.77f},b{x+k*.48f+s.around(.11f),y+s.around(.24f),height+s.around(.17f)};
            m.pipe(a,b,s.range(.184f,.242f),tint(piling,s.range(.63f,1.14f)),8);
        }
        if(i>7 && j!=0) m.beam({x,y,1.43f},{x,y-3.53f,1.44f},.594f,.427f,oldOak);
    }
}

const Mat flange=mat(0xb9bfbe,TowerPlate),outerSkin=mat(0x9da4a4,TowerPlate);
const Mat cell=mat(0x798284,TowerWeb),patch=mat(0x9ca3a4,Gusset);
const Mat bolt=mat(0x777f81,Fastener),dull=mat(0x565f61,TowerWeb);
void row(Mesh &m,V a,V b,V normal,float spacing,float size) {
    int n=max(1,int(length(a-b)/spacing));
    for(int j=0;j<=n;j++){
        V p=mix(a,b,float(j)/n);
        m.cone(p-normal*.003f,p+normal*size*.78f,size,size*.72f,bolt,6,true,false);
    }
}
void shoe(Mesh &m,V p,int sign,bool close) {
    auto origin=m.place(Frame(p));
    // The cross-shaped baseplate flares around each arm of the shaft.
    // Its stepped edges and rows of anchor nuts sit on the concrete plinth.
    for(int transverse:{0,1}) {
        V axis=transverse?north:east;
        V perp=cross(up,axis);
        float half=transverse?footWidth*.5f:footLength*.5f;
        float core=.5f*dot(shaftCore,axis);
        float side=.5f*abs(dot(shaftCore,perp));
        auto plate=[&](float z,float h,float rim,Mat material){
            V a=(half+rim)*2*axis,b=(side+rim)*2*perp;
            m.bevel({0,0,z+h*.5f},a+b*float(transverse?-1:1)+up*h,.016f,material);
        };
        plate(0,.119f,.803f,dull);
        plate(.118f,.172f,.733f,flange);
        plate(.288f,.291f,.486f,cell);
        plate(.578f,.097f,.556f,patch);
        plate(.673f,.572f,.184f,outerSkin);
        plate(1.241f,.092f,.217f,flange);
        for(int d:{-1,1}){
            V end=axis*d;
            auto anchor=[&](V a) {
                a.z=.29f;
                m.pipe(a,a+up*.058f,.123f,cell,10);
                m.cone(a+up*.057f,a+up*.205f,.108f,.108f,bolt,6,true,false);
                m.pipe(a+up*.201f,a+up*.31f,.066f,join,8);
            };
            for(int i=-3;i<=3;i++){
                float offset=i*side*.405f;
                anchor(end*(half+.61f)+perp*offset);
                if(abs(i)>2)continue;
                V a=end*(half+.475f)+perp*offset+up*.673f;
                V b=end*(half-.072f)+perp*offset+up*2.341f;
                m.polygon({a,b,{b.x,b.y,a.z}},perp*.056f,cell,patch);
                m.beam(a,b,.116f,.079f,flange,perp);
            }
            for(int s:{-1,1}){
                V outside=perp*s;
                int n=transverse?4:6;
                for(int i=0;i<n;i++){
                    float x=mix(core+.65f,half+.141f,float(i)/(n-1));
                    anchor(end*x+outside*(side+.619f));
                    if(x>half-.181f)continue;
                    V a=end*x+outside*(side+.488f)+up*.673f;
                    V b=end*x+outside*(side-.023f)+up*2.29f;
                    m.polygon({a,b,{b.x,b.y,a.z}},end*.054f,cell,patch);
                    m.beam(a,b,.104f,.067f,flange,end);
                }
            }
        }
    }
    if(close){
        V p{-4.701f,-.52f,1.32f};
        m.block(p+up*1.03f,{.21f,.81f,2.07f},dull);
        m.block(p+up*1.01f-east*.111f,{.071f,.65f,1.88f},join);
        m.block(p+up*1.85f-east*.151f,{.03f,.54f,.25f},mat(0x434945));
        {
            auto gallery=m.place(spin({-4.63f,.01f,1.32f},pi));
            landing(m,{},2.33f);
            float climb=bearingHeight+1.32f;
            access(m,{1.731f,-1.29f,-climb},climb,false);
        }
        V p0{1.49f,2.33f*sign,.68f};
        m.pipe(p0,p0+up*3.51f,.058f,cell);
        for(float h:{1.35f,3.24f})m.block(p0+up*h-east*.153f,{.39f,.153f,.088f},join);
        m.block(p0+up*3.72f,{.45f,.31f,.49f},patch);
    }
}

// Each tower shaft is a cellular cross, with projecting plate edges and recessed flanks.
void tower(Mesh &m,float station) {
    auto move=m.place(Frame({station,0,0}));
    float top=saddle(station), road=deck(station),base=plateLevel;
    float depthBottom=road-depth;
    float xb=station==W2 || station==W6?23.85f:25.5f;
    if(station==W2) westernFoundation(m,base-bearingHeight);
    else foundation(m,xb,47.2f,base);
    bool close=station==W2;
    float z0=base+1.205f,z1=top-saddleRise;
    auto distance=[&](float z){return mix(footAxis,halfRoad,(z-base)/(z1-base));};
    auto dimensions=[&](float z){return shaftSize(z,road,z1);};
    for(int sign:{-1,1}) {
        auto center=[&](float z){return V(0,distance(z)*sign,z);};
        shoe(m,center(base),sign,close);

        // The cruciform is formed by a long box aligned with the cable and
        // a shorter cross-piece. The ends of both have fixed-width faces.
        for(float start:{z0,road}){
            float stop=start==z0?road:z1;
            for(int transverse:{0,1})for(int d:{-1,1}){
                V normal=(transverse?north:east)*d;
                V lateral=cross(up,normal);
                float half=.5f*abs(dot(lateral,shaftCore));
                float root=.5f*abs(dot(normal,shaftCore));
                auto panel=[&](float z,float u,float depth=1.f){
                    float reach=.5f*abs(dot(normal,dimensions(z)));
                    return center(z)+normal*mix(root,reach,depth)+lateral*(half*u);
                };
                m.face(panel(start,-1),panel(start,1),panel(stop,1),panel(stop,-1),outerSkin);
                for(int s:{-1,1}) {
                    V side=lateral*s;
                    V a=panel(start,s),b=panel(stop,s);
                    V innerA=panel(start,s,0),innerB=panel(stop,s,0);
                    m.face(a,b,innerB,innerA,transverse?join:outerSkin);
                    m.beam(a,b,.113f,.094f,flange,normal,.015f);
                    m.beam(innerA,innerB,.136f,.118f,cell,normal);
                    // Seams between adjacent cells become more closely
                    // spaced as the projecting blades contract.
                    int fields=transverse?2:3;
                    for(int j=1;j<fields;j++){
                        float f=float(j)/fields;
                        V low=panel(start,s,f),high=panel(stop,s,f);
                        m.beam(low,high,.123f,.048f,join,side);
                        if(close)row(m,low+side*.025f,high+side*.025f,side,.232f,.026f);
                    }
                    V l=panel(start,s*.894f),h=panel(stop,s*.894f);
                    m.beam(l,h,.096f,.061f,patch,normal);
                    if(close)row(m,l+normal*.033f,h+normal*.033f,normal,.175f,.026f);
                }
                V low=panel(start,0),high=panel(stop,0);
                m.beam(low,high,.137f,.046f,join,normal);
                m.beam(low+normal*.055f,high+normal*.055f,.061f,.088f,patch,normal);
                if(close) row(m,low+normal*.098f,high+normal*.098f,normal,.253f,.024f);
                if(close && !transverse) {
                    V side=north*(-sign);
                    auto drain=[&](float z){
                        return panel(z,0,.43f)+side*(half+.156f);
                    };
                    m.pipe(drain(start),drain(stop),.069f,join,9);
                    for(float z=start+1.01f;z<stop;z+=3.19f){
                        V p=drain(z);
                        m.pipe(p,p+up*.098f,.095f,cell,9);
                        m.block(p-side*.11f,{.116f,.245f,.088f},seat);
                    }
                }
            }
        }
        // Splices wrap the two boxes separately. Thin exposed plate ends
        // and small rivet heads preserve the flat faces of the shaft.
        constexpr int lifts=15;
        for(int i=1;i<lifts;i++){
            float z=mix(z0,z1,float(i)/lifts);
            V size=dimensions(z);
            for(int transverse:{0,1}){
                V plate=transverse?V(shaftCore.x,size.y,0):V(size.x,shaftCore.y,0);
                float high=i%3==0?.583f:.359f;
                m.block(center(z),plate+V(.092f,.092f,high),i%3==0?patch:join);
                for(int j:{-1,1}){
                    m.block(center(z)+up*(j*high*.438f),plate+V(.148f,.148f,.055f),flange);
                    if(!close)continue;
                    V normal=(transverse?north:east)*j;
                    V tangent=cross(normal,up);
                    V offset=normal*(.5f*abs(dot(plate,normal))+.049f);
                    float reach=.437f*abs(dot(plate,tangent));
                    for(int d:{-1,1}){
                        V mid=center(z)+offset+up*(d*high*.219f);
                        row(m,mid-tangent*reach,mid+tangent*reach,normal,.15f,.026f);
                    }
                }
            }
        }
        // Art Deco upper plinth and cast cable saddle, with service railings.
        V head=center(z1);
        m.block(head,{4.61f,3.68f,1.27f},outerSkin);
        m.bevel(head+up*.63f,{5.05f,3.99f,.3f},.034f,flange);
        m.block(head+up*.98f,{4.43f,3.51f,.42f},channel);
        m.bevel(head+up*1.57f,{4.18f,3.11f,1.02f},.2f,steel);
        m.pipe(head+V(0,-1.48f,1.71f),head+V(0,1.48f,1.71f),1.35f,patch,24);
        for(int i=-3;i<=3;i++){
            V mid=head+V(0,.428f*i,1.69f);
            m.pipe(mid-north*.047f,mid+north*.047f,1.413f,flange,23);
        }
        for(int d:{-1,1}) {
            V p=head+V(0,d*1.94f,.78f);
            for(int i=-2;i<=2;i++) m.pipe(p+east*(i*1.21f),p+east*(i*1.21f)+up*1.09f,.037f,channel,5);
            for(float h:{.54f,1.1f}) m.pipe(p+V(-2.44f,0,h),p+V(2.44f,0,h),.034f,join,6);
            safety(m,head+V(2.42f*d,-1.94f,.78f),head+V(2.42f*d,1.94f,.78f),1.04f,4);
            m.block(head+V(2.07f*d,0,-1.11f),{.42f,2.37f,.361f},patch);
            for(int k=-3;k<=3;k++){
                V foot=head+V(k*.617f,d*1.57f,.89f);
                m.beam(foot,foot+V(0,-.241f*d,1.36f-.075f*k*k),.153f,.22f,outerSkin);
                m.pipe(foot,foot+up*.234f,.114f,dull,6);
            }
        }
        m.pipe(head+up*2.62f,head+up*3.41f,.16f,shadow);
        m.ball(head+up*3.56f,.182f,marker);
        m.pipe(head+V(.5f,.8f,2),head+V(.5f,.8f,4.47f),.041f,seat,6);

        // Truss rocker seats inside the two tower legs.
        for(int d:{-1,1}) {
            m.block({d*2.47f,sign*11.68f,depthBottom-.55f},{1.31f,3.16f,3.02f},channel);
            m.block({d*2.47f,sign*11.32f,road+.6f},{1.31f,2.41f,1.57f},join);
            m.beam({d*2.47f,sign*11.21f,depthBottom-1},{d*2.47f,sign*11.21f,road+.95f},.7f,.61f,join,north);
            V start{d*3.91f,sign*11.74f,depthBottom+.21f};
            m.beam(start,start+V(4.16f*d,-1.51f*sign,.19f),.38f,.38f,dull);
            m.pipe(start+up*.46f,start+V(3.11f*d,-1.07f*sign,.62f),.282f,channel,10);
            m.block(start+up*.32f,{.47f,.81f,1.23f},patch);
            if(close){
                auto platform=m.place(spin({d*3.97f,sign*12.84f,depthBottom-1.28f},d<0?pi:0.f));
                landing(m,{},5.21f);
                access(m,{.486f,-1.52f,0},depth+2.16f,true);
            }
        }
    }

    // Paired plate girders with laced backs. Two X panels below, three above.
    auto member=[&](V p,V q,float width,float thick) {
        V forward=unit(q-p),side=cross(east,forward);
        float half=.5f*thick;
        // Solid outer webs, recessed channels at the exposed edges and open
        // transverse lacing. The low-angle highlights belong to flange lips.
        int sections=max(2,int(length(p-q)/5.72f));
        for(int d:{-1,1}){
            V normal=east*d;
            V a=p+normal*(half-.11f),b=q+normal*(half-.11f);
            m.beam(a,b,width,.211f,outerSkin,east);
            for(int sign:{-1,1}) {
                V offset=sign*side*width*.469f;
                m.beam(a+offset,b+offset,.159f,.528f,flange,east);
                V rib=offset*.815f+normal*.136f;
                m.beam(a+rib,b+rib,.167f,.084f,patch,east);
                if(close && d==-1)
                    row(m,a+rib+normal*.045f,b+rib+normal*.045f,normal,.179f,.047f);
            }
            for(int j=1;j<sections;j++){
                V c=mix(a,b,float(j)/sections)+normal*.142f;
                m.beam(c-side*(.452f*width),c+side*(.452f*width),.51f,.092f,patch,east);
                if(close && d==-1) for(float x:{-.17f,.17f}){
                    V mid=c+normal*.056f+forward*x;
                    row(m,mid-side*(.409f*width),mid+side*(.409f*width),normal,.17f,.038f);
                }
            }
        }
        m.beam(p,q,width*.466f,thick-.48f,dull,east);
        int bays=int(length(q-p)/1.12f);
        for(int j=0;j<bays;j++){
            V a=mix(p,q,float(j)/bays),b=mix(p,q,float(j+1)/bays);
            for(float sign:{-1.f,1.f}) {
                V offset=side*sign*width*.418f;
                float h=(j%2==0?.5f:-.5f)*(thick-.462f);
                m.beam(a+offset+east*h,b+offset-east*h,.156f,.107f,patch,side);
                if(j%4==0) m.beam(a+offset+east*h,a+offset-east*h,.176f,.142f,cell,side);
            }
        }
    };
    auto bar=[&](float z,float w,float d) {
        member({0,-distance(z),z},{0,distance(z),z},w,d);
    };
    auto crossLevel=[&](float z0,float z1,float w,float thick) {
        for(int s:{-1,1}) {
            V a{0,distance(z0)*s,z0},b{0,-distance(z1)*s,z1};
            member(a,b,w,thick);
            // Flared gussets where the diagonal meets a column.
            for(float x:{-.5f*thick-.054f,.5f*thick+.054f}) {
                V l=a+east*x,r=b+east*x;
                m.face(l-up*.81f,l+up*4.26f,l+unit(b-a)*5.79f,l+V(0,-s*2.67f,.38f),patch);
                m.face(r+up*.81f,r-up*4.26f,r+unit(a-b)*5.79f,r+V(0,s*2.67f,-.38f),patch);
                if(close && x<0){
                    for(auto [q,dir]:{pair{l,unit(b-a)},pair{r,unit(a-b)}}){
                        V n=cross(dir,east);
                        for(float offset:{-.56f,0.f,.56f}){
                            V v=q+n*offset-east*.028f;
                            row(m,v+dir*2.03f,v+dir*4.83f,-east,.173f,.046f);
                        }
                    }
                }
            }
        }
        float center=mix(z0,z1,distance(z0)/(distance(z0)+distance(z1)));
        for(int s:{-1,1}){
            V c{(.5f*thick+.166f)*s,0,center};
            float h=w*.963f,b=w*.917f;
            vector<V> joint{c+V(0,-.48f,h),c+V(0,.48f,h),c+V(0,b,.44f),c+V(0,b,-.44f),
                            c+V(0,.48f,-h),c+V(0,-.48f,-h),c+V(0,-b,-.44f),c+V(0,-b,.44f)};
            m.polygon(joint,-east*s*.178f,join,patch);
            c+=east*(s*.024f);
            m.face(c+up*(h*.88f),c+north*(b*.88f),c-up*(h*.88f),c-north*(b*.88f),patch);
            if(close && s<0){
                for(int j=0;j<8;j++){
                    V a=mix(c,joint[j],.922f),b=mix(c,joint[(j+1)%8],.922f);
                    row(m,a,b,-east,.184f,.049f);
                }
                for(int d:{-1,1}) {
                    V dir=unit(V(0,d,1));
                    row(m,c-dir*1.56f,c+dir*1.56f,-east,.196f,.044f);
                }
            }
        }
    };
    float bottom=base+3.61f,lower=depthBottom-1.79f;
    float upper=road+7.07f,crown=top-4.73f;
    bar(bottom,2.41f,2.77f);
    for(int i=0;i<2;i++) crossLevel(mix(bottom,lower,i*.5f),mix(bottom,lower,(i+1)*.5f),1.89f,2.53f);
    bar(lower,3.03f,4.69f);
    bar(upper,2.39f,2.92f);
    for(int i=0;i<3;i++) crossLevel(mix(upper,crown,i/3.f),mix(upper,crown,(i+1)/3.f),1.91f,2.41f);
    bar(crown,2.04f,2.89f);
    bar(top-.91f,.93f,2.81f);
    for(int i=-2;i<=2;i++){
        V p{0,i*3.98f,top-2.46f};
        m.block(p,{2.56f,i==0?1.21f:.53f,3.1f},outerSkin);
        for(int d:{-1,1}){
            m.block(p+east*d*1.31f,{.22f,i==0?1.55f:.72f,3.15f},patch);
            m.block(p+east*d*1.39f-up*1.032f,{.27f,i==0?1.64f:.84f,.37f},flange);
            if(i==0) m.block(p+east*d*1.45f+up*1.31f,{.32f,1.48f,2.68f},outerSkin);
        }
    }
    for(int d:{-1,1}){
        for(float x:{-2.3f,2.3f}) {
            m.block({x*.83f,d*11.1f,upper-.91f},{1.08f,.91f,.39f},join);
            m.block({x,d*11.1f,upper-.96f},{.22f,.85f,.97f},shadow);
            m.ball({x,d*11.1f,upper-1.33f},.22f,marker);
        }
        m.pipe({d*1.48f,-8.59f,top-.5f},{d*1.48f,8.59f,top-.5f},.072f,seat);
    }
}

void centerPier(Mesh &m) {
    auto move=m.place(Frame({W4,0,0}));
    foundation(m,61,34,9.4f);
    float z=deck(W4);
    clipped(m,8.95f,z-8.95f,49.47f,23.55f,1.28f,stone);
    for(int sign:{-1,1}) {
        for(int i=-3;i<=3;i++) {
            V base=V(i*6.23f,sign*11.79f,10);
            m.block(base+up*25.65f,{4.89f,.12f,50.7f},mat(0x9c978b,Caisson));
        }
        for(float h:{10.45f,62.4f,z-1.63f}) clipped(m,h,.63f,49.97f,24.24f,1.24f,cap);
        m.block({0,sign*11.92f,z+4.17f},{47.24f,1.5f,12.58f},stone);
        m.block({0,sign*11.92f,z+10.31f},{47.91f,1.85f,.94f},cap);
        for(int s:{-1,1}) {
            V base{sign*19.54f,s*11.08f,z+4.91f};
            m.block(base,{8.2f,4.02f,14.16f},stone);
            m.block(base+up*7.2f,{8.55f,4.38f,.62f},cap);
            m.block(base+up*7.95f,{7.53f,3.5f,.98f},stone);
            m.pipe(base+up*8.2f,base+up*9.94f,.13f,shadow);
            m.ball(base+up*10.06f,.29f,marker);
        }
    }
    m.block({0,0,z+10.93f},{46.5f,23.5f,.48f},cap);
    m.block({0,0,z+11.34f},{40.8f,21.5f,.55f},stone);
    m.pipe({0,0,z+11.49f},{0,0,z+15.24f},.13f,shadow);
}

void approach(Mesh &m) {
    float z=deck(0);
    for(float x:{0.f,-115.f,-220.f}){
        auto f=m.place(Frame({x,0,0}));
        float h=z+x*.0362f;
        clipped(m,0,h-10,15.4f,26.5f,1.06f,stone);
        clipped(m,h-10.1f,.52f,16,26.93f,1.1f,cap);
        for(int d:{-1,1}){
            m.block({0,d*11.59f,h-2.96f},{12.3f,3.94f,14.54f},stone);
            m.block({0,d*11.59f,h+4.35f},{12.7f,4.19f,.39f},cap);
        }
    }
}

// Plate edges and shallow stiffeners remain visible from the city side of W2.
void trussDetail(Mesh &m,V lo,V hi,V loNext,V hiNext,int side,int i){
    V out=north*side;
    V p=i%2?hi:lo,q=i%2?loNext:hiNext;
    V axis=unit(q-p),across=cross(north,axis);
    // The outside face of a diagonal is divided into two flanges with lacing
    // between them. Keep the tie plates wider at the load-bearing panel points.
    for(int n:{-1,1}){
        V edge0=out*.377f+across*(n*.245f);
        m.beam(p+edge0,q+edge0,.126f,.129f,edge,north);
        m.beam(lo+east*n*.168f+out*.226f,hi+east*n*.168f+out*.226f,.087f,.092f,join,north);
    }
    for(int j=0;j<16;j++){
        V a=mix(p,q,j/16.f)+out*.352f,b=mix(p,q,(j+1)/16.f)+out*.352f;
        V e=across*(j%2?.215f:-.215f);
        m.beam(a+e,b-e,.087f,.077f,join,north);
        if(j%4==0) m.beam(a-e,a+e,.159f,.083f,steel,north);
    }
    for(int level=0;level<2;level++){
        V start=(level?lo:hi)+out*.49f,end=(level?loNext:hiNext)+out*.49f;
        for(float z:{-.28f,.28f})
            m.beam(start+up*z,end+up*z,.066f,.085f,channel,north);
        for(int j=0;j<8;j++){
            V edge=mix(start,end,j*.125f);
            m.block(edge,{.092f,.12f,.785f},join);
        }
        float dir=level?1:-1;
        V mid=start+out*.13f;
        m.block(mid,{1.38f,.183f,1.07f},patch);
        m.block(mid+up*(dir*.582f),{.87f,.246f,.77f},join);
        m.pipe(mid+out*.09f,mid+out*.21f,.194f,seat,9);
        for(float z:{-.39f,.39f}){
            V a=mid+out*.105f+up*z;
            row(m,a-east*.63f,a+east*.63f,out,.21f,.051f);
        }
    }
    for(int j=0;j<7;j++){
        V corner=mix(lo,loNext,j/7.f)+out*.38f;
        m.beam(corner+up*.59f,corner+out*.94f+up*1.44f,.11f,.171f,seat,north);
        V edge=mix(hi,hiNext,j/7.f)+out*.32f;
        m.block(edge+up*.787f,{.107f,.153f,.616f},channel);
        V floor=corner+up*3.62f;
        if(j%3==0) m.beam(floor-out*.99f,floor+out*.49f,.212f,.34f,channel);
    }
    // The concrete slab and the conduit above the inspection walk.
    m.beam(lo+up*3.27f,loNext+up*3.27f,.88f,.29f,seat);
    for(float z:{1.19f,2.01f,3.51f}){
        V r=up*z+out*.339f;
        m.pipe(lo+r,loNext+r,.084f,channel,7,false);
    }
    if(i%7==0){
        V ladder=lo+out*.84f;
        for(int d:{-1,1}) {
            V foot=ladder+east*d*.333f;
            m.pipe(foot+up*1.61f,foot+up*4.09f,.054f,edge,6);
        }
        for(int j=0;j<7;j++){
            V p=ladder+up*(1.88f+.32f*j);
            m.pipe(p-east*.33f,p+east*.33f,.042f,channel,5);
        }
        m.block(lo+out*.49f+up*4.23f,{1.11f,.46f,1.17f},seat);
        m.block(lo+out*.746f+up*4.23f,{.93f,.071f,.94f},join);
    }
}

void road(Mesh &m,float start,float end,int panels,bool suspended,float h0,float h1,float sag){
    auto cable=[&](float u,int d) {
        return V(mix(start,end,u),d*halfRoad,mix(h0,h1,u)-4*u*(1-u)*sag);
    };
    auto pos=[&](float x,float y,float z){ return V(x,y,deck(x)+z); };
    if(suspended) for(int d:{-1,1}) {
        for(int j=0;j<panels*3;j++){
            V a=cable(float(j)/(panels*3),d),b=cable(float(j+1)/(panels*3),d);
            m.pipe(a,b,cableRadius,wrapping,18,false);
            for(float r:{-.28f,.28f}) {
                V hand=V(0,r,1.33f);
                m.pipe(a+hand,b+hand,.043f,cables,5,false);
                if(a.x<W3&&a.x>12) {
                    m.pipe(a+hand-up*.47f,b+hand-up*.47f,.019f,cables,4,false);
                    m.pipe(a+hand,a+V(0,r,.19f),.037f,channel,5,false);
                    if(j%3==0) m.pipe(a+hand,a+hand+V(0,-r,.37f),.046f,channel,6,false);
                }
            }
        }
    }
    for(int i=0;i<panels;i++){
        float u=float(i)/panels;
        float x=mix(start,end,u),y=mix(start,end,float(i+1)/panels);
        Mat slab=mat(0x83827e,Concrete);
        for(float z:{0.f,-lowDeck}){
            m.beam(pos(x,0,z-.23f),pos(y,0,z-.23f),20.33f,.46f,slab);
            for(int j=-6;j<=6;j++){
                float a=j*1.53f;
                m.beam(pos(x,a,z-.905f),pos(y,a,z-.905f),.30f,.94f,shadow);
            }
            for(float t:{x,.5f*(x+y)}) {
                m.beam(pos(t,-10.23f,z-1.46f),pos(t,10.23f,z-1.46f),.45f,1.32f,channel);
            }
        }
        for(int d:{-1,1}) {
            float side=halfRoad*d;
            V lo=pos(x,side,-depth),hi=pos(x,side,0);
            V loNext=pos(y,side,-depth),hiNext=pos(y,side,0);
            for(float z:{0.f,-depth}) {
                V a=hi+up*z,b=hiNext+up*z;
                m.beam(a,b,.86f,.96f,steel);
                for(float h:{-.45f,.45f})
                    m.beam(a+up*h,b+up*h,1.01f,.126f,edge);
                m.block(a,{1.27f,1.16f,1.25f},join);
            }
            m.beam(lo,hi,.33f,.42f,steel,east);
            for(int e:{-1,1}){
                V flange=east*(.196f*e);
                m.beam(lo+flange,hi+flange,.456f,.067f,edge,east);
            }
            // Warren truss, vertical floor beam at every panel joint.
            V a=i%2?hi:lo,b=i%2?loNext:hiNext;
            m.beam(a,b,.52f,.65f,steel);
            for(float s:{-.25f,.25f}) m.beam(a+north*s,b+north*s,.093f,.72f,join);
            m.beam(lo,loNext-V(0,2*side,0),.33f,.34f,shadow);
            m.beam(lo,loNext,.31f,.34f,channel);
            if(x<W3 && x>80) trussDetail(m,lo,hi,loNext,hiNext,d,i);
            V outside=north*(d*.56f);
            for(float h:{0.f,-depth}){
                float sign=h<0?1:-1;
                V pin=hi+outside+up*h;
                m.face(pin+V(-1.22f,0,-.22f*sign),pin+V(1.22f,0,-.22f*sign),
                       pin+V(.35f,0,1.13f*sign),pin+V(-.35f,0,1.13f*sign),join);
            }
            V curb=up*.655f;
            m.beam(hi+curb,hiNext+curb,.57f,.62f,join);
            m.beam(hi+up*.989f,hiNext+up*.989f,.145f,.127f,steel);
            m.beam(lo+outside*1.46f+up*1.6f,loNext+outside*1.46f+up*1.6f,.97f,.25f,join);
            for(float h:{2.24f,2.76f}) {
                V rail=outside*2.19f+up*h;
                m.pipe(lo+rail,loNext+rail,.062f,channel,6,false);
            }
            for(int post=0;post<3;post++){
                V foot=mix(lo,loNext,post/3.f)+outside*2.19f;
                m.pipe(foot+up*1.57f,foot+up*2.79f,.053f,join,5,false);
            }
            if(i%4==1){
                V base=hi+outside;
                m.block(base+up*.37f,{.38f,.47f,.99f},channel);
                m.cone(base,base+up*8.17f,.112f,.071f,channel,7);
                m.bend(base+up*7.73f,base+up*8.81f,base+up*8.71f-outside*4.36f,.087f,join,7,6);
                m.block(base+up*8.64f-outside*4.41f,{.47f,1.21f,.18f},seat);
                m.block(base+up*8.53f-outside*4.41f,{.41f,1.03f,.07f},edge);
                if(i%12==1) {
                    m.block(base+up*2.42f,{.276f,.42f,.88f},edge);
                    m.block(base+up*2.63f+outside*.41f,{.174f,.067f,.077f},shadow);
                }
            }
            if(!suspended || i==0) continue;
            V cap=cable(u,d),axis=unit(cable(u+.001f,d)-cable(u-.001f,d));
            m.pipe(cap-axis*.42f,cap+axis*.42f,.392f,join,16);
            m.pipe(cap,cap+up*1.31f,.061f,channel,6);
            if(x<W3) for(int j:{-1,1}){
                V p=cap+axis*j*.352f;
                m.pipe(p-axis*.069f,p+axis*.069f,.425f,edge,16);
                m.block(p,{.084f,1.016f,.132f},seat);
                for(int e:{-1,1}){
                    V head=p+north*(.448f*e);
                    m.pipe(head-up*.117f,head+up*.123f,.054f,bolt,6);
                }
            }
            if(cap.z<=hi.z+.74f) continue;
            // Two 2¼-inch ropes over each side of the band. The short
            // fabricated hangers in the side spans also carry compression.
            if(panels==39 && (h0<h1?i==1:i==panels-1)){
                m.beam(hi,cap,.394f,.431f,join,north);
                for(int e:{-1,1}) m.beam(hi+east*(e*.194f),cap+east*(e*.194f),.59f,.077f,flange,east);
            } else for(int j:{-1,1}) for(int e:{-1,1}) {
                V clevis=hi+V(j*.196f,e*.231f,.63f);
                V sling=cap+V(j*.196f,e*.389f,0);
                m.pipe(clevis,sling,ropeRadius,cables,7,false);
                m.cone(clevis,clevis+up*.565f,.11f,.042f,join,9);
                if(x<W3 && e==1) {
                    m.sweep(9,6,cables,[&](float u){
                        float angle=u*pi;
                        return pair{cap+V(j*.196f,.39f*cosf(angle),.391f*sinf(angle)),ropeRadius};
                    },east);
                }
            }
            m.block(hi+up*.71f,{.86f,.62f,.56f},channel);
            if(x<W3 && cap.z-hi.z>24.f){
                // Spacers maintain separation within the paired suspender ropes.
                for(float k=hi.z+10.3f;k<cap.z-5;k+=14.61f) {
                    V center{hi.x,hi.y,k};
                    m.block(center,{.464f,.735f,.054f},join);
                }
            }
        }
    }
}
}
void bridge(Mesh &m) {
    auto r=m.place(reference);
    approach(m);
    for(float s:{W2,W3,W5,W6}) tower(m,s);
    centerPier(m);
    road(m,-314,0,31,false,0,0,0);
    // 38 + 77 + 38 bands per cable in each crossing, 612 in all.
    road(m,0,W2,39,true,deck(0)+2.12f,saddle(W2),17.6f);
    road(m,W2,W3,78,true,saddle(W2),saddle(W3),68.14f);
    road(m,W3,W4-21.55f,39,true,saddle(W3),deck(W4)+7.07f,16.98f);
    road(m,W4+21.55f,W5,39,true,deck(W4)+7.07f,saddle(W5),16.98f);
    road(m,W5,W6,78,true,saddle(W5),saddle(W6),68.14f);
    road(m,W6,YBI,39,true,saddle(W6),deck(YBI)+2.12f,17.6f);
    road(m,YBI,YBI+185,19,false,0,0,0);
}

void bridgeVehicles(Mesh &m,float t,float sample) {
    auto survey=m.place(reference);
    Seed s(3947);
    for(int d:{-1,1}) for(int i=0;i<5;i++) {
        float y=(-7.18f+3.59f*i)*d;
        float speed=(16.84f+1.13f*i+d*.8f)*d;
        // Each lane advances independently and continuously, including at the two ends.
        float a=-1880.f;
        while(a<4500){
            a+=s.range(20,77);
            float x=a+speed*t;
            bool truck=s.chance(i<3?.088f:.017f);
            bool suv=s.chance(.57f);
            float size=s.range(.89f,1.11f);
            U paint=s.choose<U>({0xe7e6e3,0xe8e7e6,0xd3d5d3,0xb0aeaa,0x868682,0x262729,
                0x313b46,0x1d2025,0x536673,0xa33421,0x2a3944,0xbfbbb2,0xe0e3e7});
            float xm=a+speed*sample;
            if(xm < -312 || xm > YBI+167) continue;
            V base{x,y,deck(x)+(d>0?-lowDeck:0)};
            V forward{float(d),0,d*.5f*(deck(x+1)-deck(x-1))};
            auto vehicle=m.place(facing(base,forward));
            Mat color=mat(paint,CarPaint);
            bool near=xm>-70 && xm<W3;
            if(truck) {
                m.block({0,0,1.91f},{2.51f,8.9f,2.96f},mat(0xd6d4d0));
                m.block({0,5.78f,1.21f},{2.4f,2.5f,1.97f},color);
                m.block({0,5.28f,2.53f},{2.37f,1.91f,.77f},mat(0x17242a,VehicleGlass));
                m.block({0,5.28f,2.98f},{2.45f,2.1f,.23f},color);
                if(near) {
                    m.block({0,4.97f,3.31f},{2.22f,1.43f,.53f},color);
                    m.block({0,0,3.427f},{2.56f,8.87f,.077f},join);
                    m.block({0,0,.59f},{2.57f,9.05f,.17f},seat);
                    for(int d:{-1,1}){
                        m.block({1.26f*d,-.76f,1.89f},{.031f,4.6f,.311f},color);
                        m.block({1.17f*d,-4.5f,1.98f},{.147f,.13f,2.86f},seat);
                        for(float y:{-3.51f,-2.34f,3.2f,5.85f}){
                            V axle{d*1.21f,y,.48f};
                            m.pipe(axle,axle-east*(.51f*d),.473f,tar,7);
                        }
                    }
                }
            } else {
                m.block({0,0,.65f},{1.88f*size,4.71f*size,.85f},color);
                float len=suv?3.12f:2.17f;
                m.block({0,-.29f,1.18f},{1.68f*size,len,suv?.68f:.43f},mat(0x1a252a,VehicleGlass));
                m.block({0,-.32f,suv?1.59f:1.47f},{1.66f*size,len-.14f,.19f},color);
                if(near) {
                    for(int d:{-1,1}) {
                        V p{d*.79f*size,-.3f,0};
                        m.block(p+up*1.24f,{.151f,.142f,.61f},color);
                        for(int dir:{-1,1}){
                            V edge=p+north*(dir*.5f*len);
                            m.beam(edge+up*1.54f,edge+V(0,.41f*dir,.97f),.14f,.14f,color);
                            V wheel{.918f*size*d,dir*size*1.52f,.338f};
                            m.pipe(wheel,wheel-east*d*.29f,.331f,tar,7);
                            V light{.59f*d,dir*size*2.35f,.76f};
                            m.block(light,{.36f,.12f,.157f},dir<0?mat(0xb7301f,Light):mat(0xfff5dd,Light));
                        }
                    }
                }
            }
        }
    }
}
