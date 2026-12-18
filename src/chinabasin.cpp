#include "basinpark.hpp"
#include "pedestrian.hpp"

// China Basin Park. The continuous cross sections tie the lower sand,
// planted berms, Bay Trail and perimeter of the lawn to the same datum.
namespace {
using namespace basin;
const Mat ledge=mat(0xc8bfb1,ConcreteCap),pale=mat(0xe2d9cd,Concrete);
const Mat granite=mat(0x96938b,Aggregate),pavement=mat(0xd3cbbd,PlazaSlab);
const Mat stripe=mat(0xf4f2e6,Striping);
const Mat frame=mat(0x363737,Handrail),steel=mat(0x999fa0,Galvanized);
const Mat seat=mat(0xb08b64,Plank),wood=mat(0x99836a,Timber);
const Mat sand=mat(0xcbbca4,BeachSand),soil=mat(0x58422e,Mulch),rocks=mat(0x696660,Rock);
const Mat grass=mat(0x687a31,MownGrass),drift=mat(0xc3b39e,Wood);
const Mat dark=mat(0x292c2c,Panel),lens=mat(0xffebce,Light);
const Mat crimson=mat(0xac1723,Enamel),glass=mat(0x273a3e,StoreGlass);

void rock(Mesh &m,Seed &s,V center,float radius){
    auto local=m.place(spin(center,s.around(pi)).local(pitch({},s.around(.56f))));
    Mat stone=mat(s.choose<U>({0x909292,0x777977,0x8c877d,0x716e67,0x9d988d,
                               0x77736e,0x797e82,0xb1aaa0,0x5b5755,0x696a6a}),Rock);
    float wet=smooth(-3.21f,-2.59f,center.z+s.around(.13f));
    stone=tint(stone,.281f+.533f*wet);
    float h=radius*s.range(.58f,1.156f);
    float elongation=s.range(1.08f,1.546f);
    V crown=V(.17f,-.13f,0)*radius+up*h,base=-crown*.94f;
    float ringAngle=s.around(.34f);
    // Short, irregular shoulders make the broken stone catch a rim of
    // light. Blend the radial normal only at the edges of each face.
    auto facet=[&](V a,V b,V c){
        V normal=unit(cross(b-a,c-a));
        auto corner=[&](V p){
            return m.vertex(p,unit(normal+unit(p)*.48f));
        };
        m.tri(corner(a),corner(b),corner(c),stone);
    };
    V rim[7],top[7];
    for(int i=0;i<7;i++){
        float angle=tau*i/7+s.around(.19f);
        float r=radius*s.range(.86f,1.1f);
        rim[i]={cosf(angle)*r*elongation,sinf(angle)*r,s.around(h*.248f)};
        top[i]=mix(crown,rotate(rim[i],up,ringAngle),s.range(.473f,.82f));
        top[i].z+=h*s.range(.16f,.34f);
    }
    for(int i=0;i<7;i++){
        int j=(i+1)%7;
        facet(crown,top[i],top[j]);
        facet(top[i],rim[i],rim[j]);
        facet(top[j],top[i],rim[j]);
        facet(base,rim[j],rim[i]);
    }
}

void armor(Mesh &m,Seed &s,V a,V b,V toeA,V toeB){
    m.face(a,b,toeB,toeA,rocks);
    float area=length(a-b)*length(a-toeA);
    for(int i=0;i<area*7.2f;i++){
        float u=s(),v=s();
        V p=mix(mix(a,b,u),mix(toeA,toeB,u),v);
        float size=s.range(.087f,.228f)+.093f*v;
        if(s.chance(.14f))size*=1.342f;
        rock(m,s,p+up*(.055f+.095f*v),size);
    }
}

// Every profile runs from the submerged toe through the public path to
// the inside edge of the promenade. Radiused profiles wrap the point.
struct Section {
    V toe,crest,beach,slope,walk,bikes,edge;
};

Section shoreline(float x){
    float y=crestY(x),z=sandHeight(x),start=trailY(x)-3.64f;
    float width=1.54f*(4.12f+z);
    float beachY=bedToe(x).y;
    if(x>=87&&x<130)beachY=start-6.32f;
    V peak=site(x,y,z-.196f+.048f*sinf(x*1.43f));
    return {site(x,y-width,-4.12f),peak,site(x,beachY,z),
            site(x,start-.47f,trailHeight(x)-.061f),trail(x,walkStart),trail(x,bikeStart),trail(x,3.91f)};
}

Section headland(V p,V outside){
    return {p+outside*13.97f-up*4.561f,p+outside*7.945f-up*.803f,
            p+outside*5.17f-up*.601f,p+outside*4.11f-up*.061f,
            p-outside*walkStart,p-outside*bikeStart,p-outside*3.91f};
}

void coastSegment(Mesh &m,Seed &s,const Section &a,const Section &b,int index,bool beach){
    armor(m,s,a.crest,b.crest,a.toe,b.toe);
    m.face(a.crest,a.beach,b.beach,b.crest,beach?sand:soil);
    m.face(a.beach,a.slope,b.slope,b.beach,soil);
    m.face(a.slope,a.walk,b.walk,b.slope,ledge);
    V left=a.bikes-a.walk,right=b.bikes-b.walk;
    V p=a.bikes-left*(.61f/length(left)),q=b.bikes-right*(.61f/length(right));
    V u=mix(a.bikes,a.edge,bikeWidth/(3.91f-bikeStart));
    V v=mix(b.bikes,b.edge,bikeWidth/(3.91f-bikeStart));
    const Mat cobble=mat(0x8c8b85,Cobble);
    const Mat walkway=mat(0x787875,Bitumen);
    const Mat path=mat(0x55575b,Bitumen);
    bool crosswalk=(index>11&&index<=17)||(index>85&&index<=90)||
                   (index>112&&index<=119)||(index>157&&index<=163);
    m.face(a.walk,p,q,b.walk,walkway);
    m.face(p,a.bikes,b.bikes,q,cobble);
    m.face(a.bikes,u,v,b.bikes,path);
    m.face(u,a.edge,b.edge,v,cobble);
    auto line=[&](V a1,V a2,V b1,V b2,float c,float w){
        float h=.5f*w;
        V dz=up*.006f;
        m.face(mix(a1,a2,c-h)+dz,mix(a1,a2,c+h)+dz,
               mix(b1,b2,c+h)+dz,mix(b1,b2,c-h)+dz,stripe);
    };
    if(crosswalk){
        // White transverse stripes and laddered approaches at crossings.
        if(index%2==0)m.face(a.bikes+up*.006f,u+up*.006f,
                             mix(u,v,.58f)+up*.006f,mix(a.bikes,b.bikes,.58f)+up*.006f,stripe);
    }else{
        line(a.bikes,u,b.bikes,v,.019f,.034f);
        line(a.bikes,u,b.bikes,v,.981f,.034f);
        if((index%6)<3)line(a.bikes,u,b.bikes,v,.5f,.027f);
        if((index>=17&&index<=23)||(index>=119&&index<=125)||(index>=151&&index<=157)){
            for(int side:{-1,1}){
                V start=side>0?u:a.bikes,end=side>0?v:b.bikes;
                float x=.11f*(index%2);
                auto sample=[&](float t){
                    return mix(start,end,t)+unit(mix(a.bikes-u,b.bikes-v,t))*(side*(.06f+.31f*t+x))+up*.008f;
                };
                m.beam(sample(0),sample(.66f),.106f,.006f,stripe);
            }
        }
    }
    line(a.walk,p,b.walk,q,.02f,.024f);
    line(a.walk,p,b.walk,q,.98f,.025f);
}

void parkMarkings(Mesh &m) {
    for(float station:{29.f,68.f,101.f,140.f,183.f}){
        for(int d:{-1,1}){
            float x=station+(d>0?-.56f:.56f);
            V dir=unit(trail(x+.5f)-trail(x-.5f))*d;
            V p=trail(x,bikeStart+.5f*bikeWidth+d*.75f)+up*.015f;
            cycleStencil(m,Frame(p,unit(cross(dir,up)),dir,unit(cross(cross(dir,up),dir))));
        }
        // Walking figures, with a head and four tapered limbs.
        for(int d:{-1,1}){
            float x=station-d*.8f;
            V p=trail(x,walkwayCenter+d*.641f)+up*.013f;
            V dir=unit(trail(x+.5f)-trail(x-.5f))*d;
            auto pose=m.place(Frame(p,unit(cross(dir,up)),dir,up));
            m.pipe({.018f,.517f,0},{.018f,.517f,.004f},.126f,stripe,15);
            auto bar=[&](float x,float y,float u,float v,float w){
                V a{x,y,0},b{u,v,0};
                m.plane((a+b)*.5f,b-a,unit(cross(up,b-a))*w,stripe);
            };
            bar(0,.361f,.016f,-.11f,.21f);
            bar(-.04f,.29f,-.329f,.071f,.103f);
            bar(.048f,.283f,.282f,.124f,.107f);
            bar(.282f,.16f,.219f,-.055f,.097f);
            bar(0,-.063f,-.242f,-.584f,.127f);
            bar(.042f,-.059f,.246f,-.33f,.138f);
            bar(.223f,-.309f,.19f,-.624f,.124f);
        }
    }
}

void trailLoop(Mesh &m){
    Seed s(169712);
    Section prev=shoreline(11);
    // Merge the footway into the wider paving at the turning radius.
    m.face(site(8.96f,-1.89f,.008f),site(9.54f,12,.006f),site(14,12,.016f),site(14,-1.89f,.017f),pavement);
    m.face(prev.toe,prev.crest,prev.crest+east*6,prev.toe+east*6,rocks);
    m.face(prev.crest,prev.edge,prev.edge+east*.15f,prev.crest+east*3.81f,pavement);
    parkMarkings(m);
    m.face(prev.walk,prev.edge,site(9.18f,3.8f,.023f),site(8.82f,-4.62f,.036f),pavement);
    m.face(prev.walk,site(8.82f,-4.62f,.036f),site(7.89f,-9.1f,.031f),prev.slope,ledge);
    for(float y:{-3.85f,.11f,3.274f}){
        V p=site(11.36f,y,.021f);
        m.pipe(p,p+up*.784f,.079f,frame,12);
        m.pipe(p+up*.688f,p+up*.769f,.081f,stripe,10);
    }
    m.face(site(8.6f,-5.1f,-.012f),site(8.6f,3.21f,-.012f),
           site(11.3f,3.21f,-.013f),site(11.3f,-5.1f,-.013f),pavement);
    for(int x=12;x<=210;x++){
        Section next=shoreline(x);
        coastSegment(m,s,prev,next,x,x>43 && x<143);
        V last=site(x-1,65,-.044f),back=site(x,65,-.044f);
        // The paved central plaza is the subgrade for the shaped lawn,
        // grove, and planted swales.
        m.face(prev.edge,last,back,next.edge,pavement);
        prev=next;
    }
    constexpr float r=22.44f;
    V center=site(210,r+trailY(210),trailHeight(210));
    for(int i=1;i<=36;i++){
        float angle=i*pi/72.f;
        V d{-sinf(angle),-cosf(angle),0};
        Section next=headland(center+r*d,d);
        coastSegment(m,s,prev,next,210+i,false);
        m.triangle(prev.edge,center,next.edge,soil);
        prev=next;
    }
    for(int j=1;j<=61;j++){
        V p=center-east*r+north*j;
        Section next=headland(p,-east);
        coastSegment(m,s,prev,next,246+j,false);
        V inside=p+east*r;
        m.face(prev.edge,inside-north,inside,next.edge,soil);
        prev=next;
    }
    // The timber wharf on the Pier 48 side of the stormwater garden.
    m.block(site(248.63f,36.14f,-.059f),{15.13f,27.75f,.76f},wood);
    for(int i=0;i<5;i++){
        V a=site(241.36f+i*3.61f,22.67f,.36f);
        m.pipe(a-up*4.77f,a+up*.217f,.255f,frame,10);
        m.pipe(a+up*.218f,a+up*.276f,.277f,steel,10);
    }
    m.beam(site(230,33,.25f),site(244,36,.24f),4.45f,.316f,wood);
}

void pathLamp(Mesh &m,V p,float height){
    m.cone(p,p+up*height,.098f,.061f,frame,8);
    m.cone(p,p+up*.35f,.147f,.127f,dark,8);
    for(int d:{-1,1}){
        V a=p+up*(height-.29f+.19f*d);
        V b=a+V(.24f*d,.13f,-.064f);
        m.pipe(a,b,.046f,frame,6);
        m.cone(b,b+V(.11f*d,0,-.181f),.102f,.117f,frame,8);
        m.pipe(b+V(.11f*d,0,-.182f),b+V(.12f*d,0,-.197f),.093f,lens,7);
    }
}

void bench(Mesh &m,V p,float width,float angle=0){
    auto local=m.place(spin(p,angle));
    for(int d:{-1,1}){
        V leg{d*width*.37f,0,0};
        m.block(leg+up*.197f,{.144f,.533f,.455f},frame);
        m.beam(leg+V(0,.19f,.32f),leg+V(0,.332f,.86f),.065f,.052f,frame);
    }
    for(int i=0;i<5;i++)m.block({0,.126f*(i-2),.464f},{width,.119f,.076f},seat);
    for(int i=0;i<3;i++)m.block({0,.191f+i*.037f,.598f+i*.125f},{width,.077f,.118f},wood);
}

void sandChair(Mesh &m,V p,float angle){
    auto local=m.place(spin(p,angle));
    for(int d:{-1,1}){
        float x=d*.362f;
        m.beam({x,-.35f,.432f},{x,.59f,-.073f},.086f,.127f,crimson);
        m.block({x,-.248f,.259f},{.104f,.119f,.627f},crimson);
        m.beam({x,.139f,.222f},{x,.499f,.966f},.075f,.073f,crimson);
        m.block({x,0,.576f},{.141f,.805f,.063f},crimson);
    }
    for(int i=-3;i<=3;i++){
        float x=.092f*i;
        m.beam({x,.096f,.214f},{1.156f*x,.552f,1.069f-.011f*i*i},.088f,.051f,crimson);
        m.beam({x,.165f,.261f},{x,-.368f,.447f},.088f,.046f,crimson);
    }
}


void shorelineSands(Mesh &m){
    Seed s(983725);
    // The accessible path doubles back below the Bay Trail. Its uphill
    // edge supports the low concrete seats at the top of the beach.
    for(int x=87;x<130;x++){
        V a=ramp(x),b=ramp(x+1);
        m.face(a-north*1.457f,a+north*1.457f,b+north*1.457f,b-north*1.457f,pale);
        m.face(a-north*1.457f,b-north*1.457f,b-north*1.457f-up*2.061f,
               a-north*1.457f-up*2.061f,ledge);
        m.face(a+north*1.457f,bedTop(x),bedTop(x+1),b+north*1.457f,soil);
    }
    V q=ramp(129);
    m.beam(q-up*.136f,trail(124,-3.18f)-up*.136f,3.07f,.308f,pale);
    m.beam(q-up*.177f,site(138,-12.67f,.33f),3.431f,.338f,ledge);
    for(int j=0;j<7;j++){
        float h=-1.54f+j*.148f;
        m.block(site(87,-7.11f+j*.537f,h-.177f),{5.91f,.552f,.359f},pale);
    }
    for(int i=0;i<5;i++){
        float x=56.42f+6.039f*i;
        bench(m,site(x,trailY(x)-10.82f,sandHeight(x)),3.72f,-.047f);
    }
    for(float x:{54.3f,57.1f,69.2f,83.61f,85.92f,99.34f,110.42f,112.76f,122.11f}){
        V p=site(x,crestY(x)+s.range(2.1f,4.48f),sandHeight(x)-.04f);
        sandChair(m,p,s.around(.49f));
    }
    for(float x:{59.3f,72.18f,91.6f,103.38f,117.52f}){
        V p=site(x,crestY(x)+1.51f,sandHeight(x)-.068f);
        V a=p+V(1.99f,s.around(.35f),.061f),b=p+V(-2.59f,s.around(.75f),.162f);
        m.sweep(8,8,drift,[&](float t){
            return pair{bezier(a,p+up*.32f,b,t),.224f-.066f*t+.032f*sinf(t*15)};
        });
        m.cone(p+up*.17f,p+V(-.737f,.14f,.703f),.129f,.083f,drift,6);
        m.cone(a,a+V(.614f,-.65f,.43f),.19f,.082f,drift,7);
    }
}

void gatheringGrove(Mesh &m){
    // Broad steps and seat walls follow the expanding tree court.
    auto edge=[](float x){return trail(x,5.4f);};
    auto back=[](float x){return site(x,10+.224f*x+3.9f*smooth(21,51,x),groveHeight);};
    for(int i=0;i<5;i++){
        float z=groveHeight-(4-i)*.234f;
        for(int x=22+i;x<96-i;x++){
            V a=edge(x),b=edge(x+1);
            a.z=b.z=z;
            V front=north*(i*.604f),rear=front+north*.62f;
            m.face(a+front,a+rear,b+rear,b+front,i==4?pavement:ledge);
            m.face(a+front,b+front,b+front-up*1.37f,a+front-up*1.37f,granite);
            if(i==4){
                m.face(a+rear,back(x),back(x+1),b+rear,pavement);
                m.face(back(x),back(x+1),back(x+1)-up*1.56f,back(x)-up*1.56f,ledge);
            }
        }
    }
    for(float x:{26,92}){
        V a=edge(x)+north*3.04f;
        a.z=groveHeight;
        m.face(a,back(x),back(x)-up*1.56f,a-up*1.56f,ledge);
    }
    for(int i=0;i<18;i++){
        V p=site(18.183f+3.31f*i,5.81f+.017f*i,.126f);
        m.pipe(p-up*.258f,p+up*.889f,.158f,granite,10);
        m.pipe(p+up*.889f,p+up*.921f,.154f,steel,10);
    }
    for(int i=0;i<6;i++){
        float x=32.42f+i*10.802f;
        bench(m,site(x,trailY(x)+9.59f,groveHeight),3.49f,-.077f);
    }
    // Strings of lights hang between the masts above the strawberry trees.
    V last;
    for(int j=0;j<7;j++){
        float x=25.34f+j*11.331f;
        V p=site(x,trailY(x)+7.97f+(j%2)*(.166f*x-1.047f),groveHeight);
        V top=p+up*7.147f;
        m.cone(p-up*.775f,top,.091f,.055f,frame,8);
        if(j){
            auto line=[&](float t){return mix(last,top,t)-up*(5.162f*t*(1-t));};
            for(int i=0;i<24;i++){
                V a=line(i/24.f),b=line((i+1)/24.f);
                m.pipe(a,b,.018f,frame,5,false);
                m.pipe(b,b-up*.093f,.024f,frame,5);
                m.ball(b-up*.124f,.068f,lens,6);
            }
        }
        last=top;
    }
}

// Drape a woven throw over the lawn, including ripples at the hem.
void picnicBlanket(Mesh &m,float x,float y,Mat base){
    auto position=[&](float a,float b){
        float px=x+a*1.227f+.19f*b;
        float py=y+.85f*b-.146f*a;
        float edge=smooth(.6f,1.f,max(abs(a),abs(b)));
        float folds=.007f*sinf(17.1f*a+9.3f*b)+.004f*sinf(27.f*b-7.64f*a);
        return green(px,py)+up*(.046f+folds+edge*.019f*sinf(a*14.47f+11*b));
    };
    const Mat cream=mat(0xe8dec1,Fabric);
    for(int i=0;i<38;i++){
        int hem=min(i,37-i);
        Mat color=hem==1||hem==3?cream:base;
        m.patch(43,1,color,[&](float u,float v){
            return position(2*u-1,(i+v)/19-1);
        });
    }
    V p=position(.799f,-.464f);
    auto pack=m.place(spin(p,-.651f));
    Mat canvas=mat(0x353638,Fabric),trim=mat(0x996742,Leather);
    m.bevel({0,0,.128f},{.302f,.417f,.251f},.086f,canvas,4);
    m.bevel({0,-.067f,.236f},{.258f,.222f,.108f},.047f,trim,3);
    for(float d:{-1.f,1.f})
        m.beam({d*.116f,-.161f,.035f},{d*.178f,.171f,.038f},.039f,.051f,canvas);
    m.pipe({-.132f,.263f,0},{-.132f,.263f,.217f},.041f,steel);
    m.pipe({-.132f,.263f,.214f},{-.132f,.263f,.258f},.028f,frame);
}

void lawn(Mesh &m){
    auto ground=[](float x,float across){
        return green(x,mix(lawnEdge(x),lawnBack(x),across));
    };
    m.patch(233,451,grass,[&](float across,float along){
        return ground(134+90*along,across);
    });
    for(int x=134;x<224;x++){
        if(x==134||x==223){
            float edge=x==134?134.f:224.f;
            float depth=x==134?3.79f:1.08f;
            for(int i=0;i<70;i++){
                V a=ground(edge,i/70.f),b=ground(edge,(i+1)/70.f);
                m.face(a,b,b-up*depth,a-up*depth,x==134?wood:soil);
            }
        }
        for(float side:{0.f,1.f}){
            for(int i=0;i<4;i++){
                V a=ground(x+.25f*i,side),b=ground(x+.25f*(i+1),side);
                m.face(a,b,b-up*.89f,a-up*.89f,soil);
            }
        }
    }
    picnicBlanket(m,171.16f,-2.24f,mat(0x425553,Fabric));
    picnicBlanket(m,185.41f,-4.12f,mat(0x475b7c,Fabric));
    picnicBlanket(m,156.21f,12.73f,mat(0x9c4a35,Fabric));
    // The broad seating tiers face the statue, parallel to the bend.
    for(int j=0;j<7;j++){
        float h=.889f+j*.433f;
        V a=site(134+.54f*j,7.94f+j*1.293f,h);
        V b=site(157-.18f*j,-3.31f+j*1.658f,h);
        m.beam(a-up*1.71f,b-up*1.71f,1.668f,3.44f,ledge);
        m.beam(a,b,1.63f,.118f,pale);
        m.beam(a-north*.706f-up*.148f,b-north*.706f-up*.148f,.091f,.181f,granite);
    }
    for(float x:{144.7f,156.51f,176.f,193.f,209.f,222.f})pathLamp(m,trail(x,4.29f),8.38f);
    // Accessible folded walk wrapping around the back of the overlook.
    auto folded=[](float x){
        float y=36.86f-(x-135)*.298f;
        return site(x,y,lawnHeight(x,y)+.161f);
    };
    for(int x=135;x<164;x++)m.beam(folded(x),folded(x+1),2.52f,.168f,pale);
    for(int i=0;i<11;i++){
        V a=site(164-i*.158f,28.22f-i*.81f,0);
        V b=a+V(.158f,-.81f,0);
        a.z=lawnHeight(-a.x,a.y)+.067f;
        b.z=lawnHeight(-b.x,b.y)+.067f;
        m.beam(a,b,2.52f,.169f,pale);
    }
}

void pavilion(Mesh &m){
    auto pose=m.place(kiosk());
    m.block({4.037f,0,-.199f},{17.261f,15.57f,.535f},pavement);
    m.block({0,0,1.675f},{11.51f,15.32f,3.553f},glass);
    m.block({0,1.81f,1.711f},{9.79f,11.43f,3.45f},dark);
    m.block({-.442f,.368f,3.341f},{13.72f,17.62f,.566f},wood);
    m.block({-.442f,.368f,3.658f},{13.91f,17.69f,.119f},granite);
    for(int i=-22;i<=22;i++){
        float x=.255f*i;
        m.block({x,-7.739f,2.867f},{.183f,.249f,.568f},seat);
        if(i%7==0)m.block({x,-7.778f,1.39f},{.128f,.224f,2.787f},frame);
    }
    for(int i=-30;i<=30;i++){
        float y=i*.25f;
        if(i<0 && i%6!=0)continue;
        m.block({5.842f,y,1.537f},{.21f,.189f,3.238f},i<0?frame:seat);
    }
    // Recessed entry, wood framing and an inset information panel.
    for(float x:{-4.7f,-3.41f,-1.91f,-.476f,1.09f,2.211f,3.764f,4.92f}){
        m.block({x,-7.715f,1.629f},{.069f,.171f,3.233f},frame);
    }
    for(float z:{.134f,2.465f,2.641f}){
        m.block({0,-7.728f,z},{11.43f,.192f,.103f},frame);
        m.block({5.811f,-3.874f,z},{.224f,7.474f,.103f},frame);
    }
    for(float x:{-.641f,-.326f,3.65f,3.89f}){
        for(float z:{.76f,1.262f})m.pipe({x,-7.713f,z},{x,-7.934f,z},.021f,steel,9);
        m.pipe({x,-7.933f,.737f},{x,-7.933f,1.287f},.024f,steel,9);
    }
    const Mat board=mat(0x2e413d,Enamel),ink=mat(0xe7dfc5,Letter);
    m.block({5.98f,3.945f,1.64f},{.174f,2.767f,1.483f},seat);
    m.block({6.061f,3.945f,1.64f},{.084f,2.651f,1.37f},board);
    lettering(m,{6.119f,3.945f,2.045f},north,up,"CHINA BASIN PARK",.173f,ink);
    for(int i=0;i<3;i++){
        float x=3.21f+i*.754f;
        m.block({6.126f,x,1.528f},{.051f,.602f,.631f},mat(0xd0c9b7,PaintMark));
        for(int line=0;line<6;line++){
            float width=.313f+.083f*sinf(i*.843f+line*1.938f);
            m.block({6.157f,x-.209f+.5f*width,1.72f-line*.062f},{.007f,width,.012f},board);
        }
    }
    for(int j=0;j<2;j++){
        V a{6.36f,-8.17f,3.716f},b=j?V(6.36f,8.911f,3.716f):V(-6.59f,-8.17f,3.716f);
        for(int i=0;i<=11;i++){
            V p=mix(a,b,i/11.f);
            m.pipe(p,p+up*1.113f,.037f,frame,6);
        }
        for(int i=1;i<=5;i++)m.pipe(a+up*(i*.224f),b+up*(i*.224f),i==5?.039f:.013f,frame,6);
    }
    for(int i=0;i<5;i++){
        V center=coffeeTable(i);
        if(i!=1){
            Mat cardboard=mat(0xba9063,Fabric);
            Mat lid=mat(0xefeee4,Enamel);
            for(int side:{-1,1}){
                if(side==1&&(i==4||i==0))continue;
                V base=center+V(.247f*side,-.137f,.799f);
                m.cone(base,base+up*.129f,.032f,.046f,cardboard,13);
                m.pipe(base+up*.128f,base+up*.144f,.049f,lid,14);
            }
            m.block(center+V(.125f,.203f,.815f),{.198f,.147f,.033f},lid);
        }
        m.pipe(center,center+up*.748f,.072f,frame,7);
        m.pipe(center+up*.741f,center+up*.799f,.492f,seat,12);
        for(int d:{-1,1}){
            V chair=center+east*(.844f*d);
            m.pipe(chair,chair+up*.438f,.062f,dark,6);
            m.pipe(chair+up*.426f,chair+up*.481f,.252f,frame,10);
        }
    }
}

void boardwalk(Mesh &m,V a,V b,float width){
    V side=unit(cross(b-a,up));
    for(int d:{-1,1}){
        V v=side*(d*(width*.5f-.064f));
        m.beam(a+v,b+v,.151f,.337f,wood);
        for(float t=.038f;t<1;t+=3.348f/length(a-b)){
            V p=mix(a,b,t)+v;
            m.pipe(p-up*1.51f,p,.103f,dark,7);
        }
    }
    int count=int(ceilf(length(a-b)*5.71f));
    for(int i=0;i<count;i++){
        V p=mix(a,b,(i+.5f)/count)+up*.18f;
        Mat board=tint(mat(0x967d64,Plank),.938f+.123f*sinf(61.33f*i));
        m.beam(p-side*width*.5f,p+side*width*.5f,.1658f,.103f,board);
        for(int d:{-1,1}){
            V nail=p+side*(d*(width*.5f-.141f))+up*.048f;
            m.pipe(nail,nail+up*.006f,.009f,dark,5);
        }
    }
}

void stormwaterGarden(Mesh &m){
    for(int x=142;x<228;x++){
        auto from=[](float x){return site(x,x<224?lawnBack(x)-.19f:8.83f,.297f);};
        auto to=[](float x){return site(x,27.93f+.1f*x,.287f);};
        m.face(from(x),to(x),to(x+1),from(x+1),soil);
    }
    V joint=site(187.52f,36,.981f),fork=site(213.01f,35,.962f),gate=site(219,17,.91f);
    boardwalk(m,site(144,35.97f,.638f),joint,2.19f);
    boardwalk(m,joint,fork,2.13f);
    boardwalk(m,fork,gate,2.13f);
    boardwalk(m,gate,site(232,23,.34f),2.13f);
    boardwalk(m,joint,site(189,48,.28f),1.96f);
    boardwalk(m,site(166,36,.74f),site(152,44,.27f),1.83f);
}

void overlook(Mesh &m){
    // Bronze ballplayer silhouette on the lower plinth beside the beach.
    V center=site(140,-14.311f,.322f);
    m.beam(center-up*1.29f,site(144,-7.43f,-.644f),7.703f,2.617f,pavement);
    m.block(center-up*1.14f,{6.01f,5.184f,2.329f},pavement);
    auto local=m.place(spin(center,-.611f));
    m.bevel({0,0,.478f},{1.961f,1.472f,.953f},.06f,granite);
    m.block({0,0,.987f},{2.085f,1.612f,.147f},pale);
    Mat bronze=mat(0x413e32,CastBronze);
    passersby::Style player(879180,passersby::HomeJersey);
    player.cap=true;
    player.scale=1.601f;
    player.shades=player.beard=player.pack=player.printed=false;
    passersby::Pose pose(player,passersby::Stroll,1.36f,-.52f,12.22f);
    Mesh casting;
    passersby::Figure{casting,player,pose,1}.render();
    for(auto &f:casting.f)f.m=bronze;
    auto plinth=m.place(spin({0,0,1.053f},pi));
    m.append(casting);
}
}

void chinaBasinPark(World &world){
    Mesh &m=world.set();
    auto local=m.place(creek::southBank());
    trailLoop(m);
    shorelineSands(m);
    gatheringGrove(m);
    lawn(m);
    pavilion(m);
    stormwaterGarden(m);
    overlook(m);
}
