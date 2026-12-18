#include "wharf.hpp"

namespace {
using namespace wharf;
const Mat coping=mat(0xc2bcad,Aggregate),body=mat(0xa9a798,Pier);
const Mat iron=mat(0x48473e,WearPlate),joint=mat(0x444039,Rubber),galv=mat(0xadafaa,Galvanized);
const Mat stainless=mat(0xb6b6ae,Metal),shadow=mat(0x222223),bronze=mat(0x967549,Brass);
const Mat charcoal=mat(0x394043,Enamel),paint=mat(0x50656a,Rail);
const Mat brass=mat(0xcbab70,Brass),ivory=mat(0xe1dbc7,Letter);
constexpr float cell=1.524f;

// The exposed Promenade railing has horizontal tubes on raked brackets
// and heavier square masonry piers at intervals around the inlet.
void inletRail(Mesh &m,V start,V finish,int bays) {
    V along=unit(finish-start);
    float bay=length(finish-start)/bays;
    auto axis=m.place(Frame(start,along,cross(up,along),up));
    const Mat porcelain=mat(0xc9ccc1,Enamel),edge=mat(0x97937f,Aggregate);
    const Mat blue=mat(0x436675,Enamel),darkMetal=mat(0x586060,Metal);
    for(int i=0;i<bays;i++){
        float span=bay-.414f;
        V left{i*bay+.207f,0,0},right=left+east*span;
        m.bevel((left+right)*.5f,{span+.023f,.341f,.376f},.021f,edge,2);
        m.beam(left+up*.184f,right+up*.184f,.339f,.032f,coping,up,.007f);
        for(int k=0;k<=4;k++){
            V a=mix(left,right,.019f+.962f*k*.25f);
            V foot=a+V(0,-.079f,.198f);
            m.bevel(foot+up*.009f,{.113f,.168f,.019f},.004f,galv);
            for(int sign:{-1,1}){
                V bolt=foot+north*(sign*.059f);
                m.cone(bolt,bolt+up*.036f,.016f,.014f,darkMetal,6,true,false);
            }
            m.beam(foot,foot+V(0,.182f,.863f),.043f,.081f,porcelain,up,.006f);
        }
        for(int k=0;k<7;k++){
            float z=.265f+k*.119f;
            V offset{0,-.045f+.21f*(z-.21f),z};
            m.pipe(left+offset,right+offset,.018f,porcelain,11,false);
        }
        V top{0,.103f,1.087f};
        m.pipe(left+top,right+top,.047f,stainless,22,false);
        m.pipe(left+top-up*.037f,right+top-up*.037f,.026f,porcelain,15);
    }
    for(int i=0;i<=bays;i++) {
        V p{i*bay,0,0};
        m.bevel(p+up*.556f,{.453f,.469f,1.13f},.022f,edge,2);
        m.bevel(p+up*1.108f,{.459f,.477f,.043f},.009f,coping);
        V inset=p+V(0,.232f,.808f);
        m.pipe(inset,inset+north*.015f,.109f,darkMetal,32);
        m.pipe(inset+north*.014f,inset+north*.021f,.097f,blue,32);
        m.ring(inset+north*.022f,north,.087f,.004f,galv,32,5);
        for(int k=0;k<3;k++)for(int j=0;j<8;j++){
            auto a=[&](int n){return inset+V((n-4)*.0149f,.023f,(k-1)*.027f+.007f*sinf(1.5f*n));};
            m.pipe(a(j),a(j+1),.0032f,porcelain,6,false);
        }
    }
}

void deck(Mesh &m) {
    V sea=edgeAt(northLimit),tip=edgeAt(wharfTip);
    V corner{cornerX,cornerY,quay},inlet{promenadeWidth,inletY,quay};
    V northEnd{promenadeWidth,northLimit,quay};
    V apron{promenadeWidth,pierApron,quay};
    m.polygon({inlet-up*.472f,corner-up*.472f,tip-up*.472f,sea-up*.472f,northEnd-up*.472f},
              up*.459f,body,body);
    Seed s(19108);
    auto strip=[&](V a,V b){
        int rows=std::ceil((b.y-a.y)/3.048f);
        for(int i=0;i<rows;i++){
            V first=mix(a,b,float(i)/rows),last=mix(a,b,float(i+1)/rows);
            float width=.5f*(first.x+last.x)-promenadeWidth;
            float y=(first.y+last.y)*.5f;
            V end{promenadeWidth+width-.41f,y,quay-.592f};
            m.beam(end,V(promenadeWidth-.1f,y,end.z),.62f,.387f,body);
            if(i%2==0)for(int j=0;j<int(width/4.31f)+1;j++){
                V cap=end-east*(j*4.31f);
                float radius=(i+j)%2?.386f:.326f;
                m.cone(cap-up*4.67f,cap,radius,radius,j%2?mat(0x51483e,Timber):body,12,false);
                m.cone(cap-up*.39f,cap+up*.13f,radius,.53f,body,8,true,false);
            }
            // Cut five-foot expansion joints at both angled returns.
            for(float x=promenadeWidth;x<max(first.x,last.x);x+=3.048f){
                float x1=x+3.041f;
                float z=quay-s.range(0,.0018f);
                Mat surface=tint(mat(0x958e80,Walkway),s.range(.961f,1.051f));
                for(float u:{0.f,.5f}){
                    V lo=mix(first,last,u),hi=mix(first,last,u+.5f);
                    if(max(lo.x,hi.x)<=x)continue;
                    if(min(lo.x,hi.x)<x) {
                        V intersection=mix(lo,hi,(x-lo.x)/(hi.x-lo.x));
                        if(lo.x<x)lo=intersection;
                        else hi=intersection;
                    }
                    m.face({x,lo.y,z},{min(x1,lo.x),lo.y,z},
                           {min(x1,hi.x),hi.y-.006f,z},{x,hi.y-.006f,z},surface);
                }
            }
        }
        m.beam(a-up*.247f,b-up*.247f,.347f,.529f,body);
    };
    strip(inlet,corner);
    strip(corner,tip);
    strip(tip,sea);
    m.block({promenadeWidth-.114f,(northLimit+pierApron)*.5f,quay-1.969f},
            {.241f,northLimit-pierApron,3.917f},body);
    for(float y=pierApron+.91f;y<inletY;y+=4.633f){
        V p{promenadeWidth+.014f,y,quay};
        m.cone(p-up*4,p-up*.23f,.292f,.314f,body,10);
        m.block(p-up*.514f,{.803f,.873f,.914f},body);
    }
    // Keep the horizontal rails facing the path at both bends.
    V elbow=corner+V(-.13f,.128f,0);
    V end=inlet+V(-.203f,.164f,0);
    inletRail(m,apron-east*.203f,end,4);
    inletRail(m,end,elbow,3);
    inletRail(m,elbow,tip+V(-.279f,.143f,0),2);
    waterfrontRail(m,sea-east*.242f,tip+V(-.279f,.143f,0),true);
}

// The promenade edge alternates between a sloped cheek and a level
// overhang for seating. Keep a single profile at adjoining panel ends.
void seatEdge(Mesh &m,V a,V b,int panels,Seed &seed) {
    for(int j=0;j<panels;j++){
        V first=mix(a,b,float(j)/panels),end=mix(a,b,float(j+1)/panels);
        V x=unit(end-first),outward=cross(x,up);
        auto section=[&](V p,float gap) {
            float rake=smooth(lawnWest+.72f,lawnWest+.15f,p.x)*
                (1.f-smooth(-30.f,-33.f,p.y)*smooth(-39.f,-36.f,p.y));
            float step=rake*(.178f+.037f*sinf(.089f*p.y));
            V edge=p+outward*.31f+x*gap;
            return array<V,8>{edge+up*.017f-outward*.031f,edge+up*.089f-outward*.031f,
                edge+up*.099f,edge+up*.167f,edge+up*.437f-outward*step,
                edge+up*.451f-outward*(step+.016f),edge+up*.451f-outward*.618f,
                edge+up*.014f-outward*.61f};
        };
        Mat concrete=tint(mat(0xaba18f,Aggregate),seed.range(.935f,1.044f));
        auto p=section(first,.0057f),q=section(end,-.0057f);
        for(int i=0;i<7;i++){
            Mat face=i<2?tint(concrete,.419f):i==4?coping:i==5?tint(concrete,1.109f):concrete;
            m.face(p[i],q[i],q[i+1],p[i+1],face);
        }
        for(int i=0;i<6;i++){
            m.triangle(p[7],p[i],p[i+1],body);
            m.triangle(q[7],q[i+1],q[i],body);
        }
        V joint=(first+end)*.5f;
        m.beam(first-up*.006f,end-up*.006f,.563f,.079f,tint(body,.43f));
        if(joint.x<lawnWest+.1f && joint.y>-25 && j%4==2) {
            V seat=(p[5]+q[5])*.5f-outward*.028f;
            m.bevel(seat,{.062f,.108f,.048f},.011f,stainless);
            m.pipe(seat+up*.022f,seat+up*.025f,.008f,iron,6);
        }
    }
}

void lawn(Mesh &m) {
    Seed seed(20314);
    Mat turf=mat(0x496624,Groundcover);
    auto point=[&](V p){
        return V(p.x,p.y,lawnSurface(p.x,p.y));
    };
    // Straight promenade side, curving bay side and semicircular return.
    V a{lawnWest,lawnTurn,quay},b{lawnWest,lawnStart,quay};
    V c{lawnEast(lawnStart),lawnStart,quay};
    seatEdge(m,b,a,63,seed);
    seatEdge(m,c,b,8,seed);
    m.patch(97,391,turf,[&](float u,float v){
        float y=mix(lawnTurn,lawnStart,v);
        return point({mix(lawnWest,lawnEast(y),u),y,quay});
    });
    for(int i=0;i<62;i++){
        float y=mix(lawnTurn,lawnStart,i/62.f),end=mix(lawnTurn,lawnStart,(i+1)/62.f);
        seatEdge(m,{lawnEast(y),y,quay},{lawnEast(end),end,quay},1,seed);
    }
    V center{lawnAxis,lawnTurn,quay};
    auto arc=[&](float u){
        float angle=pi*(u-1);
        return center+V(cosf(angle),sinf(angle),0)*lawnRadius;
    };
    m.patch(52,156,turf,[&](float r,float u){return point(mix(center,arc(u),r));});
    for(int i=0;i<52;i++)seatEdge(m,arc(i/52.f),arc((i+1)/52.f),1,seed);
}

// Continuous glass-block line in the five-foot band marking the former seawall.
void ribbon(World &world){
    Mesh &m=world.set();
    Mat rim=mat(0xb3ab9e,Aggregate),glass=mat(0x676e64,GlassBlock);
    Mat grout=mat(0x565d58,Concrete);
    U panel=world.create();
    Mesh &g=world.parts[panel];
    g.bevel({0,0,-.028f},{.196f,.195f,.058f},.007f,glass,2);
    for(int d:{-1,1}){
        g.bevel({d*.084f,0,.0004f},{.008f,.169f,.0035f},.0016f,tint(glass,.78f));
        g.bevel({0,d*.084f,.0004f},{.171f,.008f,.0035f},.0016f,tint(glass,.79f));
    }
    constexpr float top=quay+.002f;
    m.block({ribbonX,-54.7f,top-.038f},{cell,437.4f,.07f},grout);
    Seed s(65);
    for(int row=-179;row<108;row++){
        float y=(row+.5f)*cell;
        bool close=y<-37 && y>-124;
        for(int d:{-1,1}){
            V p{ribbonX+d*.435f,y,top-.042f};
            Mat color=tint(rim,s.range(.953f,1.041f));
            m.bevel(p,{.649f,cell-.009f,.084f},close?.003f:0,color);
            m.block({ribbonX+d*.106f,y,top-.027f},{.009f,cell-.005f,.053f},iron);
        }
    }
    for(int i=-1345;i<802;i++){
        V p{ribbonX,(i+.5f)*.2032f,top};
        if(p.y<23 && p.y>-135) world.use(panel,Frame(p));
        else m.plane(p,east*.198f,north*.194f,tint(glass,s.range(.84f,1.126f)));
    }
}

void waveWall(Mesh &m,float start,float end) {
    // Soft crests, flat stretches for seating and transverse panel joints.
    int panels=roundf((end-start)/2.18f);
    for(int i=0;i<panels;i++){
        float begin=mix(start,end,float(i)/panels)+.0042f;
        float stop=mix(start,end,(i+1.f)/panels)-.0042f;
        auto point=[&](float u,float side,float height){
            float y=mix(begin,stop,u);
            float r=(y-start)/(end-start);
            float crest=.56f+.28f*cosf((y+.61f)*.721f)+.12f*cosf(y*1.112f);
            float h=(.429f+.292f*smooth(.346f,.905f,crest))*smooth(0,.068f,min(r,1-r));
            return V(6.942f+.369f*side+.13f*sinf(y*.82f),y,quay+h*height);
        };
        m.patch(18,3,coping,[&](float u,float v){return point(u,2*v-1,1);});
        for(int s:{-1,1}){
            m.patch(18,2,mat(0xafa995,Aggregate),[&](float u,float v){return point(u,s,v);});
            for(int j=0;j<15;j++){
                V a=point(j/15.f,s,1),b=point((j+1)/15.f,s,1);
                m.pipe(a,b,.015f,coping,7,false);
            }
        }
        for(float u:{0.f,1.f})m.face(point(u,-1,0),point(u,1,0),point(u,1,1),point(u,-1,1),body);
    }
}

void castCover(Mesh &m,V p,float radius,bool words){
    m.pipe(p-up*.017f,p+up*.0032f,radius,iron,52);
    for(float r:{.52f,.83f,.91f,.976f})m.ring(p+up*.003f,up,r*radius,.0037f,r==.91f?shadow:iron,57,5);
    if(!words) return;
    for(int i=0;i<36;i++){
        auto f=m.place(spin(p,tau*i/36));
        m.block({0,.35f*radius,.0041f},{.007f,radius*.261f,.008f},iron);
        m.block({0,.755f*radius,.0031f},{.011f,radius*.099f,.005f},joint);
    }
    m.pipe(p,p+up*.006f,.195f*radius,bronze,25);
    lettering(m,p+up*.0061f,east,north,"SF",.049f,ivory);
}

void sidewalk(World &world) {
    Mesh &m=world.set();
    constexpr float span=273.41f;
    m.block({promenadeWidth*.5f,-42.f,quay-.121f},{promenadeWidth,462.9f,.221f},body);
    m.block({.138f,-42.f,quay-.19f},{.286f,462.9f,.34f},body);
    Seed s(89523);
    float breakpoints[]={.284f,1.446f,2.97f,ribbonX-cell*.5f,ribbonX+cell*.5f,promenadeWidth};
    for(int i=int(-span/cell);i<123;i++){
        float y=(i+.5f)*cell;
        bool detail=y<25 && y>-271;
        bool expansion=i%8==0;
        float gap=expansion?.014f:.0052f;
        float h=s.range(.0f,.0017f);
        Mat curb=tint(mat(0xb3ac9c,Granite),s.range(.938f,1.023f));
        m.bevel({.143f,y,quay-.127f},{.282f,cell-.005f,.257f},detail?.016f:0,curb);
        for(int j:{0,1,2,4}){
            float a=breakpoints[j],b=breakpoints[j+1];
            float x=(a+b)*.5f;
            Mat color=tint(mat(j==4?0xb0a897:0x897f70,Walkway),s.range(.924f,1.064f));
            V p{x,y+gap*.466f-.0024f,quay-.047f-h};
            m.bevel(p,{b-a-.0058f,cell-.0026f-gap*.5f,.094f},detail?.004f:0,color);
            if(!detail)continue;
            V highlight=p+up*.04715f;
            for(int sign:{-1,1}){
                m.plane(highlight+north*(sign*(cell-.051f)*.5f),east*(b-a-.034f),north*.027f,tint(color,1.061f));
                m.plane(highlight+east*(sign*(b-a-.05f)*.5f),east*.022f,north*(cell-.075f),tint(color,1.05f));
            }
            m.block({x,y-cell*.5f,quay-.005f},{b-a,expansion?.016f:.009f,.009f},joint);
            m.block({a,y,quay-.0051f},{.009f,cell-.004f,.009f},joint);
        }
    }
    ribbon(world);
    for(V p:vector<V>{{2.37f,-75.8f,quay},{1.44f,-84.67f,quay},{2.94f,-65.57f,quay},
                      {9.8f,-58.36f,quay},{29.64f,-54.74f,quay},{23.23f,-60,quay}})
        castCover(m,p,s.range(.17f,.351f),true);
    for(float y=-277.6f;y<114;y+=15.24f){
        V p{.768f,y,quay};
        m.bevel(p-up*.019f,{.713f,.48f,.041f},.008f,iron);
        m.bevel(p+up*.001f,{.658f,.436f,.009f},.004f,mat(0x78756b,WearPlate));
        for(int i=-6;i<=6;i++) for(int d:{-1,1})
            m.block(p+V(i*.045f,d*.148f,.0054f),{.024f,.045f,.003f},joint);
        lettering(m,p+up*.0063f,-north,east,"WATER",.057f,iron);
    }
    // Old expansion cracks, roadside fragments and the occasional fallen leaf.
    for(int i=0;i<7600;i++){
        float y=s.range(-112,20);
        float x=s.chance(.5f)?(s.chance(.44f)?s.range(.15f,1.17f):s.range(5.9f,7.91f)):s.range(.29f,y<wharfTip?promenadeWidth-.34f:coast(y));
        if(x>ribbonX-.76f && x<ribbonX+.76f)continue;
        V p{x,y,quay+.0007f};
        V v=s.circle();
        float k=s.range(.003f,.039f);
        if(i%8==1){
            V a=v*k*1.34f,b=cross(up,a)*.33f;
            Mat leaf=mat(s.choose<U>({0x88703b,0xbd8b49,0x776934,0xac7022,0x593e22}),Leaf);
            V mid=p+up*.003f;
            m.face(p-a+up*.003f,mid,p+b,mid-a*.74f+b*.67f+up*.005f,leaf);
            m.face(mid,p+a+up*.014f,p-b*.41f+a*.65f,p-b,tint(leaf,.91f));
            m.triangle(mid,p+b,p+a+up*.014f,leaf);
            m.triangle(mid,p-b,p-a+up*.003f,leaf);
        }else if(i%11==0){
            V cur=p;
            for(int n=0;n<8;n++){
                V end=cur+v*s.range(.019f,.053f)+s.circle()*.019f;
                m.plane((cur+end)*.5f,(end-cur)*1.06f,unit(cross(up,v))*.0024f,mat(0x6f6253));
                cur=end;
            }
        }else{
            m.oval(p,{k,k*.74f,s.range(.00068f,.007f)},s.chance(.78f)?tint(body,s.range(.39f,.95f)):tint(iron,1.12f),5,3);
        }
    }
}
}
void wharfPark(World &world) {
    Mesh &m=world.set();
    deck(m);
    lawn(m);
    sidewalk(world);
}
