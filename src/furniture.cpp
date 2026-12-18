#include "pier40.hpp"
#include "market.hpp"

namespace {
using namespace wharf;
const Mat iron=mat(0x344244,Rail),paint=mat(0x597e96,Rail),black=mat(0x222623,Rubber);
const Mat enamel=mat(0x365153,Enamel),aged=mat(0x68685c,WearPlate),stem=mat(0x4a6c83,Rail);
const Mat galv=mat(0xb4bbb9,Galvanized),aluminum=mat(0x9a9c94,Metal),chrome=mat(0xc6cac8,Chrome);
const Mat brass=mat(0xd1a152,Brass),bronze=mat(0x8c6942,Brass),bronzeDark=mat(0x42301e,WearPlate);
const Mat oak=mat(0x96613f,WeatheredBench),ipe=mat(0x956244,WeatheredBench);
const Mat cement=mat(0xb4aa9d,Aggregate),granite=mat(0x887b67,Granite);
const Mat white=mat(0xf6f2e5,Letter),cream=mat(0xddd8c4,Enamel);
const Mat chalk=mat(0xcccac0,Panel),orange=mat(0xf4772b,Enamel),paper=mat(0xfdedd2);

void bolts(Mesh &m,V base,int count,float radius,float size,Mat metal){
    for(int j=0;j<count;j++){
        V p=base+radius*bearing((j+.5f)*tau/count);
        m.pipe(p,p+up*size*.28f,size*1.42f,metal,12);
        m.cone(p+up*size*.24f,p+up*size*1.11f,size,size,metal,6,true,false);
        m.pipe(p+up*size,p+up*size*1.32f,size*.61f,metal,8);
    }
}

void porcelainCup(Mesh &m,V p,bool soda) {
    if(soda){
        m.lathe(p,{{.028f,0},{.033f,.009f},{.033f,.121f},{.028f,.13f},{.026f,.132f}},
                mat(0xc43e2c,Enamel),16);
        m.pipe(p+up*.131f,p+up*.132f,.028f,aluminum,16);
        m.ring(p+up*.133f,up,.027f,.0018f,chrome,18,4);
        m.oval(p+V(0,-.011f,.133f),{.01f,.008f,.001f},iron,9);
        m.ring(p+V(0,.006f,.134f),up,.007f,.0025f,chrome,9,4);
        for(int d:{-1,1}){
            V c=p+north*(.0333f*d)+up*.071f;
            lettering(m,c,-east*d,up,"SF",.02f,white,2);
        }
    }else{
        m.cone(p,p+up*.138f,.033f,.047f,paper,18);
        m.cone(p+up*.031f,p+up*.097f,.0371f,.044f,mat(0xad8051),18);
        m.lathe(p,{{.043f,.134f},{.05f,.136f},{.049f,.14f},{.043f,.143f},{.042f,.151f},{0,.151f}},white,24);
        m.ring(p+up*.151f,up,.031f,.0023f,chalk,18,5);
    }
}

// Inclined back and seat follow a continuous slatted profile.
void bench(Mesh &m,U variant) {
    Seed s(355+variant);
    V seat[]={{0,.271f,.469f},{0,.181f,.458f},{0,.091f,.446f},{0,.001f,.439f},
              {0,-.089f,.437f},{0,-.179f,.443f},{0,-.249f,.489f},{0,-.26f,.575f},
              {0,-.274f,.664f},{0,-.294f,.752f},{0,-.32f,.839f},{0,-.347f,.925f}};
    for(int sign:{-1,1}){
        V x=east*(.777f*sign);
        m.bevel(x+up*.021f,{.163f,.392f,.051f},.009f,iron);
        for(int end:{-1,1}){
            V b=x+V(0,.143f*end,.046f);
            m.cone(b,b+up*.021f,.019f,.019f,galv,6,true,false);
            m.beam(x+north*(end*.131f),x+up*.162f,.072f,.071f,paint);
            m.beam(x+up*.21f,x+north*(end*.193f)+up*.377f,.054f,.072f,paint);
        }
        m.bevel(x+up*.19f,{.086f,.112f,.321f},.018f,paint);
        m.bend(x+V(0,.217f,.393f),x+V(0,.344f,.677f),x+V(0,.159f,.686f),.032f,paint,12);
        m.beam(x+V(0,.186f,.679f),x+V(0,-.29f,.68f),.07f,.054f,paint,up,.019f);
        m.bevel(x+V(0,-.002f,.71f),{.084f,.397f,.018f},.0084f,tint(oak,s.range(.85f,1.19f)));
        V last;
        for(int i=0;i<12;i++){
            V p=seat[i]+x;
            V normal=unit(cross(seat[min(11,i+1)]-seat[max(0,i-1)],east));
            V behind=p-.046f*normal;
            if(i) m.beam(last,behind,.064f,.038f,paint,normal,.0051f);
            m.pipe(p+normal*.019f,p+normal*.023f,.007f,aluminum,7);
            last=behind;
        }
    }
    m.pipe({-.78f,0,.31f},{.78f,0,.31f},.038f,paint);
    for(int i=0;i<12;i++){
        V dir=unit(seat[min(i+1,11)]-seat[max(i-1,0)]);
        V n=unit(cross(dir,east));
        m.beam(seat[i]-east*1.093f,seat[i]+east*1.093f,.079f,.041f,tint(ipe,s.range(.83f,1.24f)),n,.006f);
    }
    if(variant==1){
        m.bevel({.481f,-.318f,.906f},{.361f,.008f,.069f},.003f,bronze);
        lettering(m,{.481f,-.313f,.912f},-east,up,"PORT OF SAN FRANCISCO",.014f,cream,1.12f,.86f);
    }
}

void picnic(Mesh &m,U variant){
    Seed s(17486+variant);
    for(int d:{-1,1}){
        V x=east*(.792f*d);
        m.bevel(x+up*.041f,{.192f,1.779f,.086f},.024f,paint);
        for(int side:{-1,1}){
            V a=x+north*(side*.777f);
            m.beam(a+up*.067f,a+up*.392f,.114f,.077f,paint,up,.009f);
            m.beam(a+up*.391f-north*.192f,a+up*.391f+north*.192f,.117f,.049f,iron);
            m.beam(x+up*.093f,x+V(0,side*.248f,.669f),.118f,.117f,paint,up,.014f);
            m.bevel(a+up*.022f,{.35f,.326f,.043f},.012f,iron);
            bolts(m,a+up*.045f,4,.15f,.014f,galv);
        }
        m.beam(x+V(0,-.42f,.652f),x+V(0,.42f,.652f),.102f,.086f,paint);
    }
    m.beam({-.833f,0,.592f},{.833f,0,.592f},.091f,.098f,iron);
    auto plank=[&](float y,float z,float len){
        m.bevel({0,y,z-.027f},{len,.082f,.054f},.005f,tint(oak,s.range(.873f,1.25f)));
        for(int d:{-1,1}) m.pipe({.792f*d,y,z-.001f},{.792f*d,y,z+.00081f},.0078f,aluminum,8);
    };
    for(int j=-4;j<=4;j++)plank(.092f*j,.744f,2.429f);
    for(int d:{-1,1}) for(int j=0;j<4;j++)plank(d*(.635f+.092f*j),.469f,2.211f);
    if(variant%4==0){
        for(int i=0;i<8;i++) for(int j=0;j<8;j++){
            m.plane({(i-3.5f)*.061f,(j-3.5f)*.061f,.7451f},east*.061f,north*.061f,(i+j)%2?iron:chalk);
        }
    }
    if(variant%3==0 || variant==1){
        porcelainCup(m,{-.57f,-.193f,.7445f},false);
        porcelainCup(m,{.91f,.261f,.7445f},true);
        m.bevel({-.11f,.164f,.824f},{.291f,.172f,.153f},.014f,mat(0xc6a36b,Matte));
        m.bevel({-.11f,.164f,.911f},{.269f,.151f,.024f},.006f,paper);
        for(int d:{-1,1})m.bend({-.191f,.165f+d*.061f,.9f},{-.11f,.164f+.053f*d,1.091f},
                               {-.027f,.164f+.061f*d,.9f},.005f,paper);
    }
}

void gauge(Mesh &m,V base,int index) {
    auto f=m.place(spin(base,-.2f+index*.38f));
    const Mat red=mat(0xb33121,TidalRed),lip=mat(0x832619,TidalRed);
    const Mat yellow=mat(0xffbf25,Enamel),tube=mat(0x242622,Enamel);
    float radius=.391f+.048f*(index==1);
    float h=3.137f+.23f*index;
    float core=radius-.083f;
    m.pipe({0,0,-.2f},up*.014f,1.014f,granite,96);
    for(float r:{.739f,.983f,1.014f}) m.ring(up*.013f,up,r,.007f,bronze,96,6);
    for(int i=0;i<48;i++){
        auto rotate=m.place(spin({},tau*i/48));
        m.block({0,.953f,.0149f},{.004f,i%4==0?.079f:.041f,.006f},bronzeDark);
    }
    m.lathe({},{{.726f,.011f},{.726f,.036f},{.689f,.081f},{.674f,.107f},{.511f,.107f}},
            bronze,80);
    bolts(m,up*.111f,12,.591f,.024f,bronze);
    m.lathe({},{{.546f,.067f},{.546f,.152f},{.503f,.177f},{.489f,.206f},
                {.481f,.27f},{radius+.027f,.313f},{radius,.32f}},red,88);
    m.pipe(up*.298f,up*h,radius,red,88,false);
    for(int d=1;d<=3;d++){
        float z=.31f+d*(h-.31f)/4;
        m.ring(up*z,up,radius-.004f,.0064f,lip,72,7);
    }
    m.lathe({},{{radius,h-.123f},{radius+.016f,h-.11f},{radius+.018f,h-.065f},
                 {radius+.061f,h-.031f},{radius+.062f,h+.036f},{radius+.047f,h+.057f},
                 {radius-.064f,h+.057f},{radius-.065f,h+.012f}},red,96);
    m.pipe(up*(h+.015f),up*(h+.044f),radius-.043f,black,64);
    bolts(m,up*(h+.055f),12,radius,.011f,galv);
    float level=h+1.178f;
    m.pipe(up*h,up*level,core,tube,80);
    for(float z=level-.107f;z>h+.067f;z-=.3048f)
        m.pipe(up*(z-.023f),up*(z+.022f),core+.0018f,yellow,80,false);
    m.pipe(up*level,up*(level+.027f),core+.009f,tube,72);
    m.oval(up*(level+.021f),{core,core,.052f},tube,64);
    // Information cast into bronze bands around the gauge.
    for(int d:{-1,1}){
        m.bevel({0,radius*d,1.16f},{.336f,.051f,.446f},.011f,bronze);
        m.bevel({0,(radius+.027f)*d,1.16f},{.292f,.013f,.396f},.006f,bronzeDark);
        lettering(m,{0,d*(radius+.035f),1.298f},-east*d,up,"TIDES",.049f,brass,1.14f);
        lettering(m,{0,d*(radius+.035f),1.213f},-east*d,up,"SAN FRANCISCO BAY",.013f,brass,1.37f);
        for(int row=0;row<7;row++)for(int j=-3;j<=3;j++){
            bool skip=(j+4*row)%8==0;
            if(!skip)m.block({j*.034f,d*(radius+.035f),1.16f-row*.021f},{.029f,.002f,.004f},bronze);
        }
        for(int k:{-1,1})for(int sign:{-1,1}){
            V p{.151f*k,d*(radius+.026f),1.16f+sign*.201f};
            m.oval(p,{.008f,.004f,.008f},brass,8);
        }
    }
    for(int i=0;i<11;i++) {
        auto rot=m.place(spin({},(i-5)*.067f));
        string c(1,"TIDAL  GAUGE"[i<5?i:i+1]);
        lettering(m,{0,.852f,.0161f},-east,-north,c,.048f,brass,1.73f);
    }
}

// Curved roof of the open picnic shelter. Outrigger ties suspend the edge beams.
// Long narrow pavilion on the bay side. One line of columns carries
// pairs of cantilever ribs, a fine screen and the folded perimeter trim.
void shade(Mesh &m) {
    V axis=unit(north-east*slope);
    auto f=m.place(facing(edgeAt(-19.14f,2.772f),axis));
    const Mat tube=mat(0x405359,Enamel),rib=mat(0x698285,Metal);
    const Mat louvre=mat(0xb5bbb2,Enamel),nose=mat(0xa9b5ac,Enamel);
    constexpr float length=32.16f;
    for(int i=-3;i<=3;i++){
        V p{0,i*4.554f,0};
        m.pipe(p,p+up*.127f,.286f,cement,21);
        m.pipe(p+up*.124f,p+up*.174f,.221f,iron,24);
        bolts(m,p+up*.177f,8,.174f,.016f,galv);
        m.pipe(p+up*.174f,p+up*3.283f,.155f,tube,24);
        for(float z:{.392f,2.577f,3.023f})m.ring(p+up*z,up,.152f,.017f,iron,16,6);
        for(int side:{-1,1}){
            V a=p+up*3.039f,b=p+V(1.974f*side,0,3.283f);
            m.beam(a,b,.147f,.123f,tube);
            m.beam(a+up*.226f,b+up*.063f,.176f,.072f,rib);
            for(int k=0;k<4;k++){
                float x=.249f+.367f*k;
                m.beam(p+V(x*side,0,3.056f+.122f*x),p+V((x+.248f)*side,0,3.269f+.037f*x),.057f,.047f,rib);
            }
        }
        if(i==0) {
            m.bevel(p+V(-.173f,0,2.333f),{.042f,.398f,.452f},.017f,cream);
            m.block(p+V(-.197f,0,2.417f),{.012f,.376f,.074f},mat(0xad3a24,Enamel));
        }
    }
    for(int i=-3;i<=3;i++){
        V p{i*.602f,0,3.36f};
        m.bevel(p,{.079f,length,.148f},.007f,tube);
    }
    for(int side:{-1,1}){
        V p{2.078f*side,0,3.414f};
        m.bevel(p,{.121f,length,.17f},.033f,nose,2);
        m.beam(p-east*(.153f*side)-up*.189f-north*(length*.49f),
               p-east*(.153f*side)-up*.189f+north*(length*.49f),.163f,.047f,tube);
        m.bevel({0,length*.5f*side,3.413f},{4.24f,.162f,.143f},.033f,nose,2);
    }
    for(int i=-116;i<=116;i++){
        V p{0,i*.1374f,3.454f};
        m.beam(p-east*2.052f,p+east*2.052f,.099f,.031f,louvre,unit(up+north*.362f));
    }
}

void fountain(Mesh &m,V p){
    auto f=m.place(Frame(p));
    m.bevel({0,0,.02f},{.581f,.533f,.05f},.02f,iron);
    m.pipe({},up*.936f,.161f,paint,28);
    for(int i=0;i<18;i++){
        V q=bearing(i*tau/18)*.156f;
        m.pipe(q+up*.043f,q+up*.91f,.013f,paint,7,false);
    }
    for(int d:{-1,1}){
        float z=.897f+.119f*d;
        V a{.291f*d,0,z};
        m.beam(up*(z-.067f),a-up*.064f,.221f,.113f,paint,up,.026f);
        m.lathe(a,{{.08f,-.12f},{.153f,-.097f},{.178f,-.038f},{.18f,0},{.166f,.007f},
                   {.139f,-.021f},{.087f,-.056f},{.021f,-.065f}},chrome,24,true);
        m.oval(a+north*.134f+up*.026f,{.041f,.04f,.051f},galv);
        m.pipe(a-east*.16f*d,a-east*.117f*d,.027f,chrome);
    }
    m.ring(up*.947f,up,.159f,.014f,chrome);
    m.pipe(up*.936f,up*1.213f,.071f,paint);
    m.bend(up*1.19f,up*1.337f,V(.123f,0,1.326f),.07f,paint);
    m.pipe({.104f,0,1.327f},{.267f,0,1.327f},.069f,paint);
}

void historyPanel(Mesh &m,V p,V right){
    auto f=m.place(Frame(p,right,cross(up,right),up));
    for(int d:{-1,1}) {
        V a{d*.591f,0,0};
        m.block(a+up*.033f,{.294f,.261f,.072f},iron);
        m.bevel(a+up*.943f,{.089f,.13f,1.861f},.009f,paint);
        m.block(a+up*1.881f,{.112f,.161f,.059f},iron);
        bolts(m,a+up*.067f,4,.126f,.013f,aluminum);
    }
    m.bevel(up*1.25f,{1.17f,.069f,1.009f},.011f,iron);
    m.block({0,-.036f,1.25f},{1.076f,.007f,.918f},black);
    lettering(m,{0,-.041f,1.624f},east,up,"BRANNAN STREET WHARF",.053f,white,1.26f);
    lettering(m,{0,-.041f,1.531f},east,up,"THE SOUTH BEACH WATERFRONT",.023f,white,1.23f);
    // A miniature plan of the former finger piers.
    m.block({0,-.041f,1.267f},{.97f,.004f,.41f},chalk);
    m.block({0,-.044f,1.146f},{.969f,.004f,.167f},aged);
    for(int j=-4;j<=4;j++){
        float depth=.21f+.058f*sinf(9.3f*j);
        m.block({j*.109f,-.048f,1.21f+depth*.5f},{j==2?.076f:.049f,.005f,depth},j==0?bronzeDark:stem);
    }
    for(int i=0;i<3;i++)for(int j=0;j<11;j++){
        float w=j==10?.18f:.281f;
        m.block({(i-1)*.323f,-.041f,1.031f-.018f*j},{w,.002f,.005f},tint(white,.841f));
    }
}

void globe(Mesh &m,V p) {
    const Mat frosting=mat(0xffcf85,Light);
    m.lathe(p,{{.097f,0},{.128f,.023f},{.129f,.062f},{.129f,.111f},{.169f,.18f},{.157f,.217f}},iron,28);
    m.lathe(p,{{.124f,.167f},{.147f,.225f},{.154f,.276f},{.188f,.369f},{.217f,.521f},
        {.216f,.628f},{.189f,.716f},{.119f,.807f},{.022f,.844f},{0,.847f}},frosting,28,true);
    for(float z:{.061f,.097f,.166f,.212f,.606f,.659f}){
        m.ring(p+up*z,up,z>.6f?.219f:z>.159f?.167f:.137f,z==.606f?.017f:.013f,paint,31,6);
    }
    m.lathe(p,{{.221f,.64f},{.233f,.659f},{.201f,.703f},{.167f,.776f},{.127f,.828f},
               {.056f,.879f},{.056f,.91f},{0,.909f}},stem,32,true);
    for(int i=0;i<8;i++){
        V d=bearing(i*tau/8);
        m.bend(p+d*.146f+up*.225f,p+d*.262f+up*.524f,p+d*.214f+up*.655f,.009f,paint,7,6);
        m.bend(p+d*.221f+up*.649f,p+d*.172f+up*.819f,p+d*.051f+up*.881f,.009f,paint,7,6);
    }
    m.ball(p+up*.942f,.052f,stem);
    m.cone(p+up*.97f,p+up*1.081f,.037f,.005f,paint);
}

void streetsideBanner(Mesh &m) {
    Mat ink=mat(0xf27932,Fabric),cloth=mat(0x25272c,Fabric);
    for(int d:{-1,1}){
        for(float h:{2.963f,4.81f}){
            m.pipe(up*h,east*(.814f*d)+up*h,.023f,aluminum);
            m.pipe(up*(h-.047f),up*(h+.047f),.107f,paint,12);
            m.ball(east*(.819f*d)+up*h,.036f,aluminum);
        }
        V p{d*.469f,0,3.889f};
        m.bevel(p,{.674f,.012f,1.829f},.003f,d>0?ink:cloth);
        for(int side:{-1,1}){
            Mat text=d>0?cloth:ink;
            V a=p+north*(side*.007f);
            lettering(m,a+up*.68f,-east*side,up,"SAN",.114f,text,1.65f,.901f,3.7f);
            lettering(m,a+up*.517f,-east*side,up,"FRANCISCO",.086f,text,1.71f,.753f,3.21f);
            m.pipe(a,a+side*north*.004f,.259f,paper,52);
            for(int e:{-1,1}){
                for(int i=-4;i<5;i++){
                    V pos=a+north*(side*.012f)+V(.049f*i,0,e*(.106f+.0049f*i*i));
                    m.beam(pos-V(.009f,.0f,.009f),pos+V(.009f,.0f,.014f),.009f,.011f,mat(0xb34727),north);
                }
            }
            lettering(m,a+up*(-.523f),-east*side,up,"GIANTS",.135f,text,2.22f,.793f,4.1f);
            lettering(m,a+up*(-.718f),-east*side,up,"ORACLE PARK",.052f,text,1.61f);
        }
    }
}
}

void trashCan(Mesh &m,V origin,bool recycle) {
    auto f=m.place(Frame(origin));
    Mat shade=recycle?mat(0x26617c,Rail):mat(0x345149,Rail);
    Mat bag=mat(0x252729,Leather);
    Mat front=recycle?mat(0x235c81,Enamel):stem;
    m.pipe({},up*.043f,.323f,iron,32);
    m.lathe({},{{.299f,.031f},{.357f,.097f},{.362f,.134f},{.35f,.163f},{.349f,.743f},
                {.371f,.791f},{.389f,.826f},{.389f,.862f},{.349f,.873f},{0,.869f}},bag,34);
    for(int i=0;i<36;i++){
        auto a=m.place(spin({},i*tau/36));
        m.bevel({0,.357f,.452f},{.036f,.027f,.673f},.006f,shade);
        m.beam({0,.356f,.771f},{0,.382f,.834f},.042f,.03f,shade);
    }
    for(float h:{.111f,.148f,.719f,.756f,.857f})
        m.ring(up*h,up,(h>.8f?.388f:.367f),.019f,shade,41,6);
    for(int d:{-1,1}) {
        m.bevel({d*.361f,0,.921f},{.052f,.153f,.42f},.017f,shade);
        m.bevel({0,d*.368f,.561f},{.374f,.036f,.259f},.012f,front);
        lettering(m,{0,d*.39f,.601f},-east*d,up,recycle?"RECYCLE":"TRASH",.041f,white);
        lettering(m,{0,d*.39f,.498f},-east*d,up,"SAN FRANCISCO",.018f,white);
    }
    m.pipe(up*.866f,up*.875f,.296f,black,27);
    m.lathe({},{{.419f,1.064f},{.424f,1.095f},{.402f,1.115f},{.331f,1.154f},{.217f,1.19f},{.101f,1.207f},{0,1.212f}},shade,40,true);
    m.ring(up*1.084f,up,.417f,.017f,shade,39,7);
}

void promenadeLight(Mesh &m,V origin,bool banner){
    auto f=m.place(Frame(origin));
    m.bevel(up*.028f,{.705f,.705f,.072f},.022f,cement);
    m.lathe({},{{.357f,.075f},{.352f,.121f},{.298f,.149f},{.284f,.196f},{.249f,.233f},
        {.226f,.323f},{.234f,.397f},{.214f,.44f},{.194f,1.042f},{.218f,1.082f},
        {.217f,1.173f},{.174f,1.198f},{.121f,1.315f},{.108f,1.372f},{.114f,1.465f},
        {.093f,1.514f},{.072f,5.21f},{.096f,5.271f},{.097f,5.337f},{.131f,5.361f}},stem,36);
    bolts(m,up*.134f,8,.317f,.027f,aged);
    for(int i=0;i<16;i++) {
        V dir=bearing(i*tau/16);
        m.pipe(dir*.221f+up*.415f,dir*.193f+up*1.07f,.013f,paint,7);
        m.cone(dir*.091f+up*1.48f,dir*.072f+up*5.24f,.0091f,.0067f,paint,6);
        m.bend(dir*.194f+up*1.148f,dir*.128f+up*1.191f,dir*.092f+up*1.44f,.021f,paint,6,6);
    }
    for(float h:{.21f,.359f,.413f,1.061f,1.154f,1.297f,1.461f,1.52f,5.257f}){
        float r=h<.35f?.259f:h<.91f?.226f:h<1.23f?.21f:h<1.4f?.135f:.108f;
        m.ring(up*h,up,r,.016f,paint,35,7);
    }
    m.bevel({0,-.194f,.769f},{.133f,.051f,.327f},.019f,iron);
    for(int d:{-1,1})m.ball({0,-.219f,.773f+d*.127f},.009f,aluminum,7);
    m.pipe(up*2.09f,up*2.173f,.104f,mat(0xeeead7));
    globe(m,up*5.34f);
    if(banner)streetsideBanner(m);
}

void parkFurniture(World &world){
    Mesh &m=world.set();
    for(int i=0;i<3;i++) {
        auto table=m.place(Frame(harborTables[i]));
        picnic(m,i);
    }
    for(V origin:harborBenches) {
        auto local=m.place(Frame(origin));
        bench(m,1);
    }
    for(int k=0;k<3;k++)gauge(m,tideSites[k],k);
    shade(m);
    for(int k=0;k<7;k++){
        auto f=m.place(picnicSite(k));
        picnic(m,k);
    }
    for(int k=0;k<3;k++) {
        U id=world.create();
        bench(world.parts[id],k);
        for(int j=k;j<13;j+=3)world.use(id,baySeat(j));
    }
    for(float s:{374.266f,379.714f,386.17f,391.98f,416.6f,425.571f}){
        auto frame=m.place(waterfront::frontage(s,s>400?10.004f:10.14f).local(spin({},pi)));
        bench(m,1);
    }
    for(float s:waterfront::forecourtBenches){
        auto frame=m.place(waterfront::plazaBench(s));
        bench(m,(int)s%3);
    }
    fountain(m,{10.94f,-61.33f,quay});
    trashCan(m,{20.52f,-66.75f,quay},false);
    trashCan(m,{21.46f,-66.22f,quay},true);
    trashCan(m,{36.25f,-48.79f,quay},false);
    historyPanel(m,{18.46f,-67.88f,quay},unit(east+.694f*north));
    historyPanel(m,{29.02f,-60.22f,quay},unit(east+.694f*north));
    for(float y=17.2f;y<157;y+=37.21f) {
        V p=edgeAt(y,1.24f);
        m.pipe(p,p+up*.371f,.132f,iron);
        m.cone(p+up*.37f,p+up*3.4f,.079f,.048f,paint);
        m.beam(p+up*3.31f,p+up*3.48f-east*.47f,.084f,.091f,paint);
        m.oval(p+up*3.43f-east*.47f,{.253f,.129f,.06f},iron,16);
        m.oval(p+up*3.404f-east*.47f,{.233f,.108f,.051f},cream,16);
    }
}
// Square striped pylons along the Embarcadero, with a bare metal shoe
// set in a recessed plate in the pavement.
static void marker(Mesh &m,V p) {
    const Mat dark=mat(0x242536,Enamel),light=mat(0xe0dfd7,Enamel);
    auto f=m.place(Frame(p));
    m.bevel(up*.003f,{.438f,.438f,.011f},.004f,iron);
    m.bevel(up*.009f,{.391f,.391f,.011f},.003f,galv);
    for(int d:{-1,1})for(int h:{-1,1}){
        V pt{.148f*d,.148f*h,.013f};
        m.pipe(pt,pt+up*.008f,.015f,iron,6);
    }
    m.bevel(up*.224f,{.198f,.198f,.422f},.009f,galv,2);
    m.bevel(up*.421f,{.214f,.214f,.056f},.006f,aged);
    for(int k=0;k<13;k++){
        m.bevel(up*(.446f+(k+.5f)*.206f),{.217f,.217f,.207f},.003f,k%2?light:dark);
    }
    m.bevel(up*3.128f,{.222f,.222f,.014f},.004f,dark);
}

static void rack(Mesh &m,V p) {
    auto f=m.place(Frame(p));
    for(int d:{-1,1}){
        V start{0,d*.32f,.009f};
        m.pipe(start,start+up*.578f,.027f,galv,12);
        m.pipe(start-up*.01f,start+up*.007f,.084f,aged,16);
        bolts(m,start+up*.01f,3,.061f,.009f,galv);
    }
    m.sweep(30,9,galv,[](float t){
        return pair{V(0,.32f*cosf(pi*t),.587f+.32f*sinf(pi*t)),.027f};
    },east);
    m.beam({0,-.32f,.37f},{0,.32f,.37f},.049f,.088f,galv,up,.007f);
}

static void bikeDock(Mesh &m,int i) {
    Mat housing=mat(0x727777,Metal),lip=mat(0x535c5f,Enamel);
    auto local=m.place(Frame({.628f,dockY(i),quay}));
    m.bevel(up*.013f,{.593f,dockStep-.003f,.029f},.005f,aged);
    m.bevel(up*.031f,{.427f,.39f,.017f},.006f,lip);
    // Cast side panels narrow toward the reader and sit astride the wheel slot.
    for(int d:{-1,1}){
        auto side=m.place(Frame(north*(d*.087f)));
        vector<V> profile={{-.242f,-.041f,.036f},{.162f,-.041f,.036f},
            {.118f,-.041f,.702f},{.088f,-.041f,.738f},{-.112f,-.041f,.738f},
            {-.141f,-.041f,.71f}};
        m.polygon(profile,north*.082f,housing,housing);
        m.bevel({-.03f,.042f*d,.652f},{.052f,.006f,.069f},.003f,lip);
        for(float z:{.112f,.591f})m.pipe({-.098f,.04f*d,z},{-.098f,.044f*d,z},.006f,galv,6);
        for(int j:{-1,1}){
            V p{.169f*j-.031f,d*.074f,.036f};
            m.pipe(p,p+up*.013f,.012f,galv,6);
        }
    }
    m.bevel({-.11f,0,.351f},{.102f,.134f,.625f},.011f,black);
    m.bevel({.03f,0,.583f},{.184f,.123f,.143f},.016f,black);
    m.block({.127f,0,.562f},{.026f,.092f,.034f},aged);
    m.bevel({-.018f,0,.741f},{.244f,.256f,.057f},.019f,lip,2);
    m.bevel({-.017f,0,.769f},{.226f,.228f,.019f},.009f,housing);
    m.bevel({.038f,0,.785f},{.083f,.106f,.014f},.004f,black);
    for(int j=-1;j<=1;j++)
        m.pipe({.101f,.033f*j,.737f},{.108f,.033f*j,.737f},.009f,
               j?aged:(i%7?cream:mat(0x75c654,Enamel)),8);
    m.bevel({.126f,-.083f,.629f},{.009f,.044f,.064f},.002f,cream);
    for(int k=0;k<4;k++)
        m.block({.132f,-.084f,.615f+.009f*k},{.003f,.031f,.003f},iron);
}

void promenadeFurniture(World &world){
    U lamp=world.create(),banner=world.create();
    promenadeLight(world.parts[lamp],{},false);
    promenadeLight(world.parts[banner],{},true);
    for(int i=-28;i<=182;i++){
        float y=-78.73f+20.68f*i;
        if(i==-1)y=-98.55f;
        if(i==-9)y=-259.91f;
        if(i==-10)y=-280.47f;
        if(i==1)y=-60.27f;
        if(i==2)y=-40.26f;
        if(i==3)y=-13.8f;
        if(atCrossing(y,2)) continue;
        bool gameBanner=y<-350.f && i%4!=-2;
        Frame post=roadFrame(y).local(Frame({.727f,0,quay}));
        world.use(gameBanner?banner:lamp,post.local(scaled({},V(.712f,.712f,.866f))));
        world.use(lamp,roadFrame(y-3.3f).local(Frame({westCurb-.83f,0,quay})));
    }
    U bin=world.create();
    trashCan(world.parts[bin],{},false);
    for(int i=-5;i<=3;i++){
        float y=-97.43f+51.7f*i;
        if(!atCrossing(y,1) && (y<-133 || y>43))world.use(bin,roadFrame(y).local(Frame({1.032f,0,quay})));
    }
    auto &m=world.set();
    marker(m,{7.373f,markerY,quay});
    marker(m,{6.872f,-120.28f,quay});
    marker(m,pier40::marker);
    for(int i=0;i<4;i++)rack(m,{9.763f+1.391f*i,-74.781f+.992f*i,quay});
    {
        auto lamp=m.place(Frame({.727f,-78.73f,quay}));
        for(float z:{2.323f,2.753f}) {
            m.pipe(up*z,up*(z+.031f),.086f,galv,12);
            m.beam({.037f,0,z},{.412f,0,z},.048f,.049f,galv);
        }
        V p{.289f,.039f,2.541f};
        m.bevel(p,{.324f,.021f,.482f},.009f,aluminum);
        m.plane(p+north*.012f,east*.303f,up*.461f,white);
        m.plane(p+V(0,.014f,.162f),east*.289f,up*.089f,mat(0xb23c39,Enamel));
        lettering(m,p+V(0,.017f,.164f),-east,up,"TOW AWAY",.041f,white);
        lettering(m,p+V(0,.016f,.067f),-east,up,"NO",.059f,iron);
        lettering(m,p+V(0,.016f,.004f),-east,up,"STOPPING",.043f,iron);
        lettering(m,p+V(0,.016f,-.124f),-east,up,"ANY TIME",.035f,iron);
    }
    const Mat casework=mat(0x747a79,Enamel),screen=mat(0x16252e,Glass);
    for(int i=0;i<27;i++){
        if(abs(dockY(i)+98.55f)>.73f)bikeDock(m,i);
    }
    {
        auto terminal=m.place(Frame({.683f,dockY(27)-.214f,quay}));
        m.bevel(up*1.089f,{.418f,.762f,2.18f},.044f,casework);
        m.bevel(up*1.356f+east*.2f,{.104f,.699f,1.574f},.025f,black);
        m.bevel({.251f,0,1.491f},{.027f,.489f,.379f},.013f,screen);
        m.bevel({.261f,0,1.108f},{.211f,.389f,.209f},.011f,iron);
        m.block({.376f,0,1.146f},{.039f,.19f,.084f},black);
        m.bevel({0,0,2.21f},{.506f,.819f,.058f},.014f,iron);
        lettering(m,{.258f,0,2.012f},north,up,"BAY WHEELS",.068f,white);
        m.plane({0,.386f,1.21f},east*.388f,up*1.734f,mat(0x4d88a8,Enamel));
    }
}
