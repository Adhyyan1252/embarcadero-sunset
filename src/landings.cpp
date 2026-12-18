#include "northern.hpp"
#include "vehicles.hpp"

namespace port {
namespace {
void wildflower(Mesh &m,Seed &s,Mat petal){
    Mat leaf=mat(s.choose<U>({0x405b26,0x465c2f,0x607033,0x728338}),Foliage);
    for(int j=0;j<46;j++){
        V dir=s.circle(),side=cross(dir,up);
        V p=s.circle()*s.range(.03f,.35f);
        float h=s.range(.1f,.44f);
        V q=p+up*h+dir*s.range(.04f,.21f);
        m.triangle(p-side*.012f,p+side*.012f,q,leaf);
        for(int k=0;k<6;k++){
            V a=mix(p,q,s.range(.21f,.86f));
            V b=a+s.circle()*.126f+up*.062f;
            V mid=(a+b)/2+up*.016f;
            Mat face=tint(leaf,s.range(.764f,1.55f));
            m.face(a,mid-side*.031f,b,mid+side*.034f,face);
        }
        if(!s.chance(.54f))continue;
        for(int i=0;i<6;i++){
            V a=bearing(i*tau/6);
            V end=q+a*.043f+up*.016f;
            m.triangle(q,end-cross(a,up)*.021f,end+cross(a,up)*.021f,petal);
        }
        m.ball(q,.011f,lemon,5);
    }
}

void stool(Mesh &m,V p,float angle){
    auto f=m.place(spin(p,angle));
    for(int i:{-1,1}){
        for(int j:{-1,1}){
            V bottom{i*.19f,j*.17f,0};
            V top{i*.16f,j*.15f,.455f};
            m.pipe(bottom,top,.017f,iron,7);
            if(j>0)m.pipe(top,top+V(0,.066f,.417f),.017f,iron,7);
        }
    }
    for(int j=-2;j<=2;j++)m.bevel({0,.072f*j,.448f},{.396f,.068f,.023f},.004f,oak);
    for(int j=0;j<3;j++)m.block({0,.201f+j*.009f,.711f+j*.063f},{.363f,.021f,.059f},oak);
}
}
void cafeTable(Mesh &m,V p,int id){
    auto frame=m.place(Frame(p));
    m.pipe({},up*.723f,.042f,iron);
    m.pipe({},up*.038f,.237f,iron);
    m.pipe(up*.723f,up*.761f,.441f,cream,22);
    m.ring(up*.747f,up,.435f,.019f,steel);
    for(int d:{-1,1}){
        stool(m,{d*.736f,0,0},d*(-1.53f)+.124f*(id%4-1));
        m.pipe({d*.233f,.022f,.755f},{d*.233f,.022f,.881f},.045f,cream);
    }
    m.block({0,.263f,.812f},{.151f,.071f,.115f},steel);
    m.block({0,.264f,.862f},{.139f,.062f,.065f},cream);
    if(id%2)return;
    m.pipe({},up*2.762f,.028f,oak);
    Mat fabric=mat(id?0xd02920:0xb42015,Fabric);
    for(int j=0;j<12;j++){
        auto edge=[](int n){return bearing(n*tau/12)*1.362f+up*2.149f;};
        V a=edge(j),b=edge(j+1);
        m.triangle(a,b,up*2.754f,fabric);
        m.face(a,b,b-up*.133f,a-up*.133f,fabric);
        m.pipe(up*2.696f,a-up*.026f,.013f,oak,6);
        m.pipe(up*1.626f,mix(up*2.692f,a,.52f),.011f,oak,6);
    }
}

namespace {
void portalSculpture(Mesh &m){
    auto pose=m.place(frontage(2563.44f,15.483f));
    m.bevel(up*.119f,{6.06f,2.41f,.28f},.069f,salt);
    for(int layer=0;layer<15;layer++){
        float u=layer/14.f;
        Mat surface=mat(layer%2?0xa6ac9d:0x767764,Chrome);
        auto point=[&](int j,float r){
            float angle=tau*j/68,warp=.31f*sinf(3*angle+u*5);
            return V((r+warp)*cosf(angle),(u-.5f)*1.34f+.377f*sinf(angle*2),
                     2.659f+(r+.15f*warp)*sinf(angle));
        };
        for(int j=0;j<68;j++){
            V a=point(j,1.64f),b=point(j+1,1.64f),c=point(j+1,2.431f),d=point(j,2.431f);
            m.face(a,b,c,d,surface);
            m.beam(c,d,.042f,.079f,surface);
            m.beam(a,b,.041f,.079f,surface);
        }
    }
}

void dwarfGrasses(World &world) {
    Seed s(19271);
    U forms[7];
    for(auto &form:forms){
        form=world.create();
        auto &m=world.parts[form];
        for(int j=0;j<385;j++){
            V a=s.circle()*s.range(.021f,.29f),dir=unit(a);
            V side=cross(dir,up)*s.range(.004f,.019f);
            float h=s.range(.154f,.764f);
            V b=a+up*h*.787f+dir*.091f;
            V c=a+up*(h*.547f)+dir*s.range(.112f,.327f);
            Mat leaf=mat(s.choose<U>({0x9b883e,0x857334,0xbaa957,0x54712e,0x777632,0x8d9a4d}),Ornamental);
            m.face(a-side,a+side,b+side,b-side,leaf);
            m.triangle(b-side,b+side,c,leaf);
        }
    }
    for(int j=0;j<8;j++){
        Frame f=frontage(2580.13f+j*12.21f,10.86f);
        auto frame=world.set().place(f);
        Mesh &m=world.set();
        m.bevel({0,0,.263f},{11.94f,2.12f,.531f},.034f,coping);
        m.block({0,0,.526f},{11.54f,1.771f,.061f},mat(0x5d4735,Mulch));
        for(int k=0;k<25;k++){
            V p{k*.453f-5.38f,s.around(.487f),.539f};
            world.use(forms[s.index(7)],f.local(spin(p,s.around(pi))).local(scaled({},V(s.range(.76f,1.41f)))));
        }
        for(int k=0;k<5;k++)m.block({-4.81f+2.411f*k,-1.058f,.273f},{.013f,.042f,.464f},slate);
    }
    U turf[3];
    for(auto &id:turf){
        id=world.create();
        auto &m=world.parts[id];
        for(int k=0;k<1692;k++){
            V p{s.around(1.01f),s.around(1.01f),0},q=p+up*s.range(.034f,.077f)-north*.007f;
            V w=s.circle()*.008f;
            m.triangle(p-w,p+w,q,mat(s.choose<U>({0x758830,0x4e7029,0x6d8b3a,0x819733}),GrassTip));
        }
    }
    auto lawn=[](float y,bool far){
        if(far)return min(64.05f,15.013f+.515f*(y-2581));
        return 12.632f+max(0.f,(y-2685)*.456f);
    };
    for(float y=2581;y<2699;y+=2.f){
        Mesh &m=world.set();
        float start=lawn(y,false),end=lawn(y,true);
        V a=roadPoint(start,y,quay+.136f),b=roadPoint(end,y,quay+.136f);
        V c=roadPoint(lawn(y+2,true),y+2,quay+.136f),d=roadPoint(lawn(y+2,false),y+2,quay+.136f);
        m.face(a,b,c,d,mat(0x738c36,MownGrass));
        for(auto [v,w]:{pair{a,d},pair{b,c}}){
            m.beam(v-up*.099f,w-up*.099f,.176f,.22f,coping);
        }
        if(y==2697)m.beam(c-up*.128f,d-up*.128f,.191f,.274f,coping);
        for(float x=start+1.18f;x<min(end-1,31.f);x+=2){
            Frame f=roadFrame(y+1).local(Frame({x,0,quay+.135f}));
            world.use(turf[s.index(3)],f);
        }
    }
}
}

void boxGarden(World &world,const Frame &f,float width,bool flowers){
    U planter=world.create();
    world.use(planter,f);
    Mesh &m=world.parts[planter];
    float h=flowers?.628f:.766f;
    m.bevel(up*(h*.5f),{width,.91f,h},.059f,mat(0xc6bcaa,Planter));
    m.bevel(up*.072f,{width-.206f,.863f,.178f},.016f,slate);
    m.bevel(up*h,{width+.036f,.963f,.156f},.022f,salt);
    m.block(up*(h+.071f),{width-.19f,.794f,.024f},mat(0x503725,Mulch));
    Seed s(hash32(int(f.p.y*100)));
    U type=world.create();
    wildflower(world.parts[type],s,mat(s.choose<U>({0xa13560,0xe7ae26,0xeb6538,0xfcaccc,0xd13b4e}),Fabric));
    for(float x=.383f-width*.5f;x<width*.5f-.17f;x+=.301f){
        Frame plant=f.local(spin({x,s.around(.191f),h+.073f},s.around(pi)));
        world.use(type,plant.local(scaled({},V(s.range(.693f,1.16f)))));
    }
}

void pierTwentyThree(World &world){
    Mesh &m=world.set();
    Seed s(14768);
    Frame f=frontage(cafe,16.73f);
    {
        auto local=m.place(f);
        finger(m,18.43f,31,-2.35f);
        Mat blue=mat(0x1c4075,Enamel),roof=mat(0x333840,Panel);
        m.block({0,7.431f,1.813f},{20.31f,12.367f,3.661f},mat(0xdfdccd,PaintedSiding));
        for(int side:{-1,1}){
            m.plane({0,5.921f+side*3.25f,4.117f},east*21.316f,V(0,side*7.074f,-.962f),roof);
            m.block({0,5.92f+side*6.783f,3.6f},{21.34f,.319f,.239f},blue);
            m.triangle({side*10.166f,-.849f,3.469f},{side*10.166f,12.74f,3.469f},
                       {side*10.166f,5.86f,4.62f},salt);
            for(int j=0;j<3;j++){
                V origin{side*(2.434f+j*3.056f),0,0};
                shopfront(m,origin+up*.867f,2.363f,1.858f,blue,s);
                m.block(origin+V(0,.639f,.489f),{3.17f,1.407f,.979f},chalk);
                m.block(origin+V(0,.639f,3.112f),{3.17f,1.41f,.896f},chalk);
                m.block(origin+V(0,-.124f,.988f),{2.56f,.43f,.151f},blue);
                for(int d:{-1,1})m.block(origin+V(1.366f*d,.489f,1.711f),{.48f,1.18f,3.423f},chalk);
            }
            m.pipe({side*.94f,0,3.6f},{side*.94f,0,6.819f},.036f,iron);
            m.pipe({side*.94f,0,6.113f},{side*2.19f,3.373f,4.223f},.036f,iron);
        }
        shopfront(m,{0,.103f,0},2.057f,3.627f,blue,s,true);
        m.block({0,-.311f,2.774f},{2.392f,1.213f,.803f},blue);
        lettering(m,{0,-.924f,2.788f},east,up,"PIER 23 CAFE",.17f,cream,1.58f,.729f);
        V center{0,-.437f,5.611f};
        m.pipe(center,center-north*.296f,1.366f,green,60);
        m.ring(center-north*.32f,north,1.301f,.028f,cream,64);
        lettering(m,center+V(0,-.334f,.764f),east,up,"PIER",.269f,cream);
        lettering(m,center-north*.334f,east,up,"23",.881f,cream,1.65f,.894f,2.17f,.026f);
        lettering(m,center-V(0,.334f,.723f),east,up,"CAFE",.264f,cream);
        for(int j=-3;j<=3;j++){
            if(!j)continue;
            cafeTable(m,{2.88f*j,-2.237f,0},j);
        }
        for(int j:{-1,1})lampString(m,{j*10.11f,-.657f,3.457f},{j*1.32f,-.657f,3.457f},12,.427f);
        waterfront::menuBoard(m,{-1.743f,-5.434f,0},"PIER 23");
        waterfront::menuBoard(m,{8.697f,-5.673f,0},"SEAFOOD");
    }
    for(int d:{-1,1})for(int k=0;k<2;k++)
        boxGarden(world,f.local(Frame({d*(4.37f+4.047f*k),-4.513f,0})),3.898f,true);
    portalSculpture(m);
}

void cruisePark(World &world){
    dwarfGrasses(world);
    Mesh &m=world.set();
    Frame terminal=stall(2648,71.19f,-33.8f*deg);
    {
        auto local=m.place(terminal);
        finger(m,69.221f,337,-23.671f);
        Mat pane=mat(0x436574,CurtainWall),metal=mat(0xa4a9aa,Panel);
        m.block({0,86.9f,5.471f},{50.96f,169.41f,11.27f},metal);
        for(int side:{-1,1}){
            float x=side*26.11f;
            for(int j=0;j<33;j++){
                float y=.298f+5.18f*j;
                m.block({x,y,5.921f},{.322f,5.162f,9.438f},pane);
                for(int k=0;k<4;k++){
                    m.block({x*1.009f,y+k*1.273f-2.59f,5.69f},{.14f,.069f,10.77f},steel);
                }
                m.block({x*1.041f,y-2.573f,5.611f},{.414f,.433f,11.24f},salt);
            }
            m.block({x,84.22f,6.043f},{1.56f,173.48f,.601f},iron);
        }
        for(int j=-13;j<=13;j++){
            V p{j*1.984f,0,6.06f};
            m.block(p,{1.996f,.261f,10.279f},pane);
            m.block(p-north*.176f,{.075f,.231f,10.394f},steel);
        }
        m.block({0,84,11.341f},{61.81f,184.99f,.564f},iron);
        m.block({0,84,11.73f},{62.32f,185.221f,.182f},steel);
        m.block({0,.61f,2.652f},{55.363f,8.46f,5.424f},metal);
        m.block({0,-5.311f,4.863f},{37.77f,5.33f,.257f},iron);
        for(int i=-5;i<=5;i++){
            m.block({i*2.59f,-3.821f,2.3f},{2.426f,.288f,4.448f},seaglass);
            m.block({i*2.59f,-3.989f,2.3f},{.09f,.081f,4.488f},steel);
        }
        lettering(m,{-21.09f,-3.925f,2.646f},east,up,"27",2.36f,navy,1.941f,.93f,2.677f,.214f);
        lettering(m,{0,-8.02f,4.881f},east,up,"JAMES R HERMAN CRUISE TERMINAL",.26f,cream);
    }
    for(int j=0;j<6;j++){
        Frame flag=frontage(2601+j*6.5f,13.47f);
        auto frame=m.place(flag);
        m.cone({},up*8.446f,.104f,.041f,steel);
        m.ball(up*8.45f,.084f,brass);
        m.block({0,.497f,5.78f},{.018f,.917f,3.19f},mat(j%2?0x22778e:0x1d5380,Fabric));
        lettering(m,{.011f,.495f,5.78f},up,north,"PIER 27",.345f,cream);
    }
    for(int j=0;j<6;j++){
        auto f=m.place(frontage(2704.2f+8.118f*j,13.637f));
        bench(m,{},3.271f,false);
    }
    for(float s=2718.f;s<2780.f;s+=8.2f){
        Frame f=roadFrame(s).local(spin({29.98f,0,quay},pi*.49f));
        auto car=m.place(f);
        motors::Car(U(19421+s),true).model(m,0,0);
    }
    // The little roof and two piers of the old passenger shelter at the
    // north edge of the plaza, just short of the Pier 29 bulkhead.
    auto f=m.place(stall(2788.1f,19.593f,.21f));
    m.block({0,3.31f,4.417f},{14.306f,7.19f,8.834f},chalk);
    for(int d:{-1,1}){
        m.block({d*6.768f,0,4.601f},{1.19f,2.244f,9.284f},salt);
        m.block({d*3.774f,-.21f,6.682f},{2.04f,.313f,2.215f},iron);
        m.plane({0,3.47f+d*2.604f,9.17f},east*16.25f,V(0,d*5.29f,-1.986f),mat(0x884430,ClayRoof));
    }
    m.block({0,-.301f,2.376f},{4.11f,.22f,4.756f},iron);
}

void alcatrazLanding(World &world){
    Mesh &m=world.set();
    Seed s(19437);
    Frame f=frontage(landing,24.908f);
    auto local=m.place(f);
    finger(m,57.43f,73.48f,-4);
    m.block({0,10.783f,4.657f},{49.53f,16.98f,9.39f},salt);
    for(int d:{-1,1}){
        m.block({d*15.263f,2.611f,4.7f},{19.53f,1.349f,9.4f},chalk);
        m.block({d*15.263f,1.107f,6.54f},{19.53f,2.284f,5.668f},chalk);
        m.block({d*15.263f,.072f,4.518f},{19.53f,.838f,.234f},coping);
        m.block({d*15.263f,.144f,9.425f},{19.53f,.948f,.291f},salt);
        for(int j=0;j<5;j++){
            V pos{d*(7.41f+j*3.776f),-.11f,0};
            shopfront(m,pos,3.261f,3.727f,ink,s);
            canvas(m,pos+up*3.465f,3.661f,1.691f,mat(0x282827,Fabric),"TICKETS");
            m.block(pos+up*7.24f,{2.47f,.143f,2.036f},seaglass);
            m.block(pos+V(0,-.171f,6.182f),{2.831f,.477f,.189f},coping);
            for(int k=-1;k<=1;k++){
                m.block(pos+V(0,-.124f,7.31f+.52f*k),{2.47f,.097f,.05f},iron);
                m.block(pos+V(k*.591f,-.126f,7.24f),{.051f,.093f,2.07f},iron);
            }
            m.block(pos+V(0,-.11f,7.24f),{.056f,.099f,2.036f},ink);
        }
        m.block({d*5.38f,0,5.221f},{1.082f,1.63f,10.442f},salt);
        for(int j=0;j<12;j++)m.block({d*5.38f,-.834f,.445f+j*.827f},{1.082f,.063f,.034f},slate);
        for(int j=0;j<4;j++)m.pipe({d*4.26f,-4.73f-j*1.868f,0},{d*4.26f,-4.73f-j*1.868f,3.09f},.052f,steel);
        m.block({d*9.42f,-7.54f,3.11f},{11.01f,6.47f,.209f},cream);
        for(int j=0;j<6;j++){
            float x=d*(4.118f+2.132f*j);
            m.block({x,-7.54f,2.943f},{.075f,6.47f,.114f},steel);
            m.beam({x,-4.39f,3.16f},{x,-7.49f,3.989f},.072f,.077f,cream);
            m.beam({x,-10.67f,3.16f},{x,-7.49f,3.989f},.072f,.077f,cream);
            if(j==5)for(float y:{-4.39f,-10.62f})m.pipe({x,y,0},{x,y,3.11f},.064f,steel);
        }
        m.block({d*9.42f,-10.87f,3.06f},{11.02f,.127f,.357f},ink);
        lettering(m,{d*9.42f,-10.939f,3.066f},east,up,d==1?"TICKETS":"BOARDING",.174f,cream);
        for(int j=0;j<4;j++){
            for(int i=0;i<5;i++){
                V p{d*(4.681f+2.523f*i),-5.69f-j*1.469f,0};
                m.pipe(p,p+up*1.083f,.031f,steel);
                m.pipe(p,p+up*.071f,.188f,ink);
                if(i)m.block(p+V(-d*1.256f,0,.951f),{2.515f,.037f,.071f},ink);
            }
        }
    }
    shopfront(m,{},9.683f,5.39f,ink,s,true);
    m.block({0,.347f,7.789f},{9.836f,1.501f,4.893f},chalk);
    for(int i=-1;i<=1;i++)m.block({2.126f*i,-.437f,8.633f},{1.634f,.188f,2.073f},seaglass);
    lettering(m,{0,-.54f,6.443f},east,up,"ALCATRAZ LANDING",.559f,iron,1.26f,.81f,3.116f,.039f);
    canvas(m,{0,-.211f,4.86f},9.929f,2.721f,mat(0x212426,Fabric),"ALCATRAZ LANDING");
    m.bevel({0,-2.972f,4.363f},{4.92f,.377f,1.506f},.147f,ink);
    m.pipe({0,-3.162f,4.427f},{0,-3.304f,4.427f},.614f,navy,32);
    m.ring({0,-3.317f,4.427f},north,.616f,.026f,brass,32);
    lettering(m,{0,-3.331f,4.447f},east,up,"ALCATRAZ",.131f,cream,1.271f,.794f);
    for(int d:{-1,1})boxGarden(world,f.local(Frame({d*8.65f,-12.924f,0})),6.01f,true);
    for(int j=0;j<5;j++)bollard(m,{-18.f+2.336f*j,-13.2f,0},iron);
}
}
