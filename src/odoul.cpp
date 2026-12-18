#include "mission.hpp"

// Third Street across Mission Creek. All stations below are relative to
// the heel of the movable leaf, with the shore on the negative y side.
namespace {
using namespace creek;
const Mat web=mat(0x414447,TowerWeb),black=mat(0x252829,Enamel);
const Mat paint=mat(0x45484b,TowerPlate),edge=mat(0x4b4c4d,Gusset);
const Mat pin=mat(0x515257,Fastener),chrome=mat(0xb1b5a5,Galvanized);
const Mat iron=mat(0x292c2c,Handrail),bar=mat(0x383b38,Handrail);
const Mat stone=mat(0xb7b1a2,Aggregate),cap=mat(0xd9d3c9,ConcreteCap);
const Mat creosote=mat(0x362b23,Timber),tarmac=mat(0x666464,Bitumen);
const Mat timber=mat(0x997f64,Plank),sheet=mat(0x65615a,Grating);
const Mat stripe=mat(0xe2a51c,Striping),white=mat(0xf0eee3,Striping);
const Mat lens=mat(0xffecbf,Light),pane=mat(0x7b8584,SashGlass);
constexpr float width=4.632f;
constexpr float chord=8.34f;
constexpr float pitchLength=spanLength/6;
constexpr float base=-.16f;
constexpr float roadTop=road+deck;

void rivet(Mesh &m,V p,V n,float radius=.021f){
    m.cone(p-n*.005f,p+n*.012f,radius,radius*.774f,pin,7);
}

// A built-up box member has two cover plates with angle irons on
// their inside edges. The open faces are stitched with flat X lacing.
void girder(Mesh &m,V a,V b,float w,float h,V side,bool laced,bool detail=false) {
    float span=length(b-a);
    auto local=m.place(stand(a,b-a,side));
    float t=clamp(.049f*w,.014f,.043f);
    for(int d:{-1,1}){
        float x=d*(w-t)/2;
        m.bevel({x,0,span/2},{t,h,span},t*.135f,paint);
        for(int j:{-1,1}){
            float y=j*(h*.5f-1.61f*t);
            m.block({x-1.67f*t*d,y,span/2},{2.79f*t,t,span},edge);
            if(detail){
                int count=max(1,int(span/.193f));
                for(int k=0;k<count;k++)
                    rivet(m,{d*.5f*w,y,(k+.5f)*span/count},east*d,.017f);
            }
        }
    }
    if(!laced){
        m.block({0,0,span/2},{w-t,t,span},web);
        return;
    }
    int count=max(1,int(roundf(span/(w*1.18f))));
    float interval=span/count;
    for(int j:{-1,1}){
        for(int i=0;i<count;i++){
            float z=i*interval;
            for(int d:{-1,1}){
                V a{d*(w*.5f-t),j*(h*.5f-2.49f*t)+d*.34f*t,z};
                V b{-a.x,a.y,z+interval};
                m.beam(a,b,w*.145f,.65f*t,web,north);
                if(detail)rivet(m,a+north*(.36f*t*j),north*j,.015f);
            }
        }
    }
}

void post(Mesh &m,V bottom,float height){
    m.lathe(bottom,{{.089f,0},{.09f,.026f},{.065f,.052f},{.045f,.124f},
                    {.043f,height-.054f},{.062f,height-.029f},{.06f,height+.012f},
                    {.026f,height+.057f},{0,height+.06f}},iron,12,true);
    for(float h:{.203f,.42f,.662f,height}){
        m.pipe(bottom+up*(h-.046f),bottom+up*(h+.048f),.057f,bar,12);
        m.ring(bottom+up*(h-.039f),up,.056f,.008f,iron,12,5);
    }
    for(int d:{-1,1})m.pipe(bottom+east*(.066f*d),bottom+east*(.066f*d)+up*.044f,.012f,pin,6);
}
void rails(Mesh &m,float x,float from,float to,float z,float height,float step=1.85f){
    int n=max(1,int(roundf((to-from)/step)));
    for(int j=0;j<=n;j++)post(m,{x,mix(from,to,float(j)/n),z},height);
    for(float h:{.203f,.42f,.662f,height})
        m.pipe({x,from,z+h},{x,to,z+h},h==height?.037f:.029f,iron,12);
}
void upperRail(Mesh &m,V a,V b){
    int count=max(1,int(length(b-a)/1.6f));
    for(int i=0;i<=count;i++){
        V p=mix(a,b,float(i)/count);
        m.pipe(p,p+up*1.05f,.024f,paint,6);
    }
    for(float z:{.51f,.774f,1.05f})m.pipe(a+up*z,b+up*z,.022f,bar,7);
}

void deckGrille(World &world,Frame origin) {
    // Open metal grid over the channel, repeated in six-foot panels.
    U panel=world.create();
    Mesh &m=world.parts[panel];
    float len=spanLength/24,screen=1.51f;
    for(int i=0;i<32;i++) {
        float x=screen*i/32;
        m.block({x,len/2,-.041f},{.008f,len,.082f},sheet);
    }
    for(int i=0;i<18;i++){
        float y=len*i/18;
        m.block({screen*.5f,y,-.019f},{screen,.009f,.036f},chrome);
        for(int j=0;j<16;j++) {
            float x=screen*j/16;
            m.beam({x,y,-.008f},{x+screen/16,y+len/18,-.008f},.0058f,.009f,sheet);
        }
    }
    for(int i=0;i<24;i++){
        for(float offset:{-7.98f,-6.47f,-3.02f,-1.51f,0.f,1.51f,5.04f,6.55f})
            world.use(panel,origin.local(Frame({offset,len*i,roadTop})));
    }
}

void surfaces(Mesh &m){
    Seed s(132031);
    float start=148.2f-hinge,end=landing-apron-hinge;
    // Concrete approaches and timber cantilever on the cove side.
    for(auto [a,b]:vector<pair<float,float>>{{start,0},{spanLength,end}}) {
        float y=(a+b)/2,span=b-a;
        m.block({0,y,roadTop-.39f},{16.26f,span,.773f},tarmac);
        m.block({-9.485f,y,deck-.238f},{2.875f,span,.476f},stone);
        m.block({9.455f,y,deck-.238f},{2.859f,span,.476f},stone);
        for(int d:{-1,1}) {
            m.block({.106f*d,y,roadTop-.001f},{.106f,span,.005f},stripe);
            if(d>0)m.block({3.422f,y,roadTop},{.142f,span,.004f},white);
            m.block({8.173f*d,y,deck-.054f},{.254f,span,.11f},cap);
            if(d<0){
                Mat curbPaint=mat(0xb54131,Striping);
                m.plane({-8.174f,y,deck+.0028f},east*.218f,north*span,curbPaint);
                m.plane({-8.044f,y,deck-.046f},north*span,up*.088f,curbPaint);
            }
            for(float k=a;k<b;k+=2.408f)
                m.block({9.512f*d,k,deck},{2.716f,.014f,.003f},web);
        }
    }
    for(float y:{0.f,spanLength}){
        m.block({0,y,roadTop-.049f},{16.36f,.23f,.081f},sheet);
        for(float v:{-.106f,.106f})m.block({0,y+v,roadTop-.012f},{16.39f,.054f,.024f},edge);
    }
    float mid=spanLength/2;
    for(int d:{-1,1}){
        for(float x:{3.098f,4.954f,8.071f}){
            m.block({d*x,mid,roadTop-.141f},{.162f,spanLength,.247f},paint);
        }
        m.block({.102f*d,mid,roadTop},{.089f,spanLength,.004f},stripe);
        m.block({d*4.032f,mid,roadTop-.001f},{1.939f,spanLength,.165f},web);
        m.block({d*3.186f,mid,roadTop+.078f},{.295f,spanLength,.16f},cap);
        m.block({d*4.9f,mid,roadTop+.078f},{.266f,spanLength,.16f},cap);
        m.block({d*8.147f,mid,deck-.102f},{.186f,spanLength,.204f},cap);
        m.block({d*9.503f,mid,deck-.109f},{2.801f,spanLength,.152f},black);
        for(int k=0;k<282;k++) {
            float pitch=spanLength/282;
            float y=(k+.5f)*pitch;
            m.block({d*4.053f,y,deck-.043f},{1.48f,pitch-.005f,.075f},tint(timber,s.range(.68f,1.13f)));
            m.block({d*9.53f,y,deck-.024f+s.around(.0009f)},{2.662f,pitch-.0038f,.048f},
                    tint(timber,s.range(.767f,1.27f)));
            if(d<0)for(float x:{8.402f,9.208f,10.521f}) {
                V hole{d*x,y+s.around(.028f),deck};
                m.pipe(hole-up*.001f,hole+up*.0014f,.012f,web,8);
            }
        }
        for(auto [a,b]:vector<pair<float,float>>{{d<0?-9.51f:start+.22f,-.113f},
                       {.149f,spanLength-.151f},{spanLength+.15f,end-.112f}}) {
            m.block({d*10.877f,(b+a)/2,deck-.018f},{.175f,b-a,.154f},edge);
            rails(m,d*10.856f,a,b,deck+.047f,1.033f);
        }
    }
    for(auto [a,b]:vector<pair<float,float>>{{start,-.114f},{.113f,spanLength-.114f},{spanLength+.113f,end}}) {
        m.block({-3.366f,(a+b)*.5f,deck-.072f},{.369f,b-a,.16f},cap);
        rails(m,-3.378f,a,b,deck+.008f,.937f,2.477f);
    }
    // Lateral stiffeners carry the deck plate and the two cantilevers.
    for(int i=0;i<=24;i++){
        float y=i*spanLength/24;
        m.block({0,y,-.561f},{21.84f,.174f,.641f},web);
        m.block({0,y,-.879f},{21.91f,.371f,.052f},paint);
        for(int d:{-1,1})m.beam({d*4.48f,y,-1.31f},{d*10.613f,y,-.307f},.234f,.193f,edge);
    }
}

void truss(Mesh &m){
    for(int d:{-1,1}){
        float x=width*d;
        girder(m,{x,0,-.621f},{x,spanLength,-.621f},.85f,1.27f,east,false);
        girder(m,{x,0,chord},{x,5*pitchLength,chord},.629f,.706f,east,true,true);
        for(int k=0;k<=5;k++){
            float y=k*pitchLength;
            V foot{x,y,base},top{x,y,chord};
            girder(m,foot,top,.522f,.513f,east,true,true);
            int dir=k<3?1:-1;
            if(k!=2 && k!=3)
                girder(m,top,foot+north*(dir*pitchLength),.399f,.472f,east,true,true);
            if(k==2 || k==3)girder(m,top,foot+north*(dir*pitchLength),.285f,.298f,east,false,true);
            if(k==5){
                V point{x,spanLength,base};
                girder(m,top,point,.641f,.734f,east,true,true);
                m.bevel(point,{.93f,1.412f,.52f},.032f,edge);
                if(d<0) {
                    V high=top+up*.49f,low=point+up*.49f;
                    upperRail(m,high,low);
                    for(int i=0;i<37;i++)
                        m.block(mix(low,high,(i+.5f)/37),{.518f,.274f,.039f},sheet);
                }
            }
            for(int face:{-1,1}){
                for(int j=0;j<2;j++){
                    V p{x+face*(j?.343f:.313f),y,j?chord-.17f:deck+.266f};
                    m.bevel(p,{.053f,1.128f,j?1.021f:.624f},.009f,edge);
                    for(int col=-3;col<=3;col++)for(int row:{-1,1})
                        rivet(m,p+V(face*.027f,col*.151f,row*(j?.389f:.237f)),east*face,.027f);
                }
            }
        }
    }
    for(int i=0;i<6;i++){
        float y=i*pitchLength;
        girder(m,{-width,y,chord-.211f},{width,y,chord-.211f},.396f,.497f,north,false);
        for(int d:{-1,1}){
            V top{d*width,y,chord};
            girder(m,top-up*1.63f,top-east*(d*1.67f),.161f,.166f,north,true);
            if(i<5)girder(m,top,{-d*width,y+pitchLength,chord},.157f,.178f,up,true);
            V p=top-east*(d*.771f)-up*.639f;
            m.pipe(p,p-up*.382f,.034f,edge,8);
            m.cone(p-up*.321f,p-up*.47f,.089f,.208f,paint,12);
            m.oval(p-up*.458f,{.188f,.188f,.064f},lens,12,5);
        }
    }
    for(int d:{-1,1}) {
        V top{d*width,0,chord+.611f};
        m.block(top+north*3.71f,{.79f,8.17f,.087f},sheet);
        upperRail(m,top+east*(d*.38f),top+east*(d*.38f)+north*7.716f);
    }
    m.block({0,pitchLength,chord+.611f},{11.121f,1.1f,.086f},sheet);
    for(int d:{-1,1})upperRail(m,{-5.51f,pitchLength+d*.498f,chord+.647f},
                                      {5.51f,pitchLength+d*.498f,chord+.647f});
}

void weight(Mesh &m,int d){
    float x=4.37f*d,y=-29.54f;
    vector<V> profile={{x-1.84f,y-2.84f,18.72f},{x-1.84f,y-2.322f,12.02f},
                       {x-1.84f,y-.928f,7.328f},{x-1.84f,y+3.138f,7.328f},
                       {x-1.84f,y+2.368f,18.69f}};
    m.polygon(profile,east*3.68f,mat(0xa29e92,Foundation),mat(0xb7b2a5,Foundation));
    for(int j:{-1,1}){
        V capPlate{x+j*1.972f,y,19.173f};
        m.bevel(capPlate,{.362f,2.139f,1.722f},.12f,edge,2);
        m.pipe(capPlate+east*(j*.17f),capPlate+east*(j*.335f),.442f,paint,24);
        m.pipe(capPlate+east*(j*.328f),capPlate+east*(j*.408f),.238f,web,16);
    }
    for(float z:{10.931f,13.471f,16.01f,17.841f})for(int j:{-1,1}){
        V hole{x+j*1.413f,y-2.831f+.076f*(18.71f-z),z};
        m.pipe(hole-north*.068f,hole+north*.09f,.069f,web,9);
    }
}

void gearing(Mesh &m){
    const float rear=-18.32f,front=-8.91f;
    for(int d:{-1,1}){
        float x=width*d;
        V head{x,rear,18.51f},elbow{x,front,12.13f},toe{x,0,.714f};
        girder(m,{x,rear,base},head,.827f,.804f,east,true,true);
        girder(m,{x,rear,.214f},elbow,.532f,.642f,east,true,true);
        girder(m,toe,elbow,.811f,1.068f,east,true,true);
        girder(m,elbow,head,.872f,.826f,east,true);
        girder(m,head,{x,-29.54f,19.17f},.851f,1.014f,east,true);
        girder(m,{x,-17.74f,12.41f},{x,-27.52f,12.41f},.749f,.72f,east,true);
        girder(m,{x,front,12.13f},{x,3.82f,8.39f},.42f,.344f,east,false);
        girder(m,{x,0,.751f},{x,rear,11.82f},.451f,.742f,east,true);
        for(V p:{head,elbow,toe}){
            m.bevel(p,{1.183f,1.911f,1.66f},.094f,edge);
            m.pipe(p-east*.802f,p+east*.802f,.612f,paint,24);
            m.pipe(p-east*.918f,p+east*.918f,.27f,web,16);
            for(int j=0;j<12;j++){
                V off=V(0,cosf(tau*j/12),sinf(tau*j/12))*.486f;
                rivet(m,p+off+east*(d*.803f),east*d,.037f);
            }
        }
        weight(m,d);
        // Steps and a maintenance walk alongside the long lever.
        V high=head+east*(d*.711f)+up*.612f,low=elbow+east*(d*.711f)+up*.612f;
        upperRail(m,high,low);
        for(int j=0;j<39;j++)m.block(mix(high,low,j/38.f),{.632f,.341f,.061f},web);
        m.block({x+d*.473f,-8.78f,12.03f},{1.81f,3.369f,.163f},web);
        upperRail(m,{x+d*1.261f,-10.32f,12.13f},{x+d*1.261f,-7.244f,12.13f});
    }
    for(float h:{11.92f,16.62f,19.329f}){
        float y=-29.541f;
        girder(m,{-4.32f,y,h},{4.32f,y,h},.653f,.691f,north,true);
    }
    for(int d:{-1,1})girder(m,{d*3.12f,-29.54f,12.14f},{-d*3.12f,-29.54f,16.61f},.319f,.327f,north,false);
    for(float z:{9.44f,13.51f,17.94f}){
        girder(m,{-width,rear,z},{width,rear,z},.717f,.578f,north,true);
        if(z<16)for(int d:{-1,1})girder(m,{d*width,rear,z},{-d*width,rear,z+4.021f},.349f,.346f,north,true);
    }
    for(int d:{-1,1}) {
        girder(m,{d*width,rear,18.51f},{-d*width,-29.54f,19.17f},.51f,.51f,up,true);
        girder(m,{d*width,rear,7.68f},{-d*width,front,7.68f},.28f,.36f,up,true);
    }
    m.block({0,-14.3f,7.258f},{11.77f,9.434f,.611f},paint);
    m.block({0,-14.3f,6.95f},{8.61f,8.63f,.044f},stone);
    for(int j=-4;j<=4;j++)m.block({j*1.161f,-14.3f,6.861f},{.129f,9.42f,.214f},edge);
    m.block({0,-14.3f,8.93f},{8.412f,6.874f,2.903f},paint);
    m.block({0,-14.3f,10.471f},{8.76f,7.192f,.207f},edge);
    for(int d:{-1,1}){
        upperRail(m,{-5.78f,-14.3f+d*4.58f,7.56f},{5.78f,-14.3f+d*4.58f,7.56f});
        upperRail(m,{d*5.78f,-18.88f,7.56f},{d*5.78f,-9.72f,7.56f});
        for(int i=-2;i<=2;i++){
            V p{i*1.56f,-14.3f+d*3.439f,9.112f};
            m.block(p,{1.16f,.116f,1.234f},pane);
            m.block(p+north*(d*.052f),{1.2f,.061f,.048f},edge);
            m.block(p+north*(d*.052f),{.046f,.061f,1.251f},edge);
        }
    }
}

void house(Mesh &m,bool south){
    V center=south?V(-14.015f,spanLength+6.774f,deck):V(-14.378f,-14.81f,deck);
    auto place=m.place(scaled(center,south?V(.812f,.781f,.866f):V(1)));
    Mat plaster=mat(0xe3d2b4,Stucco),shingle=mat(0x505757,Panel),trim=mat(0xffefd3,Enamel);
    m.block({0,0,-.348f},{8.129f,9.873f,.69f},stone);
    m.block({0,0,1.631f},{5.827f,7.692f,3.256f},plaster);
    m.block({0,0,.168f},{6.044f,7.872f,.335f},stone);
    for(int d:{-1,1}) {
        V a{d*3.331f,-4.22f,3.42f},b{d*3.331f,4.22f,3.42f};
        m.face(a,b,{0,.91f,4.51f},{0,-.91f,4.51f},shingle);
        m.triangle(a,{-a.x,a.y,a.z},{0,-.91f,4.51f},shingle);
        m.triangle(b,{-b.x,b.y,b.z},{0,.91f,4.51f},shingle);
        m.block({d*3.282f,0,3.282f},{.214f,8.49f,.292f},trim);
        m.block({0,4.167f*d,3.282f},{6.57f,.233f,.292f},trim);
        for(int i=-1;i<=1;i++){
            V p{d*2.915f,i*2.421f,1.842f};
            m.block(p,{.15f,1.825f,1.622f},trim);
            m.block(p+east*(d*.057f),{.189f,1.637f,1.433f},pane);
            m.block(p+east*(d*.15f),{.046f,.052f,1.379f},paint);
            m.block(p+V(0,0,-.818f),{.431f,2.033f,.122f},trim);
            m.block(p+V(d*.14f,0,.434f),{.079f,1.68f,.052f},edge);
        }
        m.block({-.774f,d*3.871f,1.131f},{1.157f,.121f,2.262f},paint);
        m.block({-.774f,d*3.964f,1.569f},{.961f,.084f,1.12f},pane);
        m.block({1.302f,d*3.862f,1.841f},{1.812f,.172f,1.511f},pane);
        for(int j=-3;j<=3;j++){
            float x=1.302f+j*.281f;
            m.block({x,d*3.972f,1.84f},{.047f,.062f,1.574f},bar);
        }
        for(float z:{1.072f,2.024f,2.622f}){
            m.block({1.302f,d*3.956f,z},{1.936f,.144f,.097f},trim);
            m.block({-.774f,d*4.02f,z},{1.017f,.089f,.073f},trim);
        }
        m.block({-.433f,d*4.087f,1.02f},{.162f,.091f,.049f},chrome);
        m.block({1.302f,d*3.943f,1.007f},{2.063f,.433f,.138f},trim);
        m.oval({2.517f,d*3.912f,2.602f},{.15f,.139f,.17f},lens,10,5);
    }
    m.pipe({1.82f,2.141f,3.768f},{1.82f,2.141f,5.212f},.109f,paint);
    m.block({1.82f,2.141f,5.224f},{.331f,.355f,.067f},web);
    rails(m,-3.937f,-4.87f,4.848f,.002f,1.002f);
    for(float y:{-3.804f,3.804f}){
        m.block({0,y,-3.318f},{7.74f,.523f,5.415f},stone);
        m.block({0,y,-.829f},{8.08f,.679f,.382f},edge);
    }
    for(float x:{-2.419f,.484f,2.418f}){
        m.block({x,3.911f,2.83f},{.16f,.387f,.167f},paint);
        m.oval({x,4.12f,2.816f},{.073f,.062f,.068f},lens,8,6);
    }
}

void tenderStation(Mesh &m){
    // Two levels, red siding and a projecting green observation deck.
    auto baseFrame=m.place(spin({-15.215f,spanLength+23.93f,deck},-.348f)
                           .local(scaled({},V(.944f,.944f,.941f))));
    const Mat siding=mat(0x8f3030,Panel),green=mat(0x478370,MarinePaint);
    const Mat trim=mat(0xc6c4b2,Enamel),dark=mat(0x2d433b,Enamel);
    m.block({0,0,-2.481f},{8.912f,8.927f,4.968f},stone);
    m.block({0,0,2.497f},{6.114f,6.123f,4.997f},siding);
    m.block({0,0,.219f},{6.21f,6.21f,.442f},stone);
    m.block({0,0,3.916f},{8.723f,8.719f,.268f},trim);
    m.block({0,0,5.746f},{5.972f,5.971f,1.637f},mat(0x243c43,CurtainWall));
    m.block({0,0,6.648f},{6.984f,6.978f,.315f},siding);
    m.block({0,0,6.873f},{7.416f,7.415f,.178f},green);
    for(int side=0;side<4;side++){
        auto wall=m.place(spin({},side*pi/2));
        m.triangle({-3.708f,-3.708f,6.956f},{3.708f,-3.708f,6.956f},{0,0,8.032f},green);
        for(int k=-7;k<=7;k++){
            float x=.516f*k;
            m.beam({x,-3.691f,6.971f},{x,-abs(x),8.055f-.291f*abs(x)},.026f,.031f,dark);
            m.pipe({x,-4.278f,4.013f},{x,-4.278f,5.135f},.022f,dark,6);
        }
        for(int k=-3;k<=3;k++){
            m.block({k*.989f,-3.f,5.754f},{.071f,.104f,1.637f},dark);
            if(abs(k)>1)continue;
            auto reveal=m.place(Frame({k*2.092f,-3.088f,2.097f}));
            m.block({},{.614f,.102f,1.316f},dark);
            for(int j=0;j<3;j++)
                m.block({0,-.06f,.411f*(j-1)},{.518f,.042f,.38f},mat(0x2c3b40,SashGlass));
            m.bevel({0,-.029f,-.69f},{.756f,.24f,.074f},.011f,trim);
        }
        for(int k=-15;k<=15;k++){
            float x=k*.198f;
            if(abs(k)<=1 || (abs(k)>=9&&abs(k)<=12))continue;
            m.block({x,-3.067f,2.1f},{.029f,.044f,3.36f},tint(siding,.86f));
        }
        for(int d:{-1,1}){
            m.block({3.033f*d,-3.073f,2.08f},{.116f,.112f,3.54f},tint(siding,.72f));
            for(float x:{1.23f,2.76f}){
                V bracket{x*d,-3.105f,3.05f};
                m.beam(bracket,bracket+V(0,-.951f,.732f),.096f,.14f,trim);
            }
        }
        m.block({0,-4.36f,3.98f},{8.761f,.066f,.076f},green);
        for(float z:{4.17f,4.424f,4.692f,4.958f,5.128f})
            m.pipe({-4.282f,-4.276f,z},{4.281f,-4.276f,z},.031f,green,7);
        m.block({0,-3.51f,6.662f},{7.23f,.218f,.351f},green);
    }
    V mast{-3.281f,.158f,0};
    m.cone(mast,mast+up*12.675f,.076f,.034f,chrome,8);
    m.pipe(mast+up*12.452f,mast+up*14.074f,.019f,iron,7);
    for(float h:{9.026f,10.52f,11.621f}){
        m.pipe(mast+up*h-east*.52f,mast+up*h+east*.457f,.029f,chrome,7);
    }
    m.pipe({2.68f,-2.728f,7.185f},{2.68f,-2.728f,8.943f},.044f,chrome,9);
    for(int d:{-1,1})m.block({2.68f+d*.177f,-2.728f,8.822f},{.222f,.297f,.169f},iron);
}
void bridgePiers(Mesh &m){
    for(float y:{-15.4f,-.719f,44.22f,55.75f,68.6f}){
        for(int d:{-1,1}){
            V p{d*6.629f,y,-3.22f};
            m.block(p,{4.684f,2.17f,5.52f},mat(0x887e6e,Caisson));
            m.block(p+up*1.99f,{5.216f,2.341f,.566f},stone);
        }
        m.block({0,y,-.86f},{20.81f,1.169f,.811f},stone);
    }
    for(int d:{-1,1}){
        m.block({d*9.42f,56.85f,-.86f},{.61f,25.37f,1.11f},stone);
        m.block({d*9.42f,-10.341f,-.86f},{.61f,17.94f,1.11f},stone);
        for(float station:{-2.09f,46.14f}){
            for(int i=-14;i<=14;i++){
                V p{i*1.194f,station,-2.617f};
                m.pipe(p-up*2.975f,p+up*.661f,.216f,creosote,10);
                m.pipe(p+up*.543f,p+up*.66f,.222f,edge,10);
            }
            for(float z:{-2.342f,-2.964f})m.block({0,station,z},{33.77f,.471f,.39f},creosote);
            V p{d*15.71f,station,-2.2f};
            m.pipe(p,p+up*.821f,.052f,edge,10);
            m.pipe(p+up*.819f,p+up*1.089f,.126f,mat(0xee3116,Neon),12);
        }
    }
}
}
void odoulBridge(World &world){
    Frame origin=creek::third(creek::hinge);
    Mesh &m=world.set();
    auto scope=m.place(origin);
    surfaces(m);
    deckGrille(world,origin);
    bridgePiers(m);
    truss(m);
    gearing(m);
    house(m,false);
    house(m,true);
    tenderStation(m);
}
