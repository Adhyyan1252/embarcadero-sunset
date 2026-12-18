#include "quayside.hpp"

namespace waterfront {
namespace {
using namespace wharf;

const Mat sand=mat(0xbaa58a,CutStone),buttress=mat(0x8e8772,Concrete);
const Mat crushed=mat(0xab9d8a,Aggregate),dirt=mat(0x655041,Mulch);
const Mat grass=mat(0x6d8037,MownGrass);

// The large waterfront artwork is sited on the planted berm. Its two
// orange sweeps disappear below the turf on either side of the centre.
void installation(Mesh &m){
    auto here=m.place(stall(914.37f,23.74f,11.32f*deg).local(Frame(up*2.313f)));
    const Mat ochre=mat(0xd18b4e,MarinePaint),interior=tint(ochre,.628f);
    const Mat sky=mat(0x9eafb0,Metal),wine=mat(0x972331,MarinePaint);
    const Mat seam=mat(0x515862,Metal);
    auto ribbon=[&](V a,V b,V c,V d,float narrow,float broad){
        auto section=[&](float u,float v){
            V p=bezier(a,b,c,d,u);
            V tangent=unit(bezier(b-a,c-b,d-c,u));
            V across=unit(cross(tangent,north));
            float thick=mix(narrow,broad,powf(u,.732f));
            float f=signedPower(sinf(tau*v),.48f);
            float g=signedPower(cosf(tau*v),.48f);
            float recess=.24f*smooth(.72f,.19f,abs(f))*smooth(.91f,1.f,g);
            return p+across*((g+recess)*thick)+north*(f*(.35f+thick*.68f));
        };
        m.patch(82,28,ochre,section);
        for(int i=0;i<28;i++){
            m.triangle(a,section(0,i/28.f),section(0,(i+1)/28.f),ochre);
        }
        m.patch(82,7,interior,[&](float u,float v){return section(u,.411f+.184f*v)+up*.004f;});
    };
    ribbon({-21.82f,0,13.588f},{-14.067f,.104f,13.171f},{-18.924f,0,6.081f},
           {-11.18f,0,-1.24f},.303f,1.388f);
    ribbon({21.881f,0,3.277f},{12.734f,0,7.692f},{12.415f,0,2.01f},
           {1.247f,0,-1.147f},.443f,1.152f);
    V base{-10.859f,.071f,-.459f},top{2.168f,.111f,19.342f};
    V axis=unit(top-base),normal=unit(cross(axis,north));
    m.pipe(base,top,.281f,sky,28);
    m.pipe(top-up*.062f,top+.134f*axis,.163f,seam,17);
    V high=top-1.532f*axis;
    m.pipe({-19.892f,0,13.446f},high,.058f,seam);
    m.pipe({19.673f,0,4.018f},high,.058f,seam);
    for(int side=0;side<3;side++){
        V reach=rotate(normal,axis,side*tau/3-.315f);
        V depth=unit(cross(axis,reach));
        for(int j=0;j<10;j++){
            float start=.217f+.819f*j;
            m.patch(16,18,tint(wine,.92f+.064f*(j%3)),[&](float a,float b){
                float t=start+.861f*a;
                float across=.295f+1.891f*smooth(-1.74f,2.631f,t);
                float v=signedPower(sinf(b*tau),.394f);
                float x=.197f+(.412f+.493f*v)*across;
                float fold=.092f*signedPower(cosf(b*tau),.55f)+.146f*sinf(2.012f*x);
                return top+axis*(t-9.034f-.534f*x)+reach*x+depth*fold;
            });
        }
    }
}

struct LawnSlice {
    float s,inner,rim,outer,level;
};
constexpr LawnSlice shape[]={
    {846,24.8f,25.7f,28.29f,.12f},
    {851,13.95f,27.05f,42.51f,.53f},
    {861,9.13f,23.66f,49.367f,1.14f},
    {875,8.447f,19.72f,53.78f,1.82f},
    {888,8.087f,16.428f,51.594f,2.31f},
    {906,8.049f,14.84f,44.48f,2.425f},
    {924,8.097f,13.879f,36.16f,2.411f},
    {942,8.056f,13.004f,28.351f,2.323f},
    {955,8.107f,13.339f,23.581f,1.851f},
    {969,8.069f,13.282f,19.117f,1.106f},
    {982,8.133f,12.67f,16.842f,.725f},
    {997,8.124f,10.429f,13.257f,.36f},
    {1007,8.46f,9.078f,11.315f,.061f}
};
LawnSlice section(float s){
    int i=0;
    constexpr int last=std::size(shape)-1;
    while(i+1<last && shape[i+1].s<s)i++;
    const auto &a=shape[max(i-1,0)],&b=shape[i],&c=shape[i+1],&d=shape[min(i+2,last)];
    float u=sat((s-b.s)/(c.s-b.s));
    auto interpolate=[&](float LawnSlice::*field){
        float tangentA=(c.*field-a.*field)*(c.s-b.s)/(c.s-a.s);
        float tangentB=(d.*field-b.*field)*(c.s-b.s)/(d.s-b.s);
        return mix(b.*field,c.*field,smooth(0,1,u))+u*(1-u)*((1-u)*tangentA-u*tangentB);
    };
    return {s,interpolate(&LawnSlice::inner),interpolate(&LawnSlice::rim),
              interpolate(&LawnSlice::outer),interpolate(&LawnSlice::level)};
}
float baseLevel(float s){
    return .083f+.279f*smooth(880,851,s)+.146f*smooth(969,997,s);
}
V slope(float s,float u) {
    auto w=section(s);
    float fall=baseLevel(s);
    float crest=max(fall,w.level-.339f);
    float ground=mix(fall,crest,smooth(-.186f,1.074f,u));
    ground+=u*(1-u)*(.164f*sinf(s*.338f)+.184f*cosf(s*.612f+u*1.744f));
    return roadPoint(mix(w.inner,w.rim,u),s,quay+ground);
}
V plateau(float s,float x){
    auto w=section(s);
    float end=smooth(953,979,s)+smooth(875,846,s);
    float t=sat((x-w.rim)/max(1.7f,w.outer-w.rim));
    float grade=max(.082f,w.level)*(1-smooth(.33f-.338f*end,1.067f,t));
    float undulation=.027f*sinf(.42f*x+s*.324f)+.018f*sinf(.234f*s+.294f*x);
    return roadPoint(x,s,quay+.029f+grade+undulation);
}
void landforms(Mesh &m) {
    constexpr int sections=425;
    auto at=[](float u){return mix(846.f,1007.f,u);};
    m.patch(sections,23,dirt,[&](float u,float v){return slope(at(u),v);});
    m.patch(sections,57,grass,[&](float u,float v){
        float s=at(u);
        auto w=section(s);
        return plateau(s,mix(w.rim,w.outer,v));
    });
    m.patch(sections,2,buttress,[&](float u,float v){
        float s=at(u);
        auto w=section(s);
        V p=plateau(s,w.rim);
        return mix(p-up*.061f,roadPoint(w.rim,s,quay-.026f),v);
    });
    m.patch(sections,1,crushed,[&](float u,float v){
        float s=at(u);
        auto w=section(s);
        V p=plateau(s,w.outer);
        return mix(p,roadPoint(w.outer+.081f,s,quay-.018f),v);
    });
    for(float s:{846.f,1007.f}){
        auto w=section(s);
        m.patch(23,1,sand,[&](float u,float v){
            V p=u<.5f?slope(s,u*2):plateau(s,mix(w.rim,w.outer,2*u-1));
            return mix(p,{p.x,p.y,quay-.02f},v);
        });
    }
    // Precast panels run around the southern tip and continue along
    // the top of the berm. Small joints preserve the sweeping curve.
    auto wallPoint=[&](float s,bool low){
        auto w=section(s);
        V p=low?slope(s,0):plateau(s,w.rim);
        return p+up*(low?.056f:.017f);
    };
    for(float s=846;s<1007;s+=1.581f){
        float end=min(s+1.57f,1007.f);
        bool rounded=s<871 || s>975;
        for(int level=0;level<2;level++){
            if(!rounded && level)continue;
            V a=wallPoint(s,level),b=wallPoint(end,level);
            V offset=up*(level?.246f:.224f);
            m.beam(a-offset,b-offset,level?.502f:.272f,level?.528f:.443f,sand,up,.018f);
        }
        if(!rounded){
            V a=wallPoint(s,true),b=wallPoint(end,true);
            m.beam(a-up*.105f,b-up*.105f,.116f,.165f,buttress);
        }
    }
    // Gently graded footpath around the lawn, narrowing in perspective.
    m.patch(373,6,crushed,[&](float u,float v){
        float s=mix(846.f,972.f,u);
        auto w=section(s);
        float x=w.rim+.348f+2.26f*v;
        V p=plateau(s,x);
        return p+up*.023f;
    });
    for(float s:{846.f,1007.f}){
        m.beam(slope(s,0),slope(s,1),.26f,.24f,sand);
    }
}

void groundScatter(Mesh &m,Seed &s,int kind) {
    U colors[]={0x76803a,0x52612f,0x546c47,0x737343,0x677546,0x657c61};
    Mat base=mat(colors[kind],Foliage);
    Mat husk=mat(kind==3?0xa5996a:0x83955c,Ornamental);
    for(int i=0;i<94;i++){
        float d=sqrtf(s());
        V ray=s.circle();
        V a=ray*(.196f*d)-up*.061f;
        V b=ray*(.442f*d)+up*(s.range(.233f,.358f)*(1-.51f*d*d));
        V c=ray*(.531f*d)+up*(s.range(.207f,.369f)*(1-.662f*d*d));
        float width=s.range(.018f,.063f);
        V w=unit(cross(ray,up))*width;
        Mat leaf=tint(base,s.range(.68f,1.28f));
        m.face(a-w*.45f,a+w*.45f,b+w,b-w,leaf);
        m.triangle(b-w,b+w,c,tint(leaf,1.174f));
        if(kind==0 || kind==3){
            if(i%3==0) {
                V p=b+up*s.range(.137f,.327f);
                m.triangle(a-w*.072f,a+w*.072f,p,base);
                m.triangle(p-w*.144f,p+w*.144f,p+up*.13f+ray*.069f,husk);
            }
        }else if(i%2==1){
            V side=s.circle()*.134f;
            m.face(b-side,b+w*.472f,b+side,b-w*.472f,tint(leaf,1.092f));
        }
    }
}
void bikeBarrier(Mesh &m){
    // Low blue steel loops line the vehicle side of the protected lane.
    const Mat blue=mat(0x254451,MarinePaint);
    for(float s=853.14f;s<1198;s+=3.589f){
        if(s>999&&s<1034.2f)continue;
        V p=roadPoint(-2.046f,s),q=roadPoint(-2.046f,s+3.063f);
        V f=unit(q-p);
        for(int j:{0,1}){
            V a=j?q:p,dir=j?-f:f;
            m.block(a+up*.014f,{.175f,.172f,.043f},blue);
            m.pipe(a,a+up*.767f,.035f,blue);
            m.bend(a+up*.767f,a+up*.911f,a+up*.911f+dir*.152f,.035f,blue);
        }
        m.pipe(p+up*.911f+f*.146f,q+up*.911f-f*.146f,.035f,blue);
        m.pipe(p+up*.446f,q+up*.446f,.027f,blue);
    }
}
}

void rinconPark(World &world,const U *trees,const U *grove,const U *shrubs) {
    Mesh &m=world.set();
    landforms(m);
    installation(m);
    bikeBarrier(m);
    Seed s(5160892);
    U clumps[6];
    for(int i=0;i<6;i++){
        clumps[i]=world.create();
        groundScatter(world.parts[clumps[i]],s,i);
    }
    auto plant=[&](U id,V pos,float scale,float ratio){
        world.use(id,spin(pos,s.around(pi)).local(scaled({},{scale,scale,scale*ratio})));
    };
    for(float station=846.41f;station<1006.66f;station+=.467f){
        auto w=section(station);
        int n=max(1,int((w.rim-w.inner)/.471f));
        for(int k=0;k<n;k++){
            float u=(k+s.range(.123f,.877f))/n;
            V p=slope(station+s.around(.214f),u);
            float drift=sin(.581f*station+u*3.616f)+.68f*sinf(.135f*station+8.218f*u)+s.around(.45f);
            int type=drift<-.82f?2:drift<.05f?4:drift<.771f?1:5;
            if(station>942 && station<977)type=drift<.133f?3:0;
            if(drift>1.237f && s.chance(.47f))continue;
            if((u>.768f||station<877||station>965)&&s.chance(.227f)){
                plant(shrubs[s.index(6)],p,s.range(.42f,.786f),s.range(.517f,.813f));
                continue;
            }
            plant(clumps[type],p,s.range(.859f,1.322f),s.range(.588f,1.128f));
        }
    }
    for(float station:{854.77f,859.22f,864.54f,869.91f,875.721f,970.32f,980.1f,989.85f}){
        V foot=slope(station,s.range(.256f,.623f));
        plant(grove[s.index(5)],foot,s.range(1.293f,1.86f),s.range(.856f,1.087f));
    }
    for(int j=0;j<10;j++){
        V center=plateau(867.f+j*12.39f,section(867.f+j*12.39f).outer-1.011f);
        for(int i=0;i<8;i++)plant(clumps[s.index(4)],center+s.circle()*s.range(.014f,1.02f),s.range(.811f,1.238f),1.06f);
    }
    for(float z:{856.18f,994.927f})trashCan(m,roadPoint(z>930?7.478f:10.817f,z,quay),false);
    // Sidewalk beds stop at the courts between the restaurants, leaving
    // a view through towards the Bay Trail.
    auto border=[&](float a,float b,float start,float end,float widthA,float widthB){
        auto root=[&](float u,float v){
            float station=mix(a,b,u);
            float x=mix(start,end,u)+mix(widthA,widthB,u)*v;
            return roadPoint(x,station,quay+.043f+.106f*sinf(pi*v));
        };
        m.patch(14,8,dirt,root);
        for(float v:{0.f,1.f})m.beam(root(0,v),root(1,v),.093f,.122f,buttress);
        for(float u:{0.f,1.f})m.beam(root(u,0),root(u,1),.096f,.14f,buttress);
        for(float station=a+.33f;station<b-.17f;station+=s.range(.524f,.871f)){
            float u=(station-a)/(b-a);
            int n=max(1,int(mix(widthA,widthB,u)/.692f));
            for(int k=0;k<n;k++){
                float v=(k+s.range(.31f,.69f))/n;
                V p=root(u,v);
                if(s.chance(.375f))plant(clumps[s.index(6)],p,s.range(.72f,1.584f),1.281f);
                else plant(shrubs[s.index(6)],p,s.range(.521f,1.261f),s.range(.727f,1.118f));
            }
        }
    };
    border(713.281f,727.22f,12.133f,10.171f,4.918f,5.762f);
    border(715.58f,726.17f,17.17f,16.29f,9.254f,11.134f);
    border(731.78f,748.568f,8.886f,8.839f,1.83f,3.608f);
    border(751.381f,762.54f,8.682f,8.814f,3.416f,3.566f);
    border(776.173f,790.47f,8.69f,8.838f,1.714f,5.871f);
    border(793.832f,806.554f,9.133f,9.434f,5.293f,9.577f);
    border(807.221f,824.291f,13.477f,23.861f,19.46f,14.891f);
    for(float station:{715.14f,726.52f,734.77f,745.26f,754.64f,759.319f,781.835f,788.914f,
                       799.715f,805.76f,810.37f,815.766f,819.567f}){
        float x=station<728?14.247f:station<805?9.854f:station<808?13.24f:22.953f;
        V pos=roadPoint(x,station,quay+.026f);
        float size=s.range(.933f,1.318f);
        plant(trees[s.index(6)],pos,size,s.range(.937f,1.247f));
    }
    for(int j=0;j<22;j++){
        float station=j<10?721+s.around(5):816+s.around(7);
        float x=j<10?s.range(20.373f,25.815f):s.range(25.23f,32.24f);
        plant(grove[s.index(5)],roadPoint(x,station,quay+.066f),s.range(1.32f,2.21f),s.range(.886f,1.345f));
    }
}
}
