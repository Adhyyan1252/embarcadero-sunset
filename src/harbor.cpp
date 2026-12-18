#include "pier40.hpp"
#include "vehicles.hpp"
namespace {
using namespace wharf;
const Mat curb=mat(0xa89f8e,Aggregate),slab=mat(0xb6b1a8,Walkway);
const Mat green=mat(0x39544a,Rail),metal=mat(0x7d8281,Galvanized),aluminum=mat(0xbfbeb5,Metal);
const Mat shade=mat(0x24424b,CurtainWall),wood=mat(0x926241,WeatheredBench);
const Mat grey=mat(0x727981,Enamel),cream=mat(0xe1dbcd,Enamel),roof=mat(0x828889,Galvanized);
const Mat turf=mat(0x66862c,MownGrass),navy=mat(0x293445,MarinePaint),sand=mat(0xccb97b,Stucco);

void marina(Mesh &m){
    Seed s(5842983);
    for(int dock=0;dock<7;dock++){
        float y=-316.9f-dock*36.94f;
        float start=max(43.5f,pier40::seaEdge(y)+7.8f);
        V root=pier40::dockEdge(y);
        m.beam(root-east*.41f,V(start,y,.824f),1.924f,.168f,aluminum);
        for(int side:{-1,1}) {
            V a=root+north*side*.92f;
            V b{start,a.y,.877f};
            m.pipe(a+up,b+up,.052f,metal,7);
            for(int j=0;j<8;j++){
                V post=mix(a,b,j/7.f);
                m.pipe(post,post+up,.033f,metal,6);
            }
        }
        m.block({start+80.1f,y,.63f},{163.67f,2.54f,.41f},curb);
        for(int j=0;j<=26;j++){
            float x=start+6.154f*j;
            m.pipe({x,y,-.55f},{x,y,2.89f},.294f,grey,7);
            m.cone({x,y,2.89f},{x,y,3.216f},.314f,.054f,cream,7);
            for(int d:{-1,1}) {
                V end{x,y+11.85f*d,.57f};
                m.block((end+V(x,y,.57f))*.5f,{.963f,11.86f,.392f},slab);
                if(j==26 || s.chance(.181f))continue;
                auto f=m.place(spin({x+3.01f,y+d*8.94f,.027f},s.around(.049f)+(d>0?0:pi)));
                float length=s.range(9.8f,14.68f);
                Mat hull=s.chance(.84f)?tint(cream,s.range(.85f,1.06f)):navy;
                m.oval(up*.416f,{1.908f,length*.5f,1.047f},hull,12,6,.732f);
                m.block({0,-.622f,1.63f},{2.889f,length*.416f,.851f},cream);
                m.block({0,-.591f,1.72f},{2.91f,length*.38f,.352f},shade);
                // Colored covers, booms and occasional motor yachts break the line
                // of identical white cabins along each finger of the dock.
                Mat cover=mat(s.choose<U>({0x1e3359,0x325580,0x325580,0x21434b,
                                          0xe2ded0,0xf6f3e7,0x913d3b}),Sail);
                m.bevel({0,-length*.279f,2.128f},{2.79f,1.831f,.413f},.192f,cover,2);
                for(int side:{-1,1}) {
                    m.pipe({1.497f*side,-.986f,1.23f},{1.497f*side,-.986f,2.188f},.028f,aluminum,6);
                    m.pipe({1.497f*side,-length*.328f,1.469f},{1.27f*side,-length*.318f,2.232f},.031f,aluminum,6);
                }
                if(s.chance(.288f)){
                    m.bevel({0,0,2.62f},{2.707f,length*.256f,1.12f},.247f,shade);
                    m.bevel({0,0,3.219f},{2.985f,length*.291f,.214f},.099f,cream);
                    m.pipe(up*3.319f,up*4.213f,.067f,metal,7);
                    m.oval(up*4.128f,{.321f,.252f,.25f},cream,9,4);
                    continue;
                }
                float h=length*s.range(1.047f,1.43f);
                V tip{0,.818f,h};
                m.cone({0,.818f,2.019f},tip,.108f,.054f,s.chance(.189f)?grey:cream,7);
                m.pipe({0,.816f,3.178f},{0,-length*.349f,3.416f},.171f,cover,7);
                if(s.chance(.268f)) {
                    V top=tip-up*s.range(.867f,2.324f),bottom{0,length*.436f,1.786f};
                    m.cone(bottom,top,.166f,.095f,cream,8);
                    m.pipe(bottom,mix(bottom,top,s.range(.187f,.328f)),.17f,cover,8);
                }
                for(float z:{h*.48f,h*.76f})
                    m.pipe({-1.389f,.82f,z},{1.389f,.82f,z},.055f,metal,5);
                for(int d:{-1,1}){
                    m.pipe(tip,{1.7f*d,.141f,1.046f},.009f,metal,4,false);
                    m.pipe(tip,{0,d*length*.476f,1.066f},.013f,aluminum,4,false);
                }
                m.pipe(tip,tip+up*.611f,.018f,metal,4);
                if(s.chance(.167f)){
                    V knot=tip-up*s.range(.518f,3.1f);
                    m.triangle(knot,knot-up*.513f,knot+east*1.349f-up*.472f,cover);
                }
            }
        }
    }
}
void harborOffice(Mesh &m){
    // The yacht club sits south of the playground, well beyond the open lawn.
    auto f=m.place(spin({23.781f,-431.32f,quay},.098f).local(scaled({},V(1,.573f,1))));
    m.block({0,0,3.656f},{11.563f,60.96f,7.312f},shade);
    m.block({0,0,1.326f},{11.854f,61.041f,2.652f},sand);
    for(int i=-10;i<10;i++){
        V p{5.998f,i*3.031f+1.53f,0};
        if(i%3!=0)m.block(p+up*1.557f,{.169f,2.971f,2.639f},shade);
        m.block(p+V(.102f,1.482f,1.631f),{.127f,.113f,3.262f},cream);
        m.block(p+V(-.12f,1.406f,5.554f),{.133f,.193f,4.086f},wood);
        m.block(p+V(-.147f,0,4.269f),{.162f,3.042f,.214f},wood);
        m.block(p+V(-.147f,0,6.719f),{.162f,3.042f,.221f},wood);
    }
    m.block({7.65f,0,3.37f},{3.638f,60.75f,.311f},slab);
    for(int i=-30;i<30;i++){
        m.pipe({9.414f,float(i),3.461f},{9.414f,float(i),4.546f},.031f,metal,6);
    }
    for(int j=0;j<=7;j++){
        V a{9.423f,-30.418f,3.568f+.138f*j};
        m.pipe(a,a+north*60.8f,j==7?.063f:.014f,j==7?wood:metal,7);
    }
    m.block({9.494f,0,3.403f},{.227f,14.247f,.736f},green);
    lettering(m,{9.623f,0,3.4f},north,up,"SOUTH BEACH YACHT CLUB",.418f,cream);
    for(float y:{-14.f,11.f,21.f}){
        V p{7.729f,y,3.54f};
        m.pipe(p,p+up*.733f,.078f,metal,7);
        m.pipe(p+up*.681f,p+up*.762f,.708f,wood,15);
        for(int side:{-1,1})
            m.block(p+V(0,side*1.19f,.263f),{.548f,.58f,.461f},cream);
    }
    m.block({0,0,3.41f},{15.296f,61.073f,.428f},curb);
    m.beam({-8.03f,0,7.372f},{8.116f,0,9.88f},63.01f,.419f,roof);
    for(int i=-10;i<=10;i++){
        float y=i*3.011f;
        for(int d:{-1,1}) {
            float x=d*6.641f;
            m.pipe({x,y,0},{x,y,8.513f+1.07f*d},.112f,metal,7);
            m.block({5.841f*d,y,5.413f},{.107f,.146f,4.092f},aluminum);
        }
        m.beam({-7.821f,y,7.165f},{7.881f,y,9.611f},.167f,.293f,metal);
        if(i==10)break;
        auto bow=[](float y){return V(-7.411f+.00142f*y*y,y,3.673f);};
        for(int j=0;j<18;j++) {
            V p=up*(.216f*j);
            m.beam(p+bow(y),p+bow(y+3.011f),.118f,.154f,tint(wood,.943f+.119f*sinf(6.711f*j)));
        }
    }
}
// The grass terminates in a band of native grasses and flowering plants.
// Construct each clump once so the highlights resolve into separate blades.
void garden(World &world) {
    Seed rng(73924);
    U species[7];
    for(int k=0;k<7;k++) {
        U id=species[k]=world.create();
        Mesh &plant=world.parts[id];
        for(int j=0;j<67;j++) {
            V out=rng.circle();
            V base=out*rng.range(.006f,.109f);
            float reach=rng.range(.104f,.361f);
            float rise=rng.range(.239f,.652f);
            V tip=base+reach*out+up*(rise-.5f*reach);
            V high=base+.24f*reach*out+up*(rise+.14f);
            V side=cross(up,out)*rng.range(.009f,.026f);
            Mat blade=tint(mat(k%2?0x537443:0x889251,Ornamental),rng.range(.69f,1.126f));
            plant.patch(2,5,blade,[&](float u,float v){
                return bezier(base,high,tip,v)+(2*u-1)*(1-v*v)*side
                    +out*(.006f*(1-abs(2*u-1)));
            });
        }
        for(int j=0;j<k%4;j++) {
            V head=rng.circle()*.14f+up*rng.range(.542f,.76f);
            plant.pipe({},head,.004f,mat(0x607632,Ornamental),4);
            for(int i=0;i<17;i++){
                V bud=rng.circle()*.049f+up*rng.range(-.039f,.061f);
                plant.oval(head+bud,{.019f,.018f,.034f},mat(k>3?0x8481ca:0xd5c69e,Foliage),5,3);
            }
        }
    }
    Mesh &m=world.set();
    for(float x:{-69.17f,-54.85f,-40.53f}) {
        V p{x,harborLawnEnd+.961f,harborLawnTop};
        m.block(p,{11.792f,1.149f,.049f},mat(0x654126,Earth));
        for(int i=0;i<65;i++){
            V root=p+V(rng.around(5.74f),rng.around(.426f),.02f);
            world.use(species[rng.index(7)],scaled(root,V(rng.range(.59f,1.36f))));
        }
    }
    for(float x:{-74.88f,-63.18f,-43.94f,-32.28f}){
        V p{x,harborLawnEnd-1.19f,quay};
        auto turn=m.place(spin(p,pi));
        promenadeLight(m,{},x>-70.f);
    }
    m.block({-53.f,harborLawnEnd,quay+.006f},{50.61f,.19f,.227f},curb);
    for(float x:{-66.39f,-46.33f,-38.72f}) {
        trashCan(m,{x,-451.82f,quay},false);
        trashCan(m,{x+.831f,-451.82f,quay},true);
    }
    for(int i=0;i<9;i++){
        float y=harborLawnEnd-3.21f-i*3.781f;
        m.plane({-55.3f,y,quay-.021f},east*59.f,north*.019f,mat(0x67635b,Groundcover));
    }
}

// Harbor access lane on the continuation of Second. The crosswalk stays
// level with the promenade, with the road dropping away beyond its edge.
void serviceLane(Mesh &m){
    auto frame=m.place(kingFront());
    Mat road=mat(0x807f79,Bitumen), line=mat(0xe8e5d7,Striping);
    Mat iron=mat(0x222b2a,CarTrim), red=mat(0xab3828,Aggregate);
    constexpr float lane=-10.623f;
    constexpr float end=60.978f, crossing=3.271f-gateSetback;
    m.plane({lane,.5f*(end-gateSetback),.005f},east*10.972f,north*(end+gateSetback),road);
    m.plane({lane,crossing+2.679f,.007f},east*10.966f,north*.137f,line);
    for(int i=-5;i<=5;i++){
        float x=lane+1.008f*i;
        m.plane({x,crossing,.008f},east*.563f,north*4.736f,line);
    }
    for(int d:{-1,1}){
        float x=lane+5.569f*d;
        float start=crossing+4.874f;
        m.block({x,.5f*(61.1f+start),.059f},{.193f,61.1f-start,.122f},d<0?curb:red);
        for(int i=0;i<26;i++){
            float y=-3.27f+2.44f*i;
            m.plane({x+2.47f*d,y,.006f},east*4.73f,north*.0123f,grey);
        }
        for(int j=0;j<4;j++){
            V p{x-d*.44f,crossing+4.249f+1.383f*j,.006f};
            m.lathe(p,{{.134f,0},{.13f,.034f},{.071f,.084f},{.069f,.919f},{.001f,.936f}},iron,10);
            m.pipe(p+up*.711f,p+up*.819f,.072f,sand,10);
        }
    }
    m.bevel({lane+4.864f,crossing+3.821f,.027f},{1.31f,.709f,.052f},.022f,mat(0xe1ae42,WarningTile));
    lettering(m,{lane,4.83f,.008f},-east,-north,"STOP",1.884f,line,1.64f,.497f,2.85f);
    // The service lane terminates at the waterfront.
    {
        auto post=m.place(spin({-4.408f,-1.553f,0},-1.36f));
        m.pipe({},up*3.046f,.039f,metal,10);
        V center=up*2.724f;
        {
            auto mount=m.place(turn(center,north,pi*.25f));
            m.bevel({0,-.039f,0},{.853f,.043f,.853f},.021f,aluminum);
            m.bevel({0,-.067f,0},{.839f,.019f,.839f},.009f,iron);
            m.bevel({0,-.077f,0},{.794f,.019f,.794f},.009f,mat(0xe6a526,Enamel));
        }
        for(int d:{-1,1}){
            lettering(m,center+V(0,-.09f,.084f*d),east,up,d>0?"DEAD":"END",.119f,iron,1.936f,.896f);
            m.pipe(center+up*(.427f*d)-north*.08f,center+up*(.427f*d)-north*.096f,.012f,metal,7);
        }
    }
    // Black welded picket fence and low harbor service buildings.
    for(int j=0;j<29;j++){
        V post{-21.24f-j*2.388f,1.278f,.023f};
        m.pipe(post,post+up*2.21f,.055f,iron,8);
        for(float h:{.212f,1.824f,1.994f})m.beam(post+up*h,post+up*h-east*2.387f,.057f,.066f,iron);
        for(int k=1;k<17;k++){
            V foot=post-east*(k*.14f)+up*.089f;
            m.block(foot+up*1.006f,{.024f,.021f,2.014f},iron);
            m.cone(foot+up*2,foot+up*2.088f,.025f,.001f,iron,4);
        }
    }
    for(int j=0;j<3;j++){
        V p{-27.781f-15.21f*j,12.8f+3.41f*j,.052f};
        float h=j==0?3.571f:4.341f;
        m.block(p+up*(h*.5f),{13.09f,11.37f,h},mat(0xb4ab98,Limewash));
        m.block(p+up*h,{13.42f,11.721f,.17f},grey);
        for(int k=-1;k<2;k++){
            V entry=p+east*(3.948f*k)-north*5.741f;
            m.block(entry+up*1.378f,{3.14f,.107f,2.751f},j==0?green:shade);
            for(int r=1;r<15;r++)
                m.block(entry+V(0,-.069f,r*.181f),{3.18f,.029f,.029f},grey);
        }
    }
    // Temporary barriers in front of the harbor fence. Sections have
    // two curved upper corners, projecting feet and offset hook joints.
    for(int i=0;i<5;i++) {
        auto section=m.place(spin({-20.97f-2.356f*i,-1.922f+.049f*i,0},-.032f+.028f*sinf(i)));
        for(int d:{-1,1}){
            V leg{d*1.15f,0,0};
            m.pipe(leg+up*.13f,leg+up*.954f,.019f,metal,8);
            m.bend(leg+up*.954f,leg+up*1.087f,leg+up*1.087f-east*(.131f*d),.019f,metal,6,8);
            V foot{d*.854f,0,.027f};
            m.pipe(foot-north*.316f,foot+north*.316f,.022f,metal,8);
            m.pipe(foot,foot+up*.223f,.019f,metal,8);
        }
        m.pipe({-1.019f,0,1.087f},{1.019f,0,1.087f},.019f,metal,8);
        m.pipe({-1.15f,0,.238f},{1.15f,0,.238f},.017f,metal,8);
        for(int j=-8;j<=8;j++)
            m.pipe({.13f*j,0,.231f},{.13f*j,0,1.087f},.011f,aluminum,6);
    }
    for(V p:{V(-15.18f,7.38f,.009f),V(-12.76f,8.19f,.009f),V(-12.773f,11.721f,.009f),
             V(-15.394f,17.778f,.009f),V(-6.681f,12.15f,.009f)}) {
        m.bevel(p+up*.027f,{.423f,.434f,.053f},.017f,iron);
        m.cone(p+up*.042f,p+up*.746f,.173f,.032f,mat(0xdc481d,Enamel),16);
        m.cone(p+up*.419f,p+up*.557f,.102f,.074f,cream,16);
        m.cone(p+up*.273f,p+up*.339f,.130f,.117f,cream,16);
    }
    // At the corner three blue blades point down Second toward the docks.
    auto sign=m.place(spin({-19.918f,crossing+4.61f,0},-1.19f));
    for(int d:{-1,1})m.pipe({d*.843f,0,0},{d*.843f,0,4.131f},.046f,aluminum,12);
    const char *titles[]={"SOUTH BEACH","SEALS PLAZA","CHINA BASIN"};
    const char *places[]={"HARBOR","MARINA GATE","FERRY LANDING"};
    for(int i=0;i<3;i++){
        V p{0,0,1.285f+i*.993f};
        m.block(p,{1.72f,.084f,.94f},aluminum);
        m.bevel(p-north*.04f,{1.556f,.037f,.867f},.012f,mat(0x214879,Enamel));
        lettering(m,p+V(0,-.079f,.247f),east,up,titles[i],.094f,cream,1.62f,.983f);
        lettering(m,p+V(0,-.079f,.048f),east,up,places[i],.118f,cream,1.78f,.859f);
        V head=p+V(.233f,-.079f,-.214f);
        m.block(head-east*.268f,{.41f,.013f,.043f},cream);
        m.triangle(head,head-east*.187f+up*.107f,head-east*.187f-up*.107f,cream);
    }
}

// Sea Change. Four raking steel plates support the open stainless band.
// Overall scale follows the Arts Commission dimensions, 60 by 30 feet.
void seaChange(Mesh &m) {
    auto site=m.place(spin(pier40::sculpture,-.087f));
    const Mat red=mat(0xe53c36,MarinePaint),side=mat(0xb4242a,Enamel);
    const Mat stainless=mat(0xcabfa8,Galvanized),edge=mat(0x95877a,Galvanized);
    for(int i=0;i<4;i++){
        auto leg=m.place(spin({},i*pi*.5f));
        auto corner=[](float z,float d) {
            float halfWidth=mix(3.179f,.393f,z/15.246f);
            return V(halfWidth+.303f*d,halfWidth-.303f*d,z);
        };
        for(auto [lo,hi]:vector<pair<float,float>>{{0,1.537f},{1.537f,7.033f},{7.033f,15.246f}}) {
            float angle=hi<2?0:.533f;
            Mat steel=lo>1 && lo<2?stainless:red;
            V a=corner(lo,-1),b=corner(lo,1);
            V c=corner(hi+angle,1),d=corner(hi,-1);
            if(lo>7)b=corner(lo+angle,1);
            m.polygon({a,b,c,d},{.049f,.049f,0},lo>1 && lo<2?edge:side,steel);
            m.beam((a+b)*.5f,(c+d)*.5f,.089f,.35f,steel,unit(east+north));
            for(float u:{.035f,.965f})m.beam(mix(a,b,u),mix(d,c,u),.064f,.091f,steel);
        }
        m.beam({.391f,.391f,15.3f},{.153f,.153f,15.973f},.358f,.37f,red);
        V out=bearing(pi*.25f);
        m.beam(out*1.131f+up*13.123f,out*3.589f+up*13.123f,.186f,.239f,side);
        m.pipe(out*3.529f+up*13.091f,out*3.529f+up*14.583f,.037f,edge,7);
    }
    m.lathe({},{{3.57f,12.781f},{3.674f,12.781f},{3.674f,13.693f},
                {3.577f,13.716f},{3.577f,12.781f}},stainless,112);
    for(float h:{12.81f,13.697f})m.ring(up*h,up,3.642f,.049f,edge,96,6);
    // Thin stays between the stanchions catch the light above the rim.
    for(int i=0;i<4;i++){
        V a=bearing(pi*.25f+i*pi*.5f)*3.529f+up*14.542f;
        V b=bearing(pi*.25f+(i+1)*pi*.5f)*3.529f+up*14.542f;
        m.bend(a,(a+b)*.5f-up*1.325f,b,.014f,edge,14,5);
        m.ball(a,.053f,stainless,7);
    }
    // The smaller bands turn with the wind vane above the main ring.
    m.lathe({},{{.481f,13.461f},{.863f,13.859f},{.879f,15.397f},
                {.531f,16.379f},{.309f,16.53f},{0,16.53f}},red,32,true);
    m.pipe(up*15.12f,up*17.04f,.108f,side);
    m.lathe({},{{1.317f,14.758f},{1.397f,14.758f},{1.397f,14.995f},
                {1.311f,14.995f},{1.317f,14.758f}},stainless,64);
    m.lathe({},{{1.319f,16.189f},{1.579f,16.189f},{1.579f,16.638f},
                {1.319f,16.638f},{1.319f,16.189f}},side,64);
    for(int i=0;i<4;i++){
        V arm=bearing(i*pi*.5f+.344f);
        m.beam(arm*.681f+up*14.89f,arm*1.356f+up*14.89f,.117f,.139f,side);
        m.beam(arm*.21f+up*16.083f,arm*1.481f+up*16.329f,.169f,.163f,red);
        V foot=arm*3.629f;
        m.pipe(foot+up*13.491f,foot+up*14.213f,.029f,stainless,7);
        m.beam(foot+up*13.781f,foot+up*14.296f,.057f,.08f,edge);
    }
    auto vane=m.place(spin(up*16.7f,-.614f));
    m.beam({-2.247f,0,.709f},{2.316f,0,.709f},.178f,.153f,red);
    m.beam({0,0,0},{0,0,.695f},.158f,.263f,side);
    m.polygon({{-2.062f,-.045f,.64f},{-1.388f,-.045f,.64f},
               {-1.748f,-.045f,-1.621f},{-2.364f,-.045f,-.733f}},north*.092f,side,red);
    m.polygon({{-.584f,-.058f,-1.381f},{1.787f,-.058f,.646f},{2.345f,-.058f,.635f},
               {1.468f,-.058f,-.972f}},north*.119f,side,red);
    m.beam({-1.89f,0,.71f},{1.6f,0,.71f},.153f,.084f,side);
    m.beam({-2.04f,0,.721f},{2.316f,0,1.529f},.092f,.17f,red);
    m.beam({1.496f,0,.632f},{2.289f,0,1.518f},.067f,.081f,side);
}

// The low service enclosure and playground are set into the far end
// of the lawn. Keep the sight lines over the fence open to the harbor.
void southBeachPlayground(Mesh &m) {
    const Mat fence=mat(0x526463,Galvanized), wall=mat(0xb0ab9c,Aggregate);
    const Mat pad=mat(0x797565,Bitumen), green=mat(0x386652,Enamel);
    auto site=m.place(spin({8.19f,-380.24f,harborLawnTop},.112f));
    m.bevel({0,0,.009f},{26.12f,18.07f,.033f},.013f,curb);
    m.bevel({0,0,.032f},{23.68f,17.413f,.029f},.011f,pad);
    for(int n=0;n<4;n++){
        auto side=m.place(spin({},n*pi*.5f));
        float half=n%2?8.832f:12.922f;
        float offset=n%2?12.922f:8.832f;
        int bays=n%2?8:12;
        for(int i=0;i<bays;i++) {
            V p{-half+2*half*i/bays,offset,0};
            float width=2*half/bays;
            m.pipe(p,p+up*1.33f,.042f,fence,7);
            m.ball(p+up*1.328f,.046f,fence,6);
            if((n==1 || n==3) && i==4)continue;
            for(float h:{.164f,1.161f,1.267f})
                m.beam(p+up*h,p+east*width+up*h,.044f,.042f,fence);
            for(int j=1;j<18;j++){
                V start=p+east*(width*j/18.f);
                m.pipe(start+up*.144f,start+up*1.262f,.014f,fence,5,false);
            }
        }
    }
    for(int i=0;i<7;i++){
        V c{6.497f+i*1.071f,10.664f,0};
        m.bevel(c+up*1.18f,{1.063f,3.34f,2.36f},.021f,wall);
        m.bevel(c+up*2.35f,{1.069f,3.429f,.115f},.013f,metal);
        for(float h:{.4f,1.99f})
            for(int d:{-1,1})m.ball(c+V(.39f*d,1.669f,h),.016f,fence,6);
    }
    for(int i:{-1,1}) {
        V p{2.991f*i,-1.769f*i,0};
        m.bevel(p+up*1.529f,{2.429f,2.416f,.165f},.036f,green);
        for(int d:{-1,1})for(int j:{-1,1}){
            V foot=p+V(1.121f*d,1.121f*j,0);
            m.pipe(foot,foot+up*3.412f,.071f,metal,8);
            m.pipe(foot+up*2.362f,foot+up*2.719f,.084f,sand,8);
        }
        m.cone(p+up*3.376f,p+up*4.217f,2.197f,.126f,green,4);
        V slide=p+east*(1.197f*i)+up*1.58f;
        V landing=slide+east*(3.63f*i)-up*1.374f;
        m.beam(slide,landing,.831f,.12f,sand);
        for(int d:{-1,1})m.pipe(slide+north*(.407f*d),landing+north*(.407f*d),.102f,sand);
    }
    m.beam({-3,1.77f,1.53f},{3,-1.77f,1.53f},1.136f,.15f,green);
}

void southBeach(Mesh &m){
    using namespace pier40;
    Mat paver=mat(0x998d79,ApronPaver),stripe=mat(0xe3e0cd,Striping);
    Mat lawn=mat(0x748839,MownGrass);
    auto edge=[](float y,float setback,float z){
        return V{seaEdge(y)-setback,y,quay+z};
    };
    // Concrete seat edge, brick-paved public way and the raised strip
    // of grass between the harbor and the yacht club parking lot.
    for(int i=0;i<47;i++){
        float a=harborLawnEnd-3.2f*i,b=a-3.2f;
        V p=edge(a,0,.012f),q=edge(b,0,.012f);
        float width=mix(6.915f,9.11f,smooth(-476,-537,a));
        float second=mix(6.915f,9.11f,smooth(-476,-537,b));
        V r=p-east*width,s=q-east*second;
        m.face(p,q,s,r,tint(paver,1+.024f*sinf(4.331f*i)));
        m.beam(p+up*.003f,r+up*.003f,.046f,.014f,slab);
        m.beam(p-east*.856f,q-east*.856f,.663f,.018f,curb);
        m.beam(r+east*.313f,s+east*.313f,.343f,.022f,slab);
        if(i>=28)continue;
        m.bevel(.5f*(r+s)+up*.168f,{.463f,3.151f,.379f},.043f,curb,2);
        V low{29.168f,a,quay+.098f},high{29.168f,b,quay+.098f};
        m.face(r+up*.324f,s+up*.324f,high,low,lawn);
        if(i%5==3){
            auto site=m.place(spin((r+s)*.5f+east*.193f,.112f));
            for(int k=0;k<6;k++)
                m.bevel({.092f*k-.119f,0,.461f},{.082f,2.448f,.061f},.009f,wood);
            for(int d:{-1,1})
                m.block({.12f,.923f*d,.388f},{.531f,.124f,.133f},green);
        }
        if(i%6==1){
            V v=(r+s)*.5f+east*.638f;
            for(int d:{-1,1})
                m.pipe(v+east*(.36f*d),v+east*(.36f*d)+up*.751f,.032f,metal);
            m.pipe(v-east*.36f+up*.751f,v+east*.36f+up*.751f,.032f,metal);
        }
    }
    for(float y:{-453.64f,-488.53f,-521.922f,-544.953f,-571.22f}){
        V p=edge(y,1.122f,.016f);
        m.pipe(p,p+up*4.64f,.078f,metal);
        m.bevel(p+up*4.692f,{1.337f,.31f,.177f},.027f,grey);
        for(int d:{-1,1})
            m.oval(p+V(.538f*d,0,4.61f),{.232f,.152f,.118f},cream,8,4);
    }
    for(int i=0;i<7;i++){
        V p=dockEdge(-316.9f-36.94f*i);
        auto at=m.place(Frame(p));
        for(int d:{-1,1}){
            m.pipe({-.26f,d*1.381f,0},{-.26f,d*1.381f,2.726f},.067f,metal,9);
            m.block({-.279f,d*1.026f,1.159f},{.151f,.661f,2.182f},shade);
            m.block({-.337f,d*1.072f,1.471f},{.126f,.484f,.669f},cream);
            m.block({-.432f,d*1.13f,1.493f},{.074f,.24f,.197f},navy);
        }
        m.pipe({-.26f,-1.393f,2.701f},{-.26f,1.393f,2.701f},.067f,metal,8);
        m.bevel({-.308f,0,2.455f},{.146f,1.589f,.516f},.052f,navy,2);
        string gate="GATE ";
        gate+=char('A'+i);
        lettering(m,{-.397f,0,2.449f},-north,up,gate,.24f,cream);
        for(int k=-10;k<=10;k++)
            m.pipe({-.253f,k*.119f,.108f},{-.253f,k*.119f,2.16f},.021f,metal,5);
        for(float h:{.084f,.94f,2.181f})
            m.pipe({-.248f,-1.4f,h},{-.248f,1.4f,h},.041f,metal,7);
    }
    for(int side=0;side<3;side++){
        float y=-469.75f-side*16.56f;
        m.block({5.85f,y,quay-.012f},{46.36f,14.232f,.037f},mat(0x59585b,Bitumen));
        Seed rng(181234+side);
        for(int j=0;j<16;j++){
            float x=-14.58f+2.831f*j;
            m.plane({x-1.395f,y,quay+.013f},east*.106f,north*6.012f,stripe);
            if(rng.chance(.199f))continue;
            auto site=m.place(spin({x+rng.around(.06f),y,quay+.01f},
                                   (rng.chance(.67f)?pi:0)+rng.around(.062f)));
            motors::Car vehicle(rng.next(),true);
            vehicle.model(m,0,1);
        }
    }
    for(int k=0;k<13;k++){
        V p{28.62f,-466.74f-5.3f*k,quay};
        m.pipe(p,p+up*.924f,.054f,green,9);
        for(float z:{.47f,.912f})m.pipe(p+up*z,p+up*z-north*5.3f,.033f,green,7);
    }
    for(float y:{-457.28f,-508.11f,-536.27f}){
        trashCan(m,edge(y,7.942f,.074f),false);
    }
    for(int i=0;i<5;i++){
        float y=-397.118f-12.89f*i;
        V p=edge(y,9.73f,.06f);
        m.bevel(p+up*.251f,{2.846f,1.08f,.525f},.048f,slab,2);
        for(int j=-3;j<=3;j++){
            V bush=p+V(.343f*j,0,.638f+.063f*sinf(2*j));
            m.oval(bush,{.409f,.513f,.234f},mat(0x5f7028,Hedge),9,5);
        }
    }
}

void park(Mesh &m){
    using namespace pier40;
    m.block({16.16f,-204.41f,quay-2.163f},{16.73f,70.99f,4.287f},curb);
    m.block({15.62f,-204.41f,quay-.14f},{15.24f,70.99f,.267f},slab);
    waterfrontRail(m,{23.7f,-237.12f,quay},{23.7f,pierBack,quay},false);
    // Quay geometry on one side follows King. The marina on the other side
    // stays almost straight, so the paths pull apart as the road bends.
    constexpr float end=-491.14f;
    auto edgeOfRoad=[](float s){return roadPoint(5.035f,s,quay-.011f);};
    const Mat pavers=mat(0x8b7f6b,ApronPaver), walk=mat(0xa89982,Aggregate);
    constexpr int strips=216;
    for(int i=0;i<strips;i++){
        float a=mix(grassStart,end,i/float(strips)),b=mix(grassStart,end,(i+1)/float(strips));
        V p=edgeOfRoad(a),q=edgeOfRoad(b);
        V r=dockEdge(p.y),s=dockEdge(q.y);
        m.face(p,q,s,r,slab);
        m.face(r,s,s-up*4.89f,r-up*4.89f,curb);
        if(i%6==0)m.cone(r-up*4.291f,r-up*.129f,.264f,.308f,curb,9);
        if(q.y<harborLawnEnd)continue;
        V l=roadPoint(plantingWidth(a),a,harborLawnTop);
        V k=roadPoint(plantingWidth(b),b,harborLawnTop);
        V ea{lawnEdge(l.y),l.y,harborLawnTop},eb{lawnEdge(k.y),k.y,harborLawnTop};
        if(ea.x<=l.x)ea=l+east*.061f;
        m.face(l,k,eb,ea,turf);
        m.beam(l-up*.044f,k-up*.044f,.11f,.10f,curb);
        float dropA=mix(.045f,.033f,smooth(grassStart,grassStart-3,a));
        float dropB=mix(.045f,.033f,smooth(grassStart,grassStart-3,b));
        V pa=ea-up*dropA,pb=eb-up*dropB;
        m.face(pa,pb,s+up*.008f,r+up*.008f,pavers);
        // Thin reveal at the regular tooling joints in the cast curb.
        auto strip=[&](float x0,float x1){
            auto surface=[](V start,V stop,float offset){
                return mix(start,stop+up*.008f,offset/(stop.x-start.x))+up*.0017f;
            };
            V a=surface(pa,r,x0),b=surface(pb,s,x0);
            V c=surface(pa,r,x1),d=surface(pb,s,x1);
            V e=mix(a,b,.992f),f=mix(c,d,.992f);
            m.face(a,e,f,c,walk);
            m.face(e,b,d,f,tint(curb,.531f));
        };
        strip(-.009f,.391f);
        strip(4.165f,4.635f);
        m.beam(ea-up*.055f,eb-up*.055f,.092f,.107f,curb);
    }
    // Silver parapet caps, rounded concrete stanchions and two bright
    // metal rails run up to the two sides of each marina gate.
    for(int dock=0;dock<9;dock++) {
        float gate=-316.9f-36.94f*dock;
        float begin=dock?gate+35.093f:-293.837f;
        float end=gate+1.852f;
        int bays=roundf((begin-end)/3.15f);
        for(int i=0;i<=bays;i++){
            V p=dockEdge(mix(begin,end,i/float(bays)))-east*.326f;
            m.bevel(p+up*.48f,{.274f,.434f,.956f},.062f,slab,2);
            m.oval(p+up*.931f,{.134f,.215f,.138f},slab,12,7);
            m.bevel(p+up*.071f,{.389f,.53f,.137f},.022f,curb);
            if(i==bays)continue;
            V q=dockEdge(mix(begin,end,(i+1.f)/bays))-east*.326f;
            m.beam(p+up*.079f,q+up*.079f,.331f,.169f,curb);
            for(float h:{.462f,.928f})m.pipe(p+up*h,q+up*h,.058f,aluminum,12);
        }
    }
    m.polygon({V(-113,-496,-.651f),V(seaEdge(-496),-496,-.651f),V(seaEdge(-421),-421,-.651f),
               V(-50.646f,-421,-.651f)},up*3.917f,curb,slab);
    m.polygon({V(-102,-581.18f,-.963f),V(seaEdge(-581.18f),-581.18f,-.963f),
               V(seaEdge(-495),-495,-.963f),V(-102,-495,-.963f)},up*4.29f,curb,slab);
    m.face({-7,-581.1f,quay-.026f},{58.195f,-581.1f,quay-.026f},
           {53.379f,-631.265f,quay-.026f},{-11.54f,-641.28f,quay-.026f},slab);
    southBeach(m);
    for(float y=-442.1f;y>-681.f;y-=8.37f) {
        V a=roadPoint(9.86f,y,quay-.023f),b=roadPoint(9.86f,y-8.37f,quay-.023f);
        m.face(a,b,b+roadFrame(y).x*76,a+roadFrame(y).x*76,slab);
    }
}
}
void harbor(World &world) {
    garden(world);
    Mesh &m=world.set();
    park(m);
    serviceLane(m);
    seaChange(m);
    southBeachPlayground(m);
    pierForty(world);
    javaHouse(m);
    marina(m);
    harborOffice(m);
}
