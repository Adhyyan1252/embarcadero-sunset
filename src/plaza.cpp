#include "pedestrian.hpp"

namespace {
using namespace wharf;
// Local x follows King Street. The two recessed gates face the same curb.
const Mat green=mat(0x28423a,Enamel), darkGreen=mat(0x1e332f,Enamel);
const Mat steel=mat(0x67726c,Metal), iron=mat(0x232827,CarTrim);
const Mat copper=mat(0x6c7f70,Enamel), brass=mat(0xbb9660,Brass);
const Mat ceramic=mat(0xdacbb5,Ceramic), ink=mat(0x111817,Letter);
const Mat cream=mat(0xf9efda,Letter), orange=mat(0xea5b19,Enamel);
const Mat lit=mat(0xffe6b8,Light), glass=mat(0x3d4540,StoreGlass);
const Mat slab=mat(0xb6ac9e,Aggregate), stone=mat(0x857d72,Granite);
const Mat brick=mat(0x96462c,Brick), pavement=mat(0x96684c,Cobble);
const Mat banner=mat(0x141719,Fabric), silk=mat(0xed5811,Fabric);
const Mat oak=mat(0x71432c,Plank), tar=mat(0x463d33,Rubber);

void plazaPaving(Mesh &m) {
    // Large scored slabs with a pair of commemorative brick courses, tree
    // grilles, expansion joints and metal catch basins at the bottom edge.
    m.plane({81.5f,-gateSetback*.5f,0},east*173.f,north*gateSetback,mat(0x98948b,PlazaSlab));
    for(int k=-2;k<66;k++){
        float x=k*2.4384f;
        m.plane({x,-gateSetback*.5f,.0008f},east*(k%5?.009f:.018f),north*gateSetback,stone);
    }
    for(int k=0;k*2.4384f+.82f<gateSetback;k++)
        m.plane({81,-k*2.4384f-.82f,.001f},east*174,north*.014f,stone);
    for(auto [y,w]:vector<pair<float,float>>{{-3.91f,.692f},{-8.137f,.38f},{-11.61f,.45f}}){
        m.plane({97.5f,y,.002f},east*140,north*w,pavement);
        for(int d:{-1,1})
            m.plane({97.5f,y+d*(w*.5f+.075f),.0021f},east*140,north*.151f,stone);
    }
    // Rectangular utility hatches in the paving next to the central steps.
    for(V p:{V(14.062f,-5.318f,.003f),V(20.686f,-9.119f,.003f),V(1.371f,-5.011f,.003f)}) {
        m.bevel(p,{1.176f,.766f,.018f},.008f,stone);
        m.bevel(p+up*.009f,{1.107f,.693f,.013f},.005f,iron);
        for(int d:{-1,1}) {
            V q=p+V(d*.273f,0,.016f);
            Mat cover=mat(0x756a57,WearPlate);
            m.bevel(q,{.537f,.661f,.011f},.003f,cover);
            for(int k=-6;k<=6;k++){
                for(int i=-4;i<=4;i++){
                    V rivet=q+V(.053f*i,.046f*k,.005f);
                    float sign=(i+k)%2?1.f:-1.f;
                    V ridges{.011f,sign*.011f,0};
                    m.beam(rivet-ridges,rivet+ridges,.005f,.004f,cover);
                }
            }
            for(int i:{-1,1})
                m.pipe(q+V(.213f*d,.281f*i,.005f),q+V(.213f*d,.281f*i,.009f),.019f,iron,10);
        }
    }
    for(float x:{30.42f,44.76f}){
        V base{x,-8.13f,.004f};
        m.pipe(base,base+up*.004f,.694f,stone,48);
        m.pipe(base+up*.004f,base+up*.006f,.603f,green,48);
        m.ring(base+up*.006f,up,.559f,.012f,brass,48,5);
        m.pipe(base+up*.006f,base+up*.008f,.318f,brass,40);
        for(int i=0;i<24;i++){
            V axis=bearing(i*tau/24);
            m.beam(base+axis*.372f+up*.009f,base+axis*(i%2?.445f:.51f)+up*.009f,.023f,.005f,brass);
        }
        for(float a:{-1.f,1.f}) {
            for(int k=-5;k<5;k++){
                V q=base+V(.014f*(25-k*k)*a,.041f*k,.011f);
                m.beam(q,q+V(.014f*(-2*k-1)*a,.041f,0),.016f,.006f,iron);
            }
        }
    }
    Seed r(61721);
    for(int j=0;j<1411;j++){
        V p{r.range(-5.f,98.f),r.range(.156f-gateSetback,-.2f),.006f};
        if(j%5==0){
            V axis=r.circle();
            float l=r.range(.029f,.089f);
            m.triangle(p+axis*l,p+cross(axis,up)*l*.39f+up*.006f,p-axis*l,mat(0x8e683e,Leaf));
        }else m.oval(p,{.013f,.021f,.002f},tint(stone,r.range(.54f,1.07f)),5,3);
    }
    for(float x:{-3.25f,18.4f,61.3f}){
        V p{x,.292f-gateSetback,.01f};
        m.block(p,{1.233f,.434f,.028f},iron);
        for(int i=-17;i<=17;i++)
            m.block(p+V(i*.034f,0,.017f),{.019f,.418f,.019f},steel);
        for(int d:{-1,1})m.block(p+north*(.209f*d)+up*.018f,{1.26f,.034f,.024f},steel);
    }
}

void globe(Mesh &m,V base,float height) {
    m.lathe(base,{{.15f,0},{.15f,.094f},{.127f,.148f},{.105f,.36f},{.11f,.401f},
                 {.103f,.448f},{.069f,.523f},{.057f,height-.31f},{.092f,height-.279f},
                 {.091f,height-.217f},{.15f,height-.114f},{.147f,height-.042f}},green,18,true);
    for(int i=-1;i<=1;i++) {
        V center=base+V(.559f*i,0,height-.393f*abs(i));
        if(i) {
            m.bend(base+up*(height-.96f),center-up*.734f,center-up*.169f,.047f,green);
            m.bend(base+up*(height-.49f),center-up*.52f,center-up*.173f,.026f,green);
        }
        m.cone(center-up*.253f,center-up*.112f,.084f,.17f,green);
        m.oval(center,{.186f,.186f,.216f},mat(0xeeeade,Enamel),18,13);
        m.ring(center,up,.187f,.009f,copper,18,4);
        m.ball(center+up*.233f,.042f,brass);
    }
}

void usherLane(Mesh &m,float x,float y) {
    for(float b:{0.f,-1.71f}){
        V p{x,y+b,.012f};
        m.lathe(p,{{0,0},{.189f,0},{.205f,.017f},{.157f,.037f},{.046f,.056f},
                   {.031f,.183f},{.03f,.813f},{.048f,.847f},{.048f,.976f},{0,.98f}},iron,12);
        m.pipe(p+up*.81f,p+up*.899f,.043f,orange);
        if(b==0)continue;
        for(int j=0;j<9;j++){
            float t=j/9.f;
            auto ribbon=[&](float u){ return p+V(0,u*1.71f,.928f-.043f*sinf(u*pi)); };
            m.beam(ribbon(t),ribbon(t+1/9.f),.007f,.077f,banner);
        }
        lettering(m,p+V(-.007f,.859f,.888f),-north,up,"SAN FRANCISCO GIANTS",.04f,cream,1.69f,.82f);
    }
}

void concourse(Mesh &m) {
    // The gate opens into a cross aisle under the stands. From the street
    // you can see the stair nosings and handrails past the end of the aisle.
    m.block({0,16.19f,-.136f},{8.27f,9.8f,.259f},slab);
    m.block({0,17.1f,4.907f},{8.27f,8.03f,.218f},slab);
    m.block({0,20.64f,2.46f},{8.27f,.32f,5.06f},ceramic);
    m.block({.094f,16.718f,2.4f},{.217f,7.51f,4.8f},brick);
    m.block({2.972f,16.718f,2.4f},{.263f,7.58f,4.8f},ceramic);
    for(int i=0;i<17;i++){
        float z=(i+1)*.157f, y=13.176f+i*.292f;
        m.block({1.527f,y-.021f,z*.5f},{2.674f,.3f,z},slab);
        m.block({1.527f,y-.157f,z},{2.658f,.072f,.028f},stone);
        m.block({1.527f,y-.196f,z-.012f},{2.646f,.01f,.017f},ceramic);
    }
    m.block({1.53f,18.99f,2.585f},{2.672f,2.78f,.168f},slab);
    for(float x:{.356f,1.527f,2.694f}){
        for(int i:{0,4,8,12,16}){
            V p{x,13.13f+.292f*i,.157f*(i+1)};
            m.pipe(p,p+up*.938f,.027f,green);
            m.pipe(p,p+up*.046f,.067f,steel);
        }
        V a{x,13.13f,1.095f},b=a+V(0,.292f*16,.157f*16);
        for(float dz:{0.f,-.39f}){
            m.pipe(a+up*dz,b+up*dz,.028f,green);
            m.pipe(b+up*dz,b+up*dz+north*1.36f,.028f,green);
            m.pipe(a+up*dz,a+up*dz-north*.26f,.028f,green);
        }
        m.pipe(a-north*.26f,a-north*.26f-up*.39f,.028f,green);
    }
    // A recessed concessions window with a tiled return and steel sill.
    m.block({-1.65f,17.1f,2.38f},{3.38f,.19f,4.79f},ceramic);
    m.block({-1.65f,15.37f,.514f},{3.4f,.714f,1.03f},brick);
    m.bevel({-1.65f,15.33f,1.042f},{3.45f,.938f,.082f},.014f,steel);
    m.block({-1.65f,15.82f,3.761f},{3.4f,2.12f,2.115f},green);
    m.block({-1.65f,14.743f,3.107f},{3.38f,.064f,.43f},iron);
    lettering(m,{-1.65f,14.697f,3.107f},east,up,"BALLPARK CLASSICS",.173f,ceramic,1.715f,.88f,3.12f,.014f);
    for(int i=-1;i<=1;i++){
        V center{-1.65f+1.047f*i,16.58f,2.21f};
        m.bevel(center,{1.01f,.073f,.666f},.027f,iron);
        m.plane(center-north*.041f,east*.954f,up*.611f,mat(0x40261a,Light));
        m.plane(center+V(0,-.046f,.221f),east*.905f,up*.118f,mat(0xe87e39,Light));
        for(int row=0;row<4;row++){
            float width=.453f+.083f*((row+3+i)%3);
            V p=center+V(-.411f+.5f*width,-.048f,.082f-.099f*row);
            m.plane(p,east*width,up*.035f,lit);
            m.plane(p+east*(.777f-.5f*width),east*.085f,up*.038f,lit);
        }
        m.bevel({-1.65f+1.051f*i,15.352f,1.266f},{.323f,.207f,.344f},.026f,iron);
    }
    for(float y:{7.34f,11.526f,14.391f,17.844f}){
        for(int side:{-1,1}){
            V base{side*1.473f,y,4.177f};
            m.block(base,{1.432f,.216f,.086f},steel);
            m.bevel(base-up*.059f,{1.33f,.177f,.056f},.016f,lit);
            for(float dx:{-.525f,.525f})
                m.pipe(base+east*dx,base+east*dx+up*.914f,.014f,iron,6);
        }
    }
    for(int i=0;i<3;i++){
        float x=-2.171f+.125f*i;
        m.pipe({x,.14f,4.016f},{x,13.21f,4.016f},.049f,i==1?steel:green);
        for(float y:{2.146f,5.511f,8.71f,11.93f})
            m.pipe({x,y,4.016f},{x,y+.091f,4.016f},.068f,iron);
    }
}

void portal(Mesh &m,float x) {
    auto level=m.place(Frame({x,0,0}));
    // The entry has real depth. The sightline continues beyond the
    // turnstiles toward a second set of lights under the seating deck.
    m.block({0,5.76f,-.119f},{8.32f,13,.232f},slab);
    m.block({0,6.54f,5.153f},{5.72f,13.2f,.343f},ceramic);
    concourse(m);
    for(float y:{.54f,3.23f,6.48f,10.051f}){
        m.block({0,y,4.822f},{5.65f,.292f,.293f},green);
        for(int i=-2;i<=2;i++){
            V p{i*ticketLane,y,4.641f};
            m.pipe(p,p+up*.064f,.153f,iron,10);
            m.pipe(p,p-up*.021f,.126f,lit,10);
        }
        for(float d:{-1.f,1.f}) {
            m.block({d*2.692f,y,2.52f},{.543f,.621f,5.04f},brick);
            m.block({d*2.692f,y,.613f},{.643f,.703f,1.227f},stone);
        }
    }
    for(int d:{-1,1}){
        V a{d*2.312f,-.247f,0};
        m.bevel(a+up*2.434f,{.138f,.286f,4.867f},.017f,darkGreen);
        for(int i=0;i<13;i++){
            V q=a+V(.013f*d,.128f*i+.149f,.147f);
            m.pipe(q,q+up*3.116f,.024f,green,6);
            m.cone(q+up*3.1f,q+up*3.264f,.055f,.001f,iron,6);
        }
        for(float z:{.193f,.472f,2.677f,3.031f})
            m.block(a+V(0,.893f,z),{.087f,1.688f,.067f},green);
    }
    for(int lane=-2;lane<=2;lane++) {
        V p{lane*ticketLane,.341f,0};
        m.bevel(p+up*.46f,{.257f,.811f,.931f},.043f,steel);
        m.bevel(p+up*.93f,{.274f,.831f,.093f},.039f,iron);
        m.bevel(p+V(0,-.281f,1.023f),{.211f,.227f,.183f},.032f,iron);
        m.block(p+V(0,-.397f,1.049f),{.147f,.017f,.047f},mat(0x4fce96,Neon));
        m.block(p+V(0,-.413f,.71f),{.183f,.014f,.221f},green);
        lettering(m,p+V(0,-.425f,.71f),east,up,std::to_string(3+lane),.118f,cream);
        if(lane<2)m.pipe(p+V(.106f,.097f,.719f),p+V(.248f,.097f,.719f),.098f,iron);
    }
    // Ticket readers sit directly below the illuminated lane arrows.
    for(int lane=-2;lane<2;lane++){
        V p{(lane+.5f)*ticketLane,1.627f,3.061f};
        m.bevel(p,{.773f,.135f,.278f},.023f,iron,2);
        m.plane(p-north*.069f,east*.688f,up*.201f,mat(0x112121,Enamel));
        for(int d:{-1,1}){
            V joint=p+east*(d*.256f);
            m.pipe(joint+up*.132f,joint+up*1.971f,.014f,iron,7);
            V arrow=p+V(-.213f,-.081f,.037f);
            m.beam(arrow+east*(d*.061f),arrow-up*.062f,.021f,.009f,mat(0x83dd99,Light),north);
        }
        lettering(m,p+V(.081f,-.08f,0),east,up,"ENTRY",.072f,lit,1.581f,.92f);
    }
    for(float offset:{-2.154f,0.f,2.154f})usherLane(m,offset,-.598f);
}

}

// A tripod drops the bar under each entering fan while raising the next
// one behind them.
void gateTripods(Mesh &m,float t) {
    auto local=m.place(kingFront());
    for(int portal=0;portal<2;portal++) {
        float center=gateCenter(portal);
        for(int lane=-2;lane<2;lane++) {
            float baseTime=gateRelease(portal,lane<0?-1:1);
            float crossing=baseTime+queueRamp*.5f+(firstFan+.438f)/queueSpeed;
            float turn=(lane==-2 || lane==0)?smooth(crossing-.45f,crossing+.38f,t):0;
            V hub{center+lane*ticketLane+.222f,.438f,.716f};
            V axis=unit(east-up);
            for(int arm=0;arm<3;arm++){
                float angle=tau*(arm+turn)/3;
                V bar=rotate(east,axis,-angle);
                m.pipe(hub,hub+bar*.619f,.022f,steel,10);
                m.ball(hub+bar*.619f,.022f,iron,8);
            }
        }
    }
}

namespace {
void entranceSign(Mesh &m,float x) {
    // Narrow sign within each opening, mounted against the steel lattice.
    auto f=m.place(scaled({x,-.185f,5.173f},{.851f,1,.817f}));
    Mat pine=mat(0x293e38,Enamel),lip=mat(0x873727,Enamel),red=mat(0xdd5836,Enamel);
    m.bevel({0,.104f,0},{4.789f,.256f,2.612f},.031f,pine,2);
    for(int d:{-1,1}){
        m.block({0,-.068f,d*1.281f},{4.78f,.104f,.047f},iron);
        m.block({d*2.376f,-.052f,0},{.048f,.121f,2.564f},iron);
        for(float z:{-1.07f,-.583f,.661f,1.041f})
            m.pipe({d*2.313f,-.033f,z},{d*2.313f,-.067f,z},.023f,brass,8);
    }
    auto arch=[](float u){return V(4.623f*(u-.5f),-.083f,.168f-.348f*(2*u-1)*(2*u-1));};
    for(int i=0;i<32;i++){
        V a=arch(i/32.f),b=arch((i+1)/32.f);
        m.beam(a,b,.035f,.023f,brass,north);
        m.beam(a-up*.043f,b-up*.043f,.025f,.016f,lip,north);
    }
    for(float z:{-.472f,-.881f})m.block({0,-.073f,z},{4.681f,.039f,.033f},brass);
    {
        auto letters=m.place(Frame({0,-.201f,.391f}));
        oracleLetters(m,.674f,4.334f,.209f,false);
    }
    m.pipe({0,-.116f,-.163f},{0,-.203f,-.163f},.327f,iron,40);
    m.ring({0,-.21f,-.163f},north,.299f,.025f,red,40,8);
    // Slim the two cast characters where the F crosses the bottom of the S.
    lettering(m,{-.028f,-.224f,-.099f},east,up,"S",.265f,orange,1.69f,1.064f,2.06f,.019f);
    lettering(m,{.049f,-.244f,-.224f},east,up,"F",.279f,iron,2.43f,1.154f,2.06f,.017f);
    lettering(m,{.049f,-.253f,-.224f},east,up,"F",.279f,orange,1.392f,1.154f,2.06f,.012f);
    m.block({-.042f,-.249f,-.369f},{.138f,.018f,.031f},orange);
    lettering(m,{0,-.132f,-.667f},east,up,"HOME OF THE SAN FRANCISCO GIANTS",.119f,red,1.712f,1.144f,3.67f,.027f);
    for(int d:{-1,1}){
        V a{d*1.747f,-.128f,-1.142f};
        m.face(a+up*.165f,a+V(.54f*d,0,.132f),a+east*d*.416f,a-up*.137f,lip);
        m.triangle(a+east*d*.416f,a+V(.54f*d,0,-.157f),a-up*.137f,lip);
        m.beam(a+up*.165f,a+V(.54f*d,0,.132f),.015f,.024f,brass,north);
    }
    for(int i=-20;i<20;i++){
        auto position=[](int j){return V(.092f*j,-.17f,-1.042f-.079f*j*j/400.f);};
        V a=position(i),b=position(i+1);
        m.face(a-up*.171f,b-up*.171f,b+up*.171f,a+up*.171f,mat(0xa55539,Enamel));
        for(int d:{-1,1})m.beam(a+up*(.162f*d),b+up*(.162f*d),.02f,.021f,brass,north);
    }
    Mesh text;
    lettering(text,{0,-.198f,-1.035f},east,up,"2ND STREET GATE",.142f,cream,1.642f,1.049f,5.032f,.022f);
    for(auto &v:text.v)v.pos.z-=.079f*sqr(v.pos.x/1.84f);
    m.append(text);
}

// Split stone with a saw-cut top and irregular, punched faces. The same
// cuts run across the corners so the silhouette never separates at a joint.
void stonePedestal(Mesh &m,U seed) {
    auto field=[&](float x,float z){
        int col=int(floorf(x)),row=int(floorf(z));
        auto sample=[&](int i,int j){return random01(seed+U(i)*17389u+U(j)*13199u);};
        float a=mix(sample(col,row),sample(col+1,row),fract(x));
        float b=mix(sample(col,row+1),sample(col+1,row+1),fract(x));
        return mix(a,b,fract(z))-.5f;
    };
    Mat base=mat(0xcfc5b3,Granite);
    m.bevel({0,0,1.227f},{1.459f,1.318f,.048f},.009f,base);
    for(int side=0;side<4;side++) {
        V normal=bearing((2-side)*pi*.5f),right=cross(up,normal);
        float depth=side%2?.723f:.651f;
        float half=side%2?.651f:.723f;
        m.patch(84,73,base,[&](float u,float v) {
            float x=(2*u-1)*half,z=1.227f*v;
            float corner=smooth(half-.132f,half,fabsf(x));
            float start=smooth(1,.956f,v);
            float edge=smooth(0,.057f,min(u,1-u));
            float l=side+u;
            float coarse=field(l*7.8f,v*9-.731f*x);
            float split=field(l*16.9f,24*v+coarse*1.52f+.71f*x);
            float chips=field(l*52,v*55);
            float offset=.016f+.074f*coarse+.031f*split+.013f*chips;
            float amount=(.78f+.51f*smooth(.48f,.073f,v))*start;
            if(side==0){
                float honed=smooth(.678f,.557f,abs(x))*smooth(.183f,.089f,abs(z-.788f));
                offset=mix(offset,.005f+.002f*chips,honed);
            }
            float bevel=corner*amount*(.036f+.049f*field(fmodf(roundf(l),4.f)*9.f,v*5.f));
            return (normal*depth+right*x)*(1-bevel)+normal*(offset*edge*amount)+up*z;
        });
    }
    m.bevel({0,0,1.266f},{1.132f,.924f,.058f},.012f,mat(0x4b433d,CastBronze));
}

void memorial(Mesh &m,float x,bool pitching){
    // Original bronze ballplayers flanking the central steps. Reuse the
    // figure rig for the casting, with a fixed pose and a single patina.
    auto frame=m.place(Frame({x,-3.459f,0}));
    Mat bronze=mat(0x4b433d,CastBronze);
    stonePedestal(m,pitching?81174:87778);
    // The names belong to the plinths. The castings use the same original
    // ballplayer mesh as the rest of the scene.
    lettering(m,{0,-.662f,.788f},east,up,pitching?"GAYLORD PERRY":"ORLANDO CEPEDA",
              .064f,mat(0x5c554b,Granite),1.26f,.966f,3.171f,.006f);
    passersby::Style athlete(pitching?9967:9969,passersby::HomeJersey);
    athlete.cap=true;
    athlete.printed=athlete.shades=athlete.shorts=athlete.hood=athlete.pack=athlete.beard=false;
    athlete.scale=1.156f;
    athlete.hairdo=passersby::Crop;
    passersby::Pose pose(athlete,passersby::Listen,0,0,1.39f);
    if(pitching) {
        pose.hips={0,.028f,.874f};
        pose.upper=pitch(pose.hips,-.976f);
        pose.left.foot=spin({-.087f,.29f,0},.225f);
        pose.right.foot=pitch({.196f,-.734f,.732f},-1.403f);
        for(int side:{-1,1}) {
            auto &leg=side<0?pose.left:pose.right;
            leg.hip=pose.hips+east*(side*.084f);
            leg.ankle=leg.foot.point({0,0,.092f});
            leg.knee=passersby::joint(leg.hip,leg.ankle,.446f,.434f,{.146f*side,1,-.44f});
        }
    }
    pose.head=pose.upper.local(pitch({0,.035f,.649f},pitching?.727f:.071f));
    for(int side:{-1,1}){
        auto &arm=side>0?pose.right:pose.left;
        arm.shoulder=pose.upper.point({.195f*side,0,.46f});
        V reach=pitching ? (side>0?V(-.315f,.114f,-.411f):V(-.188f,-.416f,-.165f))
                         : (side>0?V(.028f,.054f,-.543f):V(.118f,.248f,-.377f));
        arm.wrist=arm.shoulder+reach;
        arm.elbow=passersby::joint(arm.shoulder,arm.wrist,.307f,.259f,{.35f*side,-.52f,-.52f});
        arm.hand=stand(arm.wrist,arm.wrist-arm.elbow);
    }
    Mesh casting;
    passersby::Figure{casting,athlete,pose,3}.render();
    {
        auto glove=casting.place(scaled({},V(athlete.scale)).local(pose.left.hand));
        casting.oval({0,0,.086f},{.118f,.071f,.121f},bronze,20,13);
        for(int i=-2;i<=2;i++){
            V finger{.042f*i,.017f,.236f-.014f*i*i};
            casting.cone(finger*.31f,finger,.031f,.021f,bronze,10);
            casting.ball(finger,.021f,bronze,10);
        }
    }
    for(auto &face:casting.f)face.m=bronze;
    auto player=m.place(spin({0,0,1.295f},pi+(pitching?.81f:-.091f)));
    m.append(casting);
}

void champions(Mesh &m) {
    for(int i=14;i<18;i++){
        float x=ballparkBay*i;
        for(int j=0;j<2;j++){
            V p{x,-.814f,1.279f+.668f*j};
            m.bevel(p,{.526f,.171f,.601f},.014f,brass);
            m.bevel(p-north*.091f,{.458f,.033f,.536f},.007f,mat(0x503b29,Brass));
            m.oval(p+V(0,-.117f,.077f),{.142f,.036f,.146f},brass);
            for(int k=0;k<4;k++)
                m.block(p+V(0,-.113f,-.113f-.031f*k),{.38f-.03f*(k%3),.011f,.01f},brass);
        }
    }
    for(int j=7;j<10;j++){
        float x=(j+1)*2*ballparkBay;
        V top{x,-1.197f,15.81f};
        for(int d:{-1,1}){
            float z=d>0?0:-5.485f;
            m.pipe(top+up*z+north*.631f,top+up*z,.086f,steel);
            m.pipe(top+up*z-east*1.334f,top+up*z+east*1.334f,.047f,green,8);
        }
        m.plane(top-up*2.759f,east*2.261f,up*5.473f,j%2?silk:banner);
        Mat type=j%2?ink:cream;
        lettering(m,top+V(0,-.037f,-1.417f),east,up,"SF",.918f,type,2.098f,.847f,1.673f);
        lettering(m,top+V(0,-.037f,-2.604f),east,up,"WORLD",.322f,type);
        lettering(m,top+V(0,-.037f,-3.144f),east,up,"CHAMPIONS",.241f,type,1.711f,.827f);
        lettering(m,top+V(0,-.037f,-4.313f),east,up,std::to_string(2010+2*(j%3)),.484f,type);
        for(float z:{-.39f,-3.699f,-5.112f})
            m.block(top+V(0,-.017f,z),{2.241f,.021f,.044f},type);
    }
}

void streetCart(Mesh &m,V base,float yaw){
    auto local=m.place(spin(base,yaw));
    for(int d:{-1,1}){
        V p{.61f*d,0,.221f};
        for(int side:{-1,1}){
            V a=p+north*.39f*side;
            m.ring(a,north,.173f,.042f,iron,20,6);
            m.pipe(a-north*.041f,a+north*.041f,.143f,steel,15);
            m.pipe(a-north*.057f,a+north*.059f,.046f,iron,10);
        }
    }
    m.bevel({0,0,.669f},{1.757f,.831f,.591f},.054f,steel);
    m.bevel({0,0,.983f},{1.916f,.937f,.091f},.029f,iron);
    m.block({0,-.419f,.684f},{1.446f,.027f,.434f},mat(0x8d2322,Enamel));
    lettering(m,{0,-.442f,.684f},east,up,"HOT DOGS",.159f,cream);
    for(int i=0;i<3;i++){
        V p{-.553f+.119f*i,-.25f,1.031f};
        Mat bottle=i==0?mat(0xcf2821,Enamel):mat(0xe6ae17,Enamel);
        m.lathe(p,{{.046f,0},{.046f,.169f},{.032f,.182f},{.023f,.196f},{.004f,.242f}},bottle,10);
    }
    for(int j=0;j<3;j++)m.bevel({.063f+.296f*j,0,1.086f},{.277f,.68f,.142f},.033f,steel);
    m.pipe({},up*3.037f,.026f,steel);
    for(int j=0;j<12;j++){
        auto shade=m.place(spin({},j*tau/12));
        V a{1.327f,-.356f,2.321f}, b{1.327f,.356f,2.321f};
        Mat color=j%2?banner:silk;
        m.triangle(up*2.979f,a,b,color);
        m.face(a,b,b-up*.147f,a-up*.147f,color);
        m.pipe(up*2.831f,a,.011f,steel,5);
    }
}
}

void kingPlaza(World &world) {
    Mesh &m=world.set();
    auto local=m.place(kingFront());
    plazaPaving(m);
    for(int i=0;i<2;i++) {
        portal(m,gateCenter(i));
        entranceSign(m,gateCenter(i));
    }
    {
        auto side=m.place(spin({},-pi*.5f));
        entranceSign(m,-3.116f);
    }
    memorial(m,cornerAxis-4.803f,false);
    memorial(m,cornerAxis+4.803f,true);
    champions(m);
    for(float x:{34.06f,53.25f,72.41f,91.61f,110.76f,129.82f}){
        globe(m,{x,1.727f-gateSetback,0},4.31f);
        trashCan(m,{x+.866f,1.686f-gateSetback,0},false);
        trashCan(m,{x+1.612f,1.686f-gateSetback,0},true);
    }
    for(float x:{34.38f,46.19f,68.88f}){
        for(int i=0;i<=3;i++) {
            V p{x,-2.176f-i*.076f,.739f};
            m.bevel(p,{3.16f,.069f,.068f},.009f,oak);
        }
        for(int d:{-1,1})m.bevel({x+1.23f*d,-2.287f,.505f},{.182f,.361f,.404f},.013f,green);
    }
    streetCart(m,{25.76f,-5.297f,0},-.779f);
    streetCart(m,{-18.163f,.43f,0},.11f);
    // Removable sleeves sit in the apron outside the doors. The sidewalk
    // continues behind this row into the crosswalk at Second.
    const float line=-6.792f;
    m.plane({10.859f,line,.0023f},east*24.793f,north*.872f,mat(0xaeaa9c,PlazaSlab));
    for(float dy:{-.444f,.444f})
        m.plane({10.859f,line+dy,.0026f},east*24.793f,north*.021f,stone);
    Seed paint(35767);
    for(int i=-1;i<=12;i++){
        float x=1.05f+i*1.765f;
        auto post=m.place(spin({x,line+paint.around(.018f),.0026f},paint.around(.078f)));
        Mat enamel=tint(darkGreen,paint.range(.571f,.839f));
        m.pipe({},up*.009f,.157f,stone,32);
        m.pipe(up*.008f,up*.015f,.149f,iron,32);
        m.lathe({},{{.127f,.013f},{.123f,.036f},{.123f,.892f},{.122f,.903f},
                    {.118f,.909f},{.112f,.912f},{.091f,.913f},{.025f,.914f},{0,.914f}},enamel,32);
        m.ring(up*.902f,up,.12f,.003f,iron,32,5);
        for(int d:{-1,1}){
            V hole=V(.119f*d,0,.124f);
            m.pipe(hole,hole+east*(.009f*d),.013f,iron,8);
        }
        if(i==5 || i==10) {
            m.pipe({0,-.121f,.743f},{0,-.125f,.743f},.057f,iron,28);
            m.ring({0,-.126f,.743f},north,.053f,.003f,steel,24,4);
            lettering(m,{0,-.129f,.743f},east,up,"SF",.037f,steel,1.6f);
        }
    }
    // The second line follows the curb beyond the box office, leaving
    // space for the street trees and the accessible ramp.
    for(int i=13;i<36;i++) {
        V p{-.691f+i*1.784f,.862f-gateSetback,.008f};
        if(i==18 || i==19 || i==21)continue;
        m.lathe(p,{{.178f,0},{.172f,.081f},{.163f,.179f},{.161f,.964f},
                   {.155f,.986f},{.127f,.992f},{.091f,.986f},{0,.986f}},iron,24);
        m.ring(p+up*.928f,up,.16f,.007f,darkGreen,18,4);
    }
}
