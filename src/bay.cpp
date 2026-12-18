#include "mesh.hpp"

namespace {
float rand2(int x,int y) {
    return random01(x*643319u+y*1249087u);
}
float noise(float x,float y) {
    int i=floorf(x),j=floorf(y);
    float u=smooth(0,1,x-i),v=smooth(0,1,y-j);
    return mix(mix(rand2(i,j),rand2(i+1,j),u),mix(rand2(i,j+1),rand2(i+1,j+1),u),v);
}
float contours(float x,float y,float n=6) {
    float sum=0,a=.55f;
    for(int i=0;i<n;i++){
        sum+=a*(noise(x,y)-.5f);
        float xx=1.92f*x+.89f*y;
        y=1.92f*y-.89f*x; x=xx;
        a*=.53f;
    }
    return sum;
}

void hills(Mesh &m) {
    // Far profile, from the Golden Gate across the Marin headlands,
    // Mount Tamalpais, Richmond, the East Bay hills and down to San Bruno.
    struct Profile { float bearing,distance,height; };
    const Profile contour[]={
        {-181,11400,214},{-155,9400,187},{-127,8800,268},{-101,6420,278},
        {-76,5570,176},{-58,12600,252},{-41,12900,268},{-30,14900,391},
        {-20,23900,783},{-8,19900,303},{.0f,21500,342},{8,23100,235},
        {14,19600,140},{22,18500,113},{27,23500,236},{34,23200,307},
        {40,19200,404},{44,18300,328},{50,18100,392},{56,16500,519},
        {60,16200,459},{65,16800,476},{71,17900,446},{77,19300,486},
        {82,20400,417},{89,21100,414},{94,22200,269},{101,21600,309},
        {107,23900,344},{116,29500,358},{121,41200,457},{138,33800,490},
        {146,32400,643},{153,27000,499},{167,17700,461},{181,11400,214}};
    const Profile shore[]={
        {-181,4400,48},{-140,4700,64},{-90,3600,62},{-61,3900,75},
        {-43,9500,102},{-18,10300,194},{-9,10100,230},{2,16200,67},
        {12,14200,52},{19,12300,71},{26,12400,63},{34,10300,54},
        {49,9900,62},{54,8100,47},{64,7890,44},{74,6250,24},
        {85,5950,18},{95,5730,18},{102,6200,38},{114,7600,39},
        {125,11300,36},{134,18200,43},{147,27600,61},{156,23300,39},
        {168,7030,79},{181,4400,48}};
    auto interpolate=[](float theta,const Profile *a){
        while(a[1].bearing<theta) ++a;
        float f=(theta-a->bearing)/(a[1].bearing-a->bearing);
        return Profile{theta,mix(a->distance,a[1].distance,f),mix(a->height,a[1].height,f)};
    };
    for(int layer=0;layer<3;layer++) {
        constexpr int n=1420,rows=27;
        U base=m.v.size();
        for(int i=0;i<=n;i++){
            float theta=mix(-80.f,180.f,float(i)/n);
            V p=bearing(theta*deg);
            auto a=interpolate(theta,contour),b=interpolate(theta,shore);
            float r=layer==0?a.distance:(layer==1?.78f*a.distance:b.distance);
            float h=layer==0?a.height:(layer==1?.58f*a.height:b.height);
            for(int j=0;j<=rows;j++) {
                float t=float(j)/rows;
                float depth=(t-.68f)*(layer==2?1130.f:3610.f);
                V q=p*(r+depth);
                float variation=contours(q.x*.00105f+4*layer,q.y*.0017f);
                float crest=1.f-powf(abs(t-.73f)*1.54f,1.54f);
                q.z=h*(crest+.85f*variation)+4*noise(q.y,q.x);
                if(!j) q.z=-3;
                int k=m.vertex(q);
                if(j && i) {
                    float f=.77f+.4f*noise(q.x*.007f,q.y*.006f);
                    Mat slope=mat(layer==0?0x726f52:layer==1?0x525837:0x726850,Distant);
                    if(q.z<75 && layer==2 && noise(q.x*.0193f,q.y*.0184f)>.65f) slope=mat(0x928a7b,Distant);
                    m.quad(k-rows-2,k-1,k,k-rows-1,tint(slope,f));
                }
            }
        }
        assert(m.v.size()>base);
    }
    Seed s(2727);
    for(int i=0;i<1450;i++){
        float theta=s.range(-27,131);
        auto b=interpolate(theta,shore);
        V q=bearing(theta*deg)*(b.distance+s.range(-288,347));
        float h=s.range(4,24);
        Mat roof=mat(s.choose<U>({0xc2c0b5,0x8a8e89,0xa29d91,0x474d44,0x625648}),Distant);
        m.block(q+up*(h*.48f),{s.range(14,59),s.range(10,34),h},roof);
    }
}

void wildTree(Mesh &m,V p,float height,Seed &s){
    V tip=p+V(s.around(.11f),s.around(.08f),.69f)*height;
    Mat bark=mat(0x463b31,Distant);
    m.cone(p-up,tip,height*.036f,.072f,bark,5,false);
    Mat foliage=tint(mat(s.choose<U>({0x344127,0x3b4329,0x44492d,0x374124,0x444e31,0x455136,0x3b4721}),Pine),s.range(.8f,1.11f));
    for(int i=0;i<5;i++){
        V q=tip+V(s.around(.23f),s.around(.24f),s.range(-.08f,.18f))*height;
        float scale=height*s.range(.11f,.205f);
        if(i<3) m.cone(mix(p,tip,.53f),q,height*.015f,.033f,bark,4,false);
        m.oval(q,V(1,.83f,.87f)*scale,tint(foliage,s.range(.8f,1.22f)),6,4);
    }
}

void yerba(Mesh &m){
    Seed s(9965);
    V center=survey(37.81025,-122.36531);
    auto elevation=[&](V p){
        V d=p-center;
        float radius=sqrtf(sqr(d.x/490)+sqr(d.y/525));
        float k=1.f-sqr((d.y-55.f)*.0011f);
        float a=contours(p.x*.004f,p.y*.004f);
        float h=104.f*sat(k)*(1.f-powf(radius,1.56f))+a*32.f;
        // Steep southern bluffs and the low eastern shoulder.
        h+=16*expf(-sqr((d.x+167.f)/157)-sqr((d.y+244.f)/110));
        h-=22*expf(-sqr((d.x-140.f)/155)-sqr((d.y+359.f)/95));
        h+=3.4f*noise(p.x*.072f,p.y*.067f);
        return h;
    };
    const int n=173;
    for(int i=0;i<=n;i++) for(int j=0;j<=n;j++){
        V q=center+V(i-n*.5f,j-n*.5f,0)*6.87f;
        float h=elevation(q); q.z=max(-5.f,h);
        U k=m.vertex(q);
        if(i && j){
            Mat surface=h>13?mat(0x837644,Earth):mat(0x686250,Rock);
            m.quad(k-n-2,k-1,k,k-n-1,tint(surface,s.range(.88f,1.1f)));
        }
    }
    for(int i=0;i<5240;i++){
        V q=center+V(s.around(509),s.around(525),0);
        float h=elevation(q);
        if(h<7 || noise(q.x*.009f,q.y*.008f)<.29f) continue;
        float ht=s.range(7,19);
        wildTree(m,q+up*(h-1),ht,s);
    }
    // Clumps of low coastal scrub fill out the silhouette below the eucalyptus.
    Seed undergrowth(3981);
    for(int i=0;i<24500;i++) {
        V q=center+V(undergrowth.around(498),undergrowth.range(-497,160),0);
        float z=elevation(q);
        if(z<2.7f || noise(q.x*.011f,q.y*.014f)<.24f) continue;
        float ht=undergrowth.range(2.1f,8.4f);
        float light=noise(q.x*.022f,q.y*.023f)*.49f+undergrowth.range(.59f,.945f);
        Mat green=mat(undergrowth.choose<U>({0x53582a,0x686036,0x344626,0x57512c}),Distant);
        m.oval(q+up*(z+ht*.23f),V(.76f,.65f,.71f)*ht,tint(green,light),5,3);
    }
    for(int i=0;i<755;i++) {
        float a=tau*i/755;
        V q=center+bearing(a)*V(490,525,0);
        float h=elevation(q);
        if(abs(h)<14) m.oval(q+up*max(.1f,h),V(6,7,4)*s.range(.68f,1.51f),tint(mat(0x555344,Rock),s.range(.7f,1.42f)),6);
    }
    Mat plaster=mat(0xd0cbbb,Stucco),roof=mat(0x713c29),iron=mat(0x383d3b,Metal);
    for(int i=0;i<31;i++){
        V p=center+V(s.range(-381,411),s.range(-423,-164),0);
        p.z=elevation(p);
        if(p.z<7 || p.z>68) continue;
        auto frame=m.place(spin(p,.61f));
        m.block({},{17,14,20},plaster);
        for(int d:{-1,1}) m.beam({0,0,12.1f},{0,7.74f*d,9.88f},19.4f,.55f,roof);
        for(int j=-2;j<=2;j++) m.block({3.1f*j,-7.04f,7},{1.67f,.23f,2.11f},iron);
    }
    V lighthouse=survey(37.8070,-122.36249,0);
    lighthouse.z=max(19.f,elevation(lighthouse)+.5f);
    m.cone(lighthouse-up*7,lighthouse+up*5,3.5f,2.31f,plaster,8);
    m.pipe(lighthouse+up*5,lighthouse+up*6,3.3f,iron);
    m.pipe(lighthouse+up*6,lighthouse+up*9.2f,1.53f,iron);
    m.cone(lighthouse+up*9.2f,lighthouse+up*11.4f,2.23f,.22f,roof);
    m.ball(lighthouse+up*8,1.08f,mat(0xffe8ce,Light));
    V peak=center+V(77,52,0);
    peak.z=elevation(peak)-4;
    for(int i=0;i<3;i++){
        V pos=peak+V(i*19,-35,0);
        float h=s.range(21,33);
        m.cone(pos,pos+up*h,1.26f,.24f,iron,6);
        m.block(pos+up*(h*.82f),{2.66f,1.65f,4},plaster);
    }
    // East span silhouette just beyond the island.
    V mast=survey(37.81653,-122.35274);
    V axis=unit(V(.93f,.39f,0));
    V lateral=cross(up,axis);
    Mat shadow=mat(0x888679,Caisson),span=mat(0xbbbbb1,Concrete);
    for(int side:{-1,1}){
        V p=mast+lateral*(14.1f*side);
        m.beam(p-axis*541+up*56,p+axis*385+up*54,24.4f,6.1f,plaster);
        // Paired segmental viaducts descend toward the Oakland touchdown.
        auto pier=[&](int i){
            float r=sat(i/14.f);
            return p+axis*(385.f+154.f*i)-lateral*(412*r*r+1075*max(0.f,i/14.f-1))+
                up*(54-45.4f*smooth(0,1.06f,r));
        };
        for(int i=0;i<25;i++) {
            V a=pier(i),b=pier(i+1);
            m.beam(a,b,19.4f,5.6f,span);
            m.beam(a+up*2.29f,b+up*2.29f,24.4f,1.75f,plaster);
            V base{a.x,a.y,-1};
            m.block(base+up*2.17f,{18.5f,16.1f,4.6f},shadow);
            m.beam(base,a,10.42f,8.07f,span,lateral);
            m.beam(a-up*3.9f-lateral*9,a-up*3.9f+lateral*9,13.4f,3.65f,shadow);
            for(int k=0;k<3;k++){
                V pos=mix(a,b,k/3.f)+up*3.02f-lateral*11.88f;
                m.pipe(pos,pos+up*10.1f,.117f,iron,5,false);
            }
        }
    }
    for(int i=0;i<4;i++){
        V leg=V(i&1?1:-1,i&2?1:-1,0);
        m.beam(mast+leg*7.41f,mast+up*159+leg*2.41f,4.09f,4.13f,plaster);
    }
    m.block(mast+up*2.65f,{37,35,7.8f},shadow);
    for(int k=0;k<3;k++) m.block(mast+up*(146+7*k),{14,8,3},plaster);
    for(int d:{-1,1}){
        V p=mast+up*159;
        for(int i=1;i<=34;i++){
            float t=i/34.f;
            V q=mast+axis*(t*d*(d<0?177:385))+up*(58+101*sqr(1-t));
            m.pipe(p,q,.51f,plaster,5,false);
            m.pipe(q,q-up*(q.z-53),.14f,iron,4,false);
            p=q;
        }
    }
    // Treasure Island's low seawall, hangars and modern residential blocks.
    V low=survey(37.82342,-122.3709);
    m.block(low,{1090,1160,7},mat(0x858076,Distant));
    Mat roofing=mat(0x76736d,Distant),windows=mat(0x384548,Office);
    Seed planting(23877);
    auto coastalGrove=[&](V plant){
        float h=planting.range(6.1f,16.7f);
        m.cone(plant,plant+up*h,.4f,.16f,iron,5,false);
        Mat leaf=tint(mat(planting.choose<U>({0x374426,0x656839,0x2d3f32,0x555c37}),Distant),
                      planting.range(.72f,1.23f));
        for(int q=0;q<4;q++){
            V p=plant+V(planting.around(.28f),planting.around(.26f),planting.range(.69f,1))*h;
            m.oval(p,V(.36f,.29f,.32f)*h,tint(leaf,planting.range(.76f,1.31f)),5,3);
        }
    };
    for(int i=0;i<1560;i++){
        V p=low+V(planting.around(536),planting.around(574),3.51f);
        if(noise(p.x*.01f,p.y*.01f)>.52f || i<277) coastalGrove(p);
    }
    for(int i=0;i<345;i++){
        float u=(i+.5f)/345.f;
        V rock{planting.range(1.75f,4.77f),planting.range(2.3f,4.72f),planting.range(1.08f,2.87f)};
        Mat basalt=tint(mat(0x505047,Distant),planting.range(.51f,1.34f));
        m.oval(low+V(-545.9f,(u-.5f)*1160.f,1.13f),rock,basalt,5,3);
        m.oval(low+V((u-.5f)*1090.f,-581.f,1.31f),rock,basalt,5,3);
    }
    for(int i=0;i<81;i++){
        V p=low+V(s.around(460),s.around(470),0);
        float h=s.range(6,21);
        float a=s.range(22,65),b=s.range(18,42);
        auto frame=m.place(spin(p,-.45f));
        Mat facade=tint(plaster,s.range(.5f,.93f));
        m.block({0,0,h*.5f},{a,b,h},facade);
        m.block({0,0,h},{a+.49f,b+.54f,.789f},roofing);
        m.block({a*.18f,0,h+1.14f},{a*.24f,b*.35f,1.98f},roofing);
        for(float z=6.17f;z<h-.95f;z+=3.52f){
            for(float x=2;x<a-2;x+=4.1f)
                m.block({x-a*.5f,-b*.5f,z},{2.81f,.22f,1.84f},windows);
            for(float y=2;y<b-2;y+=4.1f)
                m.block({-a*.5f,y-b*.5f,z},{.22f,2.88f,1.93f},windows);
        }
    }
    V tower=survey(37.81789,-122.37097);
    m.block(tower+up*36,{41,39,72},mat(0x455258,Office));
    m.block(tower+up*73,{30,27,4},span);
    for(int i=0;i<23;i++) {
        float h=4+3.1f*i;
        m.block(tower+up*h,{42.21f,40.5f,.61f},plaster);
        for(int k=-5;k<=5;k++){
            m.block(tower+V(k*3.72f,-19.62f,h-1.56f),{3.43f,.43f,2.41f},
                    tint(mat(0x53616a,Office),s.range(.63f,1.45f)));
            m.block(tower+V(-20.52f,k*3.46f,h-1.52f),{.48f,2.94f,2.38f},
                    tint(mat(0x424d57,Office),planting.range(.61f,1.68f)));
        }
        for(int d:{-1,1})m.block(tower+V(d*15.3f,-21.04f,h),{10.51f,3.78f,.61f},plaster);
    }
    for(int d:{-1,1}) {
        m.block(tower+V(d*10.27f,-19.8f,38),{1.36f,.79f,71.56f},plaster);
        m.block(tower+V(-20.66f,d*13.19f,38),{.91f,1.71f,71.93f},plaster);
    }
    for(int i=0;i<9;i++){
        V base=tower+V(i*31.25f-135,15.8f*sinf(i)-54,0);
        float h=s.range(8,24);
        m.block(base+up*(h*.5f),{28,29,h},tint(plaster,s.range(.62f,1)));
        for(float z=5;z<h;z+=3.2f) m.block(base+up*z,{28.2f,29.3f,1.91f},windows);
        for(int k=-3;k<=3;k++){
            m.block(base+V(k*4.17f,-14.7f,h*.5f),{1.05f,1.19f,h},plaster);
            m.block(base+V(-14.3f,k*4.27f,h*.5f),{.94f,1.18f,h},plaster);
        }
        for(int j=0;j<11;j++)coastalGrove(base+V(planting.around(17.f),planting.range(-32,-18),2));
    }
    // The yacht basin lies in front of the shoreline, at the foot of the island.
    for(int i=0;i<46;i++){
        V p=tower+V(planting.range(-101,259),planting.range(-233,-115),.76f);
        float height=planting.range(8,21);
        float size=height*.712f;
        auto hull=m.place(spin(p,planting.around(1.03f)));
        m.oval({},{size*.161f,size*.5f,1.031f},i%5?plaster:windows,8,4);
        m.block({0,0,.83f},{size*.26f,size*.437f,1.04f},plaster);
        m.pipe({0,0,.73f},{0,0,height},.11f,windows,5);
        m.pipe({0,0,height*.9f},{0,-size*.44f,1},.035f,iron,4);
    }
}

void crane(Mesh &m,V p,float size,float angle,bool working,Seed &s){
    auto a=m.place(spin(p,angle));
    auto b=m.place(scaled({},V(size)));
    Mat color=mat(s.choose<U>({0xe1e1db,0xc8c5b8,0xa99c87,0xbb4731,0xd2caba}),Matte);
    Mat wire=mat(0x3f4645);
    for(int d:{-1,1}){
        m.beam({-12,d*15.f,1},{-9,d*11.f,55},3.03f,3.27f,color);
        m.beam({12,d*15.f,1},{9,d*11.f,55},3.03f,3.23f,color);
        m.beam({-10,d*11.f,54},{-10,d*4.f,93},2.25f,2.25f,color);
        m.beam({27,d*7.f,55},{-10,d*4.f,93},2,2,color);
        m.beam({-11,d*9.f,29},{26,d*7.f,56},1.5f,1.56f,color);
        m.pipe({-10,d*4.f,92},{43,d*4.f,58},.55f,wire,5);
        V start{-12,d*4.f,56},end=working?V(-84,d*4.f,57):V(-45,d*4.f,122);
        m.beam(start,end,2.07f,3.84f,color);
        m.pipe({-10,d*4.f,92},end,.48f,wire,5);
        m.pipe({-10,d*4.f,92},mix(start,end,.57f),.6f,wire,5);
    }
    m.block({15,0,55},{61,18,5.34f},color);
    m.block({27,0,62},{17,15,11},color);
    m.block({-10,0,93},{5,13,3},color);
}
void oakland(Mesh &m) {
    Seed s(2527);
    V center=survey(37.80449,-122.271);
    for(int i=0;i<184;i++){
        V p=center+V(s.gaussian()*593,s.gaussian()*621,0);
        float h=25+sqr(s())*92;
        if(i<8) h=144+i*3;
        float a=s.range(28,62),b=s.range(21,44);
        Mat glass=mat(s.choose<U>({0x404952,0x696761,0x404649,0x857869}),Office);
        Mat face=tint(mat(0xd6cfc2,Distant),s.range(.49f,1.16f));
        auto f=m.place(spin(p,s.choose<float>({-.26f,.29f})));
        m.block({0,0,h*.5f},{a,b,h},glass);
        for(float z=14;z<h;z+=4) m.block({0,0,z},{a+1,b+1,.97f},face);
        for(int d:{-1,1}) m.block({a*.45f*d,0,h*.51f},{a*.14f,b+1.21f,h*1.02f},face);
        m.block({0,0,h+3},{a*.62f,b*.71f,8},glass);
    }
    for(auto [x,y,total,angle]:vector<array<float,4>>{
        {5870,2250,8,.54f},{5890,1470,6,.15f},{5650,970,6,.028f},{6490,1140,7,.91f},
        {7290,1414,6,.52f},{7340,3820,5,1.31f},{5730,-520,4,-.93f}}) {
        for(int i=0;i<total;i++){
            V p=V(x,y,3)+V(sinf(angle),-cosf(angle),0)*(i*113);
            crane(m,p,s.range(.86f,1.28f),angle,s.chance(.44f),s);
            for(int j=0;j<18;j++){
                Mat paint=mat(s.choose<U>({0x9d492d,0x973424,0x2e566e,0x725935,0x44544b,0x80817b,0xd7d5c3}));
                float h=s.range(5,23);
                m.block(p+V(s.range(13,160),s.around(80),.5f*h),{14,16,h},paint);
            }
        }
    }
}
}

void background(World &world){
    world.farShore=world.create();
    hills(world.parts[world.farShore]);
    oakland(world.parts[world.farShore]);
    yerba(world.set());
}
