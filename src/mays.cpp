#include "mission.hpp"
#include "pedestrian.hpp"

namespace {
using namespace creek;
const Mat red=mat(0x8f4a37,Brick),column=mat(0xa55b41,Brick),clay=mat(0x915139,Cobble);
const Mat trim=mat(0xd9cdb5,Aggregate),ash=mat(0xaaa192,Granite),stone=mat(0xaba496,PlazaSlab);
const Mat beam=mat(0x2d413d,Enamel),dark=mat(0x192420,Enamel);
const Mat roof=mat(0x43524a,Panel),pane=mat(0x405051,StoreGlass),recess=mat(0x241f1a,Rubber);
const Mat brass=mat(0xa78858,Brass),orange=mat(0xf26827,Letter),chalk=mat(0xffefce,Letter);
const Mat gloss=mat(0xfff3cf,Light),black=mat(0x1f1a18,Fabric),chrome=mat(0xbcb6ad,Galvanized);

void grid(Mesh &m,V p,float w,float h,int across,int rows,Mat glass){
    m.block(p,{w,.141f,h},glass);
    for(int i=0;i<=across;i++){
        float x=w*(i/float(across)-.5f);
        bool main=i%3==0||i==across;
        m.block(p+V(x,-.128f,0),{main?.119f:.047f,main?.262f:.144f,h+.1f},beam);
    }
    for(int j=0;j<=rows;j++){
        float z=h*(j/float(rows)-.5f);
        m.block(p+V(0,-.104f,z),{w,.142f,j&&j<rows?.049f:.19f},dark);
    }
}
void crest(Mesh &m,V p,float r) {
    auto place=m.place(Frame(p));
    m.pipe({},-north*.241f,r,dark,48);
    m.ring(-north*.244f,north,r*.947f,r*.029f,brass,48,8);
    lettering(m,{-.121f*r,-.279f,.016f*r},east,up,"S",r*1.311f,orange,1.681f,1.125f,3.12f,.033f);
    lettering(m,{.119f*r,-.287f,.075f*r},east,up,"F",r*1.167f,orange,1.72f,.984f,3.12f,.038f);
}
void gate(Mesh &m){
    // The main entry is chamfered back from the intersection. The ribbon
    // and sign are hung between masonry piers, above a deep steel canopy.
    auto local=m.place(plazaGate());
    float w=35.722f;
    m.block({0,13.087f,5.11f},{w+2.43f,5.079f,10.21f},recess);
    m.block({0,7.361f,7.54f},{w+2.853f,14.7f,.416f},roof);
    for(int d:{-1,1}){
        float x=d*17.67f;
        m.block({x,.734f,8.66f},{2.76f,3.469f,17.32f},column);
        m.block({x,.734f,1.045f},{2.877f,3.594f,2.09f},ash);
        for(float h:{2.113f,7.676f,16.617f,17.431f})
            m.block({x,.734f,h},{3.049f,3.739f,.316f},trim);
        m.block({x-d*.708f,-1.147f,9.16f},{.476f,.491f,12.45f},beam);
        m.beam({x-d*.922f,-.79f,3.1f},{x-d*5.31f,-.771f,7.247f},.313f,.331f,beam);
    }
    for(int i=-2;i<=2;i++){
        float x=6.37f*i;
        m.block({x,4.872f,6.748f},{.387f,12.821f,.585f},beam);
        m.block({x,4.872f,6.428f},{.772f,12.821f,.096f},dark);
        for(float y:{1.09f,4.19f,8.17f})m.block({x,y,6.327f},{.379f,.953f,.111f},gloss);
        for(int d:{-1,1}){
            float px=x+3.162f*d;
            m.bevel({px,3.77f,3.24f},{.282f,.318f,6.49f},.02f,beam);
            m.beam({px,3.77f,4.31f},{px-d*1.728f,3.77f,6.43f},.164f,.161f,beam);
            m.block({px,3.77f,.617f},{.524f,.579f,1.234f},ash);
        }
        // Leave the middle gates open, with ticket scanners inside the
        // two side openings and a gate crest on each closed leaf.
        if(abs(i)==2){
            for(int d:{-1,1})crest(m,{x+1.52f*d,3.447f,1.47f},.389f);
        }
        for(int k=-18;k<=18;k++){
            if(abs(i)!=2 && abs(k)<16)continue;
            V p{x+.162f*k,3.62f,2.04f};
            m.block(p,{.032f,.054f,4.073f},dark);
            m.cone(p+up*2.04f,p+up*2.237f,.045f,.004f,brass,6);
        }
        for(float z:{.257f,1.127f,3.71f,4.021f}){
            if(abs(i)!=2 && z<3)continue;
            m.block({x,3.609f,z},{6.3f,.121f,.079f},beam);
        }
        for(int d:{-1,1}){
            V pier{x+3.18f*d,3.654f,0};
            m.block(pier+up*3.21f,{.938f,.906f,6.418f},column);
            m.block(pier+up*.561f,{1.011f,.979f,1.122f},ash);
            m.block(pier+up*1.149f,{1.04f,1.123f,.147f},trim);
            m.block(pier+V(0,-.472f,2.14f),{.461f,.061f,.673f},brass);
            m.beam(pier+up*4.4f,pier+V(-d*1.92f,-3.64f,6.42f),.274f,.223f,beam);
        }
        grid(m,{x,9.74f,2.71f},5.67f,4.78f,5,3,pane);
        for(float y:{4.34f,7.29f,9.18f}) {
            m.block({x,y,4.24f},{1.14f,.142f,.063f},gloss);
            m.pipe({x,y,4.25f},{x,y,6.68f},.022f,dark,7);
        }
        for(int j=0;j<4;j++){
            V p{x-2.349f+j*1.613f,5.14f,.558f};
            m.bevel(p,{.344f,1.037f,1.116f},.059f,chrome);
            m.pipe(p+up*.517f,p+up*.667f,.061f,gloss,7);
        }
    }
    for(int i=-11;i<=11;i++){
        float x=1.429f*i;
        m.block({x,-.046f,12.339f},{.133f,.241f,7.211f},beam);
    }
    for(float z:{8.321f,10.658f,15.489f}){
        m.block({0,-.078f,z},{33.689f,.701f,.372f},beam);
        m.block({0,-.092f,z+.22f},{33.778f,.761f,.093f},dark);
    }
    {
        auto letters=m.place(Frame({0,-.717f,12.878f}));
        oracleLetters(m,3.96f,30.704f,.189f,true);
    }
    crest(m,{0,-.714f,9.659f},1.462f);
    m.block({0,-1.198f,7.02f},{33.41f,.83f,1.198f},dark);
    for(int d:{-1,1})
        m.block({0,-1.607f,7.02f+d*.589f},{33.47f,.131f,.056f},beam);
    homeLetters(m,{0,-1.813f,7.024f},.946f,31.654f);
    m.block({0,3.049f,5.307f},{11.077f,.386f,.825f},column);
    lettering(m,{0,2.839f,5.324f},east,up,"WILLIE MAYS GATE",.373f,chalk,1.402f,1.071f,4.29f);
    for(int d:{-1,1})m.block({0,3.05f,5.304f+d*.432f},{11.402f,.496f,.107f},trim);
    // Upper concourse and the overhanging seating bowl behind the sign.
    m.block({0,16.63f,17.519f},{55.651f,18.623f,18.966f},red);
    for(int i=-5;i<=5;i++){
        V p{i*4.844f,7.268f,17.787f};
        m.block(p,{.817f,1.142f,22.89f},column);
        grid(m,p+V(2.32f,0,0),3.779f,12.12f,4,9,pane);
        m.beam(p+up*6,p+V(0,4,17),.549f,.531f,beam);
        m.beam(p+V(0,1,15),p+V(0,16,17),4.887f,.419f,roof);
    }
}

void retailDisplay(Mesh &m,float x,float w,bool entry,Seed &s) {
    auto place=m.place(Frame({x,0,.039f}));
    grid(m,{0,.31f,1.861f},w,3.638f,entry?6:5,1,pane);
    m.block({0,.139f,3.697f},{w+.119f,.252f,.336f},beam);
    if(entry){
        for(int j=-2;j<=2;j++) {
            m.block({j*w/6,.031f,1.586f},{.116f,.268f,3.17f},chrome);
            m.block({j*w/6-w/12,-.069f,1.028f},{w/6-.187f,.057f,.063f},chrome);
            m.block({j*w/6-.164f,-.122f,1.059f},{.047f,.056f,.522f},chrome);
        }
        m.block({0,.051f,3.228f},{w,.211f,.613f},trim);
        lettering(m,{0,-.067f,3.228f},east,up,"GIANTS     DUGOUT     STORE",.153f,dark);
        return;
    }
    m.block({0,.031f,.418f},{w+.17f,.469f,.836f},dark);
    m.block({0,.101f,.851f},{w+.236f,.501f,.158f},beam);
    for(int j=-2;j<=2;j++){
        V p{j*w/5,.092f,2.158f};
        Mat shirt=mat(s.choose<U>({0x252420,0xe4dcc5,0xa7a59c,0xd14d23}),Jersey);
        m.block(p,{.599f,.098f,.812f},shirt);
        for(int d:{-1,1}){
            auto sleeve=m.place(turn(p+V(d*.361f,0,.171f),north,-d*.644f));
            m.block({},{.213f,.109f,.318f},shirt);
        }
        m.oval(p+up*.376f,{.126f,.071f,.069f},black,9);
        lettering(m,p-north*.061f,east,up,std::to_string(11+s.index(86)),.224f,orange);
        m.block(p+up*.873f,{.57f,.096f,.171f},beam);
        m.oval(p+up*1.119f,{.176f,.134f,.132f},s.chance(.51f)?black:shirt,11,6);
        m.oval(p+V(0,-.082f,1.048f),{.181f,.112f,.019f},black,11,6);
    }
}

void dugout(Mesh &m){
    constexpr float pitch=8.64f,span=pitch*6;
    Seed s(1011);
    auto shop=m.place(third(42.368f).local(spin({-16.522f,0,0},pi*.5f)));
    m.block({span/2,10.619f,7.133f},{span,19.63f,14.266f},recess);
    m.block({span/2,9.416f,14.39f},{span+1.21f,20.852f,.629f},roof);
    for(float z:{4.839f,13.759f,14.361f})m.block({span/2,.312f,z},{span+.91f,1.79f,.236f},trim);
    for(int i=0;i<6;i++){
        float x=(i+.5f)*pitch;
        float w=pitch-1.603f;
        retailDisplay(m,x,w,i==4,s);
        m.block({x,.207f,4.431f},{w+.49f,.821f,1.91f},beam);
        grid(m,{x,.39f,9.511f},w,8.239f,9,10,tint(pane,s.range(.82f,1.215f)));
        for(int d:{-1,1}){
            float p=x+(pitch*.5f-.439f)*d;
            m.block({p,.072f,5.087f},{.918f,1.273f,10.182f},column);
            m.block({p,.074f,1},{.998f,1.459f,2},trim);
            m.block({p,.338f,12.139f},{.934f,.914f,4.271f},trim);
            m.block({p,-.21f,11.871f},{.226f,.527f,4.548f},beam);
            m.block({p,.018f,9.985f},{.998f,1.447f,.264f},trim);
        }
        if(i==3||i==4){
            V p{x,-1.312f,4.409f};
            m.bevel(p,{pitch+.094f,3.43f,.228f},.06f,beam);
            for(int j=-3;j<=3;j++){
                V point=p+V(1.147f*j,-1.461f,0);
                m.block(point+up*.16f,{.071f,3.101f,.091f},dark);
                m.pipe(point,point+V(0,2.944f,2.148f),.027f,beam);
                m.oval(point-up*.106f,{.126f,.244f,.044f},gloss,10,6);
            }
        }
        if(i==0||i==2){
            lettering(m,{x,-.234f,4.699f},east,up,"GIANTS",.732f,orange,1.42f,1.141f,3.293f,.046f);
            lettering(m,{x,-.242f,4.011f},east,up,"DUGOUT STORE",.321f,chalk);
        }
        V p{x,-.086f,5.578f};
        for(int j=-2;j<=2;j++){
            V end=p+V(j*1.319f,-.762f,.572f);
            m.bend(p+east*(1.319f*j),end+up*.217f,end,.034f,dark,7,6);
            m.cone(end,end-up*.118f,.057f,.181f,dark,9);
        }
    }
    crest(m,{4.5f*pitch,-3.065f,4.957f},1.044f);
    for(int i=0;i<6;i++){
        auto planter=m.place(Frame({6.051f+i*5.401f,-1.057f,0}));
        m.bevel({0,0,.424f},{2.053f,1.013f,.848f},.061f,ash);
        m.block({0,0,.852f},{1.778f,.831f,.029f},recess);
        for(int k=0;k<157;k++){
            V p{s.around(.882f),s.around(.403f),.861f};
            V tip=p+V(s.around(.341f),s.around(.29f),s.range(.173f,.891f));
            Mat green=mat(s.choose<U>({0x456013,0x436229,0x89942b,0x983f21}),Ornamental);
            m.triangle(p-east*.029f,p+east*.029f,tip,green);
            if(k%3==0)m.oval(tip,{.036f,.053f,.042f},green,6,3);
        }
    }
    // Return around the north corner and back towards the main gate.
    auto end=m.place(spin({0,18.237f,0},-pi*.5f));
    m.block({9.119f,3.418f,7.147f},{18.237f,6.31f,14.294f},red);
    for(int i=0;i<3;i++){
        float x=3.037f+i*6.079f;
        grid(m,{x,.051f,9.515f},4.82f,7.939f,6,8,pane);
        for(int d:{-1,1}){
            V p{x+2.704f*d,-.056f,0};
            m.block(p+up*7.151f,{.657f,.743f,14.302f},column);
            m.block(p+up*.969f,{.716f,.838f,1.938f},ash);
            m.block(p+up*9.52f,{.344f,.996f,8.798f},beam);
            m.block(p+up*5.326f,{.724f,.905f,.277f},trim);
        }
        retailDisplay(m,x,4.76f,i>0,s);
        m.block({x,-.292f,4.731f},{4.965f,.398f,1.251f},beam);
        m.beam({x,-.174f,4.751f},{x,-1.803f,3.822f},4.916f,.073f,mat(0xbf531d,Fabric));
    }
    for(float z:{5.366f,13.786f,14.351f}) {
        m.block({9.118f,-.217f,z},{19.29f,1.008f,.236f},trim);
        m.block({9.118f,-.402f,z-.144f},{19.21f,.705f,.092f},dark);
    }
    lettering(m,{9.116f,-.509f,4.79f},east,up,"SOCIAL",.619f,chalk,1.58f,1.24f,3.119f,.042f);
    for(float x:{3.037f,15.195f}){
        crest(m,{x,-.499f,4.79f},.48f);
        for(int d:{-1,1}){
            V sign{x+d*1.424f,-.516f,4.79f};
            lettering(m,sign,east,up,d<0?"PUBLIC":"HOUSE",.218f,chalk);
        }
    }
}
// A cast-bronze windup on a stone plinth at the edge of the forecourt.
void pitcher(Mesh &m){
    auto base=m.place(spin({14.971f,-17.932f,.009f},.396f));
    const Mat patina=mat(0x4a4335,CastBronze);
    m.bevel({0,0,.164f},{2.471f,2.014f,.349f},.046f,ash);
    m.bevel({0,0,.918f},{2.016f,1.662f,1.193f},.046f,trim);
    m.bevel({0,0,1.538f},{2.154f,1.781f,.142f},.024f,ash);
    m.bevel({0,-.834f,.931f},{1.132f,.044f,.61f},.012f,patina);
    lettering(m,{0,-.86f,1.119f},east,up,"27",.177f,brass);
    for(int j=0;j<5;j++)
        m.block({0,-.862f,.933f-.047f*j},{j==4?.538f:.852f,.011f,.012f},brass);

    passersby::Style player(701921,passersby::HomeJersey);
    player.cap=true;
    player.printed=player.shades=player.shorts=player.hood=player.pack=player.beard=false;
    player.scale=1.436f;
    passersby::Pose pose(player,passersby::Listen,0,0,.78f);
    pose.hips={0,0,.931f};
    pose.upper=pitch(pose.hips,.163f);
    pose.head=pose.upper.local(pitch({0,.042f,.674f},-.315f));
    pose.left.foot=pitch({-.123f,.573f,1.482f},.883f);
    pose.right.foot=spin({.105f,-.101f,0},-.346f);
    for(int side:{-1,1}){
        auto &limb=side<0?pose.left:pose.right;
        limb.hip=pose.hips+east*(side*.09f);
        limb.ankle=limb.foot.point({0,0,.093f});
        limb.knee=passersby::joint(limb.hip,limb.ankle,.453f,.438f,{.217f*side,1,.596f});
        limb.shoulder=pose.upper.point({side*.199f,0,.464f});
        limb.wrist=limb.shoulder+(side>0?V(.284f,-.421f,.201f):V(-.113f,.422f,.283f));
        limb.elbow=passersby::joint(limb.shoulder,limb.wrist,.312f,.267f,{.398f*side,-.137f,-.381f});
        limb.hand=stand(limb.wrist,limb.wrist-limb.elbow);
    }
    Mesh casting;
    passersby::Figure{casting,player,pose,2}.render();
    casting.ball(player.scale*pose.right.hand.point({0,0,.097f}),.065f,patina,9);
    casting.oval(player.scale*pose.left.hand.point({0,0,.11f}),{.175f,.149f,.187f},patina,13,9);
    for(auto &face:casting.f)face.m=patina;
    auto statue=m.place(spin({0,0,1.611f},1.221f));
    m.append(casting);
}

// The O'Doul Gate faces the bridge. Its marquee is a shallow arch
// on open steelwork, with the entry ribbon on the lower girder.
void odoulGate(Mesh &m){
    auto site=m.place(odoulFront());
    // Broad saw-cut concrete apron between the palm wells and the gates.
    m.block({2.5f,-8.904f,-.128f},{37.77f,18.85f,.269f},stone);
    for(int i=-6;i<=8;i++)
        m.plane({2.38f*i,-12.97f,.008f},east*.016f,north*10.766f,ash);
    for(int i=0;i<5;i++)
        m.plane({2.5f,-8.339f-i*2.34f,.008f},east*37.72f,north*.017f,ash);
    m.block({0,3.6f,4.559f},{24.47f,7.50f,9.12f},red);
    m.block({0,-3.8f,5.335f},{24.01f,7.59f,.434f},roof);
    m.block({0,-3.8f,9.18f},{24.31f,7.68f,.302f},trim);
    grid(m,{0,-.44f,7.276f},22.96f,3.19f,20,3,pane);
    for(int j=-2;j<=2;j++){
        float x=5.24f*j;
        m.block({x,-.307f,2.196f},{4.836f,.41f,4.401f},recess);
        grid(m,{x,-.569f,2.092f},4.163f,4.184f,4,3,pane);
        for(float z:{.19f,1.68f,3.624f,3.846f})
            m.block({x,-5.372f,z},{4.29f,.113f,.108f},beam);
        for(int i=-13;i<=13;i++){
            V post{x+i*.155f,-5.364f,0};
            m.block(post+up*1.964f,{.037f,.041f,3.923f},dark);
            m.cone(post+up*3.886f,post+up*4.071f,.046f,.014f,beam,5);
        }
        crest(m,{x,-5.49f,1.686f},.405f);
        m.block({x,-4.953f,4.488f},{4.578f,.603f,.512f},dark);
        if(j==0)lettering(m,{x,-5.27f,4.509f},east,up,"O'DOUL GATE",.309f,chalk);
        else lettering(m,{x,-5.27f,4.51f},east,up,"ORACLE PARK",.218f,chalk);
        for(int d:{-1,1}){
            V pillar{x+d*2.325f,-5.27f,0};
            m.block(pillar+up*2.686f,{.49f,1.041f,5.323f},beam);
            m.block(pillar+up*.711f,{.55f,1.204f,1.449f},ash);
            m.block(pillar+V(0,-.61f,3.588f),{.246f,.226f,.526f},gloss);
        }
    }
    for(int side:{-1,1}){
        float x=side*11.463f;
        m.block({x,-4.962f,5.238f},{2.038f,6.211f,10.475f},column);
        m.block({x,-5.024f,1.046f},{2.247f,6.37f,2.113f},ash);
        for(float z:{2.18f,4.867f,9.125f,10.57f})
            m.block({x,-5.13f,z},{2.357f,6.542f,.256f},trim);
        m.block({x,-8.277f,4.891f},{.345f,.397f,9.782f},beam);
        m.beam({x,-8.23f,6.921f},{x-side*3.641f,-8.23f,10.801f},.201f,.259f,beam);
        for(int i=0;i<4;i++){
            V p{x-side*(.912f+i*.146f),-8.084f,3.464f};
            m.pipe(p,p+up*.93f,.039f,beam,6);
        }
    }
    // O'Doul's channel letters sit on the arched steel header.
    // A second rail ties the top of the lettering back to the columns.
    auto arch=[](float x){return V(x,-8.331f,10.79f-.00824f*x*x);};
    for(int j=-15;j<15;j++){
        V a=arch(j*.768f),b=arch((j+1)*.768f);
        m.beam(a,b,.499f,.283f,beam);
        m.beam(a+up*.162f,b+up*.162f,.566f,.062f,trim);
        m.beam(a-up*.167f,b-up*.167f,.581f,.049f,dark);
    }
    m.block({0,-8.323f,13.215f},{18.62f,.151f,.093f},beam);
    for(int i=-3;i<=3;i++){
        float x=3.816f*i,top=arch(x).z;
        m.block({x,-8.323f,(top+5.72f)*.5f},{.227f,.285f,top-5.72f},beam);
        if(abs(i)<3)
            m.block({x,-8.327f,(top+13.215f)*.5f},{.109f,.146f,13.215f-top},beam);
    }
    for(int side:{-1,1}){
        V joint{3.816f*side,-8.318f,7.179f};
        m.beam(joint,arch(0),.13f,.178f,beam,north);
        m.beam(joint,{0,-8.318f,5.806f},.13f,.178f,beam,north);
    }
    // Fine expanded screen across the arch. Keep the bars behind the
    // letter faces so that the entire inscription reads from the bridge.
    for(int i=-190;i<=190;i++){
        float x=i*.06f;
        m.plane({x,-8.268f,(arch(x).z+5.78f)*.5f},east*.006f,up*(arch(x).z-5.78f),beam);
    }
    for(float z=5.82f;z<10.78f;z+=.06f){
        float span=min(11.44f,sqrtf((arch(0).z-z)/.00824f));
        m.plane({0,-8.262f,z},east*(2*span),up*.006f,beam);
    }
    m.block({0,-8.331f,7.179f},{23.141f,.314f,.19f},beam);
    m.block({0,-8.512f,5.963f},{23.158f,.321f,.186f},beam);
    m.block({0,-8.413f,5.291f},{23.667f,.86f,.947f},dark);
    for(int d:{-1,1})m.block({0,-8.844f,5.291f+d*.467f},{23.692f,.081f,.071f},beam);
    homeLetters(m,{0,-8.981f,5.301f},.764f,22.311f);
    for(int i=-5;i<=5;i++){
        V p{2.072f*i,-8.824f,5.819f};
        m.beam(p,p+V(0,-.695f,.213f),.056f,.048f,beam);
        m.block(p+V(0,-.727f,.214f),{.327f,.202f,.113f},dark);
        m.block(p+V(0,-.713f,.152f),{.296f,.161f,.024f},gloss);
    }
    {
        constexpr float width=19.28f,cap=13.778f;
        float bottom=arch(width*.5f).z+.19f;
        auto sign=m.place(Frame({0,-8.718f,(cap+bottom)*.5f}));
        oracleLetters(m,cap-bottom,width,arch(0).z-arch(width*.5f).z,true);
    }
    pitcher(m);
    trashCan(m,{-10.19f,-8.697f,.008f},true);
    trashCan(m,{-9.386f,-8.664f,.008f},false);
    // A low gathering wall and ridge of plants below the terrace.
    m.bevel({-12.46f,-10.126f,.314f},{5.388f,1.282f,.618f},.04f,red);
    m.block({-12.46f,-10.126f,.645f},{5.431f,1.363f,.156f},trim);
    Seed freeform(3941);
    for(int j=0;j<16;j++){
        V p{-14.785f+.311f*j,-10.09f+freeform.around(.116f),1.12f};
        Mat hedge=tint(mat(0x596736,Hedge),freeform.range(.74f,1.08f));
        m.oval(p,{.494f,.575f,.794f+freeform.around(.097f)},hedge,10,6);
    }
    // Return from the east pier to the waterfront wicket. A fenced
    // terrace screens the exposed end of the seating bowl.
    V a{11.921f,-7.273f,0},b{23.677f,-19.326f,0};
    m.beam(a+up*2.34f,b+up*2.34f,.621f,4.683f,red);
    for(float z:{1.066f,4.803f})m.beam(a+up*z,b+up*z,.809f,.217f,trim);
    for(float z:{5.11f,6.039f,6.161f})m.beam(a+up*z,b+up*z,.077f,.07f,beam);
    for(int i=0;i<3;i++){
        Frame face=facing(mix(a,b,(i+.5f)/3),unit(cross(up,b-a)));
        auto bay=m.place(face);
        for(int d:{-1,1}){
            V p{d*1.463f,-.374f,2.822f};
            m.bevel(p,{1.28f,.144f,1.671f},.042f,dark);
            m.bevel(p-north*.067f,{1.207f,.057f,1.602f},.033f,brass);
            m.bevel(p-north*.105f,{1.156f,.048f,1.541f},.025f,mat(0x624737,CastBronze));
            // Cast relief with the cap, collar and shoulders above the inscription.
            Mat relief=mat(0x90714b,CastBronze);
            float look=d*(i-1)*.062f;
            m.oval(p+V(look,-.15f,.298f),{.181f,.092f,.243f},relief,12,9);
            m.oval(p+V(look,-.168f,.458f),{.202f,.113f,.144f},relief,13,7);
            m.oval(p+V(look*1.3f,-.243f,.412f),{.218f,.077f,.037f},relief,12,5);
            m.oval(p+V(look*.71f,-.164f,.044f),{.128f,.055f,.117f},relief,9,5);
            m.oval(p+V(0,-.151f,-.052f),{.387f,.064f,.105f},relief,13,6);
            m.ring(p+V(0,-.164f,.223f),north,.426f,.013f,brass,31,5);
            for(int j=0;j<5;j++){
                m.block(p+V(0,-.145f,-.253f-.084f*j),{j==4?.55f:.849f,.018f,.027f},brass);
            }
        }
    }
    for(int i=0;i<=99;i++){
        V p=mix(a,b,i/99.f);
        m.pipe(p+up*4.807f,p+up*6.132f,i%9?.019f:.055f,beam,6);
        if(i%33==0){
            m.block(p+up*2.452f,{.984f,.972f,4.914f},column);
            m.block(p+up*4.92f,{1.159f,1.164f,.257f},trim);
        }
    }
}
void colonnade(Mesh &m) {
    auto f=m.place(third(42.368f).local(spin({-37.78f,0,0},pi*.5f)));
    // Terminate the straight wing where the diagonal upper concourse
    // takes over, behind the right-hand pier of the main gate.
    constexpr float start=7.607f*1.5f,end=83.845f;
    m.block({(start+end)*.5f,10.8f,11.8f},{end-start,19.831f,23.6f},red);
    for(int i=2;i<11;i++){
        float x=i*7.607f;
        grid(m,{x,.211f,11.42f},6.097f,16.451f,6,13,pane);
        m.block({x-3.648f,0,12.81f},{1.236f,1.498f,25.62f},column);
        m.block({x-.317f,-.93f,22.36f},{7.711f,.73f,4.337f},roof);
        m.block({x-3.84f,-1,28.62f},{.664f,.764f,9.018f},beam);
        m.beam({x-3.84f,-1,23.61f},{x+3.84f,-1,32.15f},.35f,.305f,beam);
        m.beam({x-3.84f,-1,32.15f},{x+3.84f,-1,23.61f},.33f,.312f,beam);
        m.beam({x,-3.53f,32.28f},{x,22.419f,34.65f},7.632f,.639f,roof);
        for(float z:{6.12f,11.48f,19.924f,24.588f,31.93f})
            m.block({x,-.391f,z},{7.611f,2.161f,.377f},trim);
    }
    // The side elevation turns toward the cove with steel gallery
    // frames in front of the upper suites.
    {
        auto endWall=m.place(spin({end,10.8f,0},.5f*pi));
        for(int j=-1;j<=1;j++){
            float x=6.21f*j;
            grid(m,{x,-.165f,16.284f},5.875f,5.872f,5,4,pane);
            m.block({x-3.06f,-.379f,17.132f},{.381f,.83f,12.381f},beam);
            m.beam({x-3.01f,-.292f,19.721f},{x+3.03f,-.292f,23.307f},.237f,.174f,beam);
        }
        for(float z:{12.712f,19.509f,23.731f})
            m.block({0,-.346f,z},{20.365f,1.724f,.436f},trim);
    }
}
void plaza(Mesh &m) {
    auto local=m.place(king());
    // The curb crosses the King grid at an angle. Stop inside the
    // overlapping sidewalk at its narrowest section, by the colonnade.
    m.block({198.96f,25.391f,-.283f},{75.334f,50.782f,.558f},stone);
    for(float y=2.692f;y<35;y+=2.441f)
        m.block({198.55f,y,-.001f},{73.81f,.014f,.001f},ash);
    for(float x=169.281f;x<236;x+=2.441f)
        m.block({x,21,-.001f},{.013f,42,.001f},ash);
    for(float r:{12.91f,26.331f,29.338f}){
        for(int i=0;i<90;i++){
            float a=(.018f+i*.971f/90)*pi*.5f,b=a+.971f*pi*.5f/90;
            V p{197.22f,29.92f,.004f};
            V x{sinf(a),-cosf(a),0},y{sinf(b),-cosf(b),0};
            m.face(p+x*r,p+y*r,p+y*(r+.797f),p+x*(r+.797f),clay);
        }
    }
    for(int i=0;i<53;i++){
        V p{134.23f+i*2.017f,1.033f,.004f};
        if(i==5||i==10||i==22)continue;
        m.lathe(p,{{.198f,0},{.194f,.092f},{.169f,.139f},{.17f,.963f},{.15f,1.013f},{0,1.016f}},beam,16);
        m.ring(p+up*.927f,up,.169f,.007f,chrome,16,5);
    }
    for(float x:{141.32f,164.97f,185.28f,207.78f,232.51f}){
        V p{x,1.755f,.001f};
        m.lathe(p,{{.263f,0},{.224f,.25f},{.173f,.57f},{.11f,.91f},{.088f,6.47f},{.189f,6.612f}},beam,16);
        m.ring(p+up*6.049f,up,.799f,.041f,beam,24,6);
        for(int j=0;j<5;j++){
            V tip=p+bearing(j*tau/5)*.812f+up*6.048f;
            m.pipe(p+up*6.42f,tip,.032f,beam,7);
            m.cone(tip+up*.123f,tip-up*.158f,.154f,.248f,beam,10);
            m.pipe(tip-up*.152f,tip-up*.162f,.222f,gloss,10);
        }
    }
    auto memorial=m.place(spin({221.437f,13.29f,.004f},.807f));
    m.bevel({0,0,.697f},{3.831f,2.012f,1.394f},.037f,ash);
    m.bevel({0,0,1.47f},{3.919f,2.137f,.185f},.036f,trim);
    lettering(m,{0,-1.013f,.891f},east,up,"WILLIE MAYS",.119f,dark,1.36f,1.186f,5.17f);
    passersby::Style style(427879,passersby::HomeJersey);
    style.cap=true;
    style.scale=1.485f;
    style.shades=style.beard=style.pack=style.printed=false;
    passersby::Pose pose(style,passersby::Stroll,1.49f,-.41f,12.41f);
    Mesh bronze;
    passersby::Figure{bronze,style,pose,2}.render();
    for(auto &face:bronze.f)face.m=mat(0x494538,CastBronze);
    auto casting=m.place(spin({0,0,1.571f},-1.917f));
    m.append(bronze);
}
}
void maysPlaza(World &world){
    Mesh &m=world.set();
    plaza(m);
    gate(m);
    dugout(m);
    colonnade(m);
    odoulGate(m);
}
