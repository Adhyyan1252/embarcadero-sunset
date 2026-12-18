#include "northern.hpp"
#include "vehicles.hpp"

namespace port {
namespace {
const Mat blue=mat(0x144898,Enamel),aqua=mat(0x279daa,Enamel);
const Mat cherry=mat(0x913623,PaintedSiding),pearl=mat(0xe6e6dc,PaintedSiding);
const Mat cedar=mat(0x976239,Timber),grey=mat(0x626164,PaintedSiding);
const Mat claret=mat(0x872d24,Enamel),wax=mat(0xfce5a5,Enamel);

void parapet(Mesh &m,V p,float w,Mat post,Mat strip){
    auto frame=m.place(Frame(p));
    m.bevel(up*1.143f,{w,.161f,.083f},.018f,strip);
    m.block(up*.132f,{w,.11f,.071f},post);
    int n=int(w/.139f);
    for(int j=0;j<=n;j++){
        float x=w*(j/float(n)-.5f);
        V q{x,0,.612f};
        float thick=j%14==0?.095f:.035f;
        m.block(q,{thick,thick,1.073f},post);
    }
}
void glazedBand(Mesh &m,V origin,float w,float h,Mat trim,Seed &s){
    auto f=m.place(Frame(origin));
    int n=max(2,int(w/1.899f));
    for(int i=0;i<n;i++){
        float x=w*((i+.5f)/n-.5f);
        Mat glass=tint(seaglass,s.range(.758f,1.374f));
        V p{x,0,h/2};
        m.block(p,{w/n,.128f,h},glass);
        m.block(p-V(w/n*.5f,.163f,0),{.147f,.293f,h+.128f},trim);
        m.block(p-V(0,.136f,0),{.059f,.113f,h},trim);
    }
    for(float z:{h,h*.741f,.02f})m.block({0,-.151f,z},{w,.201f,.118f},trim);
}
void gable(Mesh &m,V p,float w,float length,float rise,Mat trim,Mat roof){
    auto local=m.place(Frame(p));
    V tip=up*rise;
    m.triangle(-east*w*.5f,east*w*.5f,tip,trim);
    for(int side:{-1,1}){
        V sideEdge=east*(side*w*.521f);
        m.plane((sideEdge+tip+north*(length-1.38f))*.5f,sideEdge-tip,north*length,roof);
        m.beam(sideEdge-north*.743f,tip-north*.743f,.208f,.269f,trim,north);
        for(float depth=-.577f;depth<length-.583f;depth+=.758f){
            m.beam(sideEdge+north*depth,tip+north*depth,.041f,.059f,roof,north);
        }
    }
}
void hangingSign(Mesh &m,V p,const string &name,Mat color,float width){
    m.bevel(p,{width,.227f,1.036f},.102f,color);
    m.block(p-north*.121f,{width-.148f,.033f,.918f},wax);
    m.block(p-north*.142f,{width-.201f,.041f,.873f},color);
    float h=min(.543f,width/(name.length()*1.258f));
    lettering(m,p-north*.184f,east,up,name,h,cream,1.353f,.881f,2.92f,.026f);
    for(int d:{-1,1}){
        V a=p+east*(d*width*.388f);
        m.pipe(a,a+up*.891f,.029f,ink,7);
        m.beam(a+up*.862f,a+up*.862f+north*1.241f,.067f,.067f,ink);
        m.pipe(a+up*.74f,a+V(0,-.359f,.798f),.026f,iron);
        m.cone(a+V(0,-.357f,.799f),a+V(0,-.332f,.679f),.041f,.13f,iron);
    }
}

void aquariumBuilding(Mesh &m,Seed &s){
    auto f=m.place(frontage(aquarium,22.413f));
    m.block({0,20.53f,5.144f},{36.16f,40,10.493f},pearl);
    m.block({0,0,2.34f},{36.32f,2.113f,4.684f},mat(0x2664a0,PaintedSiding));
    m.block({0,-1.138f,5.208f},{36.77f,4.798f,.737f},salt);
    m.block({0,.61f,10.351f},{37.09f,2.199f,.591f},steel);
    for(int d:{-1,1}){
        V p{d*18.386f,19.7f,5.21f};
        m.block(p,{4.742f,43.467f,.625f},salt);
        auto flank=m.place(spin({d*20.664f,19.592f,5.486f},d*pi*.5f));
        parapet(m,{},43,blue,cedar);
        glazedBand(m,{0,2.34f,.5f},39.142f,3.38f,pearl,s);
        canvas(m,{0,2.381f,4.277f},38.913f,2.71f,mat(0x42a8ab,Fabric));
    }
    // Painted underwater panels, with darting schools of fish.
    for(int j=-3;j<=3;j++){
        auto local=m.place(Frame({j*4.738f,-1.111f,1.815f}));
        m.bevel({},{4.591f,.122f,2.88f},.044f,cream);
        m.block({0,-.071f,0},{4.47f,.023f,2.729f},mat(j%2?0x1e6d8b:0x244a72,Enamel));
        for(int k=0;k<32;k++){
            V p{s.around(1.86f),-.101f-k*.0018f,s.around(1.117f)};
            float r=s.range(.036f,.181f);
            Mat tone=mat(s.choose<U>({0x75cde2,0x86bfcb,0xf69725,0xffd55a,0xdb6238,0x45839c}),Enamel);
            m.oval(p,{1.18f*r,.004f,.534f*r},tone,8,4);
            m.triangle(p-east*.841f*r,p-east*1.916f*r+up*r*.638f,p-east*1.643f*r-up*r*.638f,tone);
        }
        for(int k=0;k<14;k++){
            V p{s.around(2.08f),-.206f,-1.34f};
            m.triangle(p,p+east*.114f,p+V(s.around(.198f),0,s.range(.252f,.997f)),aqua);
        }
    }
    lettering(m,{0,-1.285f,3.922f},east,up,"AQUARIUM OF THE BAY",.812f,cream,1.189f,.813f,2.928f,.056f);
    parapet(m,{0,-3.489f,5.54f},36.64f,ink,cedar);
    glazedBand(m,{0,.507f,6.041f},26,3.64f,pearl,s);
    for(int d:{-1,1}){
        V p{d*15.911f,-2.461f,0};
        m.block(p+up*2.531f,{.581f,.771f,5.068f},salt);
        for(int j=0;j<32;j++){
            float y=j*.324f;
            m.block({d*20.665f,y,-.062f+.087f*j},{3.173f,.327f,.296f+.174f*j},salt);
        }
        for(int k:{-1,1})m.pipe({d*20.655f+k*1.534f,0,1.142f},
                                  {d*20.655f+k*1.534f,10.24f,6.566f},.041f,blue);
    }
    // Arched blue ticket kiosk in front of the entry.
    auto booth=m.place(spin({-9.11f,-6.618f,0},-.287f));
    m.block(up*1.439f,{6.587f,3.081f,2.878f},pearl);
    glazedBand(m,{0,-1.618f,.971f},6.133f,1.536f,blue,s);
    m.bevel({0,-1.57f,.945f},{6.451f,.626f,.118f},.017f,steel);
    m.patch(1,22,mat(0x1646a3,Fabric),[](float u,float v){
        return V(7.191f*(u-.5f),2.36f*cosf(v*pi)-.29f,2.591f+1.553f*sinf(pi*v));
    });
    m.block({0,-2.716f,2.719f},{7.191f,.26f,.817f},blue);
    lettering(m,{0,-2.87f,2.731f},east,up,"AQUARIUM OF THE BAY",.327f,cream,1.181f,.806f);
    for(int d:{-1,1}){
        auto side=m.place(spin({d*3.327f,0,0},d*.5f*pi));
        m.block({0,.03f,1.247f},{2.96f,.086f,2.432f},blue);
        m.block({0,-.021f,1.263f},{2.837f,.037f,2.31f},aqua);
        for(int j=-1;j<=1;j++){
            V p{j*.923f,-.051f,1.246f};
            m.block(p,{.861f,.116f,2.173f},cream);
            m.block(p-north*.063f,{.768f,.024f,2.063f},navy);
            for(int k=0;k<26;k++){
                V ray=p+V(s.around(.295f),-.079f,s.around(.886f));
                float a=s.range(.031f,.098f);
                Mat hue=s.choose<Mat>({red,lemon,blue,aqua,cream});
                m.oval(ray,{a,.008f,.774f*a},hue,8,4);
                m.triangle(ray,ray+V(a,-.003f,a*.46f),ray+V(a,0,-a*.514f),hue);
            }
        }
        m.pipe({0,0,2.977f},{0,-.074f,2.977f},.943f,blue,32);
        m.ring({0,-.086f,2.977f},north,.779f,.032f,cream,34);
        lettering(m,{0,-.102f,3.182f},east,up,"BAY",.348f,cream);
        lettering(m,{0,-.102f,2.853f},east,up,"AQUARIUM",.129f,cream);
    }
    for(int j=-1;j<=1;j++){
        V p{1.996f*j,-1.842f,1.9f};
        m.block(p,{1.126f,.047f,.234f},blue);
        lettering(m,p-north*.029f,east,up,"TICKETS",.127f,cream);
    }
}
void gallery(Mesh &m,Seed &s,int d,int j){
    const char *shops[]={"MAGNETRON","THE FUDGE HOUSE","SEA LIONS","BAYSIDE GIFTS","CHOWDERS","THE SPICE LAB",
                         "CABLE CAR STORE","TRISH'S DONUTS","LEFTY'S","BAY CRUISE","CRAB HOUSE","WATERFRONT"};
    auto local=m.place(spin({d*10.28f,10.079f+j*16.21f,0},-d*pi*.5f));
    float width=16.207f;
    Mat siding=s.choose<Mat>({cherry,pearl,grey,cedar,mat(0x537784,PaintedSiding)});
    Mat trim=(j+d)%3?cream:navy;
    Mat cloth=mat(s.choose<U>({0x91382c,0x23615b,0x21447e,0xc6a349,0x5d2f27}),Fabric);
    m.block({0,12.61f,4.608f},{width,16.26f,9.289f},siding);
    m.block({0,3.171f,4.526f},{width,7.784f,.612f},oak);
    m.block({0,3.61f,4.256f},{width,7.7f,.178f},trim);
    m.block({0,3.53f,6.871f},{width,2.421f,4.026f},siding);
    m.block({0,11.38f,9.367f},{width,18.97f,.42f},slate);
    glazedBand(m,{0,2.18f,5.53f},14.291f,2.448f,trim,s);
    parapet(m,{0,-.638f,4.808f},width,trim,oak);
    for(int i=-2;i<=2;i++){
        V p{i*3.98f,.041f,0};
        m.block(p+up*2.11f,{.324f,.318f,4.241f},oak);
        m.block(p+up*.458f,{.461f,.476f,.917f},ink);
        for(int k:{-1,1})m.beam(p+up*3.171f,p+V(k*.846f,0,4.041f),.196f,.197f,oak);
    }
    if(j%3==0)gable(m,{0,1.709f,9.36f},width,19,2.618f,siding,iron);
    for(int i:{-1,1}){
        shopfront(m,{i*3.979f,2.327f,0},7.792f,4.146f,trim,s,true);
        canvas(m,{i*3.979f,2.11f,3.462f},7.742f,1.581f,cloth,"",j%3?0:cream);
    }
    hangingSign(m,{0,-1.107f,4.136f},shops[j%6+(d==1?6:0)],j%2?claret:blue,7.346f);
}
void fountain(Mesh &m,V p){
    auto tub=m.place(Frame(p));
    m.lathe({},{{2.115f,0},{2.14f,.324f},{2.31f,.458f},{2.327f,.564f},
                {2.014f,.564f},{2.01f,.431f},{0,.43f}},salt,36);
    m.pipe(up*.428f,up*.451f,2.008f,mat(0x568f95,Glass),36);
    for(int j=0;j<7;j++){
        V a=bearing(tau*j/7);
        V last=a*1.741f+up*.426f;
        for(int i=1;i<=16;i++){
            float t=i/16.f;
            V next=a*(1.741f-1.57f*t)+up*(.43f+4.65f*t*(1-t));
            m.pipe(last,next,.029f,mat(0xa7c2c1,Glass),5);
            last=next;
        }
    }
}
void pierMarquee(Mesh &m){
    // Rounded ends, white keyline and the slab serifs of the blue entrance sign.
    for(int layer=0;layer<2;layer++){
        float radius=layer?.429f:.506f;
        float depth=layer?1.551f:1.649f;
        Mat color=layer?mat(0x115caa,Enamel):cream;
        float length=12.041f;
        auto corners=m.place(Frame({0,depth,10.346f}));
        m.block({},{length,.127f,1.392f+radius*2},color);
        for(float side:{-1.f,1.f}){
            m.block({side*.5f*(length+radius),0,0},{radius,.127f,1.392f},color);
            for(float d:{-1.f,1.f}){
                V p{side*length*.5f,0,d*.696f};
                m.pipe(p-north*.061f,p+north*.061f,radius,color,24);
            }
        }
    }
    const float anchors[]={-4.41f,-2.593f,-.941f,.879f,3.085f,4.692f};
    const char *name="PIER39";
    for(int i=0;i<6;i++){
        V pos{anchors[i],1.383f,10.346f};
        lettering(m,pos,east,up,string(1,name[i]),1.463f,cream,1.22f,1.093f,3.68f,.122f);
        if(i>=4)continue;
        float stem=i==1?0:i==2?-.522f:-.547f;
        for(float h:{-.77f,.77f}){
            m.bevel(pos+V(stem,.059f,h),{.571f,.123f,.111f},.014f,cream);
            if(i==2)m.block(pos+V(.557f,.059f,h*.879f),{.123f,.12f,.289f},cream);
        }
    }
}

void pierEntrance(World &world,Seed &s){
    Frame f=frontage(midway,30.62f);
    Mesh &m=world.set();
    auto lane=m.place(f);
    finger(m,77.4f,291.41f,-4.34f);
    for(int j=0;j<238;j++){
        m.block({0,j*.221f+5.75f,.014f},{22.51f,.216f,.057f},tint(mat(0x977557,Plank),s.range(.73f,1.196f)));
    }
    for(int d:{-1,1}){
        for(int j=0;j<6;j++)gallery(m,s,d,j);
        for(int j=0;j<13;j++){
            float y=102.34f+j*13.594f,h=s.range(7,12);
            m.block({d*20.3f,y,h/2},{22,13.54f,h},s.choose<Mat>({cedar,pearl,cherry,grey}));
            m.block({d*20.3f,y,h},{23,13.76f,.627f},slate);
        }
        // The two angled corner storefronts frame the pedestrian passage.
        Frame court=spin({d*22.17f,-6.364f,0},-d*.163f);
        auto wall=m.place(court);
        Mat wood=d==1?claret:cedar;
        m.block({0,7.839f,2.166f},{23.67f,5.96f,4.385f},wood);
        m.block({0,4.906f,4.459f},{24.022f,11.106f,.381f},wood);
        m.block({0,-.463f,4.09f},{24.06f,.479f,.766f},d==1?claret:wax);
        for(int j=-2;j<=2;j++)shopfront(m,{4.719f*j,2.613f,0},4.666f,3.958f,wood,s,j%2==0);
        for(int j=0;j<=6;j++){
            V p{j*3.933f-11.8f,0,0};
            m.block(p+up*2.122f,{.46f,.46f,4.264f},wood);
            m.block(p+up*.613f,{.584f,.547f,1.226f},ink);
            m.block(p+up*3.535f,{.571f,.628f,.23f},wax);
        }
        parapet(m,{0,-.511f,4.599f},23.671f,d==1?iron:oak,cedar);
        string sign=d==1?"SAN FRANCISCO":"ONLY IN SAN FRANCISCO";
        lettering(m,{0,-.746f,4.107f},east,up,sign,.469f,d==1?cream:oak,1.514f,.846f,3.107f,.039f);
        if(d==1){
            m.block({0,6.618f,6.947f},{23.842f,9.272f,4.812f},pearl);
            glazedBand(m,{0,1.718f,5.627f},22.12f,2.919f,claret,s);
            m.block({0,1.152f,9.34f},{24.363f,2.587f,.436f},salt);
            // The fascia projects over the red gallery, clear of the eaves.
            m.block({0,-.83f,9.899f},{16.842f,3.32f,2.788f},pearl);
            auto marquee=m.place(Frame({0,-4.211f,-.501f}));
            for(int j:{-1,1}){
                for(int i=0;i<11;i++){
                    m.block({j*(6.88f+i*.14f),1.633f,10.318f},{.081f,.3f,2.67f},cedar);
                }
                m.pipe({j*6.132f,1.619f,9.176f},{j*6.132f,1.619f,11.412f},.059f,wax,7);
            }
            pierMarquee(m);
            m.lathe({0,6.057f,11.531f},{{2.688f,0},{2.69f,2.066f},{1.929f,2.512f},{1.929f,3.292f},
                                     {2.095f,3.361f},{.11f,4.08f}},pearl,8);
            m.pipe({0,6.057f,13.798f},{0,6.057f,14.742f},2.051f,seaglass,8);
            for(int j=0;j<8;j++){
                V v=2.016f*bearing(j*pi*.25f);
                m.block(v+V(0,6.057f,14.269f),{.176f,.176f,.977f},cream);
            }
        }else {
            m.block({0,6.79f,6.54f},{23.38f,6.906f,3.912f},grey);
            glazedBand(m,{-.181f,3.254f,5.337f},22,2.544f,cream,s);
            gable(m,{0,3.03f,8.423f},23.9f,10.541f,1.837f,pearl,iron);
            hangingSign(m,{0,2.471f,8.469f},"EAGLE CAFE",navy,8.869f);
        }
        lampString(m,{-11.28f,0,3.687f},{11.28f,0,3.687f},30,.247f);
        for(int j:{-1,1})boxGarden(world,f.local(court).local(Frame({j*7.214f,-1.454f,0})),4.32f,true);
    }
    for(float y:{27.f,64.f}){
        m.block({0,y,4.48f},{22,4.62f,.568f},oak);
        parapet(m,{0,y-2.22f,4.68f},22,ink,cedar);
        hangingSign(m,{0,y-2.64f,4.298f},y<30?"WELCOME TO PIER 39":"CAROUSEL",blue,11.17f);
    }
    for(float y:{7.431f,11.59f,15.674f,20.081f,35.05f,39.127f,43.238f})
        lampString(m,{-11.08f,y,5.79f},{11.08f,y,5.79f},24,1.69f);
    fountain(m,{-2.8f,14.062f,.038f});
    for(int d:{-1,1}){
        V p{d*7.93f,-6.227f,0};
        boxGarden(world,f.local(Frame(p)),3.424f,true);
        promenadeLight(m,p+V(d*2.418f,0,0),false);
        m.bevel(p+V(d*1.913f,1.017f,1.279f),{1.386f,.136f,2.57f},.046f,navy);
        V face=p+V(d*1.913f,.933f,1.66f);
        lettering(m,face+up*.519f,east,up,"PIER 39",.149f,cream);
        for(int j=0;j<6;j++){
            V line=face-up*(j*.256f);
            m.block(line,{1.162f,.027f,.229f},j%2?blue:aqua);
            const char *names[]={"DINING","BAY TOURS","AQUARIUM","SHOPPING","SEA LIONS","RESTROOMS"};
            lettering(m,line-north*.024f,east,up,names[j],.09f,cream);
        }
        waterfront::menuBoard(m,p+V(-d*1.967f,-1.571f,0),"TOURS");
        for(int i=0;i<5;i++){
            V a{d*7.21f,2.236f+i*9.153f,.046f};
            trashCan(m,a,false);
            auto seat=m.place(spin(a+north*2.772f,d>0?-pi*.5f:pi*.5f));
            bench(m,{},2.194f);
        }
    }
    for(int j=-7;j<=7;j++)if(abs(j)>2)bollard(m,{2.476f*j,-12.37f,0},blue,.747f);
    for(int d:{-1,1}){
        // Ticket carts, sun umbrellas and racks of souvenirs.
        auto stall=m.place(spin({d*19.381f,-12.93f,0},-d*.269f));
        Mat color=d==1?blue:green;
        m.bevel(up*.556f,{3.217f,1.5f,1.037f},.036f,color);
        m.block(up*1.077f,{3.459f,1.669f,.12f},cream);
        lettering(m,{0,-.759f,.615f},east,up,d==1?"CRUISES":"TICKETS",.262f,wax);
        for(int k:{-1,1}){
            V pole{k*1.379f,-.34f,1.092f};
            m.pipe(pole,pole+up*1.421f,.039f,steel,7);
            for(int j=0;j<4;j++){
                V card{k*(.512f+.181f*j),-.62f,1.305f};
                m.block(card,{.173f,.067f,.324f},j%2?lemon:red);
                m.block(card-north*.042f,{.141f,.019f,.201f},j<2?blue:aqua);
            }
        }
        m.block({0,0,2.544f},{3.682f,1.941f,.249f},color);
        for(int j=0;j<14;j++){
            float x=j*.271f-1.9f;
            Mat cloth=j%2?cream:d==1?blue:red;
            m.plane({x+.136f,-.632f,2.797f},east*.271f,V(0,1.265f,.598f),cloth);
            m.plane({x+.136f,.632f,2.797f},east*.271f,V(0,1.265f,-.598f),cloth);
            m.block({x+.136f,-1.264f,2.383f},{.27f,.049f,.251f},cloth);
            m.pipe({x+.136f,-1.291f,2.264f},{x+.136f,-1.223f,2.264f},.135f,cloth,10);
        }
    }
}
void footbridge(Mesh &m){
    auto pier=m.place(frontage(3558.8f,0));
    m.block({0,-15.022f,5.97f},{4.54f,76.66f,.527f},mat(0x8e432c,Enamel));
    for(int d:{-1,1}){
        auto side=m.place(spin({d*2.134f,-15.022f,6.22f},d*pi*.5f));
        parapet(m,{},76.61f,iron,claret);
        m.block({0,0,-.254f},{76.719f,.301f,.784f},claret);
    }
    for(float x:{-41.36f,-17.39f,1.16f,17.78f}){
        m.pipe({0,x,-.174f},{0,x,5.72f},.663f,salt,18);
        m.bevel({0,x,5.623f},{4.347f,1.62f,.833f},.079f,coping);
    }
    for(int i=0;i<35;i++){
        V tread{3.724f,22.664f-i*.317f,6.17f-i*.175f};
        m.block(tread,{3.121f,.338f,.229f},coping);
        for(int d:{-1,1}){
            V p=tread+east*(1.481f*d);
            m.pipe(p,p+up*1.172f,.023f,iron);
            m.pipe(p+up*1.173f,p+V(0,-.317f,.998f),.049f,claret);
        }
    }
}
void ferryPlaza(World &world,Seed &s){
    Mesh &m=world.set();
    Frame f=frontage(3722.6f,22.46f);
    {
    auto court=m.place(f);
    finger(m,64.42f,64.43f,-5.924f);
    m.block({0,13.48f,.25f},{71.661f,34.16f,.581f},salt);
    m.block({0,15.65f,5.457f},{66.16f,26.13f,9.81f},pearl);
    m.block({0,13.49f,5.527f},{66.48f,27.177f,.671f},navy);
    m.block({0,1.154f,7.653f},{66.06f,2.091f,4.13f},grey);
    glazedBand(m,{0,-.016f,6.141f},64.85f,3.26f,cream,s);
    for(int j=-5;j<=5;j++)shopfront(m,{5.924f*j,.238f,.526f},5.813f,4.673f,navy,s,j%2);
    for(int d:{-1,1}){
        m.plane({0,13.047f+d*7.896f,10.756f},east*69.007f,V(0,d*15.947f,-2.328f),slate);
        m.block({0,13.047f+d*15.86f,9.585f},{69.534f,.31f,.303f},cream);
        for(int j=0;j<4;j++)m.block({d*14.47f,-4.366f+j*.371f,.078f*(j+1)},{25.55f,.39f,.151f*(j+1)},coping);
        m.block({d*15.48f,-.124f,5.624f},{29.94f,.329f,1.323f},cream);
        lettering(m,{d*15.48f,-.309f,5.594f},east,up,d==1?"PIER 41  MARINE TERMINAL":"BLUE AND GOLD FLEET",
                  .657f,blue,1.314f,.841f,3.454f,.033f);
        canvas(m,{d*16.281f,.06f,4.792f},16.186f,2.421f,d==1?navy:ink,d==1?"BAY CRUISES":"COUSINS MAINE LOBSTER");
        for(int j=0;j<3;j++){
            V p{d*(6.521f+7.38f*j),-7.13f,0};
            boxGarden(world,f.local(Frame(p)),4.38f,true);
            bench(m,p+V(1.737f,-3.774f,0),3.33f,false);
        }
    }
    for(int i=-5;i<=5;i++)if(i%2==0)promenadeLight(m,{i*6.99f,-5.18f,0},false);
    for(int d:{-1,1}){
        V p{6.84f*d,-2.93f,4.059f};
        m.pipe(p,p-north*.116f,1.073f,cream,36);
        m.pipe(p-north*.119f,p-north*.152f,.938f,mat(0xcf5821,Enamel),36);
        lettering(m,p-north*.162f,east,up,"41",.682f,cream,1.281f);
        m.pipe(p+up*.886f,p+up*1.81f,.061f,navy);
        auto flank=m.place(spin({d*33.544f,14.112f,.433f},d*pi*.5f));
        glazedBand(m,{0,.021f,5.77f},26.83f,3.298f,pearl,s);
        for(int j=-2;j<=2;j++){
            shopfront(m,{j*5.271f,0,0},5.2f,4.36f,grey,s,true);
            canvas(m,{j*5.271f,-.116f,4.456f},5.32f,2.713f,blue);
        }
    }
    m.block({0,-1.631f,4.89f},{10.827f,4.088f,.694f},navy);
    lettering(m,{0,-3.75f,4.87f},east,up,"FERRY TICKETS",.359f,cream,1.289f);
    for(int d:{-1,1}){
        m.block({d*4.46f,-3.442f,2.523f},{.392f,.376f,4.551f},navy);
        hangingSign(m,{d*27.447f,-.91f,3.49f},d>0?"GATE A":"GATE B",red,5.346f);
    }
    }
    // A strip of grass between the ferry apron and the pollarded trees.
    for(float y=3584;y<3672;y+=2){
        V a=roadPoint(9.21f,y,quay+.096f),b=roadPoint(9.21f,y+2,quay+.096f);
        V c=roadPoint(17.16f,y+2,quay+.096f),d=roadPoint(17.16f,y,quay+.096f);
        Mesh &lawn=m;
        lawn.face(a,b,c,d,mat(0x858d44,MownGrass));
        lawn.beam(a-up*.083f,b-up*.083f,.12f,.199f,salt);
        lawn.beam(d-up*.083f,c-up*.083f,.12f,.199f,salt);
    }
}
}
void pierMarket(World &world){
    Seed s(184320);
    Mesh &m=world.set();
    aquariumBuilding(m,s);
    pierEntrance(world,s);
    footbridge(m);
    ferryPlaza(world,s);
    for(float station:{3427.12f,3444.3f,3479.2f,3493.71f,3528.41f,3542.86f,3572.91f,3596.19f,3631.57f}){
        Frame f=frontage(station,station<3560?1.19f:18.84f);
        boxGarden(world,f,3.131f,true);
    }
    for(float station:{3443.8f,3452.9f,3462.6f,3472.3f,3481.9f,3491.6f,3501.3f,3511.f,3520.7f,3530.4f,3540.1f}){
        auto flag=m.place(frontage(station,1.684f));
        m.pipe({},up*6.661f,.059f,navy);
        m.pipe(up*5.968f,up*6.332f,.087f,brass);
        m.oval(up*6.618f,{.186f,.186f,.378f},wax);
        for(int d:{-1,1}){
            V upper{0,d*.861f,5.86f};
            m.pipe(up*5.86f,upper,.031f,ink);
            m.block({0,d*.468f,5.061f},{.016f,.79f,1.576f},d==1?aqua:blue);
            for(int side:{-1,1}){
                V p{.013f*side,d*.468f,5.15f};
                lettering(m,p,up*side,north,"PIER 39",.172f,cream);
            }
            m.block({0,d*.468f,4.376f},{.018f,.79f,.216f},claret);
        }
    }
    motors::deliveryTruck(m,frontage(3448.74f,27.f).local(spin({},pi-.294f)),true);
}
void midwayFlags(Mesh &m,float t){
    for(float y:{3449.f,3456.f,3464.f,3513.72f-17.3f,3532.f,3688.f,3756.f}){
        Frame f=frontage(y,y>3480&&y<3500?31.873f:y<3470?20.541f:y>3680?17.276f:23.64f);
        auto flag=m.place(f);
        float z=y<3470?9.161f:y>3480&&y<3500?19.11f:11.163f;
        m.cone({},up*z,.078f,.032f,steel,10);
        m.ball(up*z,.097f,brass);
        for(int j=0;j<13;j++){
            auto point=[&](float u,float v){
                float wave=sinf(11.416f*u-6.19f*t+y+.61f*v)+.33f*sinf(21*u-12.37f*t+y*.6f);
                return V(2.571f*u,u*.287f+u*.361f*wave,z-.083f-(j+v)*.111f-u*.228f+.119f*u*wave);
            };
            m.patch(16,1,j%2?cream:red,point);
            if(j<7)m.patch(8,1,navy,[&](float u,float v){return point(u*.392f,v)-north*.016f;});
        }
    }
}
}
