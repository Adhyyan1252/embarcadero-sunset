#include "wharf.hpp"

namespace {
using namespace wharf;
const Mat slab=mat(0xa89f8d,TrackSlab),paving=mat(0xa99b86,Cobble);
const Mat sidewall=mat(0xbdb8a6,Aggregate),rail=mat(0x705544,TrackSteel);
const Mat asphalt=mat(0x514e4a,Bitumen),groove=mat(0x2b2824,Bitumen);
const Mat cable=mat(0x403b34,Cable),brace=mat(0x6c7773,Galvanized),galv=mat(0x9c9d89,Galvanized);
const Mat green=mat(0x416782,Rail),blue=mat(0x375878,Enamel),dark=mat(0x262b28,Enamel);
const Mat warning=mat(0xe8b12a,WarningTile),red=mat(0xac3322,Enamel);
const Mat glaze=mat(0x809e98,StopGlass),cream=mat(0xe4dfce,Enamel),white=mat(0xefefe5,Letter);
const Mat amber=mat(0xff9227,Neon),tile=mat(0xad7c5f,Cobble);

void rails(Mesh &m,float start,float end) {
    auto strip=[&](float lo,float hi,float z,Mat face){
        m.face(roadPoint(lo,start,z),roadPoint(hi,start,z),
               roadPoint(hi,end,z),roadPoint(lo,end,z),face);
    };
    float y=.5f*(start+end);
    bool crossing=atCrossing(y,1.62f)||abs(y-crossingY)<2.37f;
    float height=trackage-.012f;
    strip(westMedian,eastMedian,height-.008f,crossing?asphalt:paving);
    for(int side:{-1,1}) {
        float curb=side>0?eastMedian:westMedian;
        float inside=curb-2.47f*side;
        if(!crossing) {
            strip(curb,inside,quay,paving);
            strip(curb,curb-.244f*side,quay+.003f,sidewall);
            strip(inside+.168f*side,inside,quay+.002f,sidewall);
            for(float x:{curb,inside}){
                V a=roadPoint(x,start,quay),b=roadPoint(x,end,quay);
                m.face(a,b,b-up*.184f,a-up*.184f,sidewall);
            }
        }
        float x=side>0?northTrack:southTrack;
        strip(x-1.687f,x+1.687f,height,crossing?asphalt:slab);
        for(int sign:{-1,1}){
            float pos=x+.75f*sign;
            strip(pos-.126f,pos+.126f,height+.0009f,groove);
            strip(pos-.073f*sign,pos-.116f*sign,height+.002f,rail);
            m.beam(roadPoint(pos,start,trackage-.037f),roadPoint(pos,end,trackage-.037f),.067f,.074f,rail);
            if(!crossing)strip(pos+.126f*sign,pos+.221f*sign,height+.0007f,tint(slab,.714f));
        }
    }
}
void fullMedian(Mesh &m) {
    vector<float> sections;
    sections.push_back(crossingY-2.37f);
    sections.push_back(crossingY+2.37f);
    for(float y=-852;y<powell;y+=(y<northBend?6.096f:2.03f))if(y<curveEnd || y>kingBend)sections.push_back(y);
    for(int i=0;i<=76;i++) sections.push_back(mix(curveEnd,kingBend,i/76.f));
    vector<float> crossings={townsend,brannan,secondStreet,thirdCrossing};
    for(auto cross:northCrossings)crossings.push_back(cross.station);
    for(float y:crossings){
        float w=(y==townsend?15.62f:y==brannan?14.62f:12.62f);
        for(int d:{-1,1}){
            sections.push_back(y+d*w);
            auto f=m.place(roadFrame(y+d*w));
            for(float x:{eastMedian-1.23f,westMedian+1.23f}){
                m.bevel({x,0,quay-.089f},{2.46f,.14f,.181f},.016f,sidewall);
                m.bevel({x,d*.51f,quay+.004f},{1.72f,.821f,.021f},.009f,warning);
                m.cone({x,1.18f*d,quay},{x,1.18f*d,quay+.86f},.079f,.069f,green);
                m.pipe({x,1.18f*d,quay+.537f},{x,1.18f*d,quay+.714f},.081f,warning);
            }
        }
    }
    std::sort(sections.begin(),sections.end());
    for(size_t i=1;i<sections.size();i++)rails(m,sections[i-1],sections[i]);
}
void tractionPole(Mesh &m){
    m.lathe({},{{.316f,0},{.316f,.061f},{.24f,.099f},{.228f,.188f},{.195f,.197f},
                {.196f,.44f},{.173f,.59f},{.143f,.64f},{.122f,3.62f},{.119f,3.68f},
                {.09f,7.65f},{.112f,7.68f},{.119f,7.81f},{0,7.84f}},green,16,true);
    for(int i=0;i<8;i++){
        V p=bearing(i*tau/8)*.267f;
        m.pipe(p,p+up*.126f,.029f,brace,6);
    }
    m.block({.103f,0,2.23f},{.054f,.176f,.396f},cream);
    m.block({.14f,0,2.32f},{.032f,.174f,.092f},red);
    for(int d:{-1,1}){
        for(float h:{5.51f,6.287f,7.381f})
            m.pipe({0,0,h},{0,0,h+.131f},.138f,brace,10);
        V low{3.689f*d,0,5.931f},high{3.507f*d,0,6.47f};
        m.pipe({0,0,5.59f},low,.047f,brace,9);
        m.pipe({0,0,7.44f},low,.015f,cable,6);
        m.pipe({0,0,6.37f},high,.024f,brace,7);
        m.pipe(high,low,.022f,brace,8);
        m.pipe({d*2.967f,0,6.444f},{d*2.967f,0,5.693f},.013f,brace,7);
        m.pipe({d*3.446f,0,5.904f},{d*2.686f,0,5.693f},.018f,brace,7);
        for(float h:{5.713f,6.311f}){
            for(int i=0;i<6;i++){
                V p{(.303f+.041f*i)*d,0,h};
                m.pipe(p,p+east*.021f*d,.092f,dark,9);
            }
        }
        m.pipe({0,.104f,3.92f},{.56f*d,.104f,4.09f},.018f,brace,7);
    }
}
// Paired tear-drop luminaires on the fluted blue traction poles.
void twinLantern(Mesh &m){
    m.lathe({},{{.297f,0},{.29f,.072f},{.241f,.133f},{.212f,.316f},
                {.183f,1.137f},{.216f,1.154f},{.216f,1.276f},{.133f,1.366f},
                {.087f,7.38f},{.192f,7.5f},{.203f,7.881f},{0,8.033f}},green,22,true);
    for(int i=0;i<14;i++){
        V dir=bearing(i*tau/14);
        m.pipe(dir*.211f+up*.333f,dir*.182f+up*1.138f,.014f,blue,6);
    }
    for(float z:{.16f,1.26f,1.312f,5.84f,7.46f,7.85f}){
        float radius=z<1.28f?.218f:z>7.4f?.193f:.149f;
        m.ring(up*z,up,radius,.019f,blue,22,6);
    }
    for(int d:{-1,1}){
        V end{1.515f*d,0,7.91f};
        m.bend(up*7.673f,V(.676f*d,0,7.571f),end,.051f,green,15,8);
        m.bend(end,V(1.631f*d,0,7.987f),V(1.63f*d,0,7.78f),.053f,green,8,8);
        V p{1.633f*d,0,7.33f};
        m.lathe(p,{{.235f,0},{.232f,.078f},{.156f,.142f},{.12f,.248f},
                   {.09f,.346f},{.096f,.461f},{0,.525f}},green,18,true);
        m.oval(p-up*.131f,{.207f,.207f,.263f},mat(0xe5ede7,Enamel),22,13);
        m.ring(p,up,.231f,.022f,blue,18,6);
        m.ball(p-up*.394f,.041f,green);
    }
    m.pipe(up*5.912f,up*6.037f,.126f,galv);
}
void catenary(World &world){
    Mesh &m=world.set();
    U post=world.create();
    tractionPole(world.parts[post]);
    U lantern=world.create();
    twinLantern(world.parts[lantern]);
    vector<float> poles={-837,-802,-751,-703,-663,-623,-583,-553.6f,-490.7f,-452.3f,-413.1f,
        -396,-379,-362,-345,-328,-311,-294,-263.66f,-219.75f,-182.34f,-149.1f,
        -109.1f,-69.2f,-29.3f,10.6f,43.3f,82.4f,122.3f,162.2f,202.1f,242.f,281.9f,
        321.8f,366.8f,399.6f,428.5f,456.1f,484.8f,514.8f,546.3f,574.1f,597.2f,624.7f,
        640.3f,671.6f,708.3f,746.2f,790.2f,823.1f,847.2f,873.6f,902.6f,
        929.8f,954.2f,970.6f,989.15f,1004.58f,1033.9f,1071.1f,1108.2f,1145.3f,
        1182.4f,1219.5f,1253.2f,1283.4f,1314.5f,1352.f,1389.9f,1427.7f,
        1459.7f,1496.42f,1533.94f,1569.7f,1604.3f,1644.8f,1676.7f,1711.2f,1748.f,1789.f};
    for(float y=1824;y<powell;y+=31.74f) {
        if(atCrossing(y,1.5f))y+=14.f;
        poles.push_back(y);
    }
    for(size_t i=0;i<poles.size();i++){
        float y=poles[i];
        Frame p=roadFrame(y).local(Frame({median,0,trackage}));
        if((y>-306 && y<180) || (y>=671&&y<=790) || (y>1350&&y<1460)){
            auto station=m.place(roadFrame(y));
            V a{eastMedian-1.18f,0,trackage+5.976f},b{westMedian+1.18f,0,trackage+5.976f};
            for(float x:{a.x,b.x})
                world.use(lantern,Frame(roadPoint(x,y,quay)));
            m.pipe(a,b,.016f,cable,7);
            for(float x:{southTrack,northTrack}){
                m.pipe({x,0,a.z},{x,0,trackage+5.699f},.014f,brace,6);
                m.pipe({x-.094f,0,a.z},{x+.094f,0,a.z},.058f,brace,8);
            }
        } else world.use(post,p);
        if(!i)continue;
        float previous=poles[i-1];
        for(float x:{northTrack,southTrack}) {
            float shift=i%2?.195f:-.195f;
            V a=roadPoint(x-shift,previous,trackage+5.698f);
            V b=roadPoint(x+shift,y,trackage+5.698f);
            m.pipe(a,b,.0121f,cable,6,false);
            for(int k=0;k<9;k++) {
                auto span=[&](float u){return mix(a,b,u)+up*(.746f-1.451f*u*(1-u));};
                float u=k/9.f;
                m.pipe(span(u),span(u+1/9.f),.0094f,cable,5,false);
                if(k%2==1) m.pipe(span(u),mix(a,b,u),.0061f,brace,5,false);
            }
        }
        V p0=roadPoint(median,previous,trackage+7.325f);
        V p1=roadPoint(median,y,trackage+7.325f);
        m.bend(p0,(p0+p1)*.5f-up*1.046f,p1,.022f,cable,14,5);
    }
}
void handrail(Mesh &m,V a,V b,float h=1.091f){
    int n=max(1,int(round(length(b-a)/1.524f)));
    for(int i=0;i<=n;i++) {
        V p=mix(a,b,float(i)/n);
        m.pipe(p,p+up*h,.034f,green,9);
        m.pipe(p,p+up*.089f,.064f,galv,9);
    }
    for(float z:{h,h-.413f,.135f})m.pipe(a+up*z,b+up*z,.032f,green,10);
    m.pipe(a+up*.397f,b+up*.397f,.019f,green,8);
}
void stationName(Mesh &m,V base,const string &name,bool toward) {
    auto place=m.place(spin(base,toward?0:pi));
    bool king=name=="2ND & KING";
    V pole{1.277f,0,0};
    m.lathe(pole,{{.14f,0},{.144f,.061f},{.085f,.114f},{.081f,1.41f},{.069f,1.441f},
                 {.067f,3.223f},{.091f,3.249f},{.052f,3.301f},{0,3.319f}},green,14,true);
    for(float z:{.105f,.721f,1.007f,2.769f,3.147f})m.pipe(pole+up*z,pole+up*(z+.022f),.092f,brace);
    m.block({0,0,3.165f},{2.723f,.138f,.157f},green);
    m.beam({1.272f,0,2.031f},{.673f,0,2.57f},.068f,.084f,green);
    m.bevel({0,0,2.879f},{2.831f,.152f,.711f},.034f,dark,2);
    m.bevel({0,-.082f,2.879f},{2.786f,.026f,.666f},.012f,mat(0x214451,Enamel));
    m.block({0,-.099f,3.181f},{2.763f,.011f,.052f},red);
    m.pipe({-1.084f,-.094f,2.866f},{-1.084f,-.111f,2.866f},.232f,mat(0x3e819f,Enamel),40);
    m.ring({-1.084f,-.113f,2.866f},north,.232f,.007f,cream,36,6);
    lettering(m,{-1.084f,-.116f,2.865f},east,up,"N",.24f,white,2.06f);
    lettering(m,{.221f,-.104f,2.963f},east,up,name,.175f,white,1.631f,1.006f,2.994f);
    lettering(m,{.224f,-.104f,2.707f},east,up,king?"ORACLE PARK":"THE EMBARCADERO",.086f,cream,1.399f,1);
    m.block({.197f,-.105f,2.812f},{1.959f,.011f,.009f},white);
    for(int d:{-1,1})for(int k:{-1,1})
        m.pipe({d*1.343f,-.095f,2.868f+k*.244f},{d*1.343f,-.105f,2.868f+k*.244f},.011f,galv,8);
    V request{1.274f,-.103f,1.29f};
    m.bevel(request,{.218f,.142f,.312f},.027f,dark);
    m.block(request-north*.072f+up*.071f,{.151f,.016f,.065f},glaze);
    m.pipe(request-north*.069f-up*.06f,request-north*.083f-up*.06f,.057f,blue,20);
    m.ring(request-north*.087f-up*.06f,north,.043f,.002f,white,24,4);
}
void shelter(Mesh &m){
    const Mat canopy=mat(0xd6d8cd,Enamel),cap=mat(0x5a786e,Enamel);
    for(int k=-2;k<=2;k++){
        float y=k*2.626f;
        for(int d:{-1,1}){
            V p{d*.136f,y,0};
            m.bevel(p+up*.101f,{.221f,.341f,.202f},.023f,green);
            m.pipe(p,p+up*3.078f,.076f,green);
            m.pipe(p+up*1.807f,p+V(d*1.17f,0,2.924f),.041f,green);
            m.bevel(p+up*2.647f,{.174f,.203f,.202f},.014f,green);
            m.beam(p+up*3.084f,p+V(d*1.531f,0,2.916f),.166f,.121f,green);
            m.beam(p+up*2.337f,p+V(d*1.532f,0,2.864f),.057f,.074f,green);
        }
        if(k==2) continue;
        m.plane({0,y+1.313f,1.241f},north*2.59f,up*1.928f,glaze);
        m.block({0,y+1.313f,2.252f},{.117f,2.64f,.123f},green);
        m.block({0,y+1.313f,.28f},{.107f,2.64f,.101f},green);
        for(int d:{-1,1}){
            for(int seat=0;seat<3;seat++){
                V p{d*.492f,y+.562f+seat*.75f,.492f};
                m.bevel(p,{.461f,.698f,.054f},.016f,cap);
                m.beam(p-east*d*.193f,p-east*d*.279f+up*.442f,.664f,.054f,cap,east,.014f);
                m.beam(p-up*.342f-east*.311f*d,p-up*.027f,.087f,.064f,green);
                m.pipe(p+north*.349f,p+north*.349f+up*.207f,.021f,brace);
                m.pipe(p+north*.349f+up*.207f,p+north*.349f+up*.211f-east*d*.251f,.022f,brace);
            }
        }
    }
    for(int d:{-1,1}){
        V a{0,0,3.193f},b{d*1.671f,0,2.984f};
        m.beam(a,b,11.216f,.106f,canopy);
        m.bevel(b,{.113f,11.233f,.198f},.019f,cap);
        for(int k=-10;k<=10;k++)
            m.beam(a+north*(.526f*k)+up*.063f,b+north*(.526f*k)+up*.063f,.025f,.035f,cap);
        V p{.762f*d,5.23f,2.502f};
        m.bevel(p,{1.342f,.156f,.381f},.047f,dark);
        m.pipe(p+up*.16f,p+up*.586f,.034f,brace);
        lettering(m,p+north*.081f,-east,up,d>0?"N   JUDAH":"N   CALTRAIN",.102f,amber);
        lettering(m,p-north*.081f,east,up,d>0?"N   JUDAH":"N   CALTRAIN",.102f,amber);
    }
}
void brannanShelter(Mesh &m) {
    const Mat steel=mat(0x919591,Galvanized),cap=mat(0x636c68,Metal);
    const Mat greyGlass=mat(0x75b6ac,StopGlass),aqua=mat(0x7cb1a1,Enamel);
    const Mat nameplate=mat(0xb3b7b3,Enamel),ink=mat(0x544f43,Letter);
    // A continuous wave along the island, with exposed curved ribs under
    // translucent green roof panels and two branching posts.
    auto crest=[](float y){return 2.961f+.269f*cosf(tau*y/6.24f);};
    for(int j=0;j<=36;j++){
        float y=(j-18)*.348f,z=crest(y);
        if(j%3==0){
            m.bevel({0,y,z-.078f},{3.11f,.069f,.115f},.011f,steel);
            for(int k=-2;k<=2;k++) {
                V stud{k*.716f,y,z};
                m.pipe(stud-up*.081f,stud+up*.039f,.026f,cap,8);
                m.pipe(stud+up*.026f,stud+up*.055f,.044f,steel,8);
            }
        }
        if(j==36)break;
        float next=y+.348f,dz=crest(next)-z;
        m.plane({0,y+.174f,z+.5f*dz},east*3.165f,V(0,.347f,dz),greyGlass);
        for(int k=-2;k<=2;k++){
            float x=k*.723f;
            V a{x,y,z-.113f},b{x,next,z+dz-.113f};
            m.beam(a,b,.068f,.149f,steel,up,.004f);
        }
        for(int k:{-1,1}){
            V a{k*1.575f,y,z};
            m.beam(a-up*.032f,a+V(0,.348f,dz-.032f),.055f,.097f,aqua);
            m.beam(a-up*.126f,a+V(0,.348f,dz-.126f),.062f,.09f,cap);
        }
    }
    for(int d:{-1,1}){
        V post{0,d*3.143f,0};
        m.bevel(post+up*.108f,{.43f,.44f,.216f},.019f,cap);
        m.pipe(post,post+up*2.664f,.14f,steel,20);
        for(int e:{-1,1}){
            m.bend(post+up*1.91f,post+V(.198f*e,0,2.397f),
                   post+V(1.467f*e,0,2.605f),.077f,steel,16,10);
            m.bend(post+up*1.986f,post+V(0,1.14f*e,2.824f),
                   V(0,post.y+e*2.592f,crest(post.y+e*2.592f)-.21f),.063f,steel,18,9);
        }
        V p=post+V(.781f*d,0,2.331f);
        m.bevel(p,{1.221f,.156f,.262f},.014f,cap);
        for(int h:{-1,1}){
            m.plane(p+north*.082f*h,east*1.159f,up*.211f,dark);
            lettering(m,p+north*.085f*h,-east*h,up,"N  JUDAH",.099f,amber);
        }
    }
    for(int k=-2;k<2;k++){
        V p{0,k*1.48f,0};
        m.pipe(p,p+up*2.206f,.045f,cap,11);
        m.plane(p+V(0,.74f,1.201f),north*1.431f,up*1.809f,glaze);
        for(float h:{.302f,2.201f})m.block(p+V(0,.741f,h),{.069f,1.481f,.066f},cap);
        for(int side:{-1,1}){
            V seat=p+V(.367f*side,.739f,.483f);
            for(int l=0;l<7;l++)m.bevel(seat+east*((l-3)*.062f),{.05f,1.429f,.029f},.007f,steel);
            for(int l=0;l<5;l++)m.bevel(seat+V(-.199f*side,0,.173f+.07f*l),{.042f,1.429f,.056f},.008f,steel);
            m.beam(seat-east*(.263f*side)-up*.366f,seat,.104f,.05f,cap);
        }
    }
    m.pipe({0,2.96f,0},{0,2.96f,2.206f},.045f,cap,12);
    m.bevel({0,0,2.076f},{.133f,5.932f,.242f},.013f,nameplate);
    for(int d:{-1,1})lettering(m,{d*.071f,0,2.078f},north*d,up,
            "BRANNAN   &   THE EMBARCADERO",.124f,ink,1.623f,1.039f,5.611f);
}
void routePanel(Mesh &m,float y,int index) {
    auto f=m.place(Frame({0,y,.898f}));
    Mat stainless=mat(0xc4b9a4,Galvanized),navy=mat(0x243f5b,Enamel);
    for(int s:{-1,1}){
        m.bevel({.553f*s,0,1.086f},{.109f,.133f,2.173f},.029f,stainless);
        m.block({.553f*s,0,.037f},{.147f,.195f,.074f},brace);
    }
    m.bevel({0,0,1.267f},{1.116f,.109f,1.791f},.016f,stainless);
    Seed r(2341+index);
    for(int d:{-1,1}){
        auto side=m.place(spin({},d==1?0:pi));
        m.plane({0,-.056f,1.284f},east*.969f,up*1.612f,index%2?navy:cream);
        m.plane({0,-.059f,1.996f},east*.96f,up*.154f,mat(0x895b3e,Enamel));
        lettering(m,{0,-.062f,1.994f},east,up,index%2?"MUNI":"SYSTEM MAP",.083f,white);
        for(int l=0;l<19;l++){
            V p{r.around(.349f),-.059f,1.183f+r.around(.594f)};
            m.plane(p,east*r.range(.088f,.216f),up*r.range(.016f,.121f),r.chance(.3f)?red:glaze);
        }
        for(int l=-2;l<=2;l++)m.plane({l*.157f,-.06f,1.238f},V(.266f,0,1.201f),east*.02f,index%2?cream:blue);
    }
}
void highPlatform(Mesh &m,const string &name) {
    const Mat skirt=mat(0x897c69,Aggregate);
    const Mat edge=mat(0xafa999,Aggregate);
    m.block({0,-7.81f,.349f},{2.573f,66.62f,.698f},tint(skirt,.69f));
    m.block({0,-7.81f,.793f},{3.123f,66.62f,.179f},tint(skirt,.81f));
    Seed panels(5547);
    for(int i=0;i<22;i++){
        float span=66.62f/22;
        float y=25.5f-span*(i+.5f);
        Mat stone=tint(edge,panels.range(.924f,1.07f));
        m.bevel({0,y,.811f},{3.202f,span-.012f,.174f},.012f,stone,2);
        for(int d:{-1,1}){
            m.bevel({d*1.324f,y,.361f},{.136f,span-.016f,.667f},.009f,tint(skirt,panels.range(.85f,1.099f)));
            V lip{d*1.508f,y,.699f};
            m.block(lip,{.183f,span-.012f,.051f},tint(skirt,.542f));
            for(float offset:{-.904f,.904f}){
                V fixing{1.396f*d,y+offset,.418f};
                m.pipe(fixing,fixing+east*(d*.006f),.032f,tint(skirt,.56f),12);
            }
        }
    }
    for(int i=1;i<54;i++){
        float y=25.5f-i*66.62f/54;
        for(int d:{-1,1}){
            m.block({1.608f*d,y,.854f},{.004f,.012f,.091f},tint(skirt,.683f));
            m.plane({1.331f*d,y,.91f},east*.517f,north*.009f,brace);
        }
    }
    for(int d:{-1,1}){
        m.block({d*1.332f,-7.81f,.902f},{.519f,66.59f,.014f},warning);
        m.block({d*1.591f,-7.81f,.853f},{.031f,66.61f,.088f},warning);
        float y=d<0?-41.12f:25.5f;
        V a{0,y,.898f},b{0,y+d*16.3f,.001f};
        m.beam(a-up*.1f,b-up*.1f,2.84f,.19f,sidewall);
        for(int side:{-1,1}){
            handrail(m,a+east*(side*1.329f),b+east*(side*1.329f));
            m.beam(a+east*(side*1.299f),b+east*(side*1.299f),.261f,.107f,tile);
        }
        if(name!="BRANNAN")stationName(m,a-north*d*1.79f,name,d<0);
    }
    for(float y:{-19.36f,.031f}){
        auto f=m.place(Frame({0,y,.898f}));
        if(name=="BRANNAN")brannanShelter(m);
        else shelter(m);
    }
    if(name=="BRANNAN"){
        for(int k=0;k<3;k++)routePanel(m,-25.987f-1.961f*k,k);
        for(float along:{10.52f,17.21f})routePanel(m,along,1);
        for(int d:{-1,1}){
            V p{d*.739f,-40.192f,0};
            m.pipe(p,p+up*1.935f,.046f,red);
            for(int k=0;k<2;k++)m.pipe(p+up*(1.646f+.152f*k),p+up*(1.714f+.152f*k),.049f,white);
        }
        return;
    }
    for(float y:{-34.34f,14.61f}){
        V p{0,y,.898f};
        m.bevel(p+up*.992f,{.711f,.47f,1.988f},.047f,brace);
        m.bevel(p+up*1.501f-east*.358f,{.017f,.35f,.459f},.004f,dark);
        m.block(p+up*.367f,{.74f,.519f,.655f},green);
        m.bevel(p+up*1.497f-east*.369f,{.007f,.311f,.354f},.002f,glaze);
        m.block(p+up*1.108f-east*.37f,{.038f,.231f,.109f},dark);
        m.pipe(p+north*1.36f,p+north*1.36f+up*3.892f,.066f,green);
        m.oval(p+north*1.36f+up*3.834f,{.442f,.179f,.143f},cream,15);
        auto box=m.place(spin(p,pi));
        m.bevel({0,-.255f,1.327f},{.61f,.094f,1.127f},.022f,dark);
        m.block({0,-.305f,1.77f},{.58f,.02f,.183f},red);
        lettering(m,{0,-.319f,1.771f},east,up,"TICKETS",.072f,white);
        m.bevel({-.074f,-.312f,1.433f},{.371f,.052f,.338f},.018f,brace);
        m.plane({-.074f,-.343f,1.433f},east*.333f,up*.279f,mat(0x1f515c,Light));
        for(int i=0;i<3;i++)
            m.block({-.074f,-.344f,1.357f+.062f*i},{.28f,.003f,.041f},i==0?blue:green);
        m.block({.193f,-.313f,1.343f},{.114f,.052f,.143f},brace);
        m.block({.193f,-.342f,1.363f},{.073f,.021f,.022f},dark);
        m.bevel({0,-.331f,.948f},{.413f,.128f,.141f},.018f,brace);
        m.block({0,-.397f,.936f},{.36f,.038f,.056f},dark);
        for(int n=0;n<13;n++)m.block({0,-.243f,.139f+n*.023f},{.461f,.017f,.01f},dark);
    }
    for(int i=0;i<27;i++){
        float y=25.41f-i*2.482f;
        m.plane({0,y,.8991f},east*2.163f,north*(i%4?.009f:.019f),brace);
        for(float d:{-1.f,1.f}){
            m.plane({d*1.331f,y,.9092f},east*.517f,north*.008f,brace);
            m.plane({d*1.331f,y-1.241f,.9092f},east*.517f,north*.007f,brace);
            for(int s:{-1,1}){
                V p{d*1.331f+.202f*s,y+.061f,.91f};
                m.pipe(p,p+up*.002f,.009f,galv,7);
            }
        }
    }
    if(name=="2ND & KING"){
        // Cast-in curb line, drain grilles and platform marking at the cab end.
        for(int s:{-1,1}){
            V p{s*.867f,20.64f,.901f};
            m.plane(p,east*.194f,north*.504f,dark);
            for(int j=-7;j<=7;j++)
                m.block(p+north*(.033f*j)+up*.001f,{.189f,.013f,.009f},brace);
            m.plane({s*.99f,17.31f,.901f},east*.043f,north*16.12f,warning);
        }
        lettering(m,{.871f,17.792f,.904f},north,-east,"STAND BEHIND YELLOW LINE",.116f,green,1.67f,.817f);
        for(float y:{26.26f,29.36f,32.3f,35.63f,38.97f}){
            V p{0,y,.898f*sat((41.8f-y)/16.3f)+.003f};
            m.plane(p,east*2.516f,V(0,.015f,-.0008f),brace);
        }
    }
}
// Low boarding islands on either side of the Ferry Building crossing.
// The F stops have freestanding curved canopies on the back of the island.
void ferryStop(Mesh &m,int side){
    float x=side==1?eastMedian-1.227f:westMedian+1.227f;
    float s=market-side*32.31f;
    auto stop=m.place(roadFrame(s).local(spin({x,0,quay},side>0?0:pi)));
    m.block({0,0,.021f},{2.413f,35.48f,.073f},sidewall);
    m.block({-1.014f,.25f,.063f},{.316f,33.47f,.014f},warning);
    handrail(m,{1.122f,-17.41f,.056f},{1.122f,15.936f,.056f});
    handrail(m,{-.879f,-17.41f,.056f},{1.122f,-17.41f,.056f});
    for(int j=-2;j<=2;j++){
        float y=1.731f+2.797f*j;
        V base{.863f,y,.047f};
        m.bevel(base+up*.181f,{.239f,.362f,.379f},.023f,galv);
        m.beam(base,base+up*3.123f,.174f,.171f,cream);
        m.beam(base+up*2.167f,base+V(-1.477f,0,2.98f),.077f,.12f,cream);
        m.beam(base+up*2.843f,base+V(-1.924f,0,2.873f),.136f,.141f,cream);
        if(j<2){
            V back{.887f,y+1.391f,1.531f};
            m.plane(back,north*2.777f,up*1.908f,glaze);
            m.block(back+V(-.313f,0,-.964f),{.487f,2.617f,.121f},green);
            m.block(back+V(-.331f,0,-1.249f),{.194f,1.454f,.531f},cream);
            m.block(back+V(-.502f,0,1.274f),{.084f,2.381f,.057f},mat(0xffdfa2,Light));
        }
    }
    for(int i=0;i<12;i++){
        float a=-1.21f+.203f*i,b=a+.203f;
        auto roof=[](float x,float y){return V(x,y,3.23f-.131f*x*x);};
        m.face(roof(a,-4.27f),roof(b,-4.27f),roof(b,7.691f),roof(a,7.691f),cream);
        for(float y:{-4.287f,7.71f})
            m.beam(roof(a,y),roof(b,y),.134f,.183f,cream,north);
    }
    for(float d:{-1.f,1.f})
        m.block({1.213f*d,1.709f,3.014f},{.16f,12.026f,.248f},cream);
    V pole{.54f,12.408f,0};
    m.pipe(pole,pole+up*3.821f,.065f,green,10);
    m.bevel(pole+up*3.323f,{.858f,.143f,1.126f},.035f,cream);
    for(int j:{-1,1}){
        auto sign=m.place(spin(pole,j==1?0:pi));
        m.block({0,-.074f,3.49f},{.796f,.018f,.648f},red);
        lettering(m,{0,-.087f,3.49f},east,up,"F",.482f,white);
        lettering(m,{0,-.087f,2.987f},east,up,"MARKET",.121f,green);
    }
}
void sidePlatform(Mesh &m,int side,const string &stopName) {
    float x=side==1?eastMedian-1.224f:westMedian+1.224f;
    auto pos=m.place(Frame({x,0,quay}));
    float first=stopName=="BRANNAN"?crossingY+2.49f:-53.126f;
    float end=-28.491f;
    m.block({0,(first+end)*.5f,.012f},{2.371f,end-first,.029f},sidewall);
    for(int d:{-1,1}){
        float start=first+(d==side?.05f:4.213f);
        handrail(m,{d*1.054f,start,.021f},{d*1.054f,end,.021f});
    }
    handrail(m,{-1.057f,end,.021f},{1.057f,end,.021f});
    m.bevel({0,end,.58f},{.897f,.073f,.364f},.018f,mat(0x204a9c,Enamel));
    lettering(m,{0,end-.039f,.665f},east,up,"STAY BACK",.084f,white);
    lettering(m,{0,end-.039f,.503f},east,up,"FROM EDGE",.076f,white);
    for(float y=first+.53f;y<end;y+=1.006f)
        m.plane({0,y,.028f},east*2.31f,north*.008f,brace);
    m.pipe({0,-47.76f,0},{0,-47.76f,3.33f},.044f,galv);
    m.bevel({0,-47.76f,2.69f},{.751f,.113f,.683f},.012f,cream);
    m.plane({0,-47.828f,2.712f},east*.729f,up*.389f,blue);
    lettering(m,{0,-47.832f,2.69f},east,up,stopName,.102f,white);
    if(side>0){
        V name{-.51f,-14.03f,1.418f};
        const Mat enamel=mat(0x136b4f,Enamel);
        for(int d:{-1,1}){
            V foot{name.x,name.y+.43f*d,0};
            m.pipe(foot,foot+up*1.579f,.029f,galv,9);
            m.pipe(foot,foot+up*.075f,.074f,brace,9);
        }
        m.bevel(name,{.054f,1.207f,.426f},.016f,white,2);
        m.bevel(name+east*.026f,{.018f,1.164f,.389f},.008f,enamel);
        lettering(m,name+east*.038f,north,up,stopName,.146f,white,1.516f,.998f,3.24f);
    }
}
}
void railway(World &world) {
    fullMedian(world.set());
    catenary(world);
}
void stations(World &world) {
    Mesh &m=world.set();
    {
        auto f=m.place(Frame({median,0,trackage}));
        highPlatform(m,"BRANNAN");
    }
    for(int side:{-1,1})sidePlatform(m,side,"BRANNAN");
    for(int side:{-1,1})ferryStop(m,side);
    {
        auto f=m.place(roadFrame(kingPlatform).local(Frame({median,0,trackage})));
        highPlatform(m,"2ND & KING");
    }
    {
        auto f=m.place(roadFrame(folsomPlatform).local(Frame({median,0,trackage})));
        highPlatform(m,"FOLSOM");
    }
    {
        auto f=m.place(roadFrame(folsomPlatform));
        for(int side:{-1,1})sidePlatform(m,side,"FOLSOM");
    }
}
