#include "facades.hpp"

namespace frontage {
// Each facade has its own local right and depth vectors. The front of the
// building is the xz plane, with the rooms receding in positive y.
void glazing(Mesh &m,V center,float w,float h,int columns,Mat trim,Seed &s,bool store) {
    auto f=m.place(Frame(center));
    Mat frame=store?iron:trim;
    m.block({0,.007f,0},{w+.104f,.071f,h+.111f},shadow);
    float pane=w/columns;
    float header=store?.526f:.368f;
    Mat tone=mat(s.choose<U>({0x333b3b,0x465058,0x485555,0x5a5951,0x3f4748,0x304243,
                              0x344243,0x474c4a,0x373635,0x52524c,0x505457}),SashGlass);
    if(!store && s.chance(.157f))tone=mat(0x817767,SashGlass);
    if(store)tone=mat(0x2f3838,StoreGlass);
    for(int i=0;i<columns;i++){
        float x=pane*(i+.5f)-w*.5f;
        Mat panel=tint(tone,s.range(.744f,1.081f));
        m.plane({x,-.037f,-header*.5f},east*pane,up*(h-header),panel);
        m.plane({x,-.04f,.5f*(h-header)},east*pane,up*header,tint(panel,s.range(.78f,1.501f)));
        if(!store && s.chance(.213f)){
            float rise=s.range(.06f,.31f);
            m.plane({x,-.043f,(rise-h)*.5f},east*pane,up*rise,mat(0x20231f,DarkWindow));
            m.block({x,-.052f,rise-h*.5f},{pane,.044f,.041f},frame);
        }
    }
    for(int i=0;i<=columns;i++){
        float x=i*pane-.5f*w;
        m.block({x,-.059f,0},{i==0||i==columns?.067f:.039f,.096f,h+.081f},frame);
        if(i>0 && i<columns)m.block({x-.018f,-.109f,0},{.013f,.013f,h},tint(frame,1.19f));
    }
    for(int d:{-1,1}){
        m.block({0,-.071f,.5f*d*h},{w+.12f,.079f,.069f},frame);
        m.block({.5f*d*(w+.117f),-.047f,0},{.059f,.132f,h+.159f},trim);
    }
    m.block({0,-.073f,h*.5f-header},{w+.077f,.082f,.049f},frame);
    m.block({0,-.066f,-h*.5f-.07f},{w+.268f,.339f,.089f},store?limestone:trim);
    if(store) {
        m.block({0,-.101f,.011f},{w,.112f,.046f},frame);
        m.block({0,-.051f,-.5f*h+.116f},{w,.116f,.234f},tint(frame,.81f));
    }
}
void guard(Mesh &m,V origin,float width,float depth,Mat color,bool ornate){
    auto f=m.place(Frame(origin));
    float half=width*.5f;
    m.block({0,-depth*.5f,-.062f},{width+.184f,depth+.071f,.131f},limestone);
    m.block({0,-depth*.5f,-.141f},{width+.063f,depth+.031f,.059f},ash);
    int count=int(width/(ornate?.129f:.151f));
    for(int i=0;i<=count;i++){
        float x=width*i/count-half;
        m.block({x,-depth,.524f},{.018f,.023f,.984f},color);
        if(ornate && i%2)m.block({x,-depth,.632f},{.061f,.043f,.074f},color);
    }
    for(float z:{.099f,.93f,1.018f})
        m.block({0,-depth,z},{width+.051f,.046f,z==1.018f?.059f:.031f},color);
    for(int d:{-1,1}){
        float x=half*d;
        m.block({x,-depth,.553f},{.045f,.049f,1.106f},color);
        for(float z:{.101f,.913f,1.018f})
            m.block({x,-depth*.5f,z},{.051f,depth,.049f},color);
        for(float y=.083f;y<depth;y+=.137f)m.block({x,-y,.511f},{.023f,.023f,.937f},color);
        if(ornate){
            m.beam({x*.72f,-depth*.8f,-.149f},{x*.72f,0,-.462f},.136f,.128f,brown);
            m.ball({x,-depth,1.093f},.037f,bronze,7);
        }
    }
}
void canvasHood(Mesh &m,V top,float width,Mat color,const string &words,bool stripes){
    auto f=m.place(Frame(top));
    m.beam({0,.06f,-.018f},{0,-1.294f,-.651f},width,.056f,color);
    for(int d:{-1,1}){
        float x=.5f*width*d;
        m.triangle({x,0,0},{x,-1.291f,-.619f},{x,0,-.624f},tint(color,.877f));
        m.pipe({x,-1.288f,-.669f},{x,0,-.669f},.027f,iron,7);
        m.pipe({x,0,-.681f},{x,0,-.029f},.024f,iron,7);
    }
    int count=int(width/.175f);
    float step=width/count;
    for(int k=0;k<count;k++) {
        float x=step*(k+.5f)-.5f*width;
        Mat cloth=stripes && k%2?cream:color;
        if(stripes && k%2)m.beam({x,0,.011f},{x,-1.308f,-.629f},step,.059f,cloth);
        m.block({x,-1.314f,-.803f},{step+.0005f,.034f,.373f},tint(cloth,1-.026f*(k%3)));
        if(stripes) m.pipe({x,-1.291f,-.977f},{x,-1.326f,-.977f},step*.5f,cloth,11);
    }
    m.block({0,-1.338f,-.951f},{width,.016f,.024f},cream);
    if(!words.empty())lettering(m,{0,-1.337f,-.787f},east,up,words,min(.197f,width/(1.48f*words.size())),white,1.41f,1,4.527f);
}

void pot(Mesh &m,V base,float radius,Seed &s) {
    Mat color=mat(s.choose<U>({0x9f472b,0x803924,0x3a4d51,0x764b39,0xa2603b}),Planter);
    V top=base+up*radius*1.521f;
    m.cone(base,top,.627f*radius,.955f*radius,color,10);
    m.pipe(top-up*.25f*radius,top,radius,tint(color,1.147f),12);
    for(int i=0;i<46;i++){
        V axis=s.circle();
        V p=top+axis*(s()*radius*.86f);
        V a=radius*(axis*s.range(.15f,1.21f)+up*s.range(.322f,1.75f));
        V b=cross(axis,up)*radius*s.range(.051f,.27f);
        Mat leaf=mat(s.choose<U>({0x56722f,0x486022,0x39452a,0x686d36,0x2a4721}),Leaf);
        if(i%12==1)leaf=mat(s.choose<U>({0xd75241,0xb32720,0xa1252c,0xe79978}),Bud);
        m.face(p,p+a*.64f+b,p+a,p+a*.51f-b,leaf);
    }
}

namespace {
void balustrade(Mesh &m,V base,float width,Seed &s){
    guard(m,base,width,.579f,iron,true);
    if(s.chance(.44f)){
        V p=base-north*.622f+up*.677f;
        m.block(p,{width*.731f,.224f,.199f},mat(0x824533,Planter));
        m.block(p+up*.109f,{width*.76f,.239f,.042f},clay);
        for(int i=0;i<137;i++){
            V a=p+V(s.around(.36f*width),s.around(.138f),.091f);
            V end=a+.13f*s.circle()+up*s.range(.011f,.231f);
            Mat c=mat(s.choose<U>({0x2a4c22,0x516734,0x36472c,0x606838,0x27451c}),Leaf);
            m.triangle(a,end+east*.043f,end-up*.047f,c);
            if(i%5==1)m.ball(end,.033f,mat(s.chance(.53f)?0xbd2530:0xf56b63,Bud),5);
        }
    }else if(s.chance(.34f))pot(m,base+V(width*.291f,-.307f,.003f),.184f,s);
}
void hippedRoof(Mesh &m,float h,float w,float d,float rise,Seed &s) {
    float x1=w*.5f+.872f,y1=d*.5f+.909f;
    float len=max(.018f,x1-y1),breadth=max(.018f,y1-x1);
    auto f=m.place(Frame({0,.5f*d,h}));
    m.block({0,0,-.103f},{2*x1,2*y1,.221f},brown);
    m.block({0,0,-.189f},{2*x1-.119f,2*y1-.123f,.176f},ws);
    int tiles=int(ceilf(y1*2/.246f));
    for(int d:{-1,1}){
        V a{-x1,y1*d,0},b{x1,y1*d,0},c{len,breadth*d,rise},e{-len,breadth*d,rise};
        V p{x1*d,-y1,0},q{x1*d,y1,0},r{len*d,breadth,rise},t{len*d,-breadth,rise};
        m.face(a,b,c,e,terracotta);
        m.face(p,q,r,t,tint(terracotta,1.12f));
        for(auto [base,tip]:vector<pair<V,V>>{{a,e},{b,c}}){
            m.pipe(base,tip,.123f,clay,8);
            m.pipe(base+up*.081f,tip+up*.081f,.073f,terracotta,8);
        }
        for(int i=0;i<=int(w/.243f);i++){
            float x=(i*.243f-w*.5f);
            float amount=min(1.f,(x1-abs(x))/(x1-len));
            V foot{x,y1*d,.024f},top=foot+V(0,(breadth-y1)*d,rise)*amount;
            m.pipe(foot,top,.075f,tint(terracotta,s.range(.761f,1.162f)),7,false);
            m.pipe(foot,foot+north*d*.033f,.061f,shadow,6);
            if(i%3==1) m.beam(foot-north*d*.192f-up*.277f,foot-north*d*1.314f-up*.341f,.134f,.211f,brown);
            if(i%7==2) m.beam(foot-north*d*.221f-up*.33f,foot-north*d*1.119f-up*1.097f,.168f,.171f,brown);
        }
        for(int i=0;i<tiles;i++){
            float y=mix(-y1,y1,float(i+.5f)/tiles);
            V foot{x1*d,y,.018f};
            m.pipe(foot,foot+V((len-x1)*d,0,rise)*min(1.f,(y1-abs(y))/(y1-breadth)),.071f,terracotta,6,false);
        }
    }
    m.pipe({-len,-breadth,rise},{len,breadth,rise},.137f,clay,9);
}
void archPane(Mesh &m,V center,float span,float rise,Mat trim,Seed &s){
    auto f=m.place(Frame(center));
    float radius=span*.5f;
    glazing(m,{0,0,-1.29f},span,2.581f,4,bronze,s,true);
    for(int k=0;k<24;k++){
        auto point=[&](int i,float extra) {
            float t=pi*i/24;
            return V((radius+extra)*cosf(t),-.128f,(rise+extra)*sinf(t));
        };
        V a=point(k,0),b=point(k+1,0);
        m.triangle({0,-.134f,0},a,b,mat(0x27383a,StoreGlass));
        m.face(a,b,point(k+1,.189f),point(k,.189f),trim);
        m.pipe(a,b,.031f,bronze,6);
        if(k%4==0)m.beam({0,-.155f,0},a,.038f,.034f,bronze,north);
    }
    for(int d:{-1,1}){
        V p{d*(radius+.09f),-.043f,-1.429f};
        m.block(p,{.203f,.206f,2.888f},trim);
        m.block(p+up*1.352f,{.361f,.316f,.181f},trim);
    }
}
void facade(Mesh &m,float span,int count,int levels,Mat paintWall,int style,Seed &s) {
    const float first=4.284f, floor=3.167f,height=first+floor*levels;
    float cell=span/count;
    Mat lintel=blend(paintWall,ivory,.52f);
    m.block({0,-.041f,.335f},{span,.139f,.677f},tint(ash,1.14f));
    m.block({0,-.104f,.668f},{span,.156f,.123f},limestone);
    m.block({0,-.011f,first-.115f},{span,.358f,.221f},lintel);
    m.block({0,-.073f,first+.023f},{span,.291f,.112f},paintWall);
    m.block({0,-.103f,height-.41f},{span,.381f,.127f},lintel);
    for(int k=0;k<count;k++){
        float x=-.5f*span+cell*(k+.5f);
        bool doublePane=style==1 || (k+style)%3==1;
        float width=doublePane?cell*.713f:cell*.561f;
        for(int level=0;level<levels;level++){
            float z=first+floor*level;
            bool balcony=(level+style)%2==0 ? k%2==0 : k%3==2;
            float h=balcony?2.112f:1.62f;
            Mat frame=style==2?paint:sash;
            glazing(m,{x,0,z+2.37f-h*.5f},width,h,doublePane?3:2,frame,s);
            if(balcony)balustrade(m,{x,-.011f,z+.115f},width+.187f,s);
            if(style==1 || level==levels-1){
                m.block({x,-.109f,z+2.532f},{width+.327f,.309f,.174f},lintel);
                m.block({x,-.125f,z+2.631f},{width+.406f,.378f,.065f},paintWall);
            }
            if(style==2 && k%2==0){
                for(int d:{-1,1}){
                    V p{x+d*(.5f*width+.249f),-.088f,z+2.37f-h*.5f};
                    m.block(p,{.296f,.101f,h},canvas);
                    for(int n=0;n<13;n++)m.block(p+V(0,-.062f,h*(n/13.f-.46f)),{.282f,.071f,.028f},paint);
                }
            }
        }
        if(style==1){
            archPane(m,{x,-.118f,2.81f},cell-.621f,.966f,lintel,s);
        }else {
            bool entry=k==count/2;
            glazing(m,{x,-.126f,entry?1.779f:2.12f},cell-.691f,entry?3.452f:2.759f,entry?3:4,bronze,s,true);
            if(entry){
                for(int d:{-1,1}){
                    V p{x+.167f*d,-.309f,1.24f};
                    m.pipe(p,p+up*.483f,.023f,metal);
                }
                m.block({x,-.223f,.068f},{cell-.371f,.441f,.139f},limestone);
            }
            if(style!=3) canvasHood(m,{x,0,3.763f},cell-.219f,k%3==2?wine:canvas,"",style==2);
        }
        if((k+1)%3==0 && k<count-1){
            float off=x+.5f*cell;
            m.pipe({off,-.139f,.18f},{off,-.139f,height-.234f},.076f,bronze);
            for(float z=1.08f;z<height-.4f;z+=2.79f)
                m.pipe({off,-.14f,z},{off,-.14f,z+.098f},.093f,metal);
        }
        if(k<count-1){
            V p{x+cell*.5f,-.32f,3.196f};
            m.pipe(p+north*.324f,p,.029f,iron);
            m.cone(p-up*.121f,p+up*.154f,.086f,.151f,cream,6);
            m.cone(p+up*.145f,p+up*.271f,.196f,0,iron,6);
            m.pipe(p-up*.147f,p-up*.114f,.115f,iron,6);
        }
    }
}
void wing(Mesh &m,V front,float width,float depth,int floors,int windows,int style,Mat wall,Seed &s,bool endCap) {
    auto f=m.place(Frame(front,north,-east,up));
    float h=4.284f+floors*3.167f;
    m.block({0,.5f*depth,h*.5f},{width,depth,h},wall);
    facade(m,width,windows,floors,wall,style,s);
    if(endCap)for(int d:{-1,1}){
        auto occ=m.place(spin({width*.5f*d,.5f*depth,0},d*pi*.5f));
        facade(m,depth,max(2,int(roundf(depth/3.81f))),floors,wall,(style+1)%4,s);
    }
    if(style==1 || style==2 || endCap){
        hippedRoof(m,h,width,depth,(style==1?2.87f:2.413f),s);
    }else{
        m.block({0,-.22f,h-.074f},{width+.274f,.761f,.137f},brown);
        m.beam({0,-.679f,h-.029f},{0,2.228f,h+.984f},width+.381f,.149f,terracotta);
        for(float x=-width*.5f;x<width*.5f;x+=.268f){
            m.pipe({x,-.811f,h},{x,2.228f,h+1.038f},.084f,tint(terracotta,s.range(.81f,1.221f)),6);
        }
        m.block({0,depth*.449f,h+.779f},{width*.612f,depth*.521f,1.592f},tint(wall,.912f));
    }
}

// Waterfront apartments south of the restaurant. Two projecting groups
// of tile roofs flank a recessed passage with a shallow arched bridge.
constexpr float apartmentWidth=5.692f, apartmentFloor=3.062f;
constexpr float eave=13.747f, passage=-18.87f, halfCourt=3.934f;
constexpr float wallX=-44.39f;
const Mat redOchre=mat(0xae6049,Limewash),honey=mat(0xb79973,Limewash);
const Mat apricot=mat(0xbb755a,Limewash),darkSash=mat(0x363735,Enamel);
const Mat downspout=mat(0x716654,Galvanized);

// A solid spandrel above a curved opening. Recess the glazing behind
// both the spring line and the jambs so they cast real shadows.
void spandrel(Mesh &m,float span,float h,float rise,float top,float depth,Mat wall){
    for(int j=0;j<18;j++){
        auto rim=[&](int k){
            float x=k/9.f-1;
            return V(.5f*span*x,0,h+rise*(1-x*x));
        };
        V a=rim(j),b=rim(j+1);
        m.face(a,b,{b.x,0,top},{a.x,0,top},wall);
        m.face(a,b,b+north*depth,a+north*depth,tint(wall,.947f));
    }
}

void courtDoors(Mesh &m,Mat wall,Seed &s){
    constexpr float width=4.11f,height=2.922f,recess=.467f;
    for(int d:{-1,1}){
        float size=.5f*(apartmentWidth-width);
        m.block({.5f*d*(width+size),.884f,1.947f},{size,1.768f,3.894f},wall);
    }
    spandrel(m,width,height,.438f,3.894f,recess,wall);
    m.block({0,.288f,.023f},{width,.691f,.046f},ash);
    auto door=m.place(Frame({0,recess,0}));
    const Mat frame=mat(0xd8ccb4,Enamel);
    Mat screen=blend(wall,shadow,s.range(.064f,.269f));
    m.block({0,.019f,1.738f},{width,.037f,3.469f},mat(0x3d3931,DarkWindow));
    for(int d:{-1,1}){
        m.plane({d*.423f,-.006f,1.258f},east*.82f,up*2.426f,screen);
        m.block({d*.423f,-.026f,.166f},{.832f,.041f,.263f},frame);
        for(int j=0;j<2;j++){
            float x=d*(1.143f+j*.59f);
            m.plane({x,-.012f,1.254f},east*.58f,up*2.44f,
                    s.chance(.787f)?tint(cream,s.range(.553f,.895f)):glass);
        }
        for(int j=0;j<=5;j++)
            m.block({d*1.45f,-.045f,.072f+.482f*j},{1.176f,.067f,.033f},frame);
        for(float x:{.86f,1.441f,2.02f}){
            float h=height+.431f*(1-sqr(x*2/width));
            m.block({d*x,-.052f,h*.5f},{.047f,.083f,h},frame);
        }
        m.block({d*.41f,-.049f,2.921f},{.033f,.074f,.863f},frame);
        m.pipe({d*.088f,-.095f,.933f},{d*.088f,-.095f,1.326f},.021f,metal);
    }
    m.block({0,-.054f,2.486f},{width,.071f,.073f},frame);
    m.block({0,-.061f,1.666f},{.061f,.064f,3.33f},frame);
}

void apartmentWindow(Mesh &m,float x,bool balcony,bool rounded,Mat wall,Seed &s){
    auto local=m.place(Frame({x,0,0}));
    constexpr float w=1.529f,h=1.844f,depth=.162f;
    float rise=rounded?.46f:.091f;
    spandrel(m,w,h,rise,apartmentFloor-.5f,depth,wall);
    auto base=m.place(Frame({0,depth,0}));
    Mat tone=mat(s.choose<U>({0x515550,0x444a48,0x343937,0x3d3c36,0x636363,0x383d3e}),SashGlass);
    m.block({0,.066f,h*.5f},{w,.12f,h+2*rise},shadow);
    m.plane({0,-.004f,h*.5f},east*w,up*h,tone);
    for(int i=0;i<14;i++){
        auto rim=[&](int k){
            float a=k/7.f-1;
            return V(.5f*w*a,-.006f,h+rise*(1-a*a));
        };
        V a=rim(i),b=rim(i+1);
        m.face({a.x,-.003f,h},a,b,{b.x,-.003f,h},tone);
        m.pipe(a,b,.024f,darkSash,6);
    }
    for(int d:{-1,1}){
        m.block({d*.737f,-.019f,h*.5f},{.047f,.067f,h},darkSash);
        if(s.chance(.52f)){
            float span=s.range(.123f,.633f);
            Mat fabric=tint(cream,s.range(.46f,.836f));
            m.patch(29,4,fabric,[&](float u,float v){
                float width=span*(1-.36f*sinf(pi*v));
                return V(d*(.734f-u*width),-.018f+.007f*cosf(51.f*u),.038f+v*(h-.061f));
            });
        }
    }
    m.block({0,-.043f,.5f*(h+rise)},{.043f,.054f,h+rise},darkSash);
    m.block({0,-.046f,1.03f},{w,.032f,.027f},darkSash);
    for(int d:{-1,1}){
        m.block({d*w*.247f,-.039f,h*.5f},{.021f,.024f,h},darkSash);
        for(float z:{.547f,1.492f})m.block({d*w*.25f,-.032f,z},{w*.5f,.023f,.023f},darkSash);
    }
    m.block({0,-.05f,.026f},{w,.051f,.044f},darkSash);
    if(balcony)return;
    // Pale sill box with dark rails, iron straps and a single corbel.
    m.bevel({0,-.243f,-.107f},{w+.135f,.452f,.207f},.016f,ivory,2);
    m.bevel({0,-.266f,.014f},{w+.178f,.453f,.051f},.014f,iron);
    m.beam({0,-.166f,-.466f},{0,-.427f,-.204f},.079f,.09f,ivory);
    m.block({0,-.179f,-.313f},{.111f,.106f,.395f},ivory);
    for(int d:{-1,1})m.block({d*.438f,-.472f,-.074f},{.044f,.011f,.19f},iron);
    if(s.chance(.289f)){
        V p{s.around(.454f),-.315f,.054f};
        for(int i=0;i<53;i++){
            V a=p+s.circle()*s.range(0,.151f);
            V b=a+up*s.range(.045f,.153f)+s.circle()*.048f;
            m.triangle(a,b,b+east*.053f,mat(0x47552f,Leaf));
            if(i%6==0)m.ball(b,.029f,mat(0x9c3024,Bud),5);
        }
    }
}

void halfRound(Mesh &m,Mat wall,Seed &s){
    Mat tile=mat(0x824933,ClayRoof);
    for(int i=0;i<28;i++){
        auto rim=[](int j){
            float x=j/14.f-1;
            return V(2.06f*x,-.023f-1.101f*(1-x*x),0);
        };
        V a=rim(i),b=rim(i+1);
        m.triangle({},a,b,wall);
        m.triangle(up*.143f,a+up*.143f,b+up*.143f,limestone);
        m.face(a,b,b+up*1.186f,a+up*1.186f,wall);
        m.face(a+north*.139f,b+north*.139f,b+north*.139f+up*1.171f,a+north*.139f+up*1.171f,wall);
        m.beam(a+up*1.206f,b+up*1.206f,.21f,.091f,tile);
    }
    V medallion{0,-1.139f,.49f};
    m.bevel(medallion,{.226f,.063f,.213f},.012f,tile);
    m.oval(medallion-north*.038f,{.071f,.018f,.071f},tint(wall,1.41f),9);
    for(float x:{-1.119f,0.f,1.119f})
        m.beam({x,-.036f,-.342f},{x,-.539f,-.02f},.151f,.127f,ivory);
    if(s.chance(.63f))pot(m,{s.around(1.14f),-.483f,.151f},.31f,s);
}

enum BayStyle { Pair, Corner, Balcony, Double, Loggia };
void apartment(Mesh &m,Mat wall,BayStyle style,int direction,Seed &s){
    constexpr float pitch=1.129f;
    m.block({0,7.46f,eave*.5f},{apartmentWidth,11.325f,eave},wall);
    courtDoors(m,wall,s);
    for(int i=0;i<3;i++){
        auto floor=m.place(Frame({0,0,3.894f+i*apartmentFloor}));
        m.block({0,.931f,.25f},{apartmentWidth,1.862f,.5f},wall);
        bool balcony=(style==Double&&i==1)||((style==Double||style==Balcony)&&i==2);
        if(style==Loggia && i==2){
            auto room=m.place(Frame({-direction*pitch,1.792f,1.33f}));
            glazing(m,{},1.72f,2.342f,2,darkSash,s);
        }
        for(int d:{-1,1}){
            bool boxed=style==Corner && d==direction && i>=1;
            bool recessed=style==Loggia && d==-direction && i==2;
            float center=d*apartmentWidth*.25f;
            for(int side:{-1,1}){
                float edge=center+d*side*apartmentWidth*.25f;
                float radius=(boxed?1.078f:recessed?.957f:.7645f);
                float jamb=d*(pitch+side*radius),w=abs(edge-jamb);
                m.block({.5f*(edge+jamb),.925f,.5f*(apartmentFloor+.5f)},
                        {w,1.85f,apartmentFloor-.5f},wall);
            }
            if(boxed){
                float x=d*pitch;
                m.block({x,-.191f,1.519f},{2.106f,.415f,3.062f},wall);
                glazing(m,{x,-.431f,1.572f},1.943f,2.476f,2,sash,s);
                m.bevel({x,-.337f,.136f},{2.263f,.763f,.119f},.02f,clay);
                for(int k:{-1,1}){
                    auto side=m.place(spin({x+k*1.068f,-.211f,1.571f},pi*.5f*k));
                    glazing(m,{},.316f,2.476f,1,sash,s);
                }
            }else if(recessed){
                m.block({-direction*pitch,.933f,2.885f},{1.914f,1.866f,.354f},wall);
                guard(m,{-direction*pitch,.179f,.5f},1.896f,.271f,iron,true);
            }else{
                auto local=m.place(Frame({0,0,.5f}));
                apartmentWindow(m,d*pitch,balcony,i==2&&balcony,wall,s);
            }
        }
        if(balcony){
            auto base=m.place(Frame({0,0,.024f}));
            halfRound(m,wall,s);
        }
        m.block({0,-.002f,.016f},{apartmentWidth,.008f,.013f},tint(wall,.61f));
    }
    m.block({0,1.036f,13.36f},{apartmentWidth,2.072f,.776f},wall);
    for(int d:{-1,1})for(float offset:{1.258f,2.443f}){
        V a{offset*d,-.051f,eave-.216f};
        m.beam(a-north*.603f,a-up*.601f,.096f,.132f,ivory);
        m.block(a-up*.241f,{.12f,.141f,.751f},ivory);
        m.beam(a-north*.723f,a,.117f,.127f,ivory);
    }
    float x=direction*(apartmentWidth*.5f-.117f);
    m.pipe({x,-.044f,4.117f},{x,-.044f,eave-.206f},.041f,downspout);
    for(int i=0;i<4;i++){
        V a{x,-.044f,4.117f+2.951f*i};
        m.pipe(a,a+up*.067f,.065f,iron,9);
    }
    if(s.chance(.78f)){
        V p{direction*2.035f,-.234f,0};
        for(int i=0;i<17;i++){
            V a=p+s.circle()*s.range(.077f,.391f)+up*.228f;
            m.oval(a,V(.245f,.208f,s.range(.21f,.458f)),
                   tint(mat(0x495328,Hedge),s.range(.73f,1.31f)),7,4);
        }
    }
}

// The passage divides two clusters of hip roofs. The light wells between
// them descend to cream-framed glazing and have no roof over their front.
void lightWell(Mesh &m,float w,Mat wall,Seed &s){
    m.block({0,7.534f,6.52f},{w,11.5f,13.04f},wall);
    for(int i=0;i<3;i++){
        glazing(m,{0,1.761f,5.33f+3.087f*i},1.277f,1.914f,2,darkSash,s);
    }
    for(int d:{-1,1}){
        float x=d*(w*.5f-.164f);
        m.block({x,.931f,1.927f},{.328f,1.862f,3.854f},wall);
    }
    m.block({0,.946f,3.546f},{w,1.892f,.674f},wall);
    m.plane({0,.077f,1.612f},east*(w-.65f),up*3.236f,tint(cream,.914f));
    for(int k=0;k<=4;k++){
        float x=(w-.654f)*(k*.25f-.5f);
        m.block({x,.024f,1.61f},{.044f,.115f,3.22f},sash);
    }
    for(int k=0;k<=5;k++)m.block({0,.021f,.656f*k},{w-.641f,.107f,.041f},sash);
}

void apartmentCourts(Mesh &m,Seed &s){
    constexpr float wellWidth=2.846f;
    const BayStyle pattern[2][8]={{Corner,Double,Pair,Balcony,Loggia,Corner,Double,Pair},
                                 {Pair,Double,Corner,Loggia,Double,Pair,Balcony,Corner}};
    const Mat plaster[2][8]={{apricot,apricot,honey,honey,redOchre,apricot,honey,honey},
                             {honey,redOchre,honey,apricot,redOchre,honey,apricot,redOchre}};
    for(int row=0;row<2;row++){
        float span=8*apartmentWidth+2*wellWidth;
        float y=passage+(row?halfCourt:-halfCourt-span);
        for(int i=0;i<8;i++){
            if(i==2||i==5){
                auto light=m.place(Frame({wallX,y+wellWidth*.5f,quay},north,-east,up));
                lightWell(m,wellWidth,plaster[row][i-1],s);
                y+=wellWidth;
            }
            auto bay=m.place(Frame({wallX,y+apartmentWidth*.5f,quay},north,-east,up));
            int d=i>=4?1:-1;
            Mat wall=tint(plaster[row][i],1.f+.064f*sinf(1.337f*i+row*4.76f));
            apartment(m,wall,pattern[row][i],d,s);
            if(i==0||i==2||i==5){
                int count=i==0?2:3;
                float width=apartmentWidth*count;
                auto group=m.place(Frame({(count-1)*.5f*apartmentWidth,0,0}));
                hippedRoof(m,eave,width-1.054f,12.843f,s.range(2.296f,2.913f),s);
                V chimney{.355f*d*width,2.741f,eave+1.391f};
                m.block(chimney,{.663f,.837f,2.858f},wall);
                m.bevel(chimney+up*1.411f,{.752f,.913f,.171f},.022f,limestone);
                m.pipe(chimney+up*1.465f,chimney+up*1.727f,.146f,bronze);
            }
            if(i==0||i==7){
                auto corner=m.place(spin({d*apartmentWidth*.5f,0,0},d*.5f*pi));
                for(int k=0;k<3;k++)for(int j=0;j<3;j++){
                    glazing(m,{(k*3.211f+2.151f)*d,-.022f,5.418f+j*apartmentFloor},
                            1.227f,1.839f,2,bronze,s);
                }
            }
            y+=apartmentWidth;
        }
    }
    auto bridge=m.place(Frame({wallX,passage,quay},north,-east,up));
    // Tile course and ironwork around the inset pedestrian entrance.
    m.block({0,14.7f,6.622f},{14.881f,4.2f,13.244f},apricot);
    for(int i=-1;i<=1;i++)
        for(int j=0;j<3;j++)glazing(m,{i*3.53f,12.575f,2.32f+3.33f*j},1.448f,1.84f,2,sash,s);
    {
        auto walk=m.place(Frame({0,4.046f,0}));
        spandrel(m,halfCourt*2,7.029f,1.031f,8.897f,1.998f,apricot);
        m.block({0,.999f,8.938f},{halfCourt*2,1.998f,.128f},redOchre);
        m.block({0,-.112f,8.921f},{halfCourt*2+.114f,.29f,.138f},clay);
        for(int j=-7;j<=7;j++){
            V joist{j*.493f,.522f,8.775f};
            m.block(joist,{.142f,2.135f,.194f},brown);
            m.beam(joist+V(0,-1.39f,1.829f),joist+V(0,1.529f,2.314f),.146f,.153f,brown);
        }
        for(int d:{-1,1})m.block({d*3.674f,.123f,9.92f},{.225f,.23f,2.184f},brown);
        guard(m,{0,1.706f,8.992f},halfCourt*2,1.574f,iron,true);
    }
    for(int d:{-1,1}){
        m.block({d*2.457f,.061f,.358f},{2.916f,.296f,.716f},redOchre);
        m.block({d*.965f,.026f,.979f},{.348f,.361f,1.958f},apricot);
        m.ball({d*.965f,.026f,2.131f},.182f,ivory,17);
    }
    for(int i=-23;i<=23;i++){
        V p{.162f*i,-.044f,0};
        m.pipe(p+up*(abs(i)<6?.038f:.686f),p+up*1.816f,.022f,iron,7);
    }
    for(float z:{.72f,1.61f,1.821f})
        m.beam({-halfCourt,-.068f,z},{halfCourt,-.068f,z},.064f,.054f,iron);
}
}

void oldTown(Mesh &m,Seed &s){
    apartmentCourts(m,s);
    wing(m,{-44.821f,42.121f,quay},11.296f,19.44f,2,4,3,apricot,s,true);
    {
        auto shop=m.place(Frame({-44.729f,42.121f,quay},north,-east,up));
        canvasHood(m,{0,-.203f,3.469f},11.15f,canvas,"DELANCEY STREET RESTAURANT",true);
        for(int j=-1;j<=1;j++){
            V p{3.607f*j,-.734f,.196f};
            m.bevel(p,{1.771f,.598f,.392f},.047f,ivory);
            for(int i=0;i<46;i++){
                V a=p+V(s.around(.781f),s.around(.152f),.229f);
                m.ball(a,s.range(.063f,.174f),mat(0x504e1d,Hedge),6);
                if(i%3==0)m.ball(a+up*.112f,.048f,mat(0x931b26,Bud),6);
            }
        }
    }
    wing(m,{-61.166f,-108.82f,quay},14.694f,12.1f,2,3,0,sandstone,s,false);
    m.block({-67.17f,-19.386f,quay+5.812f},{11.13f,128.121f,11.624f},ochre);
    m.block({-50.3f,-30.8f,quay-.149f},{21.13f,150.419f,.268f},ash);
    // Garden fence between the last apartment stack and the next driveway.
    for(int i=0;i<4;i++){
        auto fence=m.place(Frame({wallX,-76.966f-i*5.4f,quay},north,-east,up));
        m.block({0,0,.374f},{5.4f,.369f,.748f},apricot);
        m.block({2.574f,0,1.01f},{.49f,.498f,2.02f},apricot);
        m.bevel({2.574f,0,2.003f},{.544f,.559f,.097f},.016f,clay);
        for(float z:{.817f,1.67f,1.797f})m.block({0,0,z},{5.4f,.061f,.043f},iron);
        for(int k=0;k<35;k++)
            m.block({(k-17)*.15f,0,1.281f},{.024f,.024f,1.117f},iron);
        m.block({0,6.13f,-.03f},{5.401f,11.79f,.065f},mat(0x526327,Turf));
    }
}
}
