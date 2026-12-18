#include "pier40.hpp"
#include "basinpark.hpp"
#include "quayside.hpp"

namespace {
using namespace wharf;
const Mat bark=mat(0x76634f,PalmBark),tan=mat(0x937251,PalmBark);
const Mat leafBud=mat(0x848147,Frond),spine=mat(0x808146,Frond);
const Mat dry=mat(0x8f693a,Frond),soil=mat(0x5a4639,Earth);
const Mat cement=mat(0xa19884,Aggregate),rim=mat(0x48443d,WearPlate);
const Mat hardwood=mat(0x655848,TreeTrunk),sprig=mat(0x68503b,Twigs);
const Mat forest=mat(0x365225,Foliage),citron=mat(0x8c9644,Foliage);

struct PalmLeaf {
    V base,out,side,bend;
    float reach,pitch,curl,sway;
    V at(float t) const {
        float angle=pitch-curl*t;
        float hor=(sinf(pitch)-sinf(angle))/curl;
        float rise=(cosf(angle)-cosf(pitch))/curl;
        return base+reach*(out*hor+up*rise)+sway*side*t*t+bend*(t*t*t);
    }
};
void pinna(Mesh &m,V a,V b,V c,V w,Mat color,int detail){
    V left=b-w,right=b+w;
    if(detail>0) {
        V d=mix(a,b,.472f)+up*.019f;
        m.face(a,d+w*.891f,right,b,color);
        m.face(a,b,left,d-w*.891f,color);
        m.triangle(left,b+up*.008f,c,color);
        m.triangle(right,c,b+up*.008f,color);
        m.triangle(left,right,a,color);
    }else{
        m.face(a,right,c,left,color);
    }
}
void dateFrond(Mesh &m,Seed &s,PalmLeaf leaf,float vitality,int detail){
    Mat tip=mat(s.choose<U>({0x53652b,0x3e5127,0x59692c,0x606d32,0x455d33,0x3f5027,0x696e31}),Frond);
    Mat color=blend(dry,tip,vitality);
    Mat axis=blend(dry,spine,vitality);
    int count=detail?s.index(15)+66:s.index(7)+36;
    m.sweep(detail?16:9,detail?6:4,axis,[&](float t){
        return pair{leaf.at(t),.056f*(1-t)+.007f};
    },leaf.side);
    float size=s.range(.514f,.727f);
    for(int sign:{-1,1})for(int j=0;j<count;j++){
        float t=.121f+.859f*(j+.4f*sign+s.around(.23f))/count;
        V p=leaf.at(t);
        V dir=unit(leaf.at(t+.004f)-p);
        V dorsal=unit(cross(dir,leaf.side));
        float opening=s.range(.23f,.526f)+.39f*t;
        float arch=s.range(.031f,.646f)*(1-.301f*t);
        float droop=s.range(.24f,.632f);
        float len=size*powf(sinf(t*pi),.63f)*s.range(.73f,1.191f);
        V spread=unit(leaf.side*sign+dorsal*arch+dir*opening);
        V end=p+len*(spread-up*droop);
        V middle=p+len*.57f*spread-up*.129f*len*droop;
        V across=(dir+up*s.around(.37f))*s.range(.0251f,.0448f)*(detail?1:1.62f);
        Mat tintLeaf=tint(color,s.range(.751f,1.263f));
        if(s.chance(.036f))tintLeaf=blend(tintLeaf,dry,.68f);
        pinna(m,p,middle,end,across,tintLeaf,detail);
    }
}
struct DatePalm {
    U trunk;
    V crown;
    array<U,12> fronds;
};
DatePalm palm(World &world,int variant,int detail){
    DatePalm form{};
    form.trunk=world.create();
    Mesh &m=world.parts[form.trunk];
    Seed s(12596+103*variant);
    float height=s.range(8.761f,10.892f);
    V lean=s.circle()*s.range(.193f,.665f);
    V bow=s.circle()*s.range(.179f,.37f);
    auto center=[&](float t){return up*(height*t)+lean*t+bow*sinf(t*pi);};
    auto radius=[](float t){
        return .415f+.176f*smooth(.151f,-.038f,t)+.098f*smooth(.821f,1,t)+.027f*cosf(7.43f*t);
    };
    m.sweep(detail?51:19,detail?19:11,bark,[&](float t){
        return pair{center(t),radius(t)+.009f*sinf(71.17f*t)};
    },east);
    int courses=detail?55:24;
    for(int j=0;j<courses;j++){
        float t=(j+.73f)/courses;
        V c=center(t);
        float r=radius(t);
        if(detail){
            for(int k=0;k<11;k++){
                float a=k*tau/11+j*.2917f;
                V n=bearing(a);
                V tangent=cross(up,n);
                V p=c+n*(r-.007f);
                V tip=p+n*s.range(.011f,.039f);
                V a0=p-up*.121f,a1=p+up*.123f,t0=p-tangent*.121f,t1=p+tangent*.121f;
                Mat tile=tint(bark,s.range(.724f,1.34f));
                m.triangle(t0,a0,tip,tint(tile,.758f));
                m.triangle(a0,t1,tip,tint(tile,.861f));
                m.triangle(t1,a1,tip,tile);
                m.triangle(a1,t0,tip,tile);
            }
        }else m.pipe(c,c+up*.051f,r+.029f,tint(bark,s.range(.741f,1.03f)),10,false);
    }
    V crown=center(1);
    form.crown=crown+up*.488f;
    for(U &sector:form.fronds)sector=detail?world.create():form.trunk;
    m.oval(crown-up*.161f,{.678f,.678f,.981f},bark,17,10);
    for(int i=0;i<(detail?205:92);i++){
        float t=i/(detail?205.f:92.f);
        V radial=bearing(i*2.4f),x=cross(up,radial);
        float z=mix(-1.283f,.88f,t);
        float r=.321f+.337f*sin(pi*t);
        V p=crown+radial*r+up*z;
        V tip=p+radial*s.range(.064f,.243f)+up*s.range(.11f,.241f);
        Mat cut=tint(blend(tan,leafBud,t*t),s.range(.63f,1.243f));
        m.face(p-up*.127f,p-x*.161f,tip,p+x*.161f,tint(cut,.694f));
        m.face(tip,p-x*.161f,p+up*.25f,p+x*.161f,cut);
    }
    int blades=detail?146:89;
    for(int j=0;j<blades;j++){
        float ratio=(j+s.around(.292f))/blades;
        float bearingAngle=j*2.4f+s.around(.102f);
        V out=bearing(bearingAngle);
        V base=crown+out*s.range(.183f,.441f)+up*(.211f+.582f*ratio);
        // The outer, older fronds hang below the crown. A few central
        // spears still stand almost straight up and catch the skylight.
        float upright=smooth(.827f,1.f,ratio);
        float pitch=s.range(-.056f,.247f)+ratio*1.454f;
        float reach=s.range(4.31f,5.16f)-.87f*ratio-.39f*upright;
        float curl=s.range(2.074f,2.522f)-.262f*ratio-1.51f*upright;
        if(j<6){ pitch-=.244f; curl+=.124f; reach*=.815f; }
        PalmLeaf blade{base,out,cross(up,out),-east*s.range(.086f,.44f)-north*s.range(.11f,.372f),
                       reach,pitch,curl,s.around(.385f)};
        U sector=int(fract(bearingAngle/tau)*6)+(ratio>.52f?6:0);
        float vitality=smooth(.033f,.328f,ratio+.043f*cosf(bearingAngle+variant));
        dateFrond(world.parts[form.fronds[sector]],s,blade,vitality,detail);
    }
    for(int j=0;j<(detail?9:3);j++){
        V p=crown+bearing(s()*tau)*.6f;
        V q=p+s.circle()*.267f-up*s.range(.781f,1.476f);
        m.bend(p,p*1.03f-east*.209f,q,.026f,leafBud,5,5);
        for(int k=0;k<24;k++){
            V a=q+s.circle()*s.range(.021f,.14f)+up*s.range(-.187f,.319f);
            m.oval(a,{.037f,.041f,.092f},tint(dry,s.range(.89f,1.387f)),5,3);
        }
    }
    return form;
}
// Near the clock tower the leaves are silhouetted against the sky.
// Build each spray along a twig with alternating stems and folded lobes.
void planeTreeSpray(Mesh &m,V point,V heading,float size,Mat leaf,Seed &s){
    for(int i=0;i<19;i++){
        V ray=unit(s.circle()+heading*.73f+up*s.around(1.32f));
        V tip=point+ray*size*s.range(.63f,1.189f);
        V lateral=unit(cross(ray,up));
        m.cone(point,tip,.0051f,.0016f,sprig,5,false);
        Mat color=tint(leaf,s.range(.8f,1.29f));
        float reach=s.range(.132f,.207f);
        int count=s.index(4)+8;
        for(int j=1;j<=count;j++){
            float t=(j+s.around(.293f))/count;
            V start=mix(point,tip,t);
            V axis=unit(ray*.52f+lateral*(j%2?1.f:-1.f)+up*s.around(.97f));
            V side=unit(cross(axis,up+ray*s.around(.711f)));
            V normal=cross(side,axis);
            float len=reach*s.range(.7f,1.127f);
            V a=start+axis*(.149f*len);
            V b=a+(axis*.491f+normal*.098f)*len;
            V c=a+(axis-normal*.133f)*len;
            float w=len*s.range(.36f,.477f);
            Mat blade=tint(color,s.range(.724f,1.176f)*(.86f+.26f*t));
            m.beam(start,a,.0025f,.0021f,sprig);
            for(int sign:{-1,1}){
                V span=side*(w*sign);
                V heel=a+span*.767f+axis*(len*.092f);
                V notch=a+span*.659f+axis*(len*.291f);
                V lobe=b+span+axis*(len*.128f)-normal*(len*.063f);
                V neck=b+span*.432f+axis*(len*.102f);
                m.triangle(a,heel,notch,blade);
                m.triangle(a,notch,b,blade);
                m.triangle(b,notch,lobe,blade);
                m.triangle(b,lobe,neck,blade);
                m.triangle(b,neck,c,blade);
            }
        }
    }
}
void crownGroup(Mesh &m,V point,V heading,float size,Mat leaf,Seed &s,int detail){
    if(detail==2){
        planeTreeSpray(m,point,heading,size,leaf,s);
        return;
    }
    int count=detail?112:51;
    for(int n=0;n<count;n++){
        float t=s();
        V out=s.circle();
        V delta=unit(out+up*s.around(1.29f));
        V p=point+size*(delta*t+heading*.19f);
        float r=s.range(.053f,.126f)*(detail?1.1f:1.71f);
        V side=unit(cross(heading,delta));
        V stem=unit(out+up*s.around(.761f))*r;
        V broad=side*(r*s.range(.316f,.64f));
        Mat blade=tint(leaf,s.range(.64f,1.241f)*(.861f+.29f*t));
        V fold=p+up*.024f;
        m.face(p-stem,p+broad,p+stem,fold,blade);
        m.face(p-stem,fold,p+stem,p-broad,blade);
    }
}
void branches(Mesh &m,V p,V delta,float radius,int level,Mat leaf,Seed &s,int detail) {
    V q=p+delta;
    V mid=mix(p,q,.418f)+s.circle()*.227f*length(delta)+up*s.around(.129f);
    m.cone(p,mid,radius,radius*.759f,level>1?hardwood:sprig,level>1?8:5,false);
    m.cone(mid,q,radius*.764f,radius*.462f,sprig,level>1?8:5,false);
    if(level==0) {
        crownGroup(m,q,unit(delta),s.range(.273f,.487f),tint(leaf,s.range(.81f,1.19f)),s,detail);
        return;
    }
    int forks=level==2?4:3+s.index(2);
    for(int k=0;k<forks;k++){
        float u=(k+1.f)/forks;
        V joint=mix(mid,q,u);
        V dir=unit(unit(delta)*.79f+s.circle()+up*s.range(-.431f,.729f));
        if(dir.z<-.41f)dir.z=-.264f;
        V twig=dir*length(delta)*s.range(.429f,.794f);
        branches(m,joint,twig,radius*.511f,level-1,leaf,s,detail);
    }
}
// The first tree in the court has a light, upright branching crown.
void youngTree(Mesh &m){
    Seed seeds(34123);
    V fork{-.047f,.02f,1.632f};
    m.cone({},fork,.119f,.084f,hardwood,13);
    for(int i=0;i<13;i++){
        V stem=fork;
        V radial=bearing(2.4f*i+seeds.around(.235f));
        V tip=stem+radial*seeds.range(.75f,2.014f)+up*seeds.range(2.358f,3.202f);
        V elbow=mix(stem,tip,.46f)+seeds.circle()*.207f;
        float trunk=seeds.range(.024f,.047f);
        for(int j=1;j<=10;j++){
            float t=j*.1f;
            V end=bezier(fork,elbow,tip,t)+seeds.circle()*.058f;
            m.cone(stem,end,trunk*(1.104f-t),trunk*(1.03f-t),hardwood,6,false);
            stem=end;
            if(j<3)continue;
            for(int k=0;k<4;k++){
                V a=stem;
                V d=radial*.19f+seeds.circle()*.402f+up*seeds.range(.231f,.534f);
                for(int level=0;level<3;level++){
                    V b=a+d*(.4f-.093f*level)+seeds.circle()*.041f;
                    m.cone(a,b,.0096f-.0026f*level,.007f-.0023f*level,sprig,5,false);
                    for(int e:{-1,1}){
                        V twig=b+up*seeds.range(.103f,.274f)+e*seeds.circle()*.151f;
                        m.pipe(b,twig,.002f,sprig,4,false);
                        if(seeds.chance(.32f)){
                            V leaf=seeds.circle()*.026f;
                            m.triangle(twig-leaf,twig+leaf,twig+up*.071f,citron);
                        }
                    }
                    a=b;
                }
            }
        }
    }
}

void streetTree(Mesh &m,int variant,int detail) {
    Seed s(73839+187*variant);
    float height=s.range(2.284f,3.632f);
    V top=up*height+s.circle()*.21f;
    V midpoint=top*.5f+s.circle()*.081f;
    float r=s.range(.127f,.217f);
    m.sweep(11,13,hardwood,[&](float t){
        return pair{bezier({},midpoint,top,t),r*(.799f+.471f*smooth(.418f,0,t)+.069f*sin(17.13f*t))};
    });
    for(int n=0;n<7;n++){
        V base=s.circle()*s.range(.239f,.511f);
        m.cone(base,top*.167f,.052f,.085f,hardwood,7);
    }
    Mat foliage=s.choose<Mat>({forest,mat(0x627b32,Foliage),mat(0x455929,Foliage),
        mat(0x486131,Foliage),mat(0x435b34,Foliage),mat(0x6d7737,Foliage)});
    for(int i=0;i<9;i++){
        float n=i/8.f;
        V base=mix(midpoint,top,max(.55f,n));
        float angle=i*2.39f+s.around(.282f);
        V delta=bearing(angle,.427f+.997f*n+s.around(.196f))*s.range(1.791f,2.63f);
        Mat leaf=blend(foliage,citron,s.range(.012f,.29f));
        branches(m,base,delta,r*.579f,2,leaf,s,detail);
    }
}
void treeWells(Mesh &m,bool rectangular) {
    float width=rectangular?1.538f:1.83f;
    m.block({0,0,.002f},{width,2.179f,.017f},soil);
    for(int d:{-1,1}){
        m.block({d*width*.5f,0,.018f},{.096f,2.189f,.047f},cement);
        m.block({0,1.064f*d,.018f},{width,.096f,.047f},cement);
        for(int j=0;j<5;j++){
            m.block({0,(1.f-j*.092f)*d,.018f},{width-.091f,.047f,.038f},rim);
        }
    }
    if(rectangular){
        m.ring(up*.014f,up,.351f,.021f,rim,20,5);
        for(int j=0;j<28;j++){
            V a=bearing(j*tau/28),b=a*(.719f/max(.6f,max(abs(a.x),abs(a.y))));
            m.beam(a*.358f+up*.016f,b+up*.016f,.037f,.037f,rim);
        }
    }
}
void datePalms(World &world,Seed &s){
    DatePalm forms[9];
    U well=world.create();
    treeWells(world.parts[well],false);
    for(int i=0;i<9;i++) {
        forms[i]=palm(world,i,i<6);
    }
    Seed northSeed(882731);
    for(int side=0;side<2;side++){
        for(int i=-25;i<190;i++){
            Seed &rng=i<16?s:northSeed;
            float y=i*19.51f-11.725f+.411f*side;
            if(atCrossing(y,7.26f) || (y>-60.f && y<-16.f && side==0))continue;
            if(i==1 && side==0)continue;
            if(y>1320.f&&y<1567.f)continue;
            if(y>360.f && y<625.f && side==0 && i%2)continue;
            if(side==1 && i==-1)y=-25.74f;
            if(side==1 && i==-2)y=-60.12f;
            Frame pose=roadFrame(y).local(spin({palmPositions[side],0,quay},rng.around(.27f)));
            bool near=(y>-499 && y<91)||(y>180&&y<1330&&side==0)||(y>1600&&side==0&&i%3==0);
            world.use(well,pose);
            V scale{rng.range(.917f,1.086f),rng.range(.929f,1.078f),rng.range(.91f,1.116f)};
            const DatePalm &tree=near?forms[(i+78+side*2)%6]:forms[6+rng.index(3)];
            Frame rest=pose.local(spin({},rng.around(pi))).local(scaled({},scale));
            world.use(tree.trunk,rest);
            if(near)for(U sector:tree.fronds){
                float phase=tau*random01(sector+97*i+131*side);
                world.palms.push_back({sector,rest,rest.point(tree.crown),phase});
            }
        }
    }
    Seed palms(19435);
    auto plant=[&](V p,float height) {
        const DatePalm &tree=forms[palms.index(6)];
        Frame rest=spin(p,palms.around(pi)).local(scaled({},{.776f,.776f,height}));
        world.use(well,Frame(p));
        world.use(tree.trunk,rest);
        for(U sector:tree.fronds)
            world.palms.push_back({sector,rest,rest.point(tree.crown),tau*palms()});
    };
    // Market Street and the parade of palms facing the historic depot.
    for(float s:{1351.51f,1363.02f,1374.74f,1386.21f,1397.45f,1409.72f,1421.36f,1465.48f,1477.78f,1490.23f}){
        plant(roadPoint(-48.14f,s,quay),palms.range(1.002f,1.382f));
    }
    for(float x=-59.8f;x>-126;x-=11.71f)
        for(float s:{1423.88f,1463.3f})plant(roadPoint(x,s,quay),palms.range(.917f,1.236f));
    // The two ranks flank the diagonal walk to the main entrance.
    // Place the wells in the same coordinate system as its canopy.
    for(V local:vector<V>{
            {-22.38f,-4.17f,0},{-18.81f,-7.68f,0},{-15.32f,-11.2f,0},
            {-12.02f,-14.66f,0},{-8.71f,-17.96f,0},{-6.61f,-20.08f,0},
            {-16.99f,-4.81f,0},{-13.76f,-8.03f,0},
            {14.66f,-6.42f,0},{12.47f,-10.59f,0},{10.31f,-14.79f,0},
            {8.81f,-18.95f,0},{7.26f,-23.15f,0},{12.31f,-20.51f,0}}){
        plant(creek::plazaGate().point(local),palms.range(1.72f,2.19f));
    }
    for(float y:{99.7f,106.13f,112.55f,119.03f,125.51f,131.98f})
        plant(creek::at(-16.36f,y),palms.range(1.17f,1.47f));
    for(int i=0;i<7;i++)
        plant(creek::portwalk().point({226.34f+6.347f*i,3.274f,.016f}),palms.range(1.436f,2.092f));
    for(int i=0;i<5;i++)
        plant({27.89f+1.567f*i,-582.42f+8.677f*i,quay+.013f},palms.range(1.336f,1.785f));
    for(float s:{2567.f,2579.f,2593.f,2610.f,2752.f,2763.f,2935.f,2951.f,3083.f,
                 3281.f,3293.f,3305.f,3429.f,3547.f,3562.f,3671.f,3759.f,3806.f,
                 3876.f,3898.f,3913.f,4006.f,4015.f,4027.f,4031.f}){
        float x=s<3200?10.7f:s<3730?16.8f:s<3970?11.08f:19.84f;
        if(s==3281||s==3562)x=21.06f;
        if(s==4015)x=21.567f;
        if(s==4027)x=26.87f;
        if(s==4031)x=20.486f;
        plant(roadPoint(x,s,quay),palms.range(1.09f,1.61f));
    }
    for(float s=3790;s<4220;s+=24.6f){
        if(abs(s-3881)<8||abs(s-4039)<9)continue;
        plant(roadPoint(-12.839f,s,quay),palms.range(1.23f,1.51f));
    }
}

// Groundcover roses along King Street. Separate low sprays from clipped
// evergreen shrubs so the red edge follows the paving around the bend.
void shrub(Mesh &m,Seed &s,bool flowering){
    Mat leaf=flowering ? mat(0x436031,Foliage) : mat(0x485c2f,Foliage);
    int clusters=flowering?33:87;
    // Some of the shrubs have only just started to flower.
    float petalDensity=flowering?s.range(.166f,.76f):0.f;
    for(int j=0;j<clusters;j++){
        float height=s.range(-.35f,.99f);
        V direction=s.circle()*sqrtf(1-height*height)+up*height;
        float radius=flowering?s.range(.16f,.332f):s.range(.46f,.641f);
        V end=direction*radius+up*(flowering?.237f:.62f);
        end.z*=flowering?.83f:1;
        m.cone({0,0,.04f},end,flowering?.011f:.022f,.005f,sprig,5);
        Mat color=tint(leaf,s.range(.88f,1.23f));
        for(int i=0;i<29;i++){
            V axis=s.circle();
            V center=end+s.circle()*s.range(.025f,.139f)+up*s.around(.111f);
            V length=(axis+up*s.around(.55f))*s.range(.031f,.064f);
            V half=cross(axis,up)*s.range(.016f,.036f);
            Mat blade=tint(color,s.range(.697f,1.243f));
            m.face(center-length,center+half,center+length,center+up*.009f,blade);
            m.face(center-length,center+up*.009f,center+length,center-half,blade);
        }
        if(!flowering || !s.chance(petalDensity))continue;
        Mat bloom=mat(s.choose<U>({0xab282f,0xc72b38,0xcf353d,0xd64256,0xdf6969}),Foliage);
        for(int b=0;b<3;b++){
            V center=end+direction*.094f+up*.104f+s.circle()*.047f;
            V normal=unit(direction+up*.93f+s.circle()*.34f);
            V radius=perpendicular(normal)*s.range(.013f,.023f);
            for(int i=0;i<6;i++){
                V edge=rotate(radius,normal,tau*i/6);
                V side=cross(normal,edge)*.74f;
                V p=center+edge*.83f;
                m.face(center,p+side,p+edge+normal*.014f,p-side,tint(bloom,s.range(.73f,1.13f)));
            }
        }
    }
}

void kingGardens(World &world,Seed &s,const U *trees){
    U plant[9];
    for(int i=0;i<9;i++){
        plant[i]=world.create();
        shrub(world.parts[plant[i]],s,i<6);
    }
    Mesh &m=world.set();
    auto plantAt=[&](V pos,bool roses,float scale){
        U form=roses?plant[s.index(6)]:plant[6+s.index(3)];
        world.use(form,spin(pos,s.around(pi)).local(scaled({},V(scale))));
    };
    // Begin the rose border opposite the sculpture and widen it at the
    // southern group of trees beside the playground.
    for(float station=-329.f;station>-399.6f;station-=.711f){
        float next=max(-399.6f,station-.711f);
        V a=roadPoint(5.17f,station,quay+.029f),b=roadPoint(5.17f,next,quay+.029f);
        float w=pier40::plantingWidth(station);
        m.face(a,b,roadPoint(pier40::plantingWidth(next)+.1f,next,quay+.029f),
                   roadPoint(w+.1f,station,quay+.029f),soil);
        m.beam(a,b,.076f,.111f,cement);
        for(float x=5.511f;x<w-.18f;x+=s.range(.421f,.639f)){
            V pos=roadPoint(x+s.around(.131f),station+s.around(.183f),quay+.027f);
            float outerEdge=8.541f+.771f*sinf(.221f*station)+s.around(.289f);
            bool inBloom=x<outerEdge;
            float size=inBloom?s.range(.67f,1.225f):s.range(.49f,.83f);
            plantAt(pos,inBloom,size);
        }
    }
    for(auto [start,end]:vector<pair<float,float>>{{-399.6f,-428.1f},{-431.9f,-500.07f}}){
        for(float a=start;a>end;a-=1.731f){
            float b=max(end,a-1.731f);
            V l=roadPoint(8.56f,a,quay+.025f),r=roadPoint(8.56f,b,quay+.025f);
            V farL=roadPoint(13.29f,a,quay+.025f),farR=roadPoint(13.29f,b,quay+.025f);
            m.face(l,r,farR,farL,soil);
            m.beam(l,r,.086f,.128f,cement);
            m.beam(farL,farR,.099f,.131f,cement);
        }
        for(float x=8.97f;x<10.85f;x+=.581f)
            for(float y=start-.41f;y>end+.29f;y-=s.range(.435f,.684f)){
                V root=roadPoint(x+s.around(.143f),y,quay+.027f);
                plantAt(root,true,s.range(.78f,1.26f));
            }
        for(float y=start-1.138f;y>end+.68f;y-=s.range(2.135f,3.917f)){
            V root=roadPoint(s.range(11.5f,12.41f),y,quay+.039f);
            plantAt(root,false,s.range(.83f,1.29f));
        }
    }
    for(float y:{-407.51f,-428.86f,-461.61f,-489.17f,-498.54f}){
        V p=roadPoint(12.824f,y,quay+.019f);
        float size=y<-495?.732f:s.range(.847f,1.19f);
        world.use(trees[s.index(6)],spin(p,s.around(pi)).local(scaled({},V(size,size,size*1.153f))));
    }
    // Dark curbside boxes outside the shop and ticket windows.
    const Mat granite=mat(0x575b54,Granite),iron=mat(0x373c37,CarTrim);
    Frame frontage=kingFront();
    Seed border(162927);
    for(float x:{24.189f,27.307f,30.582f,42.817f,48.945f,59.913f}){
        V base=frontage.point({x,-13.632f,.017f});
        auto box=m.place(spin(base,-kingAngle-pi*.5f));
        m.bevel({0,0,.313f},{1.813f,1.062f,.581f},.034f,granite,2);
        m.bevel({0,0,.608f},{1.876f,1.108f,.062f},.021f,granite);
        m.block({0,0,.643f},{1.716f,.948f,.017f},soil);
        for(int d:{-1,1}){
            m.block({d*.691f,0,.032f},{.273f,.883f,.081f},iron);
            V seal{0,d*.535f,.303f};
            m.ring(seal,north,.168f,.012f,iron,24,5);
            lettering(m,seal+north*(d*.008f),east*(-d),up,"SF",.146f,iron);
        }
        for(int i=-2;i<=2;i++){
            for(int side:{-1,1}){
                V root=base+frontage.dir({.329f*i,.244f*side,.644f});
                auto yaw=spin(root,border.around(pi));
                bool green=x>25 && i==0;
                float size=green?.479f:border.range(.641f,.929f);
                world.use(plant[green?6+border.index(3):border.index(6)],yaw.local(scaled({},V(size))));
            }
        }
    }
    // Street trees continue on the other side of the intersection.
    for(int j=0;j<11;j++){
        V p=roadPoint(-38.931f,-534.9f-11.66f*j,quay);
        world.use(trees[6+s.index(3)],spin(p,s.around(pi)).local(scaled({},V(s.range(1.14f,1.76f)))));
    }
}

// The park trees branch low, with a wide fan of long thin twigs and
// drooping leaves along the outside of the canopy.
void harborCanopy(Mesh &m,int id){
    Seed r(8313+id*347);
    Mat olive=mat(id?0x737539:0x59632d,Foliage);
    for(int i=0;i<13;i++){
        V radial=bearing(2.4f*i+r.around(.24f));
        float spread=r.range(2.32f,5.187f);
        V start=r.circle()*r.range(.12f,.523f)-up*.055f;
        V stem=radial*(spread*.19f)+up*r.range(1.62f,2.41f);
        V branch=radial*(spread*.626f)+up*r.range(3.12f,4.45f);
        V high=radial*spread+up*(7.84f-.091f*spread*spread+r.around(.532f));
        m.cone(start,stem,.123f,.096f,hardwood,8);
        m.cone(stem,branch,.096f,.061f,hardwood,7);
        m.cone(branch,high,.064f,.021f,sprig,6);
        for(int j=0;j<19;j++){
            V root=mix(branch,high,r.range(.1f,.98f));
            V tip=root+radial*.68f+r.circle()*r.range(.19f,1.137f)+up*r.range(.616f,1.176f);
            V joint=mix(root,tip,.46f)+r.circle()*.144f;
            m.cone(root,joint,.027f,.017f,sprig,5,false);
            m.cone(joint,tip,.017f,.006f,sprig,4,false);
            for(int k=0;k<3;k++){
                V p=mix(joint,tip,r.range(.17f,1));
                V end=p+r.circle()*.47f+up*r.range(.186f,.87f);
                V hang=end+radial*.217f-up*r.range(.31f,.953f);
                m.pipe(p,end,.007f,sprig,4,false);
                m.pipe(end,hang,.0037f,sprig,4,false);
                Mat leaf=blend(olive,citron,r.range(.03f,.57f));
                for(int n=0;n<28;n++){
                    V base=mix(end,hang,r())+r.circle()*.166f;
                    V edge=r.circle()*.066f;
                    V down=r.circle()*.077f-up*r.range(.102f,.281f);
                    m.triangle(base-edge,base+edge,base+down,tint(leaf,r.range(.77f,1.22f)));
                }
            }
        }
    }
}

void streetTrees(World &world,Seed &s){
    U forms[9],well=world.create();
    treeWells(world.parts[well],true);
    for(int i=0;i<9;i++){
        forms[i]=world.create();
        streetTree(world.parts[forms[i]],i,i<6);
    }
    for(int i=-42;i<27;i++) {
        float y=11.87f*i-3.881f+s.around(1.317f);
        float x=westCurb-s.range(1.387f,1.978f);
        if(atCrossing(y,4.797f)||abs(y+48)<6.331f||i==1||i==-3||i==-13) continue;
        bool near=y>-198 && y<141;
        Frame pose=roadFrame(y).local(Frame({x,0,quay}));
        world.use(well,pose);
        U id=near?forms[(i+48)%6]:forms[6+s.index(3)];
        float wide=s.range(.819f,1.131f)*(y<-93?1.57f:y<46?1.23f:y<143?1.81f:1.08f);
        float tall=s.range(.719f,1.253f)*(y<-93?1.42f:y<46?1.189f:y<143?1.39f:1.04f);
        world.use(id,pose.local(spin({},s.around(pi))).local(scaled({},V(wide,wide,tall))));
    }
    // Pairs of plane trees at the inland curb, with larger, irregular
    // crowns further back in Embarcadero Plaza and Sue Bierman Park.
    Seed plaza(83141);
    auto plant=[&](float x,float s,float size,bool grate){
        Frame base=roadFrame(s).local(Frame({x,0,quay}));
        if(grate)world.use(well,base);
        float w=size*plaza.range(.82f,1.31f);
        V scale{w,w,size*plaza.range(.913f,1.147f)};
        world.use(forms[6+plaza.index(3)],base.local(spin({},plaza.around(pi))).local(scaled({},scale)));
    };
    for(float s=1063;s<1691;s+=plaza.range(8.4f,11.84f)){
        if(!atCrossing(s,4.23f))plant(westCurb-1.633f,s,plaza.range(1.104f,1.69f),true);
    }
    for(float s=1351;s<1553;s+=9.64f){
        if(atCrossing(s,5.41f))continue;
        plant(-56.7f,s,1.514f,true);
        plant(-84.87f,s,1.893f,true);
    }
    for(int j=0;j<54;j++){
        float s=plaza.range(1569,1661),x=-plaza.range(46,148);
        if(sqr((s-1614)/33.f)+sqr((x+89)/27.f)<1)continue;
        plant(x,s,plaza.range(1.354f,2.341f),false);
    }
    U foreground[3];
    for(int i=0;i<3;i++){
        foreground[i]=world.create();
        streetTree(world.parts[foreground[i]],i+9,2);
    }
    Seed market(72177);
    for(int i=0;i<22;i++){
        float s=1347.44f+8.86f*i+market.around(.71f);
        if((s>1415&&s<1467)||abs(s-1505)<1.41f)continue;
        Frame f=roadFrame(s).local(Frame({1.221f,0,quay}));
        world.use(well,f);
        float w=market.range(.837f,1.141f);
        int variant=market.index(6);
        U form=i<=5?foreground[i%3]:forms[variant];
        float height=market.range(1.1f,1.369f);
        world.use(form,f.local(spin({},market.around(pi))).local(scaled({},V(w,w,height))));
    }
    Seed garden(33401);
    for(int i=0;i<13;i++){
        V p{garden.range(-56.12f,-46.241f),garden.range(-94.51f,-76.18f),quay};
        float scale=garden.range(1.53f,2.15f);
        world.use(forms[i%6],spin(p,garden.around(pi)).local(scaled({},V(scale))));
    }
    for(float y:{-51.331f,-36.19f,8.35f}){
        Frame pose({-38.77f,y,quay});
        world.use(well,pose);
        world.use(forms[garden.index(6)],pose.local(spin({},garden.around(pi))).local(scaled({},V(1.217f,1.117f,1.418f))));
    }
    for(int i=0;i<58;i++){
        V p{s.range(-173,-54),s.range(51.1f,63.1f),quay};
        if(i%2) p.y-=226;
        p.y=(i%2?townsend:brannan)+s.sign()*13.181f;
        world.use(forms[6+s.index(3)],spin(p,s.around(pi)));
    }
    for(int i=0;i<86;i++){
        V p{s.range(-333,-144),s.range(-226,101),quay};
        world.use(forms[6+s.index(3)],spin(p,s.around(pi)));
    }
    U young=world.create();
    youngTree(world.parts[young]);
    for(int i=0;i<3;i++){
        V p=pier40::patioTrees[i];
        float width=i==0?1.f:1.043f;
        float height=i==0?1.f:.793f;
        U form=i==0?young:forms[i+1];
        world.use(form,spin(p,s.around(pi)).local(scaled({},V(width,width,height))));
        auto grate=world.set().place(Frame(p));
        Mesh &m=world.set();
        Mat iron=mat(0x765644,WearPlate),gap=mat(0x221f1d,Rubber);
        m.pipe({},up*.012f,.821f,iron,40);
        for(float r:{.234f,.331f,.58f,.763f,.792f})m.ring(up*.013f,up,r,.008f,gap,44,4);
        // The two cast halves meet across the trunk and bolt to an outer rim.
        for(int d:{-1,1}) {
            m.beam(east*(.184f*d)+up*.015f,east*(.815f*d)+up*.015f,.021f,.004f,gap);
            m.pipe({.252f*d,0,.017f},{.252f*d,0,1.113f},.018f,iron,8);
            m.bend({.252f*d,0,1.109f},{.277f*d,-.02f,1.228f},
                   {.082f*d,.015f,1.227f},.012f,gap,9,5);
        }
        Seed edge(631449+i);
        for(int j=0;j<12;j++){
            V stud=bearing(tau*(j+.42f)/12.f)*.775f+up*.015f;
            m.pipe(stud,stud+up*.008f,.013f,gap,6);
        }
        for(int j=0;j<31;j++){
            V base=edge.circle()*edge.range(.819f,1.159f)+up*.002f;
            V along=edge.circle();
            V side=cross(up,along);
            float size=edge.range(.017f,.053f);
            V tip=base+along*size*1.871f+up*edge.range(.002f,.012f);
            V mid=base+along*size+up*.007f;
            Mat dry=mat(edge.choose<U>({0x967937,0x776024,0x616d32,0x907434}),Leaf);
            m.face(base,mid+side*.468f*size,tip,mid,dry);
            m.face(base,mid,tip,mid-side*.504f*size-up*.004f,tint(dry,.876f));
        }
        for(int k=0;k<83;k++){
            V d=bearing(k*tau/83);
            m.beam(d*.213f+up*.013f,d*.739f+up*.013f,.008f,.002f,gap);
        }
    }
    for(int i=0;i<58;++i) {
        float y=s.range(-482,-384);
        float x=s.range(-.73f,32.f)-.6f*max(0.f,-y-374);
        if(x<11 && y>-382)continue;
        if(y<-417&&x<-26)continue;
        if(y>-420&&y<-356&&x<23)continue;
        float size=s.range(.79f,1.56f);
        V base{x,y,quay};
        world.use(forms[s.index(9)],spin(base,s.around(pi)).local(scaled({},V(size))));
    }
    for(V p:vector<V>{{12.637f,-362.98f,harborLawnTop},{15.34f,-358.7f,harborLawnTop},{9.48f,-364.58f,harborLawnTop},
                     {23.21f,-383.7f,harborLawnTop},{-9.23f,-379.55f,harborLawnTop},
                     {-7.32f,-391.2f,harborLawnTop}}) {
        world.use(forms[s.index(6)],spin(p,s.around(pi)).local(scaled({},V(1.76f,1.79f,1.22f))));
    }
    // The lawn ends in wider tree crowns beside the marina.
    U crowns[2];
    for(int i=0;i<2;i++){
        crowns[i]=world.create();
        harborCanopy(world.parts[crowns[i]],i);
    }
    for(V p:vector<V>{{23.066f,-359.271f,harborLawnTop},{25.94f,-367.415f,harborLawnTop},
                      {6.41f,-362.946f,harborLawnTop},{-.13f,-373.774f,harborLawnTop}}){
        int id=p.x>19.f?1:0;
        world.use(crowns[id],spin(p,p.x*.715f).local(scaled({},V(1.064f,1.237f,1.179f))));
    }
    Seed roses(128709);
    kingGardens(world,roses,forms);
    Seed kingSeed(17842);
    for(int j=0;j<14;j++) {
        float x=77.51f+10.71f*j;
        V p=creek::king().point({x,1.41f+kingSeed.around(.242f),0});
        float size=kingSeed.range(1.052f,1.363f);
        world.use(well,Frame(p));
        world.use(forms[j%6],spin(p,kingSeed.around(pi)).local(scaled({},V(size,size,size*1.216f))));
        if(j%3==0)continue;
        V q=creek::king().point({x,-39.1f,0});
        world.use(well,Frame(q));
        world.use(forms[(j+1)%6],spin(q,kingSeed.around(pi)).local(scaled({},V(1.07f))));
    }
    for(float s:{14.08f,31.f,44.338f,59.106f,68.47f,95.73f}){
        Frame f=creek::third(s).local(Frame({9.82f,0,0}));
        world.use(well,f);
        world.use(forms[kingSeed.index(6)],f.local(spin({},kingSeed.around(pi))));
    }
    Seed marina(21994);
    for(int i=0;i<9;i++){
        V p{34.263f+marina.around(1.34f),-535.81f+9.1f*i,quay+.421f};
        world.use(forms[i%6],spin(p,marina.around(pi)).local(scaled({},V(marina.range(1.13f,1.55f)))));
    }
    parkTrees(world,forms);
    Seed wharfTrees(61186);
    for(float s:{3381.f,3403.f,3413.f,3433.f,3445.f,3463.f,3497.f,3510.f,3534.f,3551.f,3565.f,
                 3579.f,3591.f,3603.f,3616.f,3629.f,3641.f,3652.f,3663.f,3677.f,3693.f,3708.f,3722.f,
                 3775.f,3789.f,3801.f,3813.f,3829.f,3843.f,3861.f,3912.f,3928.f,3945.f,3959.f,3974.f,3990.f}){
        float scale=wharfTrees.range(.678f,1.16f);
        Frame pose=roadFrame(s).local(spin({.877f,0,quay+.012f},wharfTrees.around(pi)));
        world.use(well,pose);
        world.use(forms[wharfTrees.index(6)],pose.local(scaled({},V(scale))));
        if(s>=3579 && s<=3680){
            Frame f=roadFrame(s+3).local(spin({10.77f,0,quay},wharfTrees.around(pi)));
            world.use(forms[wharfTrees.index(6)],f.local(scaled({},V(1.171f*scale))));
        }
        if(s>3770 && abs(s-3881)>10) {
            Frame f=roadFrame(s-2).local(spin({-11.15f,0,quay},wharfTrees.around(pi)));
            world.use(well,f);
            world.use(forms[wharfTrees.index(6)],f.local(scaled({},V(scale))));
        }
    }
    Seed facades(334796);
    for(float s=373.2f;s<1320;s+=facades.range(9.44f,18.61f)){
        if(atCrossing(s,3.77f)||abs(s-748.f)<22.f||abs(s-911)<9)continue;
        Frame p=roadFrame(s).local(spin({-38.91f,0,quay},facades.around(pi)));
        float size=facades.range(.859f,1.369f);
        world.use(well,p);
        world.use(forms[facades.index(6)],p.local(scaled({},V(size,size,size*1.072f))));
    }
    Seed waterfront(472801);
    for(float s=1574;s<3695;s+=waterfront.range(8.91f,16.71f)){
        if(atCrossing(s,3.14f))continue;
        V p=roadPoint(-38.55f,s,quay);
        world.use(well,Frame(p));
        world.use(forms[waterfront.index(6)],spin(p,waterfront.around(pi))
                    .local(scaled({},V(waterfront.range(.93f,1.54f)))));
    }
    Seed basin(302624);
    auto parkTree=[&](float x,float y,float size){
        float ratio=basin.range(.84f,1.102f);
        Frame p=creek::southBank().local(spin({x,y,-.06f},basin.around(pi)));
        world.use(forms[basin.index(9)],p.local(scaled({},V(size,size,size*ratio))));
    };
    for(int j=0;j<13;j++){
        parkTree(-13.375f,39.321f+j*7.202f,basin.range(.719f,.924f));
        parkTree(14.826f,19.37f+j*7.421f,basin.range(.854f,1.188f));
    }
    for(int j=0;j<12;j++)
        parkTree(26.4f+basin.range(0,55.f),basin.range(16.4f,28.15f),basin.range(.804f,1.192f));
    Frame bank=creek::third(creek::landing).local(spin({14.52f,-8.73f,0},-.204f));
    for(float x=12;x<301;x+=basin.range(5.4f,10.7f)){
        Frame p=bank.local(spin({x,basin.range(4.7f,9.68f),-.17f},basin.around(pi)));
        float size=basin.range(1.179f,2.139f);
        world.use(forms[basin.index(9)],p.local(scaled({},V(size,size,size*.923f))));
    }
    // The service drive has its own line of mature trees between the
    // harbor fence and the loading zone, with gaps at the garage entrances.
    Frame front=kingFront();
    for(int i=0;i<5;i++){
        float y=4.47f+10.38f*i+roses.around(1.347f);
        Frame base=front.local(Frame({-18.643f+roses.around(.32f),y,.007f}));
        world.use(well,base);
        float size=roses.range(1.124f,1.481f);
        world.use(forms[(i+2)%6],base.local(spin({},roses.around(pi)))
                                     .local(scaled({},V(size,size,size*1.312f))));
    }
    for(float station:{-544.3f,-559.13f,-589.72f}){
        V p=roadPoint(1.08f,station,quay);
        world.use(well,Frame(p));
        world.use(forms[roses.index(6)],spin(p,roses.around(pi)).local(scaled({},V(1.17f))));
    }
}
// Clumps of ornamental grasses at the water side of the raised lawn.
// Individual folded leaves arch out from a common, darker basal crown.
void tussock(Mesh &m,Seed &s){
    Mat leaf=mat(s.choose<U>({0x697825,0x6e7b2c,0x556924,0x69752c,0x757221}),Ornamental);
    for(int i=0;i<641;i++){
        V axis=bearing(i*2.39996f+s.around(.18f));
        float r=sqrtf(s());
        V base=axis*(r*.137f)-up*.05f;
        float h=s.range(.453f,.629f)*(1-.43f*r*r);
        float reach=(.04f+.42f*r*r)*s.range(.76f,1.18f);
        V top=base+axis*reach+up*(h-.199f*r*r)-east*.091f;
        V mid=base+axis*(reach*.322f)+up*(h*.94f);
        float w=s.range(.0038f,.012f);
        V across=unit(cross(up,axis))*(w*.83f)+axis*s.around(w*.46f);
        Mat blade=s.chance(.067f)?mat(0x9c8941,Ornamental):tint(leaf,s.range(.68f,1.41f));
        m.face(base-across,base+across,mid+across*.78f,mid-across*.78f,tint(blade,.671f));
        V elbow=bezier(mid,mid+up*.098f+axis*(reach*.273f),top,.47f);
        m.face(mid-across*.78f,mid+across*.78f,elbow+across*.43f,elbow-across*.43f,blade);
        m.triangle(elbow-across*.43f,elbow+across*.43f,top,tint(blade,1.21f));
        if(i%27==1 && r<.78f){
            V stem=top+up*s.range(.086f,.235f)-east*.087f;
            m.cone(mid,stem,.0026f,.0017f,blade,4,false);
            m.cone(stem,stem+unit(stem-mid)*.124f,.0063f,.0026f,tan,4,false);
        }
    }
}
void lawnBorder(World &world){
    Seed s(16874);
    U types[9];
    for(auto &id:types){
        id=world.create();
        tussock(world.parts[id],s);
    }
    for(float y=lawnTurn+1.72f;y<lawnStart-.99f;y+=s.range(.664f,1.242f)){
        if(s.chance(.104f))continue;
        float x=lawnEast(y)-s.range(.712f,.976f);
        float radius=s.range(.679f,1.164f);
        V scale{radius,radius,s.range(.613f,1.143f)};
        world.use(types[s.index(9)],scaled({x,y,quay+grassHeight},scale));
    }
}
void turfPatch(Mesh &m,Seed &s) {
    // Interlocking clusters and individual blade highlights stand up over
    // the undulating base. Sparse dry tips break the regular mow pattern.
    for(int k=0;k<1276;k++){
        V center{s.around(.497f),s.around(.497f),0};
        float height=s.range(.036f,.058f);
        Mat green=mat(s.choose<U>({0x677829,0x637932,0x526831,0x526129,0x87933a,
                                   0x546221,0x727536,0x5e8038,0x888640}),Turf);
        if(s.chance(.071f))green=mat(0xa59347,Turf);
        float angle=s.around(pi);
        for(int k=0;k<4;k++){
            V out=bearing(angle+k*1.532f);
            V p=center+out*.011f-up*.021f;
            V a=cross(up,out)*s.range(.0012f,.0037f);
            V q=p+up*height*s.range(.772f,1.072f)+out*s.range(.01f,.031f)-east*.016f;
            m.triangle(p+a,p-a,q,tint(green,s.range(.863f,1.317f)));
        }
    }
}
void turf(World &world,Seed &s) {
    U patch[6];
    for(auto &id:patch){
        id=world.create();
        turfPatch(world.parts[id],s);
    }
    for(float y=lawnEnd+.859f;y<lawnStart-.703f;y+=.982f) {
        for(float x=lawnLeft(y-.62f)+.79f;x<min(lawnEast(y-.62f),lawnEast(y+.62f))-.79f;x+=.982f){
            V p{x,y,lawnSurface(x,y)};
            float dx=lawnSurface(x+.5f,y)-lawnSurface(x-.5f,y);
            float dy=lawnSurface(x,y+.5f)-lawnSurface(x,y-.5f);
            Frame slope=stand(p,unit(V(-dx,-dy,1)));
            world.use(patch[s.index(6)],slope.local(spin({},pi*.5f*s.index(4))));
        }
    }
    // Follow both boundaries of the wedge of lawn past Java House. Place
    // the same blade meshes in staggered rows to soften the edge in motion.
    Seed lawn(236728);
    Seed border(4364981);
    for(float y=pier40::grassStart-1.29f;y>-369.f;y-=.962f){
        // Invert the King Street arc at the road-side edge of this row.
        float station=y;
        V edge;
        for(int i=0;i<4;i++){
            edge=roadPoint(pier40::plantingWidth(station),station,harborLawnTop);
            station+=y-edge.y;
        }
        float margin=.581f+.44f*smooth(-305,-369,y);
        // Follow the sidewalk tangent with a thinner irregular strip of sod.
        // Leave a few patches of bare earth along the mower line.
        if(station>-328.7f) {
            V along=roadFrame(station).y;
            V inward=roadFrame(station).x;
            V stem=edge+inward*(.267f+border.around(.042f))-up*.007f;
            float height=border.range(.69f,.986f);
            world.use(patch[border.index(6)],Frame(stem,inward*.397f,along*.948f,up*height));
        }
        float end=min(pier40::lawnEdge(y+.582f)-.611f,edge.x+21.94f);
        // Shear the border sod to follow the curved edge. Rows of square
        // patches otherwise leave a conspicuous sawtooth at the kerb.
        if(y>-328.f){
            float tangent=pier40::lawnEdge(y+.5f)-pier40::lawnEdge(y-.5f);
            V along{.952f*tangent,.952f,0};
            for(float shift:{.416f,1.119f,1.836f}){
                V root{pier40::lawnEdge(y)-shift,y,harborLawnTop-.004f};
                float height=border.range(.716f,.92f);
                world.use(patch[border.index(6)],Frame(root,east*.764f,along,up*height));
            }
        }
        for(float x=edge.x+margin+lawn.around(.042f);x<end;x+=.956f){
            float density=sinf(.94f*x+1.085f*y)+cosf(y*.421f+x*.83f);
            float height=lawn.range(.961f,1.329f)+.134f*density;
            V p{x,y+lawn.around(.044f),harborLawnTop+lawn.around(.004f)};
            auto frame=spin(p,.5f*pi*lawn.index(4)+lawn.around(.086f));
            world.use(patch[lawn.index(6)],frame.local(scaled({},{1,1,height})));
        }
    }
    // South Beach. The straight part of the curb runs southwest beside the
    // lawn, which starts two metres east of the outer paving edge.
    const float angle=kingAngle;
    for(float y=harborLawnEnd+.505f;y<-423.f;y+=.989f){
        float edge=(kingRadius+9.81f+sin(angle)*(y-kingBend))/cos(angle)-kingRadius+2.f;
        for(float x=edge+1.02f;x<-42.2f;x+=.989f){
            V base{x,y,harborLawnTop+s.around(.004f)};
            world.use(patch[s.index(6)],spin(base,.5f*pi*s.index(4)));
        }
    }
}
}
// Arbutus 'Marina' has cinnamon bark and several twisting leaders from
// a single low fork. Keep a clear space beneath the crowns in the grove.
void strawberryTree(Mesh &m,Seed &s){
    Mat red=mat(s.choose<U>({0xa35330,0x904321,0xa56238}),TreeTrunk);
    Mat green=mat(s.choose<U>({0x465623,0x455228,0x354b24,0x516125}),Foliage);
    V root=s.circle()*.197f+up*.614f;
    m.cone(-up*.147f,root,.17f,.122f,red,10);
    for(int k=0;k<4;k++){
        V reach=bearing(k*pi*.5f+s.around(.247f));
        V start=mix(root,V(),s()*.75f);
        V bend=start+reach*s.range(.321f,1.076f)+up*.671f;
        V elbow=bend+s.circle()*.674f+up*.754f;
        V tip=start+reach*s.range(.692f,1.391f)+up*s.range(1.91f,2.61f);
        m.sweep(9,8,red,[&](float t){
            return pair{bezier(start,bend,elbow,tip,t),mix(.092f,.045f,t)};
        });
        for(int j=0;j<4;j++){
            V dir=unit(reach+s.circle()*1.933f+up*s.range(.174f,1.74f));
            V delta=dir*s.range(.886f,1.591f)+up*.452f;
            branches(m,tip,delta,.049f,2,blend(green,citron,s.range(.023f,.203f)),s,0);
        }
    }
}

// Monterey cypress foliage grows in flat fans of sprays. Let the tips
// turn up and leave gaps between the whorls along the leader.
void cypressSpray(Mesh &m,Seed &s,V root,V axis,V side,Mat leaf){
    V spine=axis*s.range(.22f,.43f);
    V tip=root+spine;
    V lift=up*s.range(.021f,.114f);
    for(int k=0;k<7;k++){
        float u=k/7.f;
        V p=root+spine*u+lift*u*u;
        V q=root+spine*(u+1.f/7)+lift*sqr(u+1.f/7);
        V width=side*(.012f-.009f*u);
        m.face(p-width,p+width,q+width,q-width,leaf);
        for(int d:{-1,1}){
            V reach=side*(d*s.range(.041f,.118f)*(1-.68f*u));
            V end=mix(p,tip,.36f)+reach+up*s.range(.012f,.082f)+lift*u;
            V fan=unit(cross(end-p,axis+up))*(.008f+.008f*s());
            Mat fresh=tint(leaf,s.range(.863f,1.47f)+.28f*u);
            m.face(p,mix(p,end,.57f)-fan,end,mix(p,end,.55f)+fan,fresh);
            V fork=end+reach*.27f+up*s.range(.012f,.048f);
            m.triangle(end-fan*.39f,mix(p,end,.53f)+fan,fork,fresh);
        }
    }
}

void windbreak(Mesh &m,Seed &s){
    float height=s.range(6.23f,8.31f);
    V wind=east*s.range(.26f,.73f)+north*s.around(.41f);
    auto stem=[&](float t){
        return up*(height*t)+wind*t*t+north*(.071f*sinf(11*t)*t);
    };
    for(int j=0;j<13;j++)
        m.cone(stem(j/13.f),stem((j+1)/13.f),.118f-.0085f*j,.11f-.0085f*j,hardwood,9);
    for(int ring=0;ring<15;ring++){
        float high=.156f+.053f*ring+s.around(.017f);
        float heading=s.around(pi);
        float spread=s.range(2.39f,3.24f)*powf(1-high,.714f);
        int arms=s.index(3)+3;
        for(int j=0;j<arms;j++){
            V root=stem(high+s.around(.017f));
            V dir=bearing(heading+tau*j/arms+s.around(.26f));
            V side=cross(up,dir);
            float reach=spread*s.range(.56f,1.21f)*(1+.28f*dot(dir,wind));
            V elbow=root+dir*(reach*.49f)+up*s.range(-.109f,.177f)+side*s.around(.097f);
            V end=root+dir*reach+up*s.range(-.03f,.32f)+wind*.416f;
            m.cone(root,elbow,.041f-.026f*high,.016f,sprig,6,false);
            m.cone(elbow,end,.017f,.004f,sprig,5,false);
            Mat leaf=mat(s.choose<U>({0x335538,0x425934,0x405b33,0x3a5c3c,0x455e38}),Pine);
            int count=6+int(5*reach);
            for(int k=0;k<count;k++){
                float u=.166f+.823f*k/count;
                V base=u<.49f?mix(root,elbow,u/.49f):mix(elbow,end,(u-.49f)/.51f);
                V out=unit(dir*s.range(.39f,1.31f)+side*(s.range(.32f,1.4f)*s.sign())
                           +up*s.range(.08f,.94f));
                V twig=out*(s.range(.26f,.533f)*(1.12f-.56f*u));
                m.cone(base,base+twig,.011f,.003f,sprig,4,false);
                V across=unit(cross(out,up));
                for(int tuft=0;tuft<4;tuft++){
                    V axis=unit(out+across*s.around(.91f)+up*s.range(.007f,.81f));
                    cypressSpray(m,s,base+twig*(.39f+.19f*tuft),axis,across,
                                 tint(leaf,s.range(.73f,1.25f)+.21f*high));
                }
            }
        }
    }
}

// Young broadleaf trees on the lawn have finer shoots than the more
// mature street specimens along the quay.
void parkSapling(Mesh &m,Seed &s){
    V lean=s.circle()*s.range(.084f,.23f);
    V base=up*s.range(1.661f,2.243f)+lean;
    m.cone(-up*.127f,base,.123f,.086f,hardwood,11);
    V tip=base+up*s.range(2.56f,3.811f)+lean*.88f;
    m.cone(base,tip,.084f,.009f,hardwood,9);
    for(int i=0;i<15;i++){
        float level=i/15.f;
        V start=mix(base,tip,level*.86f);
        V dir=bearing(2.39f*i+s.around(.49f));
        V reach=dir*s.range(1.14f,2.43f)*sqrtf(1-level);
        V end=start+reach+up*s.range(1.26f,1.996f);
        V elbow=mix(start,end,.42f)+s.circle()*.214f-up*.107f;
        m.cone(start,elbow,.044f-.023f*level,.021f,sprig,6,false);
        m.cone(elbow,end,.021f,.006f,sprig,5,false);
        Mat shade=mat(s.choose<U>({0x586e33,0x628039,0x65783a,0x748445,0x556e35}),Foliage);
        for(int k=0;k<14;k++){
            V p=bezier(start,elbow,end,s.range(.294f,1));
            V out=s.circle()*.451f+dir*.234f+up*s.range(.141f,.67f);
            V q=p+out;
            m.cone(p,q,.011f,.004f,sprig,4,false);
            for(int j=0;j<5;j++){
                V a=mix(p,q,s.range(.374f,1));
                V b=a+s.circle()*s.range(.141f,.42f)+up*s.range(.135f,.468f);
                m.pipe(a,b,.0028f,sprig,4,false);
                for(int n=0;n<24;n++){
                    V point=mix(a,b,s.range(.2f,1.03f))+s.circle()*s.range(.016f,.197f)+up*s.around(.153f);
                    V axis=s.circle()*s.range(.034f,.081f);
                    V wide=cross(axis,up)*s.range(.39f,.68f);
                    V rise=up*s.around(.059f);
                    Mat color=tint(shade,s.range(.817f,1.34f)+level*.153f);
                    m.face(point-axis,point+wide,point+axis+rise,point-wide+up*.017f,color);
                }
            }
        }
    }
}

void parkTrees(World &world,const U *trees){
    using namespace basin;
    Seed s(840195);
    Mesh &m=world.set();
    Frame bank=creek::southBank();
    auto plant=[&](U id,V p,float size,float aspect=1.f){
        Frame pose=bank.local(spin(p,s.around(pi)));
        world.use(id,pose.local(scaled({},V(size,size,size*aspect))));
    };
    U arbutus[5],conifer[3],shrubbery[6];
    for(U &id:arbutus){
        id=world.create();
        strawberryTree(world.parts[id],s);
    }
    Seed cypress(682603);
    for(U &id:conifer){
        id=world.create();
        windbreak(world.parts[id],cypress);
    }
    Seed quayGarden(89181);
    for(float station:{1621.f,1638.f,1652.f,2659.f,2688.f,2695.f,2712.f,
                       3293.f,3307.f,3316.f,3327.f,3333.f,3345.f,3355.f}){
        float x=station<1900?-49.f:station<3000?quayGarden.range(20.7f,31.34f):quayGarden.range(13.7f,26.6f);
        float scale=quayGarden.range(.92f,1.71f);
        Frame tree=spin(wharf::roadPoint(x,station,quay),quayGarden.around(pi));
        if(station==2659){
            world.use(conifer[0],tree.local(spin({1.19f,.596f,0},1.53f)).local(scaled({},V(2.084f,2.18f,1.06f))));
            world.use(conifer[2],tree.local(spin({-.916f,-.642f,0},-1.39f)).local(scaled({},V(1.96f,2.27f,1.27f))));
        }
        world.use(conifer[quayGarden.index(3)],tree.local(scaled({},V(scale,scale,scale*.82f))));
    }
    // Clusters of coyote brush, silver-leafed shrubs and dune grasses.
    for(U &id:shrubbery){
        id=world.create();
        auto &bush=world.parts[id];
        shrub(bush,s,false);
        Mat color=mat(s.choose<U>({0x65723c,0x637748,0x828453,0x647f47,0x5d6e36,0x88936d}),Foliage);
        for(auto &face:bush.f)if((face.m>>24)==Foliage)
            face.m=tint(color,s.range(.67f,1.282f));
    }

    waterfront::rinconPark(world,trees,arbutus,shrubbery);
    auto local=m.place(bank);
    for(int row=0;row<3;row++){
        for(int i=0;i<10;i++){
            float x=29.62f+i*6.415f+s.around(1.14f);
            float y=trailY(x)+11.65f+row*5.091f+s.around(1.06f);
            if(y>9.04f+x*.224f+3.9f*smooth(21,51,x))continue;
            if(fabsf(x-65.7f-1.21f*(y-15.12f))<3.f)continue;
            V p=site(x,y,groveHeight);
            auto well=m.place(spin(p,s.around(pi)));
            m.pipe(-up*.086f,up*.014f,s.range(.939f,1.471f),soil,15);
            plant(arbutus[s.index(5)],p,s.range(.976f,1.281f),s.range(.92f,1.18f));
        }
    }
    for(int i=0;i<9;i++){
        float x=23.83f+i*8.264f;
        plant(trees[s.index(6)],site(x,12.191f+x*.228f+3.892f*smooth(17,51,x),.173f),
              s.range(.82f,1.064f));
    }
    for(int i=0;i<9;i++){
        V p=site(100.17f+7.993f*i,29.784f+1.846f*i+s.around(1.19f),.21f);
        plant(trees[s.index(6)],p,s.range(.664f,1.172f));
    }
    Seed grove(83275);
    for(float x:{155.75f,174.13f,180.42f,196.f,207.46f,212.f,219.f}){
        float y=lawnEdge(x)+s.range(1.13f,3.29f);
        V p=site(x,y,lawnHeight(x,y));
        bool pine=x==174.13f||x==196||x==212||x==219;
        if(pine){
            Frame pose=bank.local(spin(p,s.around(.39f)));
            world.use(conifer[s.index(3)],pose.local(scaled({},V(s.range(.73f,1.045f)))));
        }else{
            U sapling=world.create();
            parkSapling(world.parts[sapling],grove);
            plant(sapling,p,s.range(.889f,1.01f));
        }
        // The tree wells follow the grade. A ragged mulch lip and a
        // scattering of old leaves interrupt the close-cut lawn.
        Seed fall(79341+U(x));
        float radius=fall.range(.448f,.737f);
        auto surface=[&](V q){
            return green(x-q.x,y+q.y);
        };
        for(int k=0;k<26;k++){
            auto rim=[&](int j){
                V d=bearing(tau*j/26);
                return surface(d*(radius*(.96f+.11f*sinf(j*1.45f))))+up*.034f;
            };
            m.triangle(p+up*.074f,rim(k+1),rim(k),soil);
        }
        for(int k=0;k<168;k++){
            V at=surface(fall.circle()*fall.range(.16f,radius*2.8f))+up*fall.range(.035f,.047f);
            V stem=fall.circle()*fall.range(.027f,.065f);
            V side=cross(stem,up)*fall.range(.16f,.47f);
            Mat leaf=mat(fall.choose<U>({0x958047,0x78623d,0x8c7033,0xaf9559,0x827239}),Leaf);
            m.face(at-stem,at+side,at+stem,at-side+up*.011f,leaf);
        }
    }
    for(int j=0;j<12;j++){
        float x=169+s.range(0,51);
        float y=lawnBack(x)-s.range(1.372f,5.311f);
        plant(trees[s.index(9)],site(x,y,lawnHeight(x,y)),s.range(.639f,1.251f));
    }
    coastalPlanting(world,shrubbery);
}

void planting(World &world) {
    Seed s(12671793);
    datePalms(world,s);
    streetTrees(world,s);
    turf(world,s);
    lawnBorder(world);
}
