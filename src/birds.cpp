#include "wharf.hpp"

namespace {
// Remnant creosote piles; split end grain, iron dogs, marine growth and water lines.
void pile(Mesh &m,Seed &s,V p,float r,V drift) {
    Mat wood=tint(mat(0x725e4a,Timber),s.range(.68f,1.06f));
    Mat gray=tint(mat(0xa09481,EndGrain),s.range(.73f,1.09f));
    Mat band=mat(0x654734,Galvanized);
    Mat crack=mat(0x201e18,Bark);
    V bottom{p.x+drift.x,p.y+drift.y,-1.45f};
    constexpr int n=27;
    vector<V> ring;
    for(int j=0;j<n;j++){
        V u=bearing(j*tau/n);
        float g=r*s.range(.932f,1.043f);
        V top=p+g*u+up*s.around(.013f);
        if(s.chance(.108f)) top.z-=s.range(.026f,.117f);
        ring.push_back(top);
    }
    for(int j=0;j<n;j++) {
        V a=ring[j],b=ring[(j+1)%n];
        V c=bottom+a-p,d=bottom+b-p;
        V outward=unit(.5f*(a+b)-p);
        m.face(a,b,d,c,tint(wood,s.range(.89f,1.05f)));
        m.triangle(p,a,b,gray);
        if(s.chance(.21f)){
            V u=a+outward*.002f;
            m.triangle(u,u+(b-a)*s.range(.029f,.21f),mix(a,c,s.range(.06f,.41f))+outward*.009f,crack);
            m.triangle(p+outward*.11f+up*.008f,u+.11f*(b-a),u,crack);
        }
        for(int k=0;k<13;k++){
            float z=s.range(.06f,1.39f);
            V u=mix(c,a,(z+1.45f)/(p.z+1.45f));
            float size=s.range(.011f,.047f);
            m.oval(u,{size,size,size*s.range(.68f,1.62f)},tint(mat(s.choose<U>({0xb2aea0,0x474431,0x2b332b,0x78715d}),Rock),s.range(.6f,1.1f)),5,3);
        }
    }
    V axis=unit(p-bottom);
    if(s.chance(.51f)){
        m.pipe(p-axis*.252f,p-axis*.18f,r*1.057f,band,18,false);
        for(int k=0;k<7;k++){
            V radial=bearing(tau*k/7);
            V a=p-axis*.218f+radial*r;
            m.pipe(a,a+radial*.04f,.023f,band,6);
        }
    }
    for(int i=0;i<3;i++) {
        V radial=bearing(s()*tau);
        V a=p-axis*s.range(.33f,.97f)+radial*r;
        m.pipe(a-radial*.04f,a+radial*.044f,.037f,band,8);
        m.pipe(a+radial*.028f,a+radial*.056f,.024f,crack,6);
    }
}
const V perch=wharf::northPier+V(24.39f,-39.18f,3.51f);
const Mat mist=mat(0xecece7,Feathers);
const Mat breast=mat(0xe3e3e2,Feathers);
const Mat tip=mat(0x15171a,Feathers);
const Mat mantle=mat(0x515961,Feathers);
const Mat foot=mat(0xbb7961,Skin);
const Mat beak=mat(0xf0ad34,Enamel);
void westernGull(Mesh &m,float t,float flap,float fold,float tuck,bool detail,bool cormorant=false) {
    Mat face=cormorant?tip:mist,crop=cormorant?mat(0x362e28,Feathers):breast;
    Mat grey=cormorant?mat(0x242325,Feathers):mantle;
    Mat claws=cormorant?tip:foot;
    float wing=sin(t*2*pi),follow=sin(t*2*pi-1.05f);
    float neck=smooth(.12f,.86f,tuck);
    m.oval({0,-.024f,.01f},{.104f,.214f,.106f},crop,detail?24:9);
    m.oval({0,-.073f,.047f},{.095f,.198f,.079f},grey,detail?23:9);
    m.oval({0,.107f,.036f},{.09f,.136f,.102f},crop,detail?19:8);
    V skull{0,.157f+.101f*neck,.199f-.105f*neck};
    V gaze=unit(V((1-neck)*.38f*sinf(3.52f*t+.16f*sinf(t*7)),1,-.084f));
    m.cone({0,.113f,.063f},skull,.085f,.065f,face,detail?19:7,false);
    {
        auto head=m.place(facing(skull,gaze));
        m.oval({},{.069f,.083f,.072f},face,detail?24:9);
        m.oval({0,.036f,-.018f},{.061f,.067f,.05f},face,detail?16:8);
        V base{0,.059f,-.007f},end{0,.148f,-.023f};
        m.cone(base,end,.023f,.009f,cormorant?mat(0x795e42,Skin):beak,10,false);
        m.oval({0,.141f,-.02f},{.012f,.022f,.014f},beak,9);
        if(detail){
            m.oval({0,.14f,-.032f},{.013f,.013f,.007f},mat(0xcd401f,Lip),9);
            m.oval({0,.109f,-.024f},{.013f,.041f,.0023f},tip,9);
            m.pipe({0,.142f,-.012f},{0,.158f,-.038f},.006f,beak,7);
            for(int d:{-1,1}){
                V eye{.058f*d,.034f,.01f};
                m.oval(eye,{.011f,.012f,.012f},mat(0x883e23,Lip),12);
                m.ball(eye+east*(.005f*d),.0087f,mat(0xdaa851,Enamel),10);
                m.ball(eye+east*(.009f*d),.0053f,mat(0x15120c,Glass),9);
                m.ball(eye+V(.012f*d,.001f,.003f),.0019f,mat(0xf1f1ea,Light),6);
                m.oval({.014f*d,.106f,-.01f},{.002f,.012f,.0032f},tip,7);
            }
        }
    }
    for(int i=-4;i<=4;i++){
        float s=i*.25f;
        V p{.084f*s,-.367f+.079f*abs(s),.037f+.015f*sinf(t*.9f)};
        V a{.041f*s,-.13f,.049f},w{.025f,0,0};
        m.face(a-w,a+w,p+w,p-w,face);
        m.triangle(p-w,p+w,p-north*.014f,face);
    }
    for(int d:{-1,1}) {
        V joint{d*.056f,-.044f,-.049f};
        V heel=mix(V(.062f*d,-.067f,-.138f),V(.056f*d,-.117f,-.066f),tuck);
        V ankle=mix(V(.063f*d,.008f,-.216f),V(.067f*d,-.229f,-.04f),tuck);
        m.cone(joint,heel,.033f,.009f,crop,8,false);
        m.pipe(heel,ankle,.0069f,claws,7);
        if(detail){
            V toe=ankle+V(.016f*d,.064f-tuck*.127f,.017f*tuck);
            m.ball(heel,.0091f,claws,8);
            for(int k=-1;k<=1;k++){
                m.cone(ankle,toe+east*(k*.028f),.006f,.003f,claws,6);
                if(k<1) m.triangle(ankle,toe+east*(k*.025f),toe+east*((k+1)*.025f),claws);
            }
        }
        float a=.121f+flap*wing*.82f;
        float b=-.22f+.47f*flap*follow+.23f*a;
        V start{.061f*d,.012f,.062f};
        V elbow=start+V(.245f*d*cosf(a),-.041f,.245f*sinf(a));
        V wrist=elbow+V(.182f*d*cosf(a),.111f,.182f*sinf(a));
        V end=wrist+V(.272f*d*cosf(b),-.192f,.272f*sinf(b));
        auto edge=[&](float u){
            V flight=u<.36f?mix(start,elbow,u/.36f):u<.61f?mix(elbow,wrist,(u-.36f)*4):mix(wrist,end,(u-.61f)/.39f);
            V folded=bezier(start,V(.127f*d,.145f,.118f),V(.118f*d,-.114f,.13f),V(.035f*d,-.38f,.073f),u);
            return mix(flight,folded,fold);
        };
        auto chord=[&](float u){
            float c=1-powf(u,2.63f);
            V spread{d*.028f,-.186f*c,-.084f*flap*follow*c};
            V folded={.03f*d,-.144f*c,-.118f*c};
            return mix(spread,folded,fold);
        };
        auto surface=[&](float u,float v){
            return edge(u)+chord(u)*(v-.36f)+up*(.022f*sinf(v*pi)*(1-u));
        };
        int n=detail?21:10;
        for(int i=0;i<n;i++){
            float u=float(i)/n,v=float(i+1)/n;
            Mat major=u>.77f?tip:grey;
            V a0=surface(u,.03f),a1=surface(v,.03f),b0=surface(u,.67f),b1=surface(v,.67f);
            m.face(a0,a1,b1,b0,major);
            V p=surface(u,1),q=surface(v,1);
            m.face(b0,b1,q,p,tint(major,.92f+.071f*cosf(i*9)));
            V low=(p+q)*.5f+chord(u)*.065f;
            m.triangle(p,q,low,(u>.62f && i%3)?tip:face);
            if(detail){
                m.face(a0,a1,b1-up*.013f,b0-up*.013f,u>.76f?tip:crop);
                m.face(b0-up*.013f,b1-up*.013f,q,p,u>.69f?tip:breast);
            }
        }
        if(detail) {
            // Folded secondary feathers lie over the scapulars.
            float size=max(fold,.001f);
            m.oval({d*(.064f+.021f*fold),-.058f,.045f},{.036f*size,.178f*size,.072f*size},grey,15);
        }
    }
}
}

void wharfPiles(Mesh &m){
    Seed s(22192);
    pile(m,s,perch,.237f,{.037f,-.09f,0});
    pile(m,s,perch+V(.43f,-.34f,-.37f),.211f,{.36f,.27f,0});
    pile(m,s,perch+V(-.24f,-.51f,-.11f),.227f,{-.3f,.08f,0});
    Mat dark=mat(0x42362a,Timber);
    for(int k=0;k<4;k++) {
        V center=perch+V(.059f,-.273f,-.68f-.053f*k);
        m.ring(center,unit(V(.07f,.03f,1)),.548f,.029f,dark,31,7);
    }
    for(auto a:vector<V>{{11.92f,-39.12f,2.89f},{18.84f,-38.78f,1.012f},{37.63f,-39.09f,.46f},
                         {43.15f,-39.01f,1.67f},{44.54f,-39.03f,1.24f},{47.24f,-39.f,.91f}}){
        pile(m,s,wharf::northPier+a,s.range(.173f,.267f),{s.around(.29f),s.around(.24f),0});
    }
}
void gulls(Mesh &m,Params &p,float t){
    if(p.t>347){
        Seed wing(843109);
        for(int j=0;j<74;j++){
            float site=1560.f+j*34.028f;
            float age=t-(371+(site-1570)*.088f+wing.around(4.3f));
            float height=wing.range(12.89f,21.36f);
            float phase=wing.range(0,6.28f);
            float r=wing.range(13,29),a=age*.411f+phase;
            if(abs(age+(p.t-t))>33)continue;
            Frame f=wharf::roadFrame(site);
            V pos{r+4.83f+r*sinf(a),r*cosf(a),quay+height+2.44f*cosf(a*1.93f)};
            auto flight=m.place(f.local(facing(pos,{cosf(a),-sinf(a),-.058f*sinf(a*1.93f)})));
            auto bank=m.place(turn({},north,.256f+.135f*cosf(a*2)));
            westernGull(m,phase+3.27f*t,smooth(.06f,.83f,cosf(age*.935f+phase)),0,1,false);
        }
    }
    if(p.bayOrigin.y>0.f){
        float age=t-2.3f;
        float u=smooth(-.42f,.37f,age),wing=smooth(-.21f,.44f,age);
        float crouch=sinf(pi*smooth(-.34f,.04f,age));
        float time=max(0.f,age);
        V flight=V(1.31f*time+5.01f*sqr(time)/(1+time*.46f),3.67f*time,
            .64f*smooth(.0f,.6f,time)+2.63f*time*expf(-time*.17f)+.076f*sinf(16.f*time));
        float heading=1.06f+.28f*smooth(.41f,2.54f,age);
        auto frame=m.place(facing(perch+up*(.219f-.033f*crouch)+flight,bearing(heading)));
        auto rise=m.place(pitch({},.04f+.29f*sinf(min(pi,pi*time/1.21f))));
        westernGull(m,2.91f*age+.062f*sinf(3*age),u*(1-.85f*smooth(1.49f,3.18f,age)),
                    1-wing,smooth(-.06f,.41f,age),true);
    }
    Seed s(1539);
    for(int i=0;i<23;i++){
        bool cormorant=i>=18;
        float d=s.sign();
        V origin{i%2?s.range(87,286):s.range(-121,94),s.range(18,218),s.range(5,39)};
        V heading=unit(V(d,s.around(.85f),0));
        float rate=s.range(.41f,1.17f);
        V pos=origin+heading*s.range(6.11f,11.98f)*(t-7);
        pos.z+=sinf(t*rate)*2.2f;
        if(cormorant){
            heading=unit(V(1,-.58f,0));
            pos=V(17-(i-18)*3.87f+s.around(2.8f),18+(i-18)*5.6f+s.around(3.76f),
                  .8f+rate+.33f*sinf(t*1.9f+i*2))+heading*(t*s.range(12.11f,13.14f));
        }
        if(p.t>23) continue;
        auto frame=m.place(facing(p.bayOrigin+pos,heading));
        auto banking=m.place(turn({},north,.31f*cosf(t*rate+i)));
        auto size=m.place(scaled({},V(s.range(.73f,1.09f))));
        float active=cormorant?.93f:smooth(.0f,.72f,cosf(t*.86f+4*i));
        westernGull(m,t*s.range(2.41f,3.41f)+5.3f*rate,active,0,1,false,cormorant);
    }
}
