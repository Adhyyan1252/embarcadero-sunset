#include "facades.hpp"

namespace frontage {
namespace {
using namespace wharf;
const Mat oxide=mat(0x98543d,Brick),clinker=mat(0x854232,Brick),umber=mat(0x884626,Brick);
const Mat redStone=mat(0xa1644d,CutStone),sandStone=mat(0xccad8e,CutStone);
const Mat travertine=mat(0xc7bba8,CutStone),cast=mat(0xd3cab8,Concrete);
const Mat glazingBlue=mat(0x385061,CurtainWall),greenGlass=mat(0x345157,CurtainWall);
const Mat reflective=mat(0x52616a,Office),slateGlass=mat(0x393f41,SashGlass);
const Mat charcoal=mat(0x3d3e3c,Enamel),cladding=mat(0x707574,Panel),zinc=mat(0xaaa79d,Metal);
const Mat copal=mat(0x2d524d,Metal),marble=mat(0x9e9487,Granite);

// X follows the pavement north, positive Y runs inland from the front door.
Frame curb(float station,float setback=44.75f){
    return roadFrame(station).local(spin({-setback,0,quay},pi*.5f));
}

struct Elevation {
    Mat pier,glass,trim;
    float module,column,spandrel;
    float occupancy=0;
};
const Elevation factory{oxide,slateGlass,iron,3.77f,.69f,1.16f};
const Elevation gap{travertine,glazingBlue,charcoal,3.277f,.63f,1.02f};
const Elevation retail{marble,greenGlass,bronze,4.51f,.394f,.739f};
const Elevation warehouse{clinker,slateGlass,sandStone,2.622f,.806f,1.714f};
const Elevation office{zinc,glazingBlue,cladding,1.72f,.141f,.971f};
const Elevation hotel{redStone,greenGlass,cast,2.156f,.509f,1.217f};

void ribbon(Mesh &m,float width,float h,const Elevation &style,Seed &r){
    int count=max(1,int(roundf(width/style.module)));
    float w=width/count;
    float gap=w-style.column;
    float light=h-style.spandrel;
    float projection=clamp(style.column*.435f,.073f,.453f);
    m.block({0,.137f,.5f*h},{width,.276f,h},charcoal);
    m.block({0,-projection*.31f,.412f*style.spandrel},
            {width,projection*.73f,.824f*style.spandrel},style.pier);
    m.block({0,-projection*.34f,h-.088f*style.spandrel},
            {width,projection*.806f,.176f*style.spandrel},style.pier);
    float z=.824f*style.spandrel+.5f*light;
    Seed rooms(r.state);
    int suite=0;
    Mat room=0;
    for(int j=0;j<count;j++){
        auto local=m.place(Frame({w*(.5f+j)-.5f*width,0,0}));
        m.block({0,-.050f,z},{gap+.04f,.094f,light},style.trim);
        if(suite<=0){
            suite=rooms.chance(.68f)?1:rooms.index(3)+2;
            room=rooms.chance(style.occupancy)?roomGlass(rooms):0;
        }
        --suite;
        int fields=max(1,int(ceilf(gap/1.669f)));
        for(int k=0;k<fields;k++){
            float pane=gap/fields;
            V c{pane*(k-(fields-1)*.5f),-.102f,z};
            float shade=r.chance(.091f)?r.range(1.24f,1.72f):r.range(.78f,1.123f);
            m.plane(c,east*(pane-.063f),up*(light-.087f),room?room:tint(style.glass,shade));
            if(!room&&r.chance(.18f)){
                float fraction=r.range(.097f,.615f);
                m.plane(c+up*((1-fraction)*light*.5f)-north*.01f,
                        east*(pane-.076f),up*(fraction*light-.054f),tint(style.glass,1.671f));
            }
        }
        if(style.column>.34f){
            m.block({0,-.114f,z+.246f*light},{gap,.096f,.056f},style.trim);
            m.block({0,-projection*.696f,z-light*.5f},{gap,projection+.096f,.127f},style.trim);
        }
        m.block({-.5f*gap-.5f*style.column,-projection*.496f,h*.5f},
                {style.column,projection+.06f,h},style.pier);
    }
    m.block({width*.5f-style.column*.25f,-projection*.496f,h*.5f},
            {style.column*.5f,projection+.06f,h},style.pier);
}

// Vary the blinds and infill from floor to floor while sharing the mesh
// across the many repeated upper storeys of each office tower.
void volume(World &world,Frame f,float width,float depth,float pitch,int levels,
            const Elevation &style,Seed &r,int band=0){
    int variety=min(5,levels);
    U floors[5];
    for(int i=0;i<variety;i++){
        floors[i]=world.create();
        Mesh &floor=world.parts[floors[i]];
        for(int j=0;j<4;j++){
            V corner{j==1?width*.5f:j==3?-width*.5f:0,j==0?0:j==2?depth:depth*.5f,0};
            auto side=floor.place(spin(corner,j*pi*.5f));
            ribbon(floor,j%2?depth:width,pitch,style,r);
        }
    }
    auto &m=world.set();
    auto place=m.place(f);
    float height=levels*pitch;
    m.block({0,.5f*depth,.5f*height},{width-.17f,depth-.17f,height},shadow);
    for(int i=0;i<levels;i++){
        world.use(floors[(i+r.index(variety))%variety],f.local(Frame({0,0,pitch*i})));
        if(band&&i&&i%band==0){
            m.block({0,depth*.5f,pitch*i},{width+1.107f,depth+1.112f,.312f},style.pier);
            m.block({0,depth*.5f,pitch*i+.191f},{width+.988f,depth+.981f,.141f},style.trim);
        }
    }
    m.block({0,depth*.5f,height+.177f},{width+.88f,depth+.88f,.375f},style.pier);
    m.block({0,depth*.5f,height+.409f},{width+1.131f,depth+1.131f,.101f},style.trim);
    m.plane({0,depth*.5f,height+.492f},east*(width-.31f),north*(depth-.31f),ash);
    for(int j=0;j<4;j++){
        V shaft{width*r.around(.344f),depth*r.range(.21f,.848f),height+.838f};
        m.block(shaft,{width*.114f,depth*.151f,.981f},cladding);
        m.pipe(shaft,shaft+up*.729f,.423f,zinc,10);
        m.pipe(shaft+up*.726f,shaft+up*.744f,.352f,iron,10);
    }
}

void steps(Mesh &m,V base,float width,int count){
    for(int i=0;i<count;i++){
        V h=base+V(0,(i-count+.5f)*.354f,(i+1)*.084f);
        m.block(h,{width,.36f,(i+1)*.168f},travertine);
    }
    for(int d:{-1,1}){
        V a=base+V(d*(width*.5f-.103f),-.35f*count,0);
        V b=a+V(0,.35f*count,.168f*count);
        for(V p:{a,b})m.pipe(p,p+up*1.034f,.035f,iron,8);
        m.pipe(a+up*1.031f,b+up*1.031f,.044f,iron,9);
    }
}

void loggia(Mesh &m,V origin,float bay,int count,float h,bool arch,Mat brick,Seed &r){
    auto portico=m.place(Frame(origin));
    float radius=.41f*bay,crown=h-radius-.59f;
    for(int i=0;i<count;i++){
        float x=bay*(i-(count-1)*.5f);
        auto place=m.place(Frame({x,0,0}));
        glazing(m,{0,.018f,h*.46f},bay-.442f,.881f*h,4,charcoal,r,true);
        for(float dx:{-.484f,.484f}){
            V post{dx*bay,-1.212f,h*.5f};
            m.block(post,{bay*.172f,2.828f,h},brick);
            m.block(post-up*(h*.5f-.427f),{bay*.189f,2.937f,.854f},marble);
            m.block(post+up*(h*.5f-.272f),{bay*.189f,2.911f,.549f},sandStone);
        }
        m.block({0,-1.21f,h-.283f},{bay,2.84f,.572f},brick);
        if(arch)for(int j=0;j<24;j++){
            auto lip=[&](int n,float extra){
                float angle=pi*n/24;
                return V(cosf(angle)*(radius+extra),-2.681f,crown+sinf(angle)*(radius+extra));
            };
            V a=lip(j,0),b=lip(j+1,0);
            m.face(a,b,{b.x,b.y,h},{a.x,a.y,h},brick);
            m.face(a,b,b+north*2.613f,a+north*2.613f,clinker);
            m.face(a-north*.02f,b-north*.02f,lip(j+1,.289f)-north*.02f,
                   lip(j,.289f)-north*.02f,tint(sandStone,r.range(.81f,1.089f)));
        }
    }
}

void southEnd(World &world,Seed &s){
    Mesh &m=world.set();
    // At Brannan the apartment frontage gives way to a barrel-roofed
    // shed. Keep the bridge truss visible across the next block.
    {
        auto shed=m.place(curb(163.96f,46.14f));
        const Mat membrane=mat(0xd4cfc0,Panel),skirt=mat(0xb3ab9b,Panel);
        constexpr float length=42.7f;
        m.block({0,13,1.15f},{length,26,2.3f},skirt);
        auto arch=[](float x,int i){
            float a=pi*i/32;
            return V(x,13.f-13.12f*cosf(a),2.27f+7.38f*sinf(a));
        };
        for(int i=0;i<32;i++){
            V a=arch(-length/2,i),b=arch(-length/2,i+1);
            m.face(a,a+east*length,b+east*length,b,membrane);
            for(int d:{-1,1}){
                float x=d*length/2;
                m.triangle({x,13,2.26f},arch(x,i),arch(x,i+1),membrane);
            }
            for(int j=0;j<=12;j++)
                m.beam(a+east*(j*length/12),b+east*(j*length/12),.093f,.107f,metal);
        }
        for(int i=-8;i<=8;i++){
            float x=i*2.51f;
            m.block({x,-.162f,1.19f},{.11f,.106f,2.38f},metal);
            m.block({x,1.41f,3.117f},{.09f,2.968f,.227f},shadow);
        }
        m.block({0,-.132f,2.323f},{length,.22f,.208f},ivory);
        for(int j=-5;j<=5;j++)
            m.oval({j*3.669f,-1.08f,.622f},{2.16f,.74f,s.range(.66f,.985f)},mat(0x3a5225,Hedge),11);
    }
    {
        auto lot=m.place(curb(271.09f,44.91f));
        m.block({0,24,-.124f},{116.f,48,.248f},mat(0x46474a,Bitumen));
        for(int i=-20;i<=21;i++){
            float x=(i-.5f)*2.73f;
            for(float back:{4.114f,17.5f,23.19f})
                m.plane({x,back,.007f},east*.091f,north*5.36f,mat(0xb5b19f,Striping));
            if(abs(abs(x)-19.1f)<3.4f)continue;
            m.block({x,.162f,.729f},{.092f,.098f,1.458f},iron);
            for(float z:{.413f,1.341f})m.block({x,.161f,z},{2.73f,.068f,.068f},iron);
        }
    }
    Frame slab=curb(235.17f,113.78f);
    volume(world,slab,49.f,24.561f,3.153f,20,{cast,glazingBlue,zinc,3.52f,.206f,.578f},s);
    {
        auto tower=m.place(slab);
        for(int j=1;j<=20;j++){
            float z=j*3.153f;
            m.block({0,-.308f,z},{49.347f,1.13f,.271f},cast);
            for(float x:{-16.f,0.f,16.f}){
                m.block({x,-.962f,z},{5.76f,2.05f,.248f},ivory);
                m.block({x,-1.921f,z+.591f},{5.62f,.09f,1.021f},greenGlass);
                m.block({x,-1.928f,z+1.132f},{5.69f,.087f,.088f},metal);
            }
        }
    }
    Frame northPier=curb(405.16f,53.31f);
    volume(world,northPier,78.3f,32.6f,4.385f,3,{cast,greenGlass,iron,4.018f,.5f,1.146f},s);
    volume(world,northPier.local(Frame({-19.2f,14.f,13.17f})),29.5f,29.3f,3.012f,12,office,s,4);
    volume(world,curb(480.28f,59.713f),45.762f,53.22f,4.198f,5,warehouse,s);
    Frame north=curb(626.87f,49.48f);
    volume(world,north,31.35f,38.42f,4.312f,4,retail,s,3);
    // A steel and glass residential tower set back behind the freeway.
    volume(world,curb(377.8f,120.62f),38.1f,31.21f,3.271f,30,office,s,5);
    volume(world,curb(467.f,159.73f),45.9f,49.82f,3.641f,22,hotel,s);
}

void hillsPlaza(World &world,Seed &s){
    Frame site=curb(747.01f,46.794f);
    Mesh &m=world.set();
    const Mat ocherBrick=mat(0xb6845f,Brick),header=mat(0xb09476,CutStone);
    const Elevation warehouseBays={ocherBrick,slateGlass,charcoal,3.492f,.934f,1.34f};
    // The central court is one arcade high. The plant has six floors on
    // the south side and a lower office wing facing the Folsom stop.
    for(int wing:{-1,1}){
        bool south=wing<0;
        int count=south?17:14;
        float width=count*3.492f;
        int floors=south?6:5;
        Frame main=site.local(Frame({wing*(19.13f+width*.5f),south?0.f:1.24f,0}));
        volume(world,main,width,39.2f,4.114f,floors,warehouseBays,s);
        auto block=m.place(main);
        float height=floors*4.114f;
        m.block({0,-.59f,.478f},{width,2.39f,.956f},ocherBrick);
        if(south)loggia(m,{0,-.08f,.951f},width/9,9,6.212f,true,ocherBrick,s);
        else loggia(m,{0,-.03f,.951f},width/7,7,6.212f,false,ocherBrick,s);
        m.block({0,-1.22f,7.29f},{width+.57f,3.21f,.331f},header);
        m.block({0,-1.28f,7.529f},{width+.836f,3.387f,.163f},travertine);
        m.block({0,-.301f,height-.012f},{width+.847f,1.274f,.67f},ocherBrick);
        m.block({0,-.487f,height+.341f},{width+.95f,1.24f,.169f},header);
        steps(m,{0,-2.633f,0},9.82f,6);
        for(int j=0;j<=count;j++){
            float x=j*3.492f-width*.5f;
            if(j%3==0||j==count){
                m.block({x,-.283f,(height+7.29f)*.5f},{1.104f,.902f,height-7.23f},ocherBrick);
                m.block({x,-.464f,height-.767f},{1.248f,.717f,.311f},header);
            }
            if(j==count)continue;
            for(int k=2;k<floors;k++){
                V sill{x+1.746f,-.224f,4.114f*k+1.054f};
                m.block(sill,{2.753f,.594f,.167f},header);
                m.block(sill+up*1.439f,{.131f,.217f,2.831f},iron);
                if(south&&k==floors-1){
                    for(int i=0;i<12;i++){
                        auto rim=[&](int n){
                            float a=pi*n/12;
                            return sill+V(1.342f*cosf(a),-.23f,2.426f+.631f*sinf(a));
                        };
                        m.beam(rim(i),rim(i+1),.234f,.171f,header);
                    }
                }
            }
        }
        for(float sign:{-1.f,1.f}){
            float length=width*.5f-6.8f;
            m.block({sign*(width*.25f+2.78f),-3.52f,.58f},{length,1.21f,1.16f},ocherBrick);
            for(int i=0;i<7;i++){
                V p{sign*(6.16f+length*(i+.5f)/7),-3.49f,1.283f};
                m.oval(p,{length*.096f,.816f,s.range(.47f,.71f)},mat(0x4c6128,Hedge),13);
            }
        }
    }
    {
        auto court=m.place(site);
        m.block({0,13.84f,.383f},{38.242f,32.02f,.766f},header);
        steps(m,{0,-2.11f,0},15.f,5);
        for(int i=-2;i<=2;i++){
            float x=i*7.65f;
            for(float gap:{-3.817f,3.817f})
                m.block({x+gap,-.66f,3.611f},{1.537f,2.183f,7.222f},ocherBrick);
            for(int j=0;j<24;j++){
                auto arch=[&](int n){
                    float a=pi*n/24;
                    return V(x+3.056f*cosf(a),-1.751f,3.81f+2.7f*sinf(a));
                };
                V a=arch(j),b=arch(j+1);
                m.face(a,b,{b.x,b.y,7.226f},{a.x,a.y,7.226f},ocherBrick);
                m.face(a,b,b+north*2.165f,a+north*2.165f,clinker);
                m.beam(a,b,.229f,.192f,header);
            }
        }
        m.block({0,-.657f,7.392f},{40,2.573f,.348f},header);
    }
    volume(world,site.local(Frame({-7,36.8f,0})),56.67f,33.21f,4.088f,8,warehouseBays,s,4);
    {
        auto mill=m.place(site.local(Frame({-18.51f,9.181f,0})));
        m.block({0,5.27f,14.178f},{9.76f,10.53f,28.356f},ocherBrick);
        for(int side=0;side<4;side++){
            auto f=m.place(spin({0,5.268f,0},side*pi/2));
            for(int i=-1;i<=1;i++){
                V p{i*2.252f,side%2?-4.909f:-5.299f,24.991f};
                m.block(p,{1.087f,.167f,3.037f},iron);
                for(int j=-6;j<=6;j++)m.block(p+up*(j*.223f),{1.164f,.269f,.056f},bronze);
            }
        }
        m.block({0,5.27f,28.441f},{10.258f,11.032f,.391f},header);
        m.pipe({0,5.2f,28.55f},{0,5.2f,34.76f},.055f,zinc);
    }
    Frame residential=site.local(Frame({26.f,42.96f,0}));
    volume(world,residential,54.33f,28.846f,3.276f,17,{sandStone,glazingBlue,marble,2.691f,.321f,1.19f},s,3);
    volume(world,residential.local(Frame({5,2.31f,55.93f})),31.46f,21.f,3.11f,2,hotel,s);
}

void twoFolsom(World &world,Seed &s){
    Mesh &m=world.set();
    Frame front=curb(906.4f,46.764f);
    const Mat stone=mat(0xe0d8cb,CutStone),brick=mat(0x8c4f3d,Brick);
    const Mat bronzeSash=mat(0x473e34,Enamel),pane=mat(0x2d414d,SashGlass);
    constexpr float floor=4.163f;
    // The street wall has grouped steel windows over a two-storey stone
    // storefront. Return the limestone courses around the Folsom corner.
    volume(world,front,67.6f,53.f,floor,6,{brick,pane,bronzeSash,4.83f,.807f,.981f},s);
    for(int face:{0,-1,1}){
        Frame f=front.local(spin({33.8f*face,face?26.5f:0.f,0},face*pi*.5f));
        auto plane=m.place(f);
        float w=face?53.f:67.6f;
        int n=face?11:14;
        for(int j=0;j<n;j++){
            float x=w*((j+.5f)/n-.5f);
            if(!face && abs(x)<9.1f)continue;
            auto bay=m.place(Frame({x,-.403f,0}));
            for(int d:{-1,1}){
                V jamb{d*(w/n-.38f)*.5f,-.33f,4.02f};
                m.block(jamb,{.377f,.984f,8.056f},stone);
                m.block(jamb-up*3.722f,{.414f,1.078f,.651f},marble);
            }
            glazing(m,{0,-.11f,2.289f},3.994f,4.221f,3,copal,s,true);
            glazing(m,{0,-.094f,6.332f},3.736f,2.719f,3,bronzeSash,s);
            m.block({0,-.33f,4.649f},{w/n,1.007f,.593f},stone);
            m.block({0,-.27f,7.999f},{w/n,.935f,.686f},stone);
            for(int k=2;k<6;k++){
                V sill{0,.018f,k*floor+.742f};
                m.block(sill,{4.16f,.496f,.176f},redStone);
                for(int d:{-1,1})m.block(sill+V(d*.681f,.21f,1.666f),{.081f,.316f,3.217f},bronzeSash);
                m.block(sill+V(0,.19f,2.44f),{4.13f,.338f,.093f},bronzeSash);
            }
        }
        for(int j=2;j<=6;j++){
            m.block({0,-.412f,j*floor},{w+.931f,1.023f,.32f},stone);
            m.block({0,-.421f,j*floor-.201f},{w+.893f,.943f,.095f},bronzeSash);
        }
        m.block({0,-.611f,25.18f},{w+1.262f,1.496f,.437f},stone);
    }
    // Setbacks expose the stepped crown above the mature palms.
    const Elevation upper{stone,mat(0x324657,CurtainWall),bronzeSash,3.791f,1.04f,1.41f};
    volume(world,front.local(Frame({0,31.29f,24.92f})),46.91f,28.111f,3.77f,9,upper,s,5);
    for(int level=0;level<4;level++){
        V pos{0,13.12f+level*3.11f,level?53.01f+(level-1)*8.123f:24.95f};
        float w=26.43f-level*5.33f;
        Frame tower=front.local(Frame(pos));
        volume(world,tower,w,21.61f-level*2.53f,level?4.067f:4.006f,level?2:7,upper,s);
        auto top=m.place(tower);
        float h=level?8.19f:28.06f;
        for(int d:{-1,1})m.block({d*(w*.5f-.36f),-.116f,h*.5f},{.93f,1.13f,h},stone);
        if(level==3)m.block({0,6.743f,h+1.144f},{5.893f,9.598f,2.427f},cast);
    }
    // Three tall recessed lights frame the principal entrance.
    auto lobby=m.place(front);
    m.block({0,-.91f,13.08f},{19.78f,1.92f,26.16f},stone);
    for(int i=-1;i<=1;i++){
        auto opening=m.place(Frame({i*4.558f,-1.911f,0}));
        glazing(m,{0,0,3.424f},3.704f,6.746f,4,copal,s,true);
        glazing(m,{0,0,14.31f},3.64f,13.03f,4,bronzeSash,s);
        glazing(m,{0,0,23.103f},3.561f,2.856f,3,bronzeSash,s);
        for(int side:{-1,1})m.block({side*2.103f,-.403f,12.562f},{.689f,1.107f,25.124f},stone);
    }
    for(int d:{-1,1})m.block({d*8.158f,-2.172f,13.082f},{2.651f,1.864f,26.164f},stone);
    for(float z:{7.253f,21.261f,25.472f})m.block({0,-2.34f,z},{14.278f,1.21f,.866f},stone);
    m.block({0,-2.093f,26.124f},{20.46f,2.58f,.381f},stone);
    m.block({0,-3.993f,6.439f},{14.11f,4.44f,.283f},copal);
}

void portals(World &world,Seed &s){
    // Changes of scale between the low Embarcadero facades, the glass
    // additions on Steuart and the high-rises on Spear and Main.
    // One Steuart Lane. Five planes of glass step back in unequal groups
    // of floors above a transparent podium, with deep limestone sunshades.
    Frame bent=curb(980.66f,47.04f);
    const Mat pale=mat(0xe5e2d8,CutStone),mirror=mat(0x526a75,CurtainWall);
    float base=0;
    for(int band=0;band<5;band++){
        int levels=band==0?4:band==4?2:3;
        float h=levels*4.183f,w=42.7f-band*1.73f,depth=36.23f-band*.96f;
        Frame tier=bent.local(Frame({band*.946f,band*1.248f,base}));
        volume(world,tier,w,depth,4.183f,levels,{zinc,mirror,charcoal,1.782f,.114f,.294f},s);
        auto volumeFrame=world.set().place(tier);
        Mesh &m=world.set();
        m.block({0,depth*.5f,h+.118f},{w+3.921f,depth+3.927f,.81f},pale);
        m.block({0,depth*.5f,h-.346f},{w+3.73f,depth+3.74f,.137f},charcoal);
        for(int side=0;side<4;side++){
            V p{side==1?w*.5f:side==3?-w*.5f:0,side==2?depth:side==0?0:depth*.5f,0};
            auto skin=m.place(spin(p,side*pi*.5f));
            float width=side%2?depth:w;
            int count=int(roundf(width/2.17f));
            for(int j=0;j<=count;j++){
                float x=(float(j)/count-.5f)*width;
                float gap=(j==count/2+1&&side!=3)?1.16f:.19f;
                m.block({x,-.736f,h/2},{gap,1.46f,h},pale);
            }
        }
        base+=h;
    }
    Frame howard=curb(1068.23f,48.315f);
    volume(world,howard,57.77f,27.51f,4.367f,5,{ivory,reflective,zinc,2.019f,.116f,1.032f},s,1);
    {
        Mesh &m=world.set();
        auto entrance=m.place(howard);
        for(int i=-5;i<=5;i++)
            m.block({i*5.37f,-2.108f,2.427f},{.852f,1.11f,5.024f},travertine);
        // Curved horizontal strips at the corner of Howard.
        for(int k=1;k<=4;k++){
            float z=k*4.366f;
            auto corner=[&](int j){
                float a=pi*j/52;
                float reach=18.21f-1.54f*k;
                return V(-13.1f-reach*cosf(a),9.21f-reach*sinf(a),z);
            };
            for(int j=0;j<26;j++){
                V a=corner(j),b=corner(j+1);
                m.face(a,b,b+up*4.366f,a+up*4.366f,tint(glazingBlue,s.range(.946f,1.164f)));
                m.beam(a,b,.86f,1.18f,cast);
                m.pipe(a,a+up*4.366f,.055f,metal,5);
                m.face(a,b,b+north*8,a+north*8,cast);
            }
            V end=corner(26);
            m.block({7.93f,end.y,z},{42.07f,.841f,1.189f},cast);
            m.block({7.93f,end.y+.357f,z+2.114f},{42.07f,.407f,4.298f},glazingBlue);
            for(int j=0;j<21;j++)
                m.block({-12.98f+2.037f*j,end.y+.132f,z+2.121f},{.097f,.112f,4.242f},zinc);
            m.block({7.93f,end.y+4,z+4.23f},{42.07f,8.25f,.65f},cast);
        }
    }
    volume(world,howard.local(Frame({16.654f,36.3f,0})),41.51f,31.f,3.968f,20,office,s,4);
    Frame ymca=curb(1126.34f,45.33f);
    volume(world,ymca,54.f,36.91f,3.91f,8,warehouse,s,3);
    {
        Mesh &m=world.set();
        auto clubhouse=m.place(ymca);
        for(int d:{-1,1}){
            V col{d*16.3f,-.71f,13.017f};
            m.block(col,{9.69f,1.531f,26.31f},oxide);
            for(int i=0;i<7;i++)for(int k=-1;k<=1;k++)
                glazing(m,col+V(k*2.49f,-.849f,i*3.735f-10.227f),1.43f,2.169f,2,sash,s);
        }
        loggia(m,{0,-.137f,0},5.217f,10,7.443f,true,sandStone,s);
        m.block({0,-2.01f,8.451f},{53.736f,2.14f,1.628f},travertine);
        lettering(m,{0,-3.126f,8.45f},east,up,"EMBARCADERO YMCA",.774f,iron);
    }
    Frame bays=curb(1172.63f,45.092f);
    volume(world,bays,36.78f,33.71f,3.887f,6,factory,s,3);
    Frame audiffred=curb(1206.35f,45.31f);
    volume(world,audiffred,27.753f,34.81f,4.316f,3,{clinker,slateGlass,iron,3.169f,.625f,1.147f},s);
    {
        Mesh &m=world.set();
        auto b=m.place(audiffred);
        m.block({0,16.37f,13.54f},{29.51f,35.74f,1.1f},copal);
        for(int j=-4;j<=4;j++){
            V p{j*3.118f,0,0};
            for(int n=0;n<13;n++)
                m.block(p+V(.116f*n-1.35f,-.514f,13.93f+1.737f*cosf(.23f*n)),{.175f,1.831f,.331f},copal);
        }
        for(int i=-2;i<=2;i++)canvasHood(m,{i*5.234f,-.187f,3.726f},4.957f,wine,"");
        lettering(m,{0,-1.82f,3.129f},east,up,"BOULEVARD",.394f,cream);
    }
    Frame hotelSite=curb(1282.39f,46.763f);
    const Mat facade=mat(0xb27153,Brick),jamb=mat(0x434b50,Metal);
    volume(world,hotelSite,65.493f,35.87f,3.491f,7,
           {facade,greenGlass,jamb,2.478f,1.148f,1.106f,.197f},s);
    volume(world,hotelSite.local(Frame({-6.31f,4.97f,24.43f})),51.763f,28.561f,3.698f,2,
           {sandStone,greenGlass,zinc,2.323f,.36f,.756f,.22f},s);
    {
        Mesh &m=world.set();
        auto block=m.place(hotelSite);
        loggia(m,{0,-.277f,0},4.923f,13,6.844f,false,redStone,s);
        steps(m,{0,-3.041f,0},9.937f,4);
        // Projecting metal bays run over the brick pier at the north corner.
        for(int j=0;j<5;j++){
            auto bay=m.place(Frame({j*5.766f+5.973f,-1.481f,7.138f}));
            for(int i=0;i<5;i++){
                auto floor=m.place(Frame({0,0,i*3.47f}));
                ribbon(m,5.676f,3.47f,{jamb,glazingBlue,iron,1.41f,.117f,.413f,.18f},s);
                for(int d:{-1,1}){
                    m.block({2.767f*d,.702f,1.747f},{.197f,1.693f,3.519f},jamb);
                    m.block({2.756f*d,-.287f,1.747f},{.227f,.661f,3.519f},jamb);
                }
            }
        }
        m.block({17.36f,-.864f,24.712f},{29.47f,2.793f,.398f},zinc);
        m.block({-13.713f,-.327f,19.133f},{4.284f,1.103f,24.194f},facade);
        for(int j=0;j<8;j++)m.block({-13.713f,-.929f,8.11f+3.054f*j},{1.439f,.117f,1.681f},greenGlass);
    }
    volume(world,curb(1104.21f,117.1f),114.41f,62.712f,3.781f,10,gap,s,3);
    volume(world,curb(1081.17f,111.34f),48.31f,36.31f,3.695f,24,hotel,s);
    volume(world,curb(1160.08f,107.76f),47.486f,48.14f,3.759f,21,gap,s,3);
}

void telegraphHill(World &world,Seed &r){
    Mesh &m=world.set();
    Frame summit=curb(2754.3f,385.6f);
    auto site=summit.local(spin({},-.846f));
    auto hill=m.place(site);
    auto height=[](float x,float y){
        float d=sqrtf(sqr(x/391.f)+sqr(y/(y<0?245.f:474.f)));
        return -.31f+86.5f*smooth(.978f,.138f,d);
    };
    const Mat leaf=mat(0x495735,Foliage),exposed=mat(0x957b60,Rock);
    for(int i=0;i<96;i++){
        float a=i*tau/96,b=(i+1)*tau/96;
        auto ground=[&](float radius,float angle){
            float x=radius*391*cosf(angle),y=radius*sinf(angle)*(sinf(angle)<0?245:474);
            return V(x,y,height(x,y));
        };
        for(int j=0;j<16;j++){
            float d=j/16.f;
            V p=ground(d,a);
            m.face(p,ground(d,b),ground(d+.0625f,b),ground(d+.0625f,a),p.y< -140?exposed:leaf);
        }
    }
    for(float x=-315;x<322;x+=r.range(12,24))for(float y=-272;y<268;y+=r.range(17,34)){
        float z=height(x,y);
        if(z>71 || z<0)continue;
        float w=r.range(8.4f,16.7f),h=r.range(9.1f,18.6f);
        Mat body=mat(r.choose<U>({0xb19480,0xd8cbbc,0xb5a792,0xcfc9c1,0xdadbd7,0xb6bdb6,0xc4ae99}),Stucco);
        m.block({x,y,z+h*.5f-2},{w,14.9f,h+4},body);
        m.block({x,y,z+h},{w+.48f,15.32f,.294f},slateGlass);
        for(int side:{-1,1})for(int j=0;j<3;j++){
            V p{x+w*.29f*side,y-7.521f,z+h-2.23f-2.88f*j};
            m.block(p,{w*.26f,.283f,1.79f},slateGlass);
            m.block(p+V(0,-.234f,-.95f),{w*.32f,.811f,.211f},body);
            m.block({x+side*w*.5f,y,p.z},{.29f,6.21f,1.766f},slateGlass);
        }
    }
    for(int j=0;j<730;j++){
        float x=r.around(312.f),y=r.around(291.f);
        float z=height(x,y);
        if(z<18)continue;
        m.oval({x,y,z+3.56f},{r.range(3,8),r.range(4,8),r.range(5,14)},tint(leaf,r.range(.73f,1.78f)),8,5);
    }
    // The fluted shaft and the unglazed gallery at the crown of Coit Tower.
    V base=up*85.5f;
    m.lathe(base,{{9.99f,0},{9.99f,7.5f},{6.583f,7.72f},{5.46f,54.19f},
                  {5.91f,55.69f},{6.28f,56.18f},{6.28f,57.14f}},travertine,40);
    for(int j=0;j<16;j++){
        V dir=bearing(tau*j/16);
        m.cone(base+dir*6.31f,base+dir*5.46f+up*55.81f,.56f,.38f,cast,9);
        m.pipe(base+dir*5.79f+up*56,base+dir*5.79f+up*63.74f,.656f,travertine,10);
    }
    m.pipe(base+up*63.16f,base+up*64.05f,6.61f,cast,40);
    m.ring(base+up*63.98f,up,6.58f,.153f,travertine,40);
}
void northernBlocks(World &world,Seed &r){
    telegraphHill(world,r);
    const Elevation loft{sandStone,slateGlass,iron,3.09f,.417f,1.009f};
    const Elevation stucco{travertine,slateGlass,cast,2.953f,.725f,1.21f};
    struct Site {float s,x,w,d;int floors;Elevation finish;bool arch;};
    for(Site lot:vector<Site>{
            {1712,45,84,21,4,loft,true},{1816,47,75,35,4,warehouse,false},
            {1860,46,24,39,5,loft,true},{1931,48,59,48,4,stucco,false},
            {2023,47,82,38,4,factory,true},{2113,54,46,32,5,loft,false},
            {2168,49,46,41,3,warehouse,false},{2259,49,36,39,4,factory,true},
            {2303,53,47,39,3,loft,false},{2405,51,73,51,4,office,false},
            {2514,47,67,34,4,stucco,false},{2635,65,76,41,6,factory,true},
            {2753,54,69,41,4,stucco,false},{2811,48,38,34,5,office,false},
            {2917,48,75,35,3,warehouse,true},{3028,53,82,47,4,loft,false},
            {3089,53,36,39,5,stucco,false},{3176,52,71,34,5,gap,false},
            {3234,50,39,48,3,factory,true},{3314,49,69,54,3,warehouse,false},
            {3403,59,28,44,4,stucco,false},{3452,73,36,36,3,loft,false}}){
        Frame f=curb(lot.s,lot.x);
        volume(world,f,lot.w,lot.d,3.74f,lot.floors,lot.finish,r,lot.arch?3:0);
        int n=int(lot.w/5.082f);
        {
            auto patio=world.set().place(f);
            loggia(world.set(),{},5.f,n,5.4f,lot.arch,lot.finish.pier,r);
        }
        if(lot.s<2000||lot.s>2918){
            volume(world,curb(lot.s,123.f+r.range(0,40)),lot.w*.77f,43.69f,3.474f,
                   4+r.index(5),lot.arch?loft:stucco,r);
        }
    }
    Frame garage=curb(3602,44.36f);
    auto deck=world.set().place(garage);
    Mesh &m=world.set();
    for(int level=0;level<5;level++){
        float h=level*3.3f;
        m.block({0,24.91f,h+.115f},{152.01f,49.66f,.477f},cast);
        m.block({0,0,h+.703f},{152.61f,.294f,1.11f},travertine);
        for(int j=-8;j<=8;j++){
            m.block({9.37f*j,1.11f,h+1.62f},{.645f,2.43f,3.32f},cast);
            m.block({9.37f*j,7.52f,h+1.083f},{6.41f,3.38f,1.312f},iron);
        }
    }
    m.block({-39.4f,3.267f,9.11f},{14.44f,11.43f,18.31f},mat(0xaf7754,Panel));
    lettering(m,{-39.4f,-2.51f,14.91f},east,up,"PIER 39",1.588f,cream);
    lettering(m,{-39.4f,-2.51f,8.41f},east,up,"PARKING",.95f,cream);
}

// Across from the depot, the long masonry building has paired punched
// windows below two tall floors of pilasters. The office towers stand
// behind the southern end of the block, past the glazed link.
void oneMarket(World &world,Seed &r){
    const Mat granite=mat(0xc5ad8f,CutStone),brick=mat(0xb26a4e,Brick);
    const Mat smoked=mat(0x21303b,DarkWindow);
    Frame base=curb(1366.91f,112.91f);
    constexpr float width=85.96f,depth=47.64f;
    volume(world,base,width,depth,4.05f,9,{brick,smoked,bronze,2.867f,1.386f,1.88f,.098f},r);
    Frame attic=base.local(Frame({0,0,36.45f}));
    volume(world,attic,width,depth,4.413f,2,{granite,smoked,bronze,2.86f,.719f,.712f,.194f},r);
    Mesh &m=world.set();
    {
        auto facade=m.place(base);
        loggia(m,{0,-.371f,0},6.084f,14,7.61f,true,redStone,r);
        for(int i=-7;i<=7;i++){
            float x=i*width/15;
            m.block({x,-.469f,21.968f},{.722f,.351f,28.891f},tint(redStone,1.18f));
            m.block({x,-.491f,40.968f},{.676f,.651f,8.793f},granite);
            m.block({x,-.519f,44.679f},{.961f,1.324f,.723f},granite);
        }
        for(float z:{7.72f,35.89f,45.41f}){
            m.block({0,depth/2,z},{width+2.39f,depth+2.39f,.633f},granite);
            m.block({0,depth/2,z+.432f},{width+3.42f,depth+3.42f,.214f},travertine);
        }
        for(int i=-39;i<=39;i++)
            m.block({i*1.084f,-1.017f,44.931f},{.57f,.971f,.458f},granite);
        for(int side:{-1,1})
            m.block({side*(width*.5f-.787f),-.31f,22.561f},{1.883f,1.131f,44.68f},granite);
    }
    const Elevation plaza{cast,smoked,zinc,5.537f,.714f,1.078f,.163f};
    for(int i=0;i<2;i++){
        Frame site=curb(i?1274.64f:1316.18f,i?110.93f:121.72f);
        float w=i?37.47f:39.f,d=i?48.67f:44.39f;
        int floors=i?38:29;
        volume(world,site,w,d,4.211f,floors,plaza,r);
        auto tower=m.place(site);
        float height=4.211f*floors;
        for(int side:{-1,1}){
            m.block({side*w*.5f,-.267f,height*.5f},{1.04f,.694f,height+1.32f},cast);
            m.block({side*(w*.5f-.63f),d*.51f,height*.5f},{2.57f,3.67f,height+1.41f},cast);
        }
        m.block({0,d/2,height+1.361f},{w-.227f,d-.212f,2.17f},cast);
        m.block({0,d/2,height+3.612f},{w*.79f,d*.849f,2.48f},cladding);
    }
    volume(world,curb(1292.4f,102.76f),68.16f,29.83f,4.94f,4,
           {travertine,greenGlass,iron,5.414f,.534f,1.119f,.21f},r);
}

void hyatt(World &world,Seed &r){
    Mesh &m=world.set();
    const Mat travertinePanel=mat(0xbeb7a9,Concrete);
    const Mat windows=mat(0x263339,DarkWindow);
    Frame hotelSite=curb(1472.62f,131.61f);
    volume(world,hotelSite,67.6f,72.7f,4.311f,2,retail,r);
    // The balcony slab ends recede up the triangular atrium. Keep a
    // continuous vertical back wall on the Market Street side.
    auto exterior=m.place(hotelSite);
    constexpr float pitch=3.684f;
    for(int i=0;i<15;i++){
        float z=8.619f+pitch*i;
        float w=68.03f-2.754f*i;
        auto tier=m.place(Frame({w*.5f-34,.317f,z}));
        m.block({0,31.716f,1.836f},{w,61.42f,pitch},travertinePanel);
        ribbon(m,w,pitch,{travertinePanel,windows,charcoal,3.74f,.427f,.568f,.272f},r);
        m.block({0,-.604f,.124f},{w,2.067f,.273f},cast);
        m.block({0,-1.479f,.609f},{w,.227f,.773f},travertinePanel);
        m.block({0,-1.479f,1.096f},{w,.114f,.091f},bronze);
        int rooms=roundf(w/3.74f);
        for(int j=0;j<=rooms;j++)
            m.block({w*(float(j)/rooms-.5f),-.315f,1.781f},{.272f,2.721f,pitch},cast);
        for(int sign:{-1,1}){
            auto side=m.place(spin({w*.5f*sign,31.34f,0},pi*.5f*sign));
            ribbon(m,62.49f,pitch,{cast,windows,bronze,3.832f,.251f,.928f,.178f},r);
            m.block({0,-.608f,.416f},{62.71f,1.452f,.883f},cast);
        }
    }
    for(float x:{-33.919f,-10.91f}){
        m.block({x,-1.758f,36.318f},{2.718f,5.791f,57.618f},travertinePanel);
        m.block({x-.179f,-4.669f,35.97f},{.387f,.171f,53.165f},charcoal);
    }
    m.block({-19.314f,31.071f,64.482f},{31.53f,66.37f,1.338f},cast);
}

// The office stacks at Four Embarcadero follow the Downtown street
// grid. The short ends have projecting ribs, the long sides read as
// uninterrupted ribbons of smoked glass with narrow concrete sills.
void embarcaderoCenter(World &world,Seed &r){
    const Mat precast=mat(0xc4c2b8,Concrete),dark=mat(0x202f3b,DarkWindow);
    Frame datum=curb(1541.98f,185.13f).local(spin({},-30.72f*deg));
    volume(world,datum.local(Frame({0,-44,0})),62.59f,86.24f,4.67f,3,retail,r,2);
    Mesh &m=world.set();
    constexpr float pitch=3.741f,span=10.086f;
    const int floors[]={34,38,42,40,35};
    const float ends[]={-24.17f,-31.41f,-39.06f,-34.76f,-27.317f};
    for(int i=0;i<5;i++){
        float x=(i-2)*span;
        float depth=22.41f+.852f*abs(2-i)-ends[i];
        float height=pitch*floors[i];
        Frame fin=datum.local(Frame({x,ends[i],14.021f}));
        U variants[10];
        for(U &id:variants){
            id=world.create();
            Mesh &floor=world.parts[id];
            ribbon(floor,span,pitch,{precast,dark,charcoal,2.017f,.331f,.623f,.121f},r);
            for(int side:{-1,1}){
                auto sideWall=floor.place(spin({side*span*.5f,depth*.5f,0},side*pi*.5f));
                ribbon(floor,depth,pitch,{precast,dark,charcoal,1.579f,.109f,.849f,.107f},r);
                floor.block({0,-.167f,.581f},{depth+.076f,.293f,.161f},precast);
            }
        }
        for(int j=0;j<floors[i];j++)
            world.use(variants[r.index(10)],fin.local(Frame({0,0,pitch*j})));
        auto local=m.place(fin);
        m.block({0,depth/2,height/2},{span-.33f,depth-.25f,height},charcoal);
        m.block({0,depth/2,height+.799f},{span+.391f,depth+.674f,1.61f},precast);
        m.block({0,depth/2,height+1.68f},{span+.503f,depth+.769f,.151f},zinc);
        for(int j=0;j<=5;j++){
            float w=j==0||j==5?.565f:.319f;
            m.block({(j-2.5f)*span/5,-.274f,height*.5f+.764f},{w,.642f,height+1.743f},precast);
        }
        for(int side:{-1,1}){
            m.block({side*span*.5f,depth-.347f,height*.5f},{.477f,1.121f,height},precast);
            m.block({side*span*.5f,.417f,height*.5f},{.51f,.865f,height},precast);
        }
        if(i==2){
            m.pipe({-3,2,height},{-3,2,height+7.31f},.096f,zinc);
            m.ball({-3,2,height+7.31f},.161f,mat(0xff4536,Beacon));
        }
    }
}

void district(World &world,Seed &r){
    oneMarket(world,r);
    hyatt(world,r);
    embarcaderoCenter(world,r);
    // The Steuart Street garden and the two paved terraces across
    // Market. A broad break in the planting follows the crosswalk.
    Mesh &m=world.set();
    for(int j=0;j<2;j++){
        auto plaza=m.place(curb(j?1507.73f:1383.83f,43.64f));
        float width=j?88.619f:76.319f;
        m.block({0,34.78f,-.136f},{width,70.15f,.262f},mat(j?0xa0654c:0xab9c86,PlazaSlab));
        for(int side:{-1,1}){
            V center{side*(width*.5f-12.17f),20.881f,0};
            m.bevel(center+up*.241f,{21.714f,24.68f,.492f},.049f,cast);
            m.block(center+up*.521f,{20.911f,23.87f,.141f},mat(0x5c6a38,MownGrass));
            for(int k=-2;k<=2;k++){
                V lamp=center+V(k*4.4f,-13.83f,0);
                m.pipe(lamp,lamp+up*.849f,.102f,iron,10);
                m.pipe(lamp+up*.735f,lamp+up*.818f,.115f,mat(0xffbf74,Light),10);
            }
        }
        for(int k=-4;k<=4;k++)
            m.ball({k*6.193f,1.372f,.45f},.573f,marble,12);
    }
    // The pale stepped apartments behind the tree line of Sue Bierman Park.
    Frame gateway=curb(1742.9f,143.84f).local(spin({},-.516f));
    for(int j=0;j<3;j++){
        int floors=j==1?19:14;
        Frame site=gateway.local(Frame({(j-1)*40.14f,j*4.72f,0}));
        volume(world,site,40.38f,28.17f,3.187f,floors,
               {cast,mat(0x2d3a3a,DarkWindow),charcoal,3.144f,.358f,.957f,.193f},r);
        auto wing=world.set().place(site);
        for(int i=1;i<=floors;i++)
            world.set().block({0,-.753f,i*3.187f-.11f},{40.44f,1.875f,.502f},cast);
    }
    for(int i=0;i<4;i++){
        volume(world,curb(1847.67f+45.121f*i,96.443f+r.around(18)),
               41.263f,49.973f,3.504f,8+r.index(15),i%2?hotel:gap,r,5);
    }
}
}
void cityFront(World &world){
    Seed r(318443);
    southEnd(world,r);
    hillsPlaza(world,r);
    twoFolsom(world,r);
    portals(world,r);
    district(world,r);
    northernBlocks(world,r);
}
}
