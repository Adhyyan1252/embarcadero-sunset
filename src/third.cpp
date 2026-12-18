#include "mission.hpp"
#include "vehicles.hpp"

void cycleStencil(Mesh &m,Frame pose){
    const Mat white=mat(0xe3e0d2,Striping);
    auto stencil=m.place(pose);
    auto stroke=[&](V a,V b,float width){
        m.plane((a+b)*.5f,b-a,unit(cross(up,b-a))*width,white);
    };
    for(float y:{-.479f,.479f}){
        for(int half=0;half<2;half++){
            for(int j=0;j<20;j++){
                float a=pi*(half+.029f+.942f*j/20),b=a+pi*.942f/20;
                auto tire=[&](float angle,float radius){
                    return V(.141f+cosf(angle)*radius*.74f,y+sinf(angle)*radius,0);
                };
                m.face(tire(a,.231f),tire(a,.343f),tire(b,.343f),tire(b,.231f),white);
            }
        }
    }
    stroke({-.278f,-.35f,0},{.294f,.074f,0},.139f);
    stroke({-.268f,-.416f,0},{-.508f,.079f,0},.173f);
    stroke({-.488f,.069f,0},{-.266f,.234f,0},.118f);
    stroke({-.265f,.189f,0},{-.265f,.501f,0},.126f);
    for(int j=0;j<24;j++) {
        V c{-.533f,.397f,0};
        m.triangle(c,c+bearing(tau*j/24)*.139f,c+bearing(tau*(j+1)/24)*.139f,white);
    }
    m.plane({0,1.57f,0},east*.151f,north*.883f,white);
    m.triangle({-.279f,1.968f,0},{.279f,1.968f,0},{0,2.621f,0},white);
}

namespace {
using namespace creek;
const Mat curbFace=mat(0xb9b0a0,Aggregate),slabs=mat(0xb5ac9d,PlazaSlab);
const Mat patch=mat(0x817b75,Aggregate),joint=mat(0x665d51,Aggregate);
const Mat paint=mat(0xd6ac28,Striping),white=mat(0xe3e0d2,Striping);
const Mat red=mat(0xb83e32,Aggregate),green=mat(0x588b49,Striping);
const Mat asphalt=mat(0x635e5b,Bitumen),black=mat(0x363734,Enamel),iron=mat(0x293331,Handrail);
const Mat steel=mat(0x90918a,Galvanized),enameled=mat(0x315647,Enamel);
const Mat amber=mat(0xffb20e,Enamel),reflective=mat(0xefeadd,Enamel),post=mat(0x3b4540,Enamel);
const Mat lamp=mat(0xfdf8d9,Light),tile=mat(0xf1c045,WarningTile);
const Mat signGreen=mat(0x21503f,Enamel),letter=mat(0xfff8de,Letter);
constexpr float berry=82.66f;

void lane(Mesh &m,float a,float b,float l,float r,float z,Mat finish){
    auto p=[&](float x,float y){return at(x,y,rise(y)+z);};
    int n=1+int((b-a)/1.5f);
    for(int i=0;i<n;i++){
        float u=mix(a,b,float(i)/n),v=mix(a,b,float(i+1)/n);
        m.face(p(l,u),p(r,u),p(r,v),p(l,v),finish);
    }
}
// The rider and wheels are separate stencil cuts, elongated in the
// travel direction. The same marking faces the two streams of riders.

void flexPost(Mesh &m,Frame pose){
    auto placement=m.place(pose);
    m.bevel({0,0,.023f},{.178f,.612f,.046f},.022f,reflective);
    for(int d:{-1,1})m.pipe({0,d*.231f,.044f},{0,d*.231f,.056f},.014f,black,8);
    m.cone({0,0,.044f},{0,0,.889f},.047f,.039f,reflective,12);
    for(float z:{.508f,.676f})m.pipe(up*z,up*(z+.083f),.043f,steel,12);
}

// At Berry the northbound lane connects to
// a dashed green crossing. Beyond the ballpark driveway, a second lane
// feeds the protected two-way bikeway on the east side of the span.
void bikeway(Mesh &m){
    constexpr float base=road+.006f,ink=road+.009f;
    auto stripe=[&](V a,V b,float w,Mat color){
        V dir=unit(cross(up,b-a));
        m.plane((a+b)*.5f,b-a,dir*w,color);
    };
    auto surface=[](float x,float y){return at(x,y,ink+rise(y));};
    auto postAt=[&](float x,float y){flexPost(m,third(y).local(Frame({x,0,ink+rise(y)})));};

    for(auto [a,b]:vector<pair<float,float>>{{5.4f,71.96f},{76.49f,88.81f},{93.37f,109.08f}}){
        lane(m,a,b,-8.264f,-6.215f,base,green);
        if(a<6){
            lane(m,a,b,6.135f,8.182f,base,green);
            for(float x:{5.363f,6.079f,8.123f})lane(m,a,b,x,x+.133f,ink,white);
            for(float y=6.69f;y<71.f;y+=2.97f) {
                stripe(surface(5.433f,y),surface(6.15f,y+.791f),.14f,white);
                if(y<69)postAt(5.793f,y+.413f);
            }
            for(float y:{14.29f,45.87f,62.91f})cycleStencil(m,third(y).local(Frame({7.137f,0,ink})));
        }
        lane(m,a,b,-8.307f,-8.197f,ink,white);
        lane(m,a,b,-6.293f,-6.136f,ink,white);
    }
    for(float y:{12.7f,45.71f,66.91f,86.51f,101.74f})
        cycleStencil(m,third(y).local(spin({-7.246f,0,ink+.002f},pi)));

    // White hatching and rubber curbs, interrupted at the crosswalks.
    lane(m,5.42f,71.96f,-5.493f,-5.348f,ink,white);
    for(float y=7.184f;y<71.f;y+=2.176f)
        stripe(surface(-6.218f,y),surface(-5.39f,y-.839f),.133f,white);
    for(float y=10.51f;y<65.f;y+=3.64f) {
        auto marker=m.place(third(y).local(Frame({-5.816f,0,ink})));
        m.bevel({0,0,.069f},{.34f,2.886f,.138f},.048f,black);
        for(int d:{-1,1})m.block({0,.978f*d,.139f},{.263f,.132f,.003f},reflective);
    }
    for(float s:{7.76f,24.89f,43.12f,61.3f,67.35f,70.76f})postAt(-5.82f,s);

    // The T on the north side of the intersection is for turns onto Berry.
    lane(m,76.52f,79.41f,-6.38f,-5.332f,ink+.001f,green);
    for(int j=0;j<11;j++){
        float x=-5.096f+1.251f*j;
        lane(m,76.63f,79.39f,x,x+.894f,base,green);
        for(float y:{76.48f,79.42f})
            lane(m,y,y+.133f,x,x+.86f,ink,white);
    }
    lane(m,79.45f,88.74f,-4.32f,-4.18f,ink,white);
    lane(m,80.49f,88.74f,6.1f,8.183f,base,green);
    lane(m,80.49f,88.74f,6.071f,6.223f,ink,white);
    lane(m,80.49f,88.74f,8.091f,8.241f,ink,white);
    cycleStencil(m,third(83.58f).local(Frame({7.162f,0,ink})));
    for(float y:{79.64f,82.89f,86.14f})
        stripe(surface(-6.218f,y),surface(-4.229f,y+1.969f),.144f,white);

    // Flare the buffer approaching the drive aisle, then follow the
    // bend into the wider, railing-separated section of the approach.
    lane(m,93.41f,108.87f,-4.367f,-4.216f,ink,white);
    for(float y=93.41f;y<106.81f;y+=3.049f)
        stripe(surface(-6.218f,y),surface(-4.293f,y+1.883f),.15f,white);
    for(float y:{94.812f,99.414f,104.086f,108.13f})postAt(-5.33f,y);
    for(float y:{109.49f,110.97f,112.45f,113.93f}){
        lane(m,y,y+.942f,-8.14f,-6.27f,base,green);
        for(float x:{-8.21f,-6.261f})lane(m,y,y+.933f,x,x+.131f,ink,white);
    }
    for(int i=0;i<4;i++){
        float x=-6.121f+i*.701f;
        m.triangle(surface(x,114.84f),surface(x+.591f,114.84f),
                   surface(x+.295f,114.091f),white);
    }
    lane(m,115.26f,120.16f,-8.12f,-6.29f,base,green);
    for(float x:{-4.099f,-3.356f})lane(m,115.26f,137.86f,x-.073f,x+.073f,ink,white);
    // Carry the inner edge of the hatched buffer into the narrower
    // opening beside the truss. Paint follows the change in grade.
    for(int i=0;i<16;i++){
        float y=mix(137.86f,bendEnd,i/16.f);
        float end=mix(137.86f,bendEnd,(i+1)/16.f);
        float x=mix(-4.099f,-4.8545f,smooth(137.86f,bendEnd,y));
        float next=mix(-4.099f,-4.8545f,smooth(137.86f,bendEnd,end));
        stripe(surface(x,y),surface(next,end),.145f,white);
    }
    for(float y=116.15f;y<137.f;y+=2.593f){
        stripe(surface(-4.1f,y),surface(-3.37f,y+.753f),.131f,white);
        postAt(-3.734f,y+.393f);
    }
    for(float y=120.45f;y<bendEnd-.641f;y+=4.571f)
        lane(m,y,min(y+1.517f,bendEnd),-6.105f,-5.969f,ink,paint);
    for(float y:{124.41f,140.611f}){
        // Stencil plane follows the slight rise of the bridge apron.
        Frame f=third(y);
        f.y.z=(rise(y+1)-rise(y-1))*.5f;
        for(int d:{-1,1})cycleStencil(m,f.local(spin({-6.033f+.883f*d,0,ink+rise(y)},d<0?pi:0)));
    }

    // The truss takes a strip out of the asphalt. Ease the two lanes
    // toward the outside curb before the open steel grate begins.
    auto trackCenter=[](float s){return -6.038f-.465f*smooth(149,161,s);};
    for(float y=bendEnd+.41f;y<hinge-1;y+=4.571f)
        stripe(surface(trackCenter(y),y),surface(trackCenter(y+1.51f),y+1.51f),.128f,paint);
    for(int d:{-1,1}){
        cycleStencil(m,third(155.93f).local(spin({trackCenter(155.93f)+d*.84f,0,ink+deck},d<0?pi:0)));
        cycleStencil(m,third(spanEnd+8.01f).local(spin({-6.392f+d*.796f,0,ink+deck},d<0?pi:0)));
    }
    for(float y=spanEnd+1.13f;y<landing-apron-1.6f;y+=4.571f)
        lane(m,y,y+1.51f,-6.45f,-6.32f,ink,paint);
    for(auto [a,b]:vector<pair<float,float>>{{bendEnd,hinge-.15f},{spanEnd+.15f,landing-apron}}){
        lane(m,a,b,-4.927f,-4.782f,ink,white);
        for(float y=a+.85f;y<b;y+=2.661f)postAt(-4.521f,y);
    }

    // Temporary lane delineation alongside the north counterweight.
    for(int j=0;j<8;j++){
        float y=118.44f+4.477f*j;
        auto local=m.place(third(y).local(Frame({.032f,0,ink+rise(y)})));
        Mat safety=mat(0xf05b22,Enamel);
        m.bevel(up*.029f,{.378f,.378f,.058f},.024f,black);
        m.cone(up*.058f,up*.817f,.161f,.027f,safety,12);
        for(float z:{.379f,.612f}){
            float r=.162f-(z-.058f)*.176f;
            m.cone(up*z,up*(z+.089f),r,r-.015f,reflective,12);
        }
    }
}

void pavement(Mesh &m) {
    Seed gen(29914);
    for(int j=0;j<75;j++){
        float a=mix(-1.72f,bendEnd,j/75.f),b=mix(-1.72f,bendEnd,(j+1)/75.f);
        auto edgeAt=[](float s,float d,float z){return at(d*curb(s),s,z+rise(s));};
        m.face(edgeAt(a,-1,road),edgeAt(a,1,road),edgeAt(b,1,road),edgeAt(b,-1,road),asphalt);
        for(int d:{-1,1}){
            float x=d<0?-19.913f:23.42f;
            if(d>0 && a>76 && b<90)continue;
            float y=max(0.f,a);
            V aa=edgeAt(y,d,0),bb=edgeAt(b,d,0);
            if(y<b){
                m.face(aa,at(x,y,rise(y)),at(x,b,rise(b)),bb,tint(slabs,gen.range(.953f,1.023f)));
                m.face(aa,bb,bb-up*.184f,aa-up*.184f,gen.chance(.08f)?red:curbFace);
                m.face(aa,aa+third(y).x*(d*.227f),bb+third(b).x*(d*.227f),bb,curbFace);
                float width=d<0?9.8f:6.742f;
                m.beam(aa+up*.001f,aa+third(y).x*(d*width)+up*.001f,
                       j%5?.011f:.021f,.002f,joint);
            }
            V q=edgeAt(a,d,road+.002f),r=edgeAt(b,d,road+.002f);
            m.face(q,q-third(a).x*(d*.379f),r-third(b).x*(d*.379f),r,patch);
        }
    }
    for(int d:{-1,1}) {
        for(float x:{9.23f,11.84f,14.45f,17.06f})
            lane(m,3.11f,131.f,d*x,d*x+.011f,.002f,joint);
        for(auto [a,b]:vector<pair<float,float>>{{8.25f,71.77f},{93.14f,bendEnd}}) {
            lane(m,a,b,.103f*d-.052f,.103f*d+.052f,road+.004f,paint);
            float dashEnd=d<0?min(b,109.f):b;
            for(float s=a;s<dashEnd-2.66f;s+=9.14f)
                lane(m,s,s+2.66f,d*3.348f,d*3.348f+.127f,road+.004f,white);
        }
    }
    bikeway(m);
    {
        auto side=m.place(third(berry));
        m.plane({52.81f,0,road-.011f},east*89.07f,north*15.372f,asphalt);
        for(int d:{-1,1}){
            m.plane({51.f,.108f*d,road},east*75.66f,north*.128f,paint);
            m.block({53.f,9.91f*d,-.12f},{87.112f,4.493f,.235f},patch);
        }
        for(int j=-6;j<=6;j++)m.plane({10.96f,1.143f*j,road},east*3.963f,north*.656f,white);
    }
    for(float s:{3.01f,berry-8.43f,berry+8.43f}){
        auto zebra=m.place(third(s));
        for(int i=-7;i<=7;i++) {
            float x=i*1.094f;
            m.plane({x,0,road+.008f},east*.612f,north*4.381f,white);
        }
        m.block({-8.982f,0,.009f},{.817f,3.762f,.018f},tile);
        if(s==berry-8.43f)m.plane({3.607f,-3.11f,road+.009f},east*7.121f,north*.423f,white);
        else m.plane({-2.11f,3.061f,road+.009f},east*4.032f,north*.396f,white);
    }
    for(float y:{14.38f,36.47f,41.9f,60.749f,89.93f,99.26f,117.72f,131.391f}){
        auto place=m.place(third(y));
        V p{-curb(y)-.72f,0,.003f};
        m.bevel(p,{.9f,1.281f,.011f},.004f,curbFace);
        m.bevel(p+up*.004f,{.681f,1.038f,.012f},.004f,mat(0x6d665f,WearPlate));
        for(int i=-8;i<=8;i++){
            m.block(p+V(0,.057f*i,.011f),{.56f,.013f,.003f},black);
        }
        m.pipe({1.541f,0,road},{1.541f,0,road+.01f},.418f,mat(0x685f56,WearPlate),20);
    }
}

void lights(Mesh &m,V p){
    auto place=m.place(Frame(p));
    m.bevel({0,0,0},{.441f,.359f,1.213f},.051f,black);
    for(int j=-1;j<=1;j++){
        V center{0,-.189f,.379f*j};
        m.pipe(center,center-north*.073f,.161f,iron,16);
        m.pipe(center-north*.073f,center-north*.081f,.133f,
               j==-1?mat(0x61e9b4,Neon):mat(j?0x4d1f13:0x56401d,Tinted),16);
        for(int k=0;k<14;k++) {
            float a=(k/14.f-.5f)*3.901f,b=a+3.901f/14;
            V first=center+V(sinf(a),0,cosf(a))*.153f;
            V last=center+V(sinf(b),0,cosf(b))*.153f;
            m.face(first,first-north*.279f,last-north*.279f,last,black);
        }
    }
}
void signal(Mesh &m,Frame pose,const string &label) {
    auto f=m.place(pose);
    m.bevel({0,0,.192f},{.497f,.498f,.384f},.024f,patch);
    m.cone(up*.382f,up*7.15f,.14f,.072f,steel,14);
    m.cone(up*6.58f,{-10.35f,0,7.11f},.143f,.066f,steel,12);
    m.pipe({0,0,5.953f},{-2.24f,0,6.699f},.052f,steel,10);
    for(float x:{-10.f,-3.88f}){
        m.pipe({x,0,6.531f},{x,0,7.11f},.071f,post,8);
        lights(m,{x,-.092f,6.136f});
    }
    m.block({-6.831f,-.121f,6.178f},{4.159f,.114f,.739f},signGreen);
    lettering(m,{-6.831f,-.185f,6.178f},east,up,label,.362f,letter,1.42f,.942f);
    if(label=="BERRY"){
        m.block({-6.831f,-.121f,5.498f},{4.159f,.093f,.549f},signGreen);
        lettering(m,{-6.56f,-.175f,5.501f},east,up,"CHASE CENTER",.229f,letter,1.371f,1.021f);
        V a{-8.52f,-.186f,5.501f};
        m.beam(a-up*.186f,a+up*.165f,.049f,.021f,letter,north);
        for(int d:{-1,1})m.beam(a+east*(d*.132f),a+up*.161f,.049f,.024f,letter,north);
    }
    m.block({-.163f,0,2.616f},{.76f,.274f,.664f},black);
    m.block({-.163f,-.139f,2.616f},{.616f,.071f,.533f},mat(0x1a1d19,Rubber));
    m.pipe({-.14f,-.181f,2.759f},{-.14f,-.189f,2.759f},.048f,lamp,10);
    m.beam({-.14f,-.191f,2.67f},{-.19f,-.189f,2.523f},.078f,.023f,lamp,north);
    for(int d:{-1,1}){
        m.beam({-.17f,-.19f,2.552f},{-.174f+.104f*d,-.19f,2.421f},.036f,.022f,lamp,north);
        m.beam({-.15f,-.19f,2.65f},{-.14f+.121f*d,-.19f,2.59f},.032f,.022f,lamp,north);
    }
    m.bevel({0,-.179f,1.137f},{.197f,.186f,.429f},.03f,amber);
}
void lampPost(Mesh &m,V base,float dir){
    auto f=m.place(Frame(base));
    m.cone(up*.047f,up*8.171f,.159f,.068f,steel,12);
    m.pipe({},up*.617f,.212f,black,14);
    V tip{dir*2.93f,0,8.828f};
    m.bend(up*7.734f,{dir*2.06f,0,8.883f},tip,.057f,steel,10,8);
    m.oval(tip,{.55f,.218f,.123f},post,12,6);
    m.oval(tip-up*.077f,{.478f,.18f,.058f},lamp,12,6);
}
// Transition from the steel bridge to Mission Rock. Stations are
// relative to the junction of the two surveyed street centerlines.
void missionRockCrossing(Mesh &m){
    auto point=[](float u,float x,float h=0.f){
        return exitFrame(u).point({x,0,exitLevel(u)+h});
    };
    auto edge=[](float u){return exitX(u,-8.053f,-9.372f);};
    auto divider=[](float u){return exitX(u,-6.386f,-7.802f);};
    auto buffer=[](float u){return exitX(u,-4.84f,-6.217f);};
    auto paintLine=[&](float a,float b,float left,float right,float w,Mat ink){
        m.face(point(a,left-w*.5f,.006f),point(a,left+w*.5f,.006f),
               point(b,right+w*.5f,.006f),point(b,right-w*.5f,.006f),ink);
    };
    for(int i=0;i<40;i++){
        float a=mix(-apron,apron,i*.025f);
        float b=mix(-apron,apron,(i+1)*.025f);
        float h=exitX(a,deck,0),k=exitX(b,deck,0);
        float left=exitX(a,-10.922f,-11.204f),right=exitX(b,-10.922f,-11.204f);
        float op=exitX(a,8.061f,10.882f),oq=exitX(b,8.061f,10.882f);
        float far=exitX(a,10.883f,15.03f),nextFar=exitX(b,10.883f,15.03f);
        V p=exitFrame(a).point({edge(a),0,h}),q=exitFrame(b).point({edge(b),0,k});
        V u=exitFrame(a).point({op,0,h}),v=exitFrame(b).point({oq,0,k});
        V out=exitFrame(a).point({left,0,h}),next=exitFrame(b).point({right,0,k});
        m.face(point(a,edge(a)),point(a,op),point(b,oq),point(b,edge(b)),asphalt);
        m.face(point(a,edge(a)),point(b,edge(b)),q,p,curbFace);
        m.face(point(a,op),point(b,oq),v,u,curbFace);
        m.face(out,p,q,next,slabs);
        m.face(u,exitFrame(a).point({far,0,h}),exitFrame(b).point({nextFar,0,k}),v,slabs);
        m.face(out,next,next-up*.24f,out-up*.24f,curbFace);
        // Pave the narrow wedge between the curved sidewalk and the
        // squared-off mouth of the park trail, beside the tender house.
        Frame park=southBank();
        auto back=[&](V corner){
            float y=dot(corner-park.p,park.y);
            return park.point({-12.084f,y,-.006f});
        };
        m.face(out,back(out),back(next),next,slabs);
        if(i%5==0)m.beam(out,p,.015f,.003f,joint);
        if(i<15)m.beam(p,q,.174f,.01f,red);
    }

    constexpr float end=21.61f;
    for(int i=0;i<68;i++){
        float a=mix(-apron,end,i/68.f),b=mix(-apron,end,(i+1)/68.f);
        float sa=exitX(a,0,1),sb=exitX(b,0,1);
        for(float d:{-1.f,1.f}){
            paintLine(a,b,(.103f+.891f*sa)*d,(.103f+.891f*sb)*d,.117f,paint);
        }
        paintLine(a,b,buffer(a),buffer(b),.151f,white);
        paintLine(a,b,buffer(a)+.713f,buffer(b)+.713f,.151f,white);
        paintLine(a,b,exitX(a,3.422f,4.471f),exitX(b,3.422f,4.471f),.139f,white);
        if(i%10<4)paintLine(a,b,divider(a),divider(b),.118f,paint);
        if(a>=apron){
            m.face(point(a,edge(a),.129f),point(a,-10.936f,.129f),
                   point(b,-10.936f,.129f),point(b,edge(b),.129f),slabs);
            m.face(point(a,edge(a)),point(b,edge(b)),
                   point(b,edge(b),.129f),point(a,edge(a),.129f),curbFace);
        }
    }
    for(float u=-apron+.443f;u<20.24f;u+=2.302f){
        Frame pose=exitFrame(u);
        flexPost(m,pose.local(Frame({buffer(u)+.353f,0,exitLevel(u)})));
        if(u>-4.f){
            float w=.09f+.847f*smooth(-apron,apron,u);
            paintLine(u,u+1.251f,-w,w,.211f,paint);
        }
    }
    for(float station:{-5.2f,14.63f}){
        for(int d:{-1,1}){
            float x=divider(station)+.771f*d;
            auto pose=exitFrame(station).local(spin({x,0,exitLevel(station)+.009f},d<0?pi:0));
            cycleStencil(m,pose);
        }
    }
    Mat crossing=mat(0x537f45,Striping);
    auto frame=m.place(southBank());
    for(int i=0;i<8;i++){
        float x=-6.617f+i*2.166f;
        V a{x,23.373f+.27f*(x+6.617f),-.118f};
        V b=a+V(1.172f,.314f,0);
        m.face(a,b,b+north*3.29f,a+north*3.29f,crossing);
        for(float offset:{-.044f,3.317f})m.beam(a+north*offset,b+north*offset,.121f,.007f,white);
    }
    m.plane({-7.814f,24.881f,-.119f},east*2.819f,north*5.92f,crossing);
    m.plane({-7.814f,33.824f,-.119f},east*2.831f,north*3.345f,crossing);
    for(int j=-7;j<=8;j++){
        float x=j*1.115f;
        m.plane({x,30.863f,-.116f},east*.541f,north*3.866f,white);
    }
    for(float x:{-10.29f,10.71f}) {
        m.bevel({x,29.73f,-.084f},{1.43f,14.756f,.179f},.088f,curbFace);
        m.plane({x,30.297f,.011f},east*.672f,north*3.127f,tile);
    }
    for(int d:{-1,1}){
        V p{11.298f*d,23.94f,0};
        m.cone(p,p+up*5.291f,.133f,.068f,steel,10);
        lights(m,p+up*4.52f);
        m.block(p+V(0,-.157f,2.532f),{.691f,.294f,.727f},black);
        m.block(p+V(0,-.298f,2.532f),{.315f,.037f,.306f},amber);
    }
    signal(m,Frame({11.381f,37.837f,0}),"TERRY FRANCOIS");
}

void bikeWarning(Mesh &m,float y){
    auto pose=m.place(third(y).local(spin({-curb(y)-.417f,0,0},-.17f)));
    const Mat fluorescent=mat(0xd8db31,Enamel);
    m.pipe({},up*3.927f,.042f,steel,10);
    {
        auto diamond=m.place(turn(up*3.282f,north,pi/4));
        m.bevel({0,-.052f,0},{.872f,.044f,.872f},.018f,fluorescent);
        m.bevel({0,-.079f,0},{.815f,.016f,.815f},.008f,black);
        m.bevel({0,-.089f,0},{.789f,.013f,.789f},.006f,fluorescent);
    }
    V p{0,-.103f,3.172f};
    for(int d:{-1,1})m.ring(p+east*(d*.172f),north,.116f,.011f,black,23,6);
    V a=p-east*.091f+up*.157f,b=p+east*.087f+up*.171f;
    m.beam(a,p-east*.172f,.034f,.011f,black,north);
    m.beam(a,p+east*.031f,.032f,.015f,black,north);
    m.beam(a,b,.029f,.009f,black,north);
    m.beam(b,p+east*.177f,.031f,.009f,black,north);
    m.beam(b,p+east*.031f,.025f,.01f,black,north);
    m.beam(p+east*.027f,p-east*.174f,.026f,.01f,black,north);
    m.beam(a+up*.036f,b+up*.141f-east*.127f,.062f,.013f,black,north);
    m.pipe(p+up*.393f+east*.036f,p+up*.393f+east*.036f-north*.012f,.047f,black,16);
    m.block({0,-.071f,2.429f},{.876f,.036f,.304f},fluorescent);
    lettering(m,{0,-.092f,2.429f},east,up,"TWO WAY",.111f,black,1.513f,.913f);
}
void approach(Mesh &m) {
    bikeWarning(m,104.83f);
    for(int d:{-1,1}){
        auto place=m.place(third(132.84f));
        V p{d*8.493f,0,.019f};
        m.bevel(p+up*.621f,{.521f,.696f,1.241f},.052f,steel);
        for(int i=0;i<27;i++){
            V a=p+V(-.033f*d*i,0,.834f+i*.391f);
            m.beam(a,a+V(-.033f*d,0,.398f),.103f,.112f,
                   i%4<2?reflective:mat(0xc63a2d,Enamel),north);
        }
        m.pipe(p+up*.989f-north*.461f,p+up*.989f+north*.457f,.176f,black,12);
        m.block(p+up*1.671f,{.521f,.303f,.227f},iron);
        for(int k:{-1,1}){
            V light=p+V(.162f*k,-.182f,1.694f);
            m.pipe(light,light-north*.131f,.102f,mat(0x922623,TaillightLens),14);
        }
    }
    {
        auto place=m.place(third(137.81f));
        constexpr int d=1;
        V p{d*8.409f,0,.041f};
        lampPost(m,p,-d);
        auto face=m.place(spin(p,d<0?0:pi));
        lights(m,{- .311f,-.079f,3.197f});
        m.block({0,-.169f,2.124f},{1.317f,.058f,.544f},signGreen);
        lettering(m,{0,-.205f,2.227f},east,up,"LEFTY O'DOUL",.111f,letter,1.42f,.71f);
        lettering(m,{0,-.205f,2.025f},east,up,"BRIDGE",.118f,letter);
        m.block({0,-.182f,4.448f},{.828f,.056f,.913f},amber);
        lettering(m,{0,-.213f,4.591f},east,up,"15",.389f,iron);
        lettering(m,{0,-.213f,4.227f},east,up,"MPH",.16f,iron);
        {
            auto diamond=m.place(turn({0,-.182f,5.684f},north,pi/4));
            m.bevel({},{.926f,.055f,.926f},.017f,amber);
        }
        m.block({-.15f,-.218f,5.587f},{.094f,.039f,.444f},black);
        m.block({.017f,-.218f,5.798f},{.408f,.039f,.096f},black);
        for(int j:{-1,1})
            m.beam({.238f,-.218f,5.798f},{.022f,-.218f,5.798f+j*.176f},.067f,.039f,black,north);
    }
    // Follow the same curve as the painted buffer and the fixed deck.
    // A straight rail cuts through the first lane on the outside of the bend.
    auto endPost=[](float y){
        float x=mix(-3.523f,-3.378f,smooth(137.81f,bendEnd,y));
        return at(x,y,rise(y));
    };
    for(int j=0;j<=14;j++){
        float y=mix(137.81f,bendEnd,j/14.f);
        V p=endPost(y);
        m.pipe(p,p+up*.928f,.045f,iron,8);
        if(j==14)break;
        V q=endPost(mix(137.81f,bendEnd,(j+1)/14.f));
        for(float z:{.237f,.474f,.728f,.941f})
            m.pipe(p+up*z,q+up*z,.031f,iron,8);
        m.beam(p-up*.075f,q-up*.075f,.28f,.161f,curbFace);
    }
    auto place=m.place(third(137.81f));
    // Reflective impact attenuator just before the north portals.
    V nose{4.46f,8.514f,.017f};
    m.bevel(nose+north*2.176f+up*.296f,{.831f,4.359f,.816f},.052f,steel);
    m.bevel(nose+up*.307f,{.809f,.126f,.798f},.032f,amber);
    for(int i=0;i<3;i++)for(int d:{-1,1})
        m.beam(nose+V(0,-.066f,.207f+.207f*i),nose+V(.391f*d,-.066f,.041f+.207f*i),.092f,.018f,black,north);
}
}
void thirdStreet(World &world){
    Mesh &m=world.set();
    pavement(m);
    signal(m,creek::third(94.641f).local(Frame({9.016f,0,0})),"BERRY");
    signal(m,creek::third(70.49f).local(spin({-9.037f,0,0},pi)),"BERRY");
    signal(m,creek::third(8.34f).local(Frame({9.383f,0,0})),"KING");
    for(float s:{27.63f,52.31f,92.8f,119.88f}){
        auto local=m.place(creek::third(s));
        lampPost(m,{-creek::curb(s)-.53f,0,0},1);
    }
    approach(m);
    missionRockCrossing(m);
}

void bridgeTraffic(Mesh &m,Params &p,float t){
    static const auto cars=creek::crossings();
    for(const auto &car:cars){
        if(!car.onStreet(p.t))continue;
        float range=length(car.frame(p.t).p-p.open.pos);
        if(range>217)continue;
        auto placement=m.place(car.frame(t));
        motors::Car vehicle(car.id);
        vehicle.model(m,(t-car.when)*car.speed,range<36?2:range<87?1:0);
    }
}
