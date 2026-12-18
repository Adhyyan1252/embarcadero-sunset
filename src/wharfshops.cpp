#include "northern.hpp"
#include "vehicles.hpp"

namespace port {
namespace {
const Mat dark=mat(0x262d2d,Metal),water=mat(0x325268,CurtainWall);
const Mat claret=mat(0x912a21,Fabric),umber=mat(0x70442f,PaintedSiding);
const Mat siding=mat(0xc0b69b,PaintedSiding),teal=mat(0x28645b,MarinePaint);
const Mat eaves=mat(0x625e52,ClayRoof),blue=mat(0x164780,Fabric);

// A horizontal band of pressed-steel casements. The upper lights follow
// the changing height of the gable on the warehouse end walls.
void sash(Mesh &m,V p,float width,float h1,float h2,int count,Mat trim){
    auto f=m.place(Frame(p));
    float dx=width/count;
    m.face({-width*.5f,0,0},{width*.5f,0,0},{width*.5f,0,h2},{-width*.5f,0,h1},water);
    for(int i=0;i<=count;i++){
        float h=mix(h1,h2,i/float(count));
        m.block({dx*i-width*.5f,-.066f,.5f*h},{i%3?.054f:.093f,.142f,h},trim);
    }
    for(float z:{.058f,1.329f})m.block({0,-.088f,z},{width,.153f,.091f},trim);
    m.beam({-width*.5f,-.077f,h1},{width*.5f,-.077f,h2},.101f,.139f,trim);
    m.bevel({0,-.076f,-.052f},{width+.122f,.386f,.136f},.012f,salt);
}
void bakeryGable(Mesh &m,Seed &s) {
    m.block({0,.926f,4.543f},{27.32f,1.76f,9.086f},chalk);
    m.triangle({-13.66f,0,9.085f},{13.66f,0,9.085f},{0,0,12.663f},chalk);
    for(int i=-2;i<=2;i++){
        float x=i*5.366f;
        float h=6.19f-abs(x)*.261f;
        float slope=i<0?.553f:i>0?-.553f:0;
        sash(m,{x,-.073f,5.147f},4.431f,h-slope,h+slope,6,dark);
        m.block({x,.176f,2.31f},{4.804f,.527f,4.62f},chalk);
        if(abs(i)<2){
            shopfront(m,{x,-.511f,0},4.516f,3.754f,green,s,i==0);
        }else{
            m.block({x,-.111f,1.641f},{3.153f,.126f,3.334f},green);
            for(int j=0;j<17;j++)m.block({x,-.187f,.164f+j*.181f},{3.121f,.046f,.036f},iron);
        }
    }
    for(int d:{-1,1}){
        V apex{0,-.61f,12.743f},end{14.47f*d,-.61f,8.953f};
        m.beam(end,apex,.411f,.358f,dark);
        m.beam(end+up*.167f,apex+up*.167f,.451f,.068f,steel);
        m.pipe({d*13.24f,-.171f,.049f},{d*13.24f,-.171f,9.131f},.094f,iron);
    }
    // Covered outdoor tables and their transparent wind screens.
    for(int j=-3;j<=3;j++){
        float x=j*3.489f;
        V a{x-1.744f,-6.033f,2.923f},b=a+east*3.489f;
        m.face(a,b,b+V(0,5.66f,1.204f),a+V(0,5.66f,1.204f),mat(0xe8ded3,Sail));
        m.face(a,b,b-up*.244f,a-up*.244f,cream);
        m.pipe(a,a-up*2.921f,.047f,steel);
        if(j%3==0)continue;
        m.plane({x,-5.928f,1.20f},east*3.49f,up*2.381f,mat(0x728586,StopGlass));
        for(float h:{.09f,1.01f,2.368f})m.block({x,-5.985f,h},{3.536f,.078f,.055f},iron);
    }
}
void breadOven(Mesh &m,Seed &s){
    const Mat crust=mat(0xbe732e,Leather),score=mat(0xebc277,Leather);
    m.block({0,3.177f,1.809f},{9.634f,.142f,3.734f},umber);
    for(int i=-4;i<=4;i++){
        float x=i*1.093f;
        m.block({x,.045f,1.817f},{.059f,.182f,3.68f},dark);
        if(i==4)continue;
        m.plane({x+.541f,.116f,1.918f},east*1.089f,up*3.132f,mat(0x526660,EntranceGlass));
        m.block({x+.553f,1.221f,.492f},{1.099f,1.518f,1.043f},umber);
        for(int j=0;j<3;j++){
            float h=.964f+.363f*j;
            m.block({x+.546f,.937f,h},{1.124f,.576f,.046f},oak);
            for(int k=0;k<4;k++){
                V p{x+.152f+k*.251f,.854f+s.around(.047f),h+.121f};
                m.oval(p,{.119f,.162f,.109f},tint(crust,s.range(.71f,1.212f)),10);
                m.beam(p+V(-.051f,-.11f,.069f),p+V(.052f,-.11f,.071f),.022f,.016f,score);
            }
        }
        m.pipe({x+.54f,1,2.876f},{x+.54f,1,3.6f},.015f,ink,6);
        m.cone({x+.54f,1,2.807f},{x+.54f,1,3.033f},.231f,.068f,brass,10);
        m.ball({x+.54f,1,2.791f},.091f,mat(0xf4b14b,Light),9);
    }
    m.block({0,-.067f,.224f},{9.861f,.231f,.448f},chalk);
    m.block({0,-.068f,2.827f},{9.861f,.156f,.087f},dark);
}
void bakery(World &world,Seed &s){
    Mesh &m=world.set();
    constexpr float start=3919.98f,length=78.34f,end=start+length,setback=12.638f;
    {
        auto place=m.place(frontage((start+end)*.5f,setback));
        m.block({0,15.31f,4.534f},{length,23.954f,9.061f},chalk);
        m.block({0,1.679f,6.386f},{length,3.324f,5.314f},chalk);
        for(int d:{-1,1}){
            V a{-40.04f,13.671f,12.769f};
            V b=a+V(0,14.486f*d,-3.81f);
            m.face(a,b,b+east*80.08f,a+east*80.08f,eaves);
            for(int k=0;k<106;k++)m.beam(a+east*(k*.756f),b+east*(k*.756f),.049f,.049f,iron);
            m.block({0,b.y,8.749f},{80.04f,.283f,.465f},dark);
        }
        for(int j=-6;j<=6;j++){
            float x=j*5.93f;
            sash(m,{x,-.014f,5.071f},5.372f,3.184f,3.184f,7,dark);
            m.block({x+2.965f,-.113f,4.377f},{.372f,.518f,8.758f},chalk);
            m.beam({x+2.964f,-.266f,2.851f},{x+2.964f,-1.847f,4.14f},.096f,.133f,dark);
            if(abs(j)<5)shopfront(m,{x,.316f,0},5.608f,3.902f,dark,s,j%3==0);
            if(j==0||abs(j)==5)continue;
            canvas(m,{x,-.263f,3.787f},5.524f,1.591f,claret,abs(j)%2?"BOUDIN":"BAKERY");
        }
        for(int d:{-1,1}){
            float x=d*32.481f;
            auto table=m.place(Frame({x,0,0}));
            breadOven(m,s);
        }
        m.block({0,-.286f,4.266f},{length+.82f,3.312f,.208f},dark);
        m.block({0,-1.969f,4.327f},{length+.85f,.106f,.242f},iron);
        for(float x:{-30.94f,0.f,30.94f}){
            m.bevel({x,-2.073f,4.342f},{10.87f,.279f,1.328f},.074f,ink);
            lettering(m,{x,-2.248f,4.337f},east,up,"BOUDIN",.845f,cream,1.486f,.901f,4.817f,.066f);
            for(int d:{-1,1}){
                m.pipe({x+d*4.59f,-2.21f,4.34f},{x+d*4.59f,-2.299f,4.34f},.45f,red,26);
                lettering(m,{x+d*4.59f,-2.317f,4.34f},east,up,"B",.574f,cream,1.74f);
            }
        }
        for(float x:{-24.291f,-6.171f,7.64f,28.304f}){
            m.pipe({x,16,11.5f},{x,16,14.336f},.288f,steel);
            m.pipe({x,16,14.281f},{x,16,14.591f},.39f,dark);
        }
        for(float x:{-36.f,-16.f,5.742f,17.651f,36.93f}){
            V p{x,-.537f,4.976f};
            m.pipe(p,p-north*1.783f,.032f,ink);
            m.pipe(p-north*1.757f,p-north*1.781f-up*1.958f,.014f,ink);
            m.bevel(p+V(0,-1.747f,-.924f),{.136f,1.18f,1.834f},.064f,claret);
            for(float d:{-1.f,1.f}){
                V center=p+V(.087f*d,-1.747f,-.868f);
                m.pipe(center-east*.03f*d,center,.491f,cream,22);
                lettering(m,center+east*(.019f*d),north*d,up,"B",.563f,claret,2.12f);
            }
        }
    }
    for(int d:{-1,1}){
        auto side=m.place(roadFrame(d==1?end:start).local(spin({setback+13.67f,0,quay},d==1?pi:0)));
        bakeryGable(m,s);
    }
    for(int i=0;i<7;i++){
        float site=start+3.48f+i*11.93f;
        if(i%3==0)continue;
        boxGarden(world,frontage(site,10.37f),3.114f,true);
        auto f=m.place(frontage(site+3.92f,10.473f));
        waterfront::menuBoard(m,{0,0,0},i%2?"BISTRO":"BREAD");
    }
}
void hotelBlock(Mesh &m,float station,float x,float width,int levels,Seed &s) {
    auto pose=m.place(inland(station,x));
    m.block({0,17.531f,levels*1.676f},{width,35.013f,levels*3.351f},mat(0xc2b99d,Stucco));
    for(int j=0;j<levels;j++){
        for(float dx=-width*.5f+2.4f;dx<width*.5f-1.58f;dx+=3.921f){
            V o{dx,0,j*3.338f+1.668f};
            m.block(o,{2.776f,.14f,1.72f},s.chance(.38f)?seaglass:water);
            m.block(o-north*.126f,{.079f,.196f,1.774f},iron);
            m.block(o-up*.91f,{3.094f,.496f,.156f},salt);
        }
        m.block({0,0,3.351f*j},{width,.973f,.234f},cream);
    }
    m.block({0,17.49f,levels*3.35f},{width+.48f,36.04f,.586f},salt);
    for(int i=-2;i<=2;i++)m.block({i*width*.172f,11.46f,levels*3.35f+1.231f},{5.237f,3.453f,2.121f},iron);
}
void retail(Mesh &m,Seed &s){
    hotelBlock(m,3810,-41,119,5,s);
    hotelBlock(m,3959,-55,128,4,s);
    hotelBlock(m,4112,-47,101,5,s);
    struct Front {float station,w;const char *name;Mat finish,trim;int levels;};
    for(auto store:vector<Front>{
        {3771,19.5f,"CAFE",umber,cream,1},{3792,22.32f,"THE WHARF",dark,cream,1},
        {3814,21.51f,"ZEPHYR",charcoal,cream,1},{3834,18.2f,"BAY GIFTS",dark,claret,1},
        {3855,23.69f,"SAN FRANCISCO",charcoal,lemon,1},{3899,17.86f,"SOUVENIRS",dark,cream,1},
        {3916,16.12f,"RIPLEY'S",red,cream,2},{3938,27.66f,"WAX MUSEUM",umber,lemon,2},
        {3962,19.75f,"ICE CREAM",chalk,blue,1},{3981.36f,18.86f,"BAYSIDE",ink,cream,1},
        {4001,20.03f,"JEFFERSON",chalk,green,2},{4022,21.37f,"APPLEBEE'S",red,cream,2},
        {4062,19.96f,"OYSTER BAR",teal,cream,1},{4087,28.87f,"CANDY",siding,red,1},
        {4112,20.48f,"GIFTS",chalk,blue,1},{4140,34.41f,"SEAFOOD",umber,cream,2}}){
        float w=store.w,h=store.levels==1?6.493f:10.94f;
        auto shop=m.place(inland(store.station,-16.43f));
        m.block({0,12.485f,h*.5f},{w,19.48f,h},store.finish);
        m.block({0,1.414f,5.172f},{w,2.848f,2.694f},store.finish);
        m.block({0,11.258f,h+.026f},{w+.02f,22.68f,.283f},iron);
        if(store.levels==2){
            m.block({0,1.628f,8.73f},{w,2.901f,4.583f},store.finish);
            for(int i:{-1,1}){
                sash(m,{i*w*.25f,.059f,6.61f},w*.433f,3.34f,3.34f,6,iron);
            }
            m.block({0,-.286f,10.678f},{w+1.15f,1.777f,.388f},store.trim);
        }else{
            for(float dx=-w*.5f+.21f;dx<w*.5f;dx+=.341f)
                m.block({dx,-.032f,5.28f},{.091f,.212f,2.412f},iron);
        }
        for(int d:{-1,1}){
            shopfront(m,{d*w*.25f,.311f,0},w*.471f,3.857f,dark,s,true);
            if(store.levels==2||store.station>3960)
                canvas(m,{d*w*.25f,.029f,3.887f},w*.463f,1.876f,store.trim==cream?teal:store.trim);
        }
        float letteringSize=min(.913f,w/(1.69f*string(store.name).size()));
        m.bevel({0,-.202f,5.181f},{w*.834f,.158f,1.661f},.026f,store.finish);
        lettering(m,{0,-.317f,5.176f},east,up,store.name,letteringSize,store.trim,1.73f,.858f,3.165f,.079f);
        m.beam({-w*.417f,0,5.926f},{-w*.417f,-2.32f,5.926f},.126f,.124f,iron);
        m.bevel({-w*.417f,-1.36f,4.717f},{.196f,1.706f,2.142f},.08f,store.trim);
        lettering(m,{-w*.417f-.11f,-1.36f,4.704f},-north,up,string(1,store.name[0]),1.025f,store.finish);
        for(float x:{-w*.473f,0.f,w*.473f}){
            m.bevel({x,0,1.934f},{.311f,.691f,3.91f},.042f,store.finish);
            m.block({x,-.509f,.398f},{.476f,.442f,.824f},iron);
        }
    }
}
void smokeHouse(Mesh &m,Seed &s){
    auto eatery=m.place(frontage(3902.23f,19.23f));
    m.block({0,11.347f,5.004f},{20.18f,17.761f,10.017f},siding);
    for(int d:{-1,1}){
        shopfront(m,{d*4.983f,0,0},9.92f,3.83f,iron,s,true);
        canvas(m,{d*4.974f,0,3.811f},9.763f,1.828f,green,"GRILL AND BUFFET");
        sash(m,{d*4.983f,-.172f,5.129f},9.65f,3.828f,3.828f,8,cream);
    }
    m.block({0,1.416f,6.982f},{20.486f,2.83f,6.139f},siding);
    m.bevel({0,-.138f,4.451f},{21.407f,1.069f,.806f},.064f,dark);
    lettering(m,{0,-.729f,4.408f},east,up,"LEFTY'S",.561f,cream,1.38f,.875f,3.43f,.039f);
    m.block({0,10.04f,10.03f},{21.48f,21.22f,.475f},iron);
    {
        auto end=m.place(spin({10.218f,9.73f,0},pi*.5f));
        for(int d:{-1,1}){
            sash(m,{d*4.41f,-.07f,5.111f},7.83f,3.742f,3.742f,8,dark);
            m.block({d*4.426f,-.04f,1.757f},{7.932f,.244f,3.592f},seaglass);
            for(int j=-3;j<=3;j++)m.block({d*4.426f+1.12f*j,-.214f,1.755f},{.091f,.132f,3.61f},dark);
            canvas(m,{4.41f*d,-.028f,3.932f},8.45f,1.51f,teal);
        }
        lettering(m,{0,-.211f,4.516f},east,up,"LEFTY'S GRILL",.682f,dark,1.75f,.797f,3.712f,.102f);
    }
    for(int k=-1;k<=1;k++)cafeTable(m,{k*3.214f,-3.728f,0},k?2:1);
    for(int j=-4;j<=4;j++)m.pipe({1.409f*j,-6.369f,0},{1.409f*j,-6.369f,1.137f},.038f,iron);
    for(float h:{.141f,.981f})m.pipe({-5.632f,-6.369f,h},{5.632f,-6.369f,h},.035f,iron);
}
void arcade(Mesh &m,int i,Seed &s){
    const char *labels[]={"GUARDINO'S","CRAB STAND","SABELLA","ALIOTO'S","FISHERMENS GROTTO"};
    auto loc=m.place(roadFrame(4055.62f).local(Frame({11.216f+10.513f*i,0,quay})));
    m.block({0,9.544f,2.331f},{10.537f,13.72f,4.762f},siding);
    m.block({0,.491f,3.672f},{10.548f,5.123f,.54f},chalk);
    m.plane({0,1.793f,4.244f},east*10.539f,V(0,8.211f,1.266f),eaves);
    for(int j=0;j<14;j++)m.block({0,-2.19f+.57f*j,3.686f+.088f*j},{10.54f,.024f,.049f},slate);
    m.bevel({0,-2.031f,3.829f},{10.51f,.457f,.33f},.046f,cream);
    m.bevel({0,-1.193f,4.571f},{10.485f,.239f,1.102f},.033f,cream);
    lettering(m,{0,-1.346f,4.559f},east,up,labels[i],i==4?.411f:.658f,blue,1.792f,.782f,2.351f,.058f);
    for(int d:{-1,1}){
        m.pipe({d*4.971f,-1.87f,0},{d*4.971f,-1.87f,3.61f},.114f,dark);
        m.bevel({d*4.971f,-1.87f,.362f},{.39f,.39f,.792f},.079f,salt);
        shopfront(m,{d*2.481f,.637f,0},4.938f,3.491f,steel,s,i==1);
    }
    if(i==0){
        auto side=m.place(spin({-5.318f,4.471f,0},-.5f*pi));
        m.block({0,0,4.528f},{11.29f,.171f,1.084f},chalk);
        lettering(m,{0,-.147f,4.549f},east,up,labels[0],.732f,blue,1.77f,.838f,2.591f,.051f);
        shopfront(m,{0,.031f,0},9.439f,3.61f,iron,s,true);
    }
    if(i>=2){
        float h=i==3?4.317f:2.942f;
        m.block({0,9.901f,4.622f+h*.5f},{10.516f,12.647f,h},i==2?red:umber);
        sash(m,{0,3.537f,4.953f},9.845f,h-.541f,h-.541f,7,iron);
        m.block({0,9.329f,4.754f+h},{10.68f,14.033f,.372f},iron);
        lettering(m,{0,3.219f,5.191f+h},east,up,labels[i],i==4?.421f:.796f,lemon,1.592f,.761f,2.363f,.162f);
    }
    if(i==1)return;
    canvas(m,{0,-.884f,3.429f},8.764f,1.418f,i%2?blue:claret,"FRESH CRAB");
    m.bevel({0,-.584f,.584f},{7.91f,1.36f,1.147f},.084f,steel);
    m.bevel({0,-.624f,1.189f},{8.129f,1.463f,.193f},.063f,cream);
    for(int k=-4;k<=4;k++){
        V plate{k*.819f,-.86f,1.338f};
        m.bevel(plate,{.784f,.643f,.112f},.029f,steel);
        for(int j=0;j<9;j++){
            V p=plate+V(s.around(.262f),s.around(.197f),s.range(.079f,.181f));
            m.oval(p,{.153f,.094f,.061f},s.chance(.34f)?lemon:red,8);
        }
    }
    for(int k=-1;k<=1;k++){
        m.bevel({k*2.47f,-.38f,2.33f},{2.231f,.082f,.801f},.031f,ink);
        for(int j=0;j<5;j++)m.block({k*2.47f,-.433f,2.603f-j*.132f},{s.range(1.38f,2.f),.011f,.042f},cream);
    }
}
void servicePier(Mesh &m,Seed &s){
    auto dock=m.place(frontage(4051.17f,43.89f));
    finger(m,158.8f,86,-1.427f);
    m.block({0,38.85f,-.081f},{158.77f,79.27f,.139f},coping);
    for(int j=0;j<2;j++){
        float x=32.47f-65.34f*j;
        auto shed=m.place(Frame({x,58.221f,0}));
        finger(m,49.04f,243.f);
        m.block({0,108.f,5.567f},{40.424f,210.f,11.326f},j?siding:chalk);
        m.block({0,72.6f,5.079f},{42.031f,146.f,10.153f},j?siding:chalk);
        m.triangle({-21,0,10.15f},{21,0,10.15f},{0,0,14.73f},chalk);
        for(int d:{-1,1}){
            m.plane({10.89f*d,106.26f,12.49f},V(21.789f*d,0,-4.668f),north*213,eaves);
            m.block({d*12.66f,-.031f,3.873f},{9.02f,.307f,7.778f},navy);
            m.block({d*12.66f,-.268f,8.763f},{9.084f,.213f,1.108f},seaglass);
        }
        lettering(m,{0,-.461f,9.694f},east,up,"PIER 45",1.962f,navy,1.734f,.867f,3.139f,.114f);
    }
    for(int j=0;j<3;j++){
        float y=15.182f+12.86f*j;
        for(int k=-22;k<=22;k++){
            if(s.chance(.188f)||abs(k)<3)continue;
            auto space=m.place(spin({k*3.248f,y,-.013f},s.chance(.47f)?pi:0));
            motors::Car(s.next(),true).model(m,0,0);
        }
    }
    motors::deliveryTruck(m,spin({20.53f,6.764f,0},.5f*pi),true);
}
void octagon(Mesh &m) {
    auto stand=m.place(roadFrame(4023.41f).local(Frame({44.71f,0,quay})));
    m.lathe({},{{6.44f,0},{6.44f,3.49f},{7.234f,3.511f},{7.234f,3.839f},
                {4.592f,5.36f},{4.592f,6.51f},{5.32f,6.67f},{.062f,8.841f}},eaves,8);
    for(int j=0;j<8;j++){
        auto side=m.place(spin({},j*tau/8+pi/8));
        m.block({0,-5.976f,1.839f},{4.938f,.169f,3.342f},siding);
        m.block({0,-6.077f,1.86f},{4.481f,.133f,1.831f},seaglass);
        m.block({0,-4.297f,5.889f},{3.487f,.134f,.764f},seaglass);
        for(int k=-2;k<=2;k++){
            m.block({k*.827f,-4.396f,5.922f},{.073f,.084f,.863f},iron);
            m.block({1.068f*k,-6.171f,1.861f},{.078f,.082f,1.868f},oak);
        }
        m.block({0,-6.242f,1.011f},{5.28f,.754f,.151f},cream);
        canvas(m,{0,-6.143f,3.458f},5.042f,1.739f,blue,j%2?"FRESH SEAFOOD":"SNACK BAR");
    }
}
void paintedSeat(Mesh &m,const Frame &f,float width){
    auto site=m.place(f);
    m.bevel(up*.296f,{width,.869f,.598f},.052f,mat(0xc9c4ae,Concrete));
    m.bevel(up*.613f,{width+.041f,.932f,.104f},.032f,cream);
    for(int d:{-1,1}){
        for(int j=0;j<24;j++){
            float a=j/24.f,b=(j+1)/24.f;
            auto wave=[&](float u,float h){return V((u-.5f)*(width-.052f),d*.437f,.324f+.116f*sinf(14.64f*u)+h);};
            m.face(wave(a,-.138f),wave(a,0),wave(b,0),wave(b,-.138f),mat(0x6eb5ae,Enamel));
            m.face(wave(a,0),wave(a,.107f),wave(b,.107f),wave(b,0),lemon);
        }
    }
}
void courtFurniture(World &world){
    Mesh &m=world.set();
    auto lot=m.place(roadFrame(4020).local(Frame({0,0,quay})));
    for(int j=-2;j<=2;j++){
        cafeTable(m,{32.12f,j*3.038f,0},j%2?2:0);
        cafeTable(m,{28.9f,j*3.038f,0},j%2?1:2);
    }
    for(int j=0;j<3;j++){
        for(int i=0;i<2;i++){
            paintedSeat(m,spin({15.716f+i*7.722f,-7.841f+j*10.816f,0},.5f*pi),6.43f);
        }
    }
    for(int i=0;i<10;i++){
        V p{11.32f+2.521f*i,16.42f,0};
        bollard(m,p,i%3?lemon:red,.827f);
    }
    for(float x:{10.671f,19.73f,30.128f}){
        m.pipe({x,-11.24f,0},{x,-11.24f,7.819f},.069f,iron);
        for(int j:{-1,1}){
            V p{x+j*.414f,-11.24f,7.821f};
            m.pipe(p,p-east*(j*.419f),.046f,iron);
            m.oval(p,{.214f,.257f,.139f},steel,9);
        }
    }
    for(float x:{12.75f,22.49f}){
        V base{x,-1.471f,0};
        m.bevel(base+up*1.125f,{1.23f,.162f,2.266f},.034f,oak);
        m.bevel(base+up*1.264f-north*.091f,{1.167f,.089f,1.941f},.028f,navy);
        for(int k=0;k<3;k++){
            m.plane(base+V(0,-.148f,1.687f-.498f*k),east*.944f,up*.419f,k%2?lemon:blue);
            const char *titles[]={"PIER 45","WATERFRONT","BAY TOURS"};
            lettering(m,base+V(0,-.155f,1.691f-.5f*k),east,up,titles[k],.076f,k%2?ink:cream);
        }
    }
}
}
void shops(World &world){
    Seed s(596831);
    Mesh &m=world.set();
    retail(m,s);
    smokeHouse(m,s);
    bakery(world,s);
    servicePier(m,s);
    octagon(m);
    for(int j=0;j<5;j++)arcade(m,j,s);
    courtFurniture(world);
    for(float y:{3763.f,3773.f,3799.f,3812.f,3829.f,3883.f,3896.f,3909.f}){
        boxGarden(world,frontage(y,10.173f),4.496f,true);
        auto f=m.place(frontage(y+3.54f,10.182f));
        bench(m,{},2.267f);
    }
    for(float y:{3796.f,3820.f,3841.f,3852.f,3865.f,3919.f,3935.f,3978.f,4021.f}){
        boxGarden(world,inland(y,-10.921f),4.234f,false);
    }
}
}
