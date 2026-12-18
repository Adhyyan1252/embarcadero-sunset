#include "mission.hpp"

// Mission Rock, seen across McCovey Cove. Model the stepped profiles,
// including the cuts between the buildings, from the scale of Third Street.
// All the coordinates below are metres in the south bank frame.
namespace {
const Mat precast=mat(0xe5e4dd,Stucco),soffit=mat(0xd2d1ce,Panel);
const Mat chalk=mat(0xf0ede5,Panel),aluminum=mat(0x8e9598,Panel);
const Mat bronze=mat(0x28282a,Panel),iron=mat(0x323538,Handrail);
const Mat glass=mat(0x273446,CurtainWall),deep=mat(0x1a2226,StoreGlass);
const Mat gray=mat(0x626662,Concrete),edge=mat(0x454848,Panel);

void planter(Mesh &m,Seed &rng,V p,float width){
    m.block(p+up*.218f,{width,.846f,.436f},gray);
    for(int j=0;j<width*1.88f;j++){
        V a=p+V(rng.around(width*.48f),rng.around(.27f),.49f);
        Mat leaf=mat(rng.choose<U>({0x4d612c,0x353f24,0x687838,0x4c5922,0x708140}),Hedge);
        float h=rng.range(.41f,.964f);
        m.oval(a+up*(h*.4f),{.53f,.51f,h},leaf,7,5);
    }
}

// The narrow face of each precast fin is proud of the glass and
// tapers back at the head. The deep return casts a triangular shadow.
void windowFin(Mesh &m,V p,float height,float step,Mat stone){
    float width=step*.228f;
    V bottom=p+V(0,-.745f,.014f),top=p+V(0,-.301f,height-.013f);
    V left=bottom-east*(.19f*width),right=bottom+east*(.19f*width);
    V upperLeft=top-east*(.44f*width),upperRight=top+east*(.44f*width);
    m.face(left,right,upperRight,upperLeft,stone);
    for(int d:{-1,1}){
        V base=p+V(width*.726f*d,.004f,.014f);
        V head=base+up*(height-.027f);
        V a=d<0?left:right,b=d<0?upperLeft:upperRight;
        m.face(base,a,b,head,stone);
        m.triangle(base,a,bottom+north*.54f,stone);
    }
}

void glassBays(Mesh &m,Seed &rng,int count,float step,float height,bool open,
               bool setback=false){
    float length=step*count;
    m.block({length/2,-.211f,height-.063f},{length+.034f,.539f,.287f},precast);
    m.block({length/2,-.421f,.123f},{length+.022f,.532f,.269f},precast);
    for(int j=0;j<=count;j++){
        float x=step*j;
        if(open || setback){
            m.block({x,-.265f,height/2},{.338f,.439f,height},chalk);
        } else {
            windowFin(m,{x,0,0},height,step,precast);
        }
        if(j==count||open)continue;
        float mid=x+step/2;
        Mat pane=tint(mat(0x28456a,CurtainWall),rng.range(.47f,1.66f));
        m.plane({mid,.016f,height*.5f},east*step,up*height,pane);
        m.block({x,-.019f,height/2},{.11f,.089f,height},aluminum);
        m.block({mid,-.017f,height-.295f},{step,.051f,.171f},edge);
        // The spandrels behind the sill are visible through the lower glass.
        m.block({mid,-.006f,.506f},{step-.135f,.029f,.48f},tint(pane,.657f));
        if(rng.chance(.287f)){
            float drop=rng.range(.713f,3.269f);
            m.plane({mid,-.012f,height-.38f-drop/2},east*(step-.152f),up*drop,
                    tint(mat(0x54646d,SashGlass),rng.range(.67f,1.141f)));
        }
        m.face({x,.007f,.344f},{x+step,.007f,.344f},
               {x+step,-.646f,.248f},{x,-.646f,.248f},soffit);
    }
}

void terrace(Mesh &m,Seed &rng,float w,bool high=false){
    m.block({w*.5f,-.171f,.028f},{w+.072f,.629f,.139f},chalk);
    for(int j=0;j<=8;j++)
        m.block({w*j/8,0,.582f},{.037f,.053f,1.12f},iron);
    m.block({w*.5f,0,1.149f},{w,.068f,.059f},iron);
    if(high || rng.chance(.87f))planter(m,rng,{w*rng.range(.38f,.62f),.831f,.019f},w*.63f);
    if(!high)return;

    // The tall planting is visible against the sky between groups of fins.
    // Leave the middle of each terrace open to the office glazing.
    Mat bark=mat(0x564c39,Timber);
    for(int d:{-1,1}){
        V p{w*(.5f+d*rng.range(.193f,.356f)),.864f,.346f};
        float h=rng.range(1.12f,2.05f);
        m.cone(p,p+up*h,.089f,.031f,bark,6);
        for(int k=0;k<11;k++){
            V tip=p+V(rng.around(.625f),rng.around(.534f),h+rng.around(.538f));
            Mat leaves=mat(rng.choose<U>({0x515e29,0x748344,0x526629,0x384520}),Hedge);
            m.pipe(p+up*(h*.32f),tip,.019f,bark,5);
            m.oval(tip,{.414f,.362f,rng.range(.39f,.76f)},leaves,6,4);
        }
    }
}

void visa(Mesh &m,Seed &rng){
    // Four groups of five fins on each face, stepping down along the
    // west side. The highest row at the corner frames the open roof deck.
    constexpr float spacing=2.062f,width=5*spacing,story=4.349f;
    constexpr float first=5.491f;
    constexpr float x0=-132.41f,y0=68.61f;
    constexpr int levels[4][4]={
        {12,13,13,13},
        {12,13,13,12},
        {12,13,13,11},
        {12,12,12,10}
    };
    constexpr int stepX[]={0,1,0,-1},stepY[]={-1,0,1,0};
    for(int row=0;row<4;row++)for(int col=0;col<4;col++){
        int n=levels[row][col];
        float baseX=x0+col*width,baseY=y0+row*width;
        V center{baseX+width/2,baseY+width/2,0};
        float roof=first+story*n;
        bool pergola=n==13 && col==3 && row==0;
        float solid=roof-(pergola?story:0);
        m.block(center+up*((solid+first)/2),{width-.327f,width-.327f,solid-first},deep);
        m.block(center+up*(solid-.132f),{width,width,.267f},soffit);
        for(int side=0;side<4;side++){
            int i=col+stepX[side],j=row+stepY[side];
            int other=(i<0 || j<0 || i>=4 || j>=4)?0:levels[j][i];
            if(other>=n)continue;
            // Along the paseo, the four blades step outward as the top
            // floors step down. Each end wall closes the resulting return.
            float projection=side==1 && col==3?row*.868f:0;
            auto f=m.place(spin(center,side*pi*.5f).local(Frame({-width/2,-width/2-projection,0})));
            for(int k=other;k<n;k++){
                auto level=m.place(Frame({0,0,first+k*story}));
                bool open=pergola && k==n-1;
                bool stepped=side==1 && col==3 && k==n-1 && !open;
                int bays=stepped?4:5;
                glassBays(m,rng,bays,width/bays,story,open,stepped);
                if(projection>0){
                    m.block({width/2,projection/2+.154f,story/2},
                            {width,projection+.222f,story-.158f},glass);
                    m.block({width/2,projection/2,story-.061f},
                            {width,projection+.381f,.183f},soffit);
                    m.block({.068f,.316f,story/2},{.273f,1.113f,story},precast);
                }
                if(side==1 && col==3 && k==2-row){
                    // Shallow planted balconies at the two park-facing corners.
                    m.block({width/2,-1.126f,-.089f},{width,2.278f,.25f},chalk);
                    auto deck=m.place(Frame({0,-2.044f,.079f}));
                    terrace(m,rng,width);
                }
            }
            for(float x:{0.f,width}){
                float z=first+other*story,h=(n-other)*story;
                m.block({x,-.231f,z+h/2},{.518f,.607f,h},precast);
            }
            auto top=m.place(Frame({0,.09f,solid}));
            if(n<13 || pergola)terrace(m,rng,width,side==1 || side==0);
        }
    }
    m.block({-112.31f,89.775f,59.189f},{18.51f,24.95f,6.531f},soffit);
    m.block({-112.31f,89.775f,62.467f},{18.89f,25.27f,.308f},chalk);
    for(int i=0;i<11;i++)
        m.block({-103.f,78.39f+2.157f*i,60.053f},{.218f,1.86f,3.219f},aluminum);

    // The lower terraces run diagonally along China Basin Park.
    constexpr float podiumX=-143.24f,run=10.786f;
    constexpr int stack[]={3,3,2,1,0};
    for(int i=0;i<5;i++){
        float x=podiumX+i*run;
        float front=60.37f-2.397f*i;
        float depth=y0-front+.228f;
        int levels=stack[i];
        auto section=m.place(Frame({x,front,0}));
        m.block({run/2,depth/2,first/2-.145f},{run-.078f,depth-.348f,first+.29f},deep);
        m.block({run/2,.14f,first-.32f},{run+.12f,.799f,.798f},precast);
        for(int k=0;k<2;k++)
            m.block({run*.5f*k,-.482f,first/2},{.781f,.965f,first},precast);
        for(int k=0;k<=6;k++)
            m.block({run*k/6,.062f,first*.5f},{.127f,.374f,first},bronze);
        for(int k=0;k<levels;k++){
            auto tier=m.place(Frame({0,0,first+k*story}));
            m.block({run/2,depth/2+.094f,story/2},{run-.146f,depth-.167f,story},deep);
            glassBays(m,rng,5,run/5,story,false);
            for(int d:{-1,1}){
                int adjacent=i+d;
                int other=adjacent>=0 && adjacent<5?stack[adjacent]:0;
                float len=k>=other?depth:2.397f;
                if(d==1 && k<other)continue;
                auto back=m.place(spin({d<0?0.f:run,d<0?len:0,0},d*pi/2));
                int count=max(1,int(roundf(len/spacing)));
                glassBays(m,rng,count,len/count,story,false);
            }
        }
        auto ledge=m.place(Frame({0,0,first+levels*story}));
        m.block({run/2,depth/2,0},{run,depth,.169f},soffit);
        terrace(m,rng,run);
    }
    // Ground-floor retail on Dr Maya Angelou Paseo.
    m.block({-111.17f,89.31f,2.59f},{41.052f,41.243f,5.83f},deep);
    for(int j=0;j<=8;j++){
        m.block({-90.983f,y0+j*5.146f,first/2},{.842f,.872f,first},precast);
    }
    {
        auto logo=m.place(Frame({-137.96f,59.484f,first+2.49f*story},
                                east,north,up+.164f*east));
        lettering(m,{},east,up,"VISA",2.074f,mat(0x2c4371,Letter),2.113f,.99f,3.12f,.113f);
    }
    m.block({-137.86f,84.96f,9.258f},{10.54f,32.722f,18.576f},deep);
    for(int j=0;j<3;j++){
        auto local=m.place(spin({-143.181f,100.97f,first+j*story},-pi/2));
        glassBays(m,rng,16,2.028f,story,false);
    }
}

const Mat red=mat(0xa95a43,Stucco),sunset=mat(0xb66952,Stucco);
const Mat oxide=mat(0x713c30,Stucco),reveal=mat(0x402e2b,Panel);
constexpr float podiumTop=22.92f;

void punchedWindow(Mesh &m,Seed &rng,float width,float height,Mat finish,
                   bool office,bool corner,bool terrace){
    // Paired lights are a little wider in living rooms than in bedrooms.
    float w=width*(office?.678f:rng.range(.516f,.641f));
    float h=height*(office?.764f:.707f);
    float sill=(height-h)*.514f;
    float head=height-h-sill;
    Mat color=tint(finish,rng.range(.927f,1.089f));
    float jamb=(width-w)*.5f;
    float inset=terrace?.863f:.354f;
    if(corner) {
        m.block({0,-.245f,height/2},{width-.013f,.284f,height},mat(0x283534,CurtainWall));
        for(int k=-1;k<2;k++)
            m.block({k*(width/2-.043f),-.417f,height/2},{.09f,.093f,height},bronze);
        return;
    }
    m.block({0,-inset/2,sill/2},{width-.012f,inset,sill-.017f},color);
    m.block({0,-inset/2,height-head/2},{width-.012f,inset,head-.011f},color);
    for(int d:{-1,1}){
        m.block({d*(w+jamb)/2,-inset/2,sill+h/2},{jamb-.011f,inset,h+.012f},color);
        m.block({d*(w*.5f-.036f),-.104f,sill+h/2},{.069f,.123f,h},bronze);
    }
    float center=sill+h*.5f;
    float divider=office?.156f:0;
    Mat glazing=tint(mat(0x223e68,CurtainWall),rng.range(.34f,1.38f));
    m.plane({0,-.065f,center},east*w,up*h,glazing);
    m.block({0,-inset-.012f,sill-.021f},{w+.088f,.116f,.055f},oxide);
    m.block({0,-inset+.043f,height-.017f},{width-.018f,.099f,.031f},oxide);
    m.block({divider,-.102f,center},{.063f,.084f,h},bronze);
    for(float z:{sill+.021f,sill+h-.021f})
        m.block({0,-.126f,z},{w,.087f,.062f},bronze);
    if(rng.chance(.358f)){
        float shade=rng.range(.47f,h-.058f);
        float length=(w*.5f+divider);
        Mat screen=tint(mat(0x756e66,SashGlass),rng.range(.44f,1.28f));
        m.plane({(divider-w/2)/2,-.082f,sill+h-.036f-shade/2},
                east*(length-.093f),up*shade,screen);
    }
    if(terrace){
        m.block({0,-inset+.064f,sill+.477f},{w,.04f,.884f},mat(0x383a35,SashGlass));
        m.block({0,-inset+.065f,sill+.964f},{w,.061f,.055f},bronze);
    }
}

void canyonTower(Mesh &m,Seed &rng){
    // The tall wing backs onto Toni Stone Crossing. The flat Third
    // Street face wraps a staggered stack of balconies on the east.
    constexpr float sx=25.84f,sy=39.47f;
    constexpr float level=3.016f;
    constexpr int stories=17;
    constexpr float height=stories*level;
    auto frame=m.place(Frame({-28.719f,92.723f,podiumTop}));
    m.block({0,0,height/2},{sx-2.19f,sy-.516f,height},reveal);
    for(int side=0;side<4;side++){
        float width=side%2?sy:sx;
        float depth=side%2?sx:sy;
        int bays=side%2?12:7;
        float span=width/bays;
        auto face=m.place(spin({},side*pi/2).local(Frame({-width/2,-depth/2,0})));
        for(int k=0;k<stories;k++){
            bool crown=k==stories-1;
            for(int j=0;j<bays;j++){
                int rake=(stories-1-k)/2;
                float extra=0;
                bool balcony=false;
                if(side==3){
                    extra=rake*.219f+((j+2*k)%7<3?.363f:0.f);
                    balcony=!crown && (j+2*k)%7<3;
                } else if(side==0 && j==0){
                    extra=rake*.051f;
                }
                V p{span*(j+.5f),-extra,k*level};
                if(side==0 && !j) {
                    float trim=rake*.261f+(k%3==0?.523f:.163f);
                    m.block({-trim/2,.114f,k*level+level/2},
                            {trim+.023f,.78f,level-.003f},red);
                }
                auto bay=m.place(Frame(p));
                if(crown && side==0){
                    // A belt of small high openings at the parapet.
                    m.block({0,.38f,.928f},{span,1.424f,1.856f},red);
                    m.block({0,.38f,level-.133f},{span,1.424f,.266f},red);
                    for(int d:{-1,1})m.block({span*.411f*d,.38f,2.283f},{span*.179f,1.424f,.92f},red);
                    m.plane({0,-.143f,2.291f},east*(span*.644f),up*.973f,glass);
                    continue;
                }
                m.block({0,.516f+extra/2,level/2},{span,1.077f+extra,level},reveal);
                punchedWindow(m,rng,span,level,red,false,false,balcony);
                if(k==0 || crown)m.block({0,-.303f,.052f},{span,.083f,.079f},oxide);
            }
        }
        m.block({width*.5f,-.032f,height+.115f},{width+.65f,.697f,.274f},oxide);
    }
    m.block({0,0,height-.09f},{sx,sy,.188f},gray);
    m.block({-.9f,.67f,height+1.175f},{18.695f,29.53f,2.35f},aluminum);
    m.block({-.9f,.67f,height+2.38f},{18.961f,29.869f,.19f},soffit);
    for(int i=0;i<3;i++)m.block({7.643f,-9.416f+i*8.031f,height+2.632f},{1.51f,5.994f,1.47f},gray);
}

void canyonWing(Mesh &m,Seed &rng,V corner,float width,float depth,int nx,int ny,bool west){
    // Low shop and apartment wings define the open walk from the park.
    auto frame=m.place(Frame(corner+V(width/2,depth/2,0)));
    float floors[]={0,5.427f,9.67f,13.86f,16.88f,19.9f,podiumTop};
    m.block({0,0,podiumTop/2-.19f},{width-3.64f,depth-3.73f,podiumTop+.368f},reveal);
    m.block({0,0,podiumTop-.082f},{width-.42f,depth-.43f,.157f},gray);
    for(int side=0;side<4;side++){
        int count=side%2?ny:nx;
        float w=side%2?depth:width,d=side%2?width:depth;
        float step=w/count;
        bool courtyard=side==(west?3:1);
        auto face=m.place(spin({},side*pi/2).local(Frame({-w/2,-d/2,0})));
        for(int j=0;j<count;j++){
            float x=step*(j+.5f);
            bool shopCorner=west && ((side==1 && j<2)||(side==0 && j>=count-1));
            Mat wall=west?sunset:tint(red,.773f);
            if(side==0 && j%2==0){
                // The corner has dark pickets at the glass parapet.
                m.block({x-step*.49f,-.276f,podiumTop+.77f},{.08f,.092f,1.65f},bronze);
            }
            float ground=floors[1];
            Mat display=shopCorner?mat(0x345452,CurtainWall):deep;
            m.block({x,.921f,ground*.5f-.129f},{step,1.143f,ground+.258f},display);
            if(shopCorner){
                m.block({x,.222f,.714f},{step,.179f,1.302f},mat(0x688b80,SashGlass));
                m.block({x,.111f,1.384f},{step,.183f,.087f},bronze);
            }
            m.block({x-step/2,.084f,ground*.5f},{.83f,1.12f,ground},shopCorner?bronze:oxide);
            m.block({x,.314f,ground*.5f},{.084f,.096f,ground},bronze);
            m.block({x,.268f,ground-.817f},{step,.087f,.137f},iron);
            if(side==0 || side==1){
                for(int k=1;k<=3;k++)
                    m.block({x+step*(k*.25f-.5f),-.058f,ground/2},{.072f,.184f,ground},bronze);
                m.block({x,-.066f,2.866f},{step,.152f,.103f},bronze);
                m.block({x,-.441f,.096f},{step+.032f,1.452f,.193f},gray);
            }
            for(int k=1;k<=5;k++){
                bool odd=((j*3+k+side*5)%11<3);
                bool inset=courtyard || (side==1 && odd && j>=5 && j<10);
                float lip=courtyard?.642f*(5-k)+.411f*(j%3):inset?.232f:.004f;
                if(west && side==1 && k>=3 && j<11)
                    lip+=((j+2*k)%6<3)?.532f:.081f;
                float height=floors[k+1]-floors[k];
                auto bay=m.place(Frame({x,-lip,floors[k]}));
                m.block({0,.976f+lip/2,height/2},{step,2.041f+lip,height-.011f},reveal);
                punchedWindow(m,rng,step,height,wall,k<=2,shopCorner && k==1,inset);
            }
            m.block({x,-.158f,podiumTop+.18f},{step,.273f,.378f},wall);
            m.block({x,-.177f,podiumTop+.392f},{step,.329f,.06f},bronze);
            if(!west || side!=1 || j<8){
                if(side!=0)
                    m.block({x,.04f,podiumTop+1.017f},{step-.014f,.061f,1.217f},glass);
                m.block({x-step/2,.021f,podiumTop+1.087f},{.052f,.078f,1.462f},iron);
                if(j%3==1)planter(m,rng,{x,.789f,podiumTop+.18f},step*1.21f);
            }
        }
    }
    m.block({0,-depth*.213f,podiumTop+1.323f},{width*.541f,depth*.316f,2.651f},soffit);
    for(int j=0;j<6;j++) {
        V p{-width*.19f+j*width*.077f,-depth*.239f,podiumTop+2.66f};
        m.block(p,{width*.057f,depth*.263f,.133f},aluminum);
    }
}

void canyon(Mesh &m,Seed &rng){
    canyonWing(m,rng,{-34.38f,33.18f,0},18.61f,79.237f,5,21,true);
    canyonWing(m,rng,{-68.92f,43.04f,0},23.324f,38.54f,7,11,false);
    canyonWing(m,rng,{-68.93f,81.574f,0},34.554f,30.832f,9,8,false);
    m.block({-37.532f,93.428f,11.106f},{14.75f,38.768f,22.829f},oxide);
    for(int j=0;j<5;j++){
        float h=2.91f+j*3.51f;
        for(int d:{-1,1}){
            V p{-40.75f+d*(3.58f+j*.56f),49.401f+j*2.365f,h};
            m.block(p,{2.21f,19.75f,.794f},oxide);
            planter(m,rng,p+V(0,-9.266f,.421f),2.192f);
        }
    }
    canyonTower(m,rng);
    for(int j=0;j<7;j++)planter(m,rng,{-39.261f,52.f+j*3.187f,.41f},3.977f);
    lettering(m,{-24.801f,32.412f,13.798f},east,up,"Capgemini",.681f,
              mat(0x5db4e2,Letter),1.589f,1.037f,3.14f,.039f);
}

void verde(Mesh &m,Seed &rng){
    // The dark green tower on the far side of Toni Stone Crossing has
    // narrow alternating offsets that give the floors their folded edges.
    constexpr float height=3.185f;
    const Mat pine=mat(0x507963,Panel);
    auto group=m.place(Frame({-122.31f,150.06f,0}));
    m.block({6,2,6.591f},{50.14f,47.541f,13.389f},pine);
    for(int k=0;k<20;k++){
        float inset=.147f*abs(9-(k+5)%14);
        float width=30.f+2*inset;
        float depth=34.623f+1.76f*inset;
        auto course=m.place(Frame({0,0,13.28f+k*height}));
        m.block({0,0,height/2},{width,depth,height},pine);
        m.block({0,0,height-.127f},{width+.47f,depth+.43f,.265f},edge);
        for(int side=0;side<2;side++){
            auto wall=m.place(spin({},side*pi/2).local(Frame({0,side?-width/2:-depth/2,0})));
            float w=side?depth:width;
            for(int j=0;j<11;j++){
                float x=w*(float(j-5)/11);
                m.plane({x,-.038f,1.62f},east*(w/11-.273f),up*2.268f,tint(deep,rng.range(.52f,1.62f)));
                m.block({x-.33f,-.093f,1.632f},{.094f,.22f,2.28f},pine);
            }
        }
    }
    m.block({0,0,78.417f},{20,22,3.147f},edge);
    for(int d:{-1,1})
        m.block({d*12.26f,0,79.59f},{.215f,29.18f,.323f},pine);
}
}

void missionRockBuildings(Mesh &m){
    Seed rng(245124);
    visa(m,rng);
    canyon(m,rng);
    verde(m,rng);
}
