#include "pier40.hpp"
#include "quayside.hpp"

namespace {
const Mat concrete=mat(0xbeb7a7,Concrete),wall=mat(0xaaa497,Pier);
const Mat girder=mat(0x75716a,Pier),tie=mat(0x594536,Wood),wood=mat(0x372b22,Bark);
const Mat frame=mat(0xa3a39b,Galvanized),tar=mat(0x2e2c28);
const Mat shed=mat(0xdad6c5,Stucco),window=mat(0x202c2f,Glass);
const Mat grey=mat(0x727273),rust=mat(0x895239),red=mat(0xa52a1f,Enamel);
const Mat rubber=mat(0x191b1b,Rubber);

void mooringBitt(Mesh &m,V p){
    m.block(p+up*.065f,{.87f,.73f,.13f},tar);
    m.pipe(p,p+up*.69f,.244f,tar);
    m.pipe(p+up*.55f,p+up*.76f,.324f,tar);
    m.pipe(p+V(-.51f,0,.49f),p+V(.51f,0,.49f),.125f,tar);
}

void finger(Mesh &m,Seed &s,float y0,float y1,float length,bool heavy,bool northFace) {
    float width=y1-y0;
    V center{7.91f+length*.5f,(y0+y1)*.5f,quay};
    m.block(center-up*.603f,{length,width,.93f},girder);
    m.block(center-up*.274f,{length+.07f,width+.21f,.482f},wall);
    m.block(center-up*.048f,{length+.018f,width-.09f,.129f},concrete);
    for(float x=9.61f;x<length+8;x+=4.97f){
        m.block({x,center.y,quay-1.14f},{.79f,width-.35f,.60f},girder);
        int rows=std::ceil((width-2.1f)/4.8f);
        for(int j=0;j<=rows;j++) {
            float y=mix(y0+1.05f,y1-1.05f,float(j)/rows);
            float r=s.range(.296f,.397f);
            V pos{x,y,0};
            m.cone(pos-up*.78f,pos+up*2.1f,r*.89f,r,tint(wall,s.range(.67f,1)),9);
            if(j==0 || j==rows) m.cone(pos+up*1.44f,pos+up*2.07f,r,.68f,wall,9);
        }
    }
    float edge=northFace?y1:y0,sign=northFace?1:-1;
    for(float z:{1.95f,2.58f}) m.block({center.x,edge+.06f*sign,z},{length,.39f,.355f},tie);
    for(float x=8.46f;x<length+7.7f;x+=5.12f) {
        float r=s.range(.174f,.231f);
        Mat col=tint(wood,s.range(.7f,1.41f));
        float h=quay+s.range(-.08f,.342f);
        m.pipe({x,edge+sign*.42f,-1},{x+s.around(.083f),edge+.33f*sign,h},r,col,9);
        m.block({x,edge-.27f*sign,quay+.069f},{1,.64f,.096f},girder);
        m.pipe({x,edge+sign*.47f,h-.23f},{x,edge+sign*.47f,h-.2f},r*1.18f,tar,8);
        if(s.chance(.26f)) {
            m.ring({x,edge+.57f*sign,1.7f},north,.546f,.173f,rubber,16,5);
            for(int d:{-1,1}) m.pipe({x+.1f*d,edge,quay},{x+.44f*d,edge+.49f*sign,2.03f},.036f,tar,6);
        }
        if(s.chance(.21f)) mooringBitt(m,{x,edge-1.06f*sign,quay});
    }
    for(float y=y0+.1f;y<y1;y+=4.96f) {
        V p{length+8.22f,y,0};
        m.pipe(p-up,p+up*(quay+.27f),.25f,wood,8);
        if(s.chance(.29f)) mooringBitt(m,p+V(-1.28f,.21f,quay));
    }
    if(heavy){
        for(float x=10;x<length+7;x+=4.9f)
            m.block({x,edge-.38f*sign,quay+.227f},{4.51f,.489f,.45f},concrete);
    }
}

void parked(Mesh &m,Seed &s,V p){
    auto f=m.place(spin(p,s.around(.12f)));
    bool tall=s.chance(.49f);
    int sign=s.sign();
    float h=tall?1.69f:1.42f;
    Mat body=mat(s.choose<U>({0xe4e3dc,0xb8bab9,0x22303e,0x8c979e,0x292c31,0xe8e8e6,0x484742,
                             0x972a1d,0xdcdcd4,0xb0aeaa,0x3e4043,0x465d62}),CarPaint);
    Mat glass=mat(0x111e27,VehicleGlass);
    m.oval({0,0,.68f},{.923f,2.25f,.48f},body,12,7,.41f);
    m.oval({0,.25f*sign,1.003f},{.845f,1.67f,h-1},glass,12,7,.52f);
    m.block({0,.32f*sign,h-.057f},{1.47f,tall?2.58f:1.84f,.135f},body);
    for(int d:{-1,1}) {
        m.block({.82f*d,0,1.19f},{.07f,.137f,h-.93f},body);
        m.block({.697f*d,2.213f*sign,.82f},{.38f,.139f,.239f},red);
        m.block({.697f*d,-2.213f*sign,.82f},{.38f,.139f,.239f},mat(0xe9e8d5,Enamel));
        for(int z:{-1,1}) m.pipe({.91f*d,1.43f*z,.33f},{.68f*d,1.43f*z,.33f},.336f,rubber,9);
    }
    m.block({0,2.278f*sign,.618f},{.4f,.044f,.23f},concrete);
}
// The finger piers fan out from the turn past Bryant. In the northward
// view their roll-up doors sit just beneath a narrow band of clerestory.
void northernShed(Mesh &m,Seed &s,int number,float length,float width,int bays) {
    auto local=m.place(waterfront::pierPortal(number).local(spin({},pi*.5f)));
    const Mat trim=mat(0xd9c9a9,Stucco), deck=mat(0x685f53,Concrete);
    const Mat roofing=mat(0x69645d,Metal),kerb=mat(0xa88968,Concrete);
    float mid=length*.5f;
    float half=width*.5f;
    float spacing=length/bays;
    m.block({mid,0,-.92f},{length+7.24f,width+8.76f,1.84f},deck);
    m.block({mid+17.f,0,4.19f},{length-34.f,width-.93f,8.38f},mat(0x84735e,Concrete));
    m.block({mid,0,8.249f},{length,width,.273f},deck);
    for(int d:{-1,1}){
        m.block({17.5f,d*(half*.5f+2.748f),3.984f},{34.f,half-5.347f,8.104f},wall);
        for(int i=0;i<6;i++){
            V p{4.391f+i*5.76f,d*5.12f,0};
            m.block(p+up*3.992f,{.441f,.692f,8.064f},kerb);
            m.block(p+V(0,-d*.379f,6.827f),{.071f,.116f,2.492f},frame);
            m.pipe(p+up*6.192f,p+up*8.186f-north*(d*4.131f),.081f,grey,7);
            if(d>0){
                m.beam(p+up*7.424f,p+up*7.424f-north*10.24f,.216f,.416f,kerb);
                m.block({p.x,0,7.189f},{.384f,1.493f,.096f},mat(0xdbc295,Light));
            }
        }
    }
    m.block({mid,0,8.71f},{length,12.93f,3.26f},window);
    for(int d:{-1,1}) {
        m.beam({mid,0,11.34f},{mid,d*7.04f,10.31f},length+.8f,.26f,roofing);
        m.beam({mid,d*6.37f,9.01f},{mid,d*(half+.59f),8.25f},length+.69f,.28f,roofing);
        m.block({mid,d*(half+.53f),8.18f},{length+.39f,.283f,.49f},trim);
    }
    for(int i=0;i<bays;i++){
        float x=(i+.5f)*spacing;
        float post=x-spacing*.5f;
        Mat door=mat(s.choose<U>({0x87644a,0x876b54,0x745a47,0x866c5b,0xb28d63,0xb39b76,0xd1b888}),Enamel);
        m.block({x,-half+.23f,2.61f},{spacing-.87f,.34f,5.22f},door);
        m.block({x,-half-.21f,5.41f},{spacing-.55f,.57f,.49f},deck);
        m.block({x,-half,6.69f},{spacing-1.04f,.32f,1.92f},window);
        m.block({x,-half-.1f,6.77f},{spacing,.208f,.106f},kerb);
        m.block({post,-half,4.072f},{.94f,1.34f,8.144f},tint(trim,s.range(.81f,.995f)));
        m.block({post,-half-.13f,.756f},{1.089f,1.49f,1.512f},kerb);
        for(int j=0;j<5;j++) {
            float u=post+j*spacing/5;
            m.block({u,-half-.173f,6.69f},{.109f,.11f,1.92f},kerb);
            m.block({u,-6.573f,9.63f},{.171f,.421f,1.304f},trim);
        }
        for(float z:{1.13f,3.22f,4.71f})
            m.block({x,-half+.037f,z},{spacing-.87f,.052f,.068f},tint(door,.69f));
        m.pipe({post+.44f,-half-.734f,0},{post+.44f,-half-.734f,8.22f},.092f,frame,7);
        if(i%3==1)m.block({x,-half-.64f,5.78f},{.48f,.827f,.26f},grey);
        if(i%5==0)m.pipe({x,2,11.1f},{x,2,12.37f},.214f,frame,8);
    }
    // Keep the first few loading bays hollow behind the portal.
    m.block({27.8f,0,2.847f},{1.94f,8.94f,5.699f},tar);
    m.block({14.37f,0,.021f},{31.45f,10.95f,.042f},deck);
}

void apronEntrance(Mesh &m,float y) {
    const Mat mesh=mat(0x555754,Galvanized),paint=mat(0x295155,Enamel);
    const Mat safety=mat(0xe6ad46,Enamel);
    for(float a=y+1;a<344;a+=2.79f){
        if((a>201 && a<215)||(a>296 && a<312))continue;
        V p{9.61f,a,quay};
        m.pipe(p,p+up*2.139f,.049f,mesh,7);
        m.beam(p+up*2.018f,p+north*2.787f+up*2.018f,.043f,.063f,mesh);
        for(int i=0;i<24;i++){
            V lo=p+north*(i*2.79f/24);
            m.beam(lo+up*.08f,lo+up*2.019f,.012f,.014f,mesh);
        }
        for(int i=0;i<9;i++){
            V lo=p+up*(.12f+i*.219f);
            m.beam(lo,lo+north*2.79f,.012f,.014f,mesh);
        }
    }
    for(float a:{199.3f,216.8f,295.21f,313.6f}){
        V base{8.91f,a,quay};
        m.pipe(base,base+up*3.99f,.063f,frame,10);
        V panel=base+V(0,-.083f,3.39f);
        m.bevel(panel,{1.25f,.052f,1.52f},.017f,frame);
        m.block(panel-north*.027f,{1.226f,.008f,1.496f},paint);
        V face=panel-north*.034f;
        const Mat ink=mat(0xe6e2d6,Enamel);
        for(float sign:{-1.f,1.f}){
            m.block(face+up*(.689f*sign),{1.104f,.003f,.022f},ink);
            m.block(face+east*(.541f*sign),{.022f,.003f,1.39f},ink);
            V bolt=face+up*(.638f*sign);
            m.pipe(bolt,bolt-north*.012f,.016f,frame,8);
        }
        lettering(m,face+up*.219f,east,up,"P",.618f,ink,1.88f);
        V arrow=face-up*.371f;
        m.block(arrow-east*.09f,{.547f,.005f,.104f},ink);
        m.triangle(arrow+V(.125f,0,-.175f),arrow+east*.411f,arrow+V(.125f,0,.175f),ink);
        for(int i=0;i<3;i++){
            V bollard=base+east*(.74f+i*1.42f);
            m.pipe(bollard,bollard+up*1.037f,.077f,safety,8);
        }
    }
    for(float a:{209.f,304.f}){
        V p{14.48f,a,quay};
        m.block(p+up*1.443f,{2.863f,2.07f,2.886f},paint);
        m.block(p+up*1.91f,{2.891f,2.114f,1.201f},window);
        m.block(p+up*2.94f,{3.42f,2.59f,.289f},shed);
        m.block(p+up*2.712f,{3.07f,2.219f,.274f},red);
    }
}

void pierThirty(Mesh &m) {
    Seed s(712973);
    const float y0=wharf::northLimit,y1=y0+199.94f,len=266.5f;
    finger(m,s,y0,y1,len,true,false);
    m.block({7.94f+len/2,(y0+y1)*.5f,quay+.018f},{len-.8f,y1-y0-2.12f,.024f},mat(0x6a675e,Asphalt));
    for(int j=0;j<11;j++) for(int i=0;i<77;i++){
        float x=18+i*3.1f,y=y0+9+16*j;
        if(s.chance(.24f) && (x>83 || x<38)) parked(m,s,{x,y,quay});
        if(x<54){
            Mat stripe=mat(0xc5bfad,Striping);
            m.plane({x-1.55f,y,quay+.034f},east*.106f,north*5.16f,stripe);
            m.plane({x,y+2.58f,quay+.034f},east*3.101f,north*.103f,stripe);
        }
    }
    for(float x:{16.f,92.2f,175.1f,259.1f}) for(float y:{y0+46,y0+111,y0+181}){
        V bottom{x,y,quay},top{x,y,quay+s.range(9,11.7f)};
        m.pipe(bottom,bottom+up*1.31f,.462f,wall);
        m.cone(bottom,top,.17f,.092f,frame,7);
        m.beam(top-north,top+north,.173f,.21f,grey);
        for(int d:{-1,1}) m.block(top+north*d,{.81f,.55f,.31f},grey);
    }
    for(float x:{23.f,191.f,268.f}) {
        V pos{x,y0+4.1f,quay};
        m.pipe(pos,pos+up*4.7f,.058f,frame);
        m.block(pos+up*3.38f,{.47f,.085f,.69f},shed);
        m.block(pos+up*3.58f,{.47f,.09f,.17f},red);
    }
    for(int j=0;j<13;j++){
        float x=133+6.2f*j;
        if(s.chance(.42f)) continue;
        Mat paint=mat(s.choose<U>({0x675e4d,0xb05036,0x234956,0xe6e3dd,0x304251}));
        m.block({x,y0+95,quay+1.32f},{5.99f,2.52f,2.64f},paint);
        for(int i=-9;i<=9;i++) m.block({x+.31f*i,y0+93.68f,quay+1.32f},{.089f,.14f,2.64f},tint(paint,.83f));
    }

    apronEntrance(m,y0);
    // The outside edge turns at Red's. Leave the gap to Pier 28 open.
    for(float x=39;x<114;x+=s.range(4.37f,7.98f))
        parked(m,s,{x,359.27f+s.around(.55f),quay});
    northernShed(m,s,28,202.16f,36.73f,25);
    northernShed(m,s,26,228.9f,44.12f,30);
}

// The north loading apron of Pier 38 faces Brannan Street Wharf. The end
// by the bulkhead has a mezzanine, a narrow fire stair and steel sash.
void wharfLoadingApron(Mesh &m,float bay,float y,int count){
    Seed s(75183);
    const Mat lime=mat(0xeae9e1,Stucco),seam=mat(0xc3c2b9,Concrete);
    const Mat iron=mat(0x434b45,Metal),slate=mat(0x293532,DarkWindow);
    const Mat sage=mat(0x466946,Enamel),steel=mat(0x72776d,Galvanized);
    m.block({bay*count*.5f,y+.224f,4.057f},{bay*count,.551f,8.114f},lime);
    m.block({bay*count*.5f,y+.452f,8.186f},{bay*count,.31f,.66f},lime);
    m.block({bay*count*.5f,y+.475f,8.562f},{bay*count,.361f,.121f},iron);
    auto light=[&](V p,float width,float h,int nx,int nz){
        m.block(p,{width,.105f,h},iron);
        float dx=width/nx,dz=h/nz;
        for(int i=0;i<nx;i++)for(int j=0;j<nz;j++){
            V c=p+V((i+.5f)*dx-width*.5f,.056f,(j+.5f)*dz-h*.5f);
            m.plane(c,east*(dx-.034f),up*(dz-.031f),tint(slate,s.range(.63f,1.26f)));
        }
    };
    for(int i=0;i<count;i++){
        float x=(i+.5f)*bay;
        V p{x,y+.534f,0};
        V jamb=p-east*(bay*.5f);
        m.block(jamb+up*4.034f,{.16f,.047f,8.062f},tint(lime,.973f));
        if(i==0){
            m.block(p+V(-1.72f,.09f,5.124f),{1.311f,.161f,2.334f},seam);
            m.block(p+V(-1.72f,.194f,5.117f),{1.142f,.06f,2.147f},iron);
            m.block(p+V(1.48f,.087f,5.691f),{1.381f,.159f,.798f},slate);
            lettering(m,p+V(1.48f,.177f,5.72f),-east,up,"PIER 38",.186f,lime);
            continue;
        }
        if(i==1){
            for(int k=-1;k<=1;k++)light(p+V(k*1.782f,0,5.911f),1.649f,1.97f,4,5);
            light(p+up*1.86f,5.149f,3.72f,10,7);
            for(int k=-2;k<=2;k++){
                V door=p+V(k*.971f,.181f,1.257f);
                m.block(door,{.961f,.091f,2.527f},iron);
                m.block(door+north*.062f,{.796f,.036f,2.123f},tint(seam,s.range(.76f,1.09f)));
                m.block(door+north*.099f+up*.471f,{.762f,.021f,.05f},steel);
            }
            continue;
        }
        m.block(p+up*2.515f,{bay-.997f,.132f,5.03f},iron);
        Mat leaf=tint(sage,s.range(.81f,1.25f));
        for(int k=-1;k<=1;k++){
            V panel=p+V(k*1.614f,.074f,2.467f);
            m.block(panel,{1.579f,.057f,4.907f},tint(leaf,s.range(.879f,1.073f)));
            for(int rib=0;rib<15;rib++){
                m.block(panel+V((rib-7)*.106f,.04f,0),{.018f,.027f,4.853f},tint(leaf,.872f));
            }
        }
        if(i==3 || i==14 || (i%9==2 && i>8))light(p+V(0,.156f,3.911f),4.794f,1.881f,8,4);
        if(i==5){
            m.block(p+V(0,.117f,5.032f),{5.104f,.397f,.467f},iron);
            m.block(p+V(0,.162f,3.791f),{4.784f,.088f,2.037f},tint(seam,.72f));
            for(int j=-2;j<=2;j++)m.block(p+V(.964f*j,.209f,3.789f),{.034f,.044f,2.03f},steel);
        }
        if(i%4==2){
            V c=p+V(-1.561f,.16f,1.162f);
            m.block(c,{1.041f,.064f,2.324f},lime);
            m.block(c+north*.049f,{.884f,.056f,2.133f},iron);
            m.bevel(c+north*.092f+up*.591f,{.312f,.036f,.194f},.006f,seam);
        }
        if(i%2==0){
            m.pipe(jamb+up*6.77f,jamb+V(0,.518f,6.616f),.036f,steel,7);
            m.bevel(jamb+V(0,.514f,6.58f),{.457f,.41f,.129f},.009f,iron);
        }
        if(i%6==0){
            V a=jamb+north*.112f;
            m.pipe(a,a+up*8.063f,.078f,seam,9);
            for(float h:{.51f,3.413f,6.366f})m.pipe(a+up*h,a+up*(h+.076f),.101f,steel,9);
        }
    }
    // Exterior steps descend away from the office building.
    V landing{.491f,y+1.396f,4.252f};
    m.block(landing,{1.572f,1.281f,.166f},iron);
    for(int side:{-1,1}){
        V a=landing+V(.731f,.568f*side,0),b=a+V(5.831f,0,-4.252f);
        m.beam(a,b,.128f,.207f,iron);
        m.pipe(a,a-up*4.252f,.062f,iron,7);
        m.pipe(a-east*1.421f+up*1.097f,a+up*1.097f,.031f,iron);
        for(float h:{.52f,1.097f})m.pipe(a+up*h,b+up*h,.032f,iron);
        for(int i=0;i<=8;i++){
            V p=mix(a,b,i/8.f);
            m.pipe(p,p+up*1.097f,.027f,iron,8);
        }
    }
    for(int i=0;i<24;i++){
        V p=landing+V(.79f+(i+.5f)*5.831f/24,0,-(i+.5f)*4.252f/24);
        m.block(p,{.268f,1.112f,.043f},steel);
    }
    for(int i=0;i<=12;i++){
        V p{-.217f+i*1.04f,y+2.279f,0};
        m.pipe(p,p+up*2.208f,.031f,iron);
        if(!i)continue;
        for(float h:{.074f,1.939f,2.119f})m.pipe(p+up*h,p+up*h-east*1.04f,.029f,iron);
        for(int j=1;j<9;j++){
            V c=p-east*.116f*j;
            m.pipe(c,c+up*2.151f,.012f,iron,5);
        }
    }
}
void pierShed(Mesh &m,float x0,float center,float length,float width) {
    Seed s(9218);
    auto f=m.place(Frame({x0,center,quay}));
    const Mat weathered=mat(0xcac6b8,Concrete),rib=mat(0xb6afa0,Concrete);
    const Mat door=mat(0x596765,Enamel),trim=mat(0xe3dfcf,Stucco);
    const Mat metal=mat(0x626762,Metal),steel=mat(0x6d746c,Enamel);
    float half=width*.5f;
    bool loadingShed=center==wharf::pierCenter;
    m.block({length/2,0,4.11f},{length,width-.68f,8.22f},wall);
    if(loadingShed){
        m.block({length/2,0,8.48f},{length,width*.41f,1.396f},wall);
    }else{
        m.block({length/2,0,8.69f},{length,width*.41f,3.66f},wall);
    }
    for(int d:{-1,1}){
        // Raised central monitor with clerestory vents and two lean-to roofs.
        V roofA{.5f*length,0,11.87f},roofB{.5f*length,d*(half*.42f+.24f),10.42f};
        V roofC{.5f*length,d*(half*.391f),9.58f},roofD{.5f*length,d*(half+.57f),8.14f};
        if(loadingShed){
            roofA.z=9.481f;
            roofB.z=9.143f;
            roofC.z=8.561f;
        }
        m.beam(roofA,roofB,length+.74f,.32f,grey);
        m.beam(roofC,roofD,length+.54f,.24f,rib);
        m.beam(roofD-east*.5f*length,roofD+east*.5f*length,.32f,.51f,trim);
        m.block({length/2,d*half,.38f},{length,.58f,.76f},wall);
        int count=roundf(length/6.12f);
        float bay=length/count;
        bool northApron=d==1 && loadingShed;
        if(northApron)wharfLoadingApron(m,bay,half,count);
        for(int i=0;i<count;i++) {
            float x=bay*(i+.5f),y=half*d;
            if(northApron){
                m.block({x,half*.42f,8.853f},{bay,.16f,.582f},window);
                continue;
            }
            m.block({x,y,4.37f},{bay-.035f,.47f,7.23f},tint(weathered,s.range(.854f,1.084f)));
            m.block({x-.5f*bay,y+.29f*d,4.03f},{.32f,.33f,8.06f},rib);
            bool entrance=(i%6==1 || i%9==5);
            Mat c=entrance?tint(door,s.range(.69f,1.17f)):tint(weathered,s.range(.74f,.974f));
            float w=bay-.82f;
            m.block({x,y+.239f*d,2.7f},{w,.048f,5.26f},c);
            if(entrance){
                m.block({x,y+.32f*d,5.46f},{w+.21f,.289f,.38f},steel);
                for(int j=1;j<=39;j++) m.block({x,y+.273f*d,j*.13f},{w,.027f,.016f},tint(c,.61f));
            } else {
                for(int j=0;j<4;j++) m.block({x+(j-1.5f)*w/4,y+.27f*d,2.99f},{w/4-.045f,.054f,4.53f},tint(c,s.range(.89f,1.1f)));
            }
            float y0=y+.25f*d;
            m.block({x,y0,6.84f},{w,.09f,2.01f},window);
            for(int j=0;j<10;j++) {
                Mat glass=tint(mat(0x344443,Glass),s.range(.77f,1.41f));
                m.block({x+w*(j-4.5f)/10,y0+.07f*d,6.87f},{w/10-.045f,.062f,1.85f},glass);
                m.block({x+w*(j-5)/10,y0+.121f*d,6.87f},{.051f,.061f,1.94f},metal);
            }
            for(float z:{5.87f,6.36f,6.84f,7.33f,7.79f}) m.block({x,y0+.131f*d,z},{w,.084f,.059f},steel);
            m.block({x,y0+.168f*d,5.8f},{w+.15f,.25f,.121f},trim);
            float zBand=loadingShed?8.853f:10.f;
            m.block({x,half*d*.42f,zBand},{w+.52f,.16f,.77f},window);
            for(int j=0;j<6;j++)m.block({x+w*(j-3)/6,half*d*.42f+.12f*d,zBand},{.13f,.21f,.83f},rib);
            if(i%3==2){
                float a=x+.5f*bay,b=y0+.44f*d;
                m.pipe({a,b,.22f},{a,b,8.21f},.089f,frame,8);
                for(int j=0;j<4;j++) m.pipe({a,b,.33f+2*j},{a,b,.45f+2*j},.11f,metal,7);
                m.pipe({a,b,.19f},{a,b+.36f*d,.14f},.09f,metal);
            }
            if(i%4==0){
                V p{x-.44f*bay,y+.46f*d,5.4f};
                m.bend(p,p+north*d*.86f,p+north*d*.86f-up*.39f,.051f,steel,5);
                m.cone(p+north*d*.86f-up*.64f,p+north*d*.86f-up*.38f,.32f,.07f,door);
                m.oval(p+north*d*.86f-up*.65f,{.23f,.23f,.081f},trim);
            }
        }
    }
    if(loadingShed)return;
    m.block({length/2,0,11.87f},{length+.71f,.49f,.35f},rib);
    for(int i=0;i<10;i++){
        V p{s.range(16,length-5),s.range(-4,4),11.45f};
        m.pipe(p,p+up*1.64f,.34f,metal);
        m.pipe(p+up*1.4f,p+up*1.89f,.48f,steel);
    }
}

void pier38(Mesh &m){
    using namespace wharf;
    Seed s(85765);
    // The finger runs a little north of the perpendicular to the seawall.
    // A wedge of timber decking widens out under the external stair.
    V pivot{shedX+2.23f,pierCenter,0};
    Frame fingerFrame=spin(pivot,shedAngle).local(Frame(-pivot));
    float northFace=pierCenter+shedWidth*.5f+5.63f;
    V end=fingerFrame.point({50.72f,northFace,quay-.011f});
    V base{13.81f,pierApron-.027f,quay-.014f};
    m.polygon({base,end,{14.113f,end.y-7.306f,end.z}},-up*.741f,tie,wood);
    for(int i=0;i<127;i++){
        V a=mix(base,end,(i+.5f)/127.f);
        float len=a.y-mix(end.y-7.306f,end.y,(i+.5f)/127.f);
        m.block(a-north*(len*.5f)-up*.037f,{.291f,len,.083f},tint(tie,s.range(.83f,1.284f)));
    }
    for(int i=0;i<10;i++){
        V a=mix(base,end,i*.1f);
        m.cone(a-up*4,a+up*.21f,.236f,.213f,wood,11);
        m.pipe(a+up*.154f,a+up*.223f,.22f,tar,10);
        m.beam(a-up*.219f,mix(base,end,(i+1)*.1f)-up*.219f,.27f,.32f,wood);
    }
    {
        auto aligned=m.place(fingerFrame);
        finger(m,s,pierBack,northFace,274.32f,false,true);
        auto height=m.place(scaled(up*(quay*.124f),{1,1,.876f}));
        pierShed(m,pivot.x,pierCenter,260.23f,shedWidth);
        for(float x=34.3f;x<279;x+=17.22f){
            V p{x,northFace-1.2f,quay};
            if(s.chance(.46f)){
                m.block(p+up*.429f,{.48f,.53f,.874f},tint(wall,1.27f));
                m.block(p+up*.89f,{.54f,.62f,.089f},grey);
                m.block(p+up*.78f+north*.27f,{.21f,.021f,.082f},red);
            }else{
                m.pipe(p,p+up*.72f,.139f,mat(0x9c8142,Enamel));
                m.pipe(p+up*.5f,p+up*.641f,.142f,rubber);
            }
        }
    }
    // Leave the paved forecourt, parking and kayak storage open to Townsend.
    // The warehouse entrance lies well out on the pier, behind the lot.
    auto pier=m.place(pier40::spur().local(Frame(-up*quay)));
    finger(m,s,-20.17f,19.62f,212.f,false,true);
    pierShed(m,71.13f,.38f,146.31f,30.72f);
}
}

void piers(Mesh &m) {
    pierThirty(m);
    pier38(m);
}
