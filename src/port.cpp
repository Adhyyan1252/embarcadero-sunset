#include "northern.hpp"

namespace port {
// Pier and wharf frames have X along the facade and +Y pointing out to sea.
void finger(Mesh &m,float width,float length,float back){
    auto frame=m.place(Frame({0,back,0}));
    m.block({0,length*.5f,-.514f},{width,length,.978f},mat(0x897e71,Pier));
    for(int side:{-1,1}){
        float x=side*width*.5f;
        m.block({x,length*.5f,-.29f},{.242f,length,.452f},coping);
        m.block({x,length*.5f,-.966f},{.307f,length,.331f},mat(0x403a32,Timber));
        for(float y=2;y<length;y+=4.267f){
            V p{x-side*.447f,y,-6.1f};
            m.pipe(p,p+up*5.48f,.335f,mat(0x554f45,Pier),9);
            m.beam(p+up*.3f,p+V(0,3.91f,5.26f),.201f,.183f,oak);
            if(y+1<length)m.block({x+side*.13f,y,-1.94f},{.347f,.343f,3.9f},mat(0x4e4032,Timber));
        }
    }
    for(float x=-width*.5f+.5f;x<width*.5f;x+=3.66f)
        m.pipe({x,length-.36f,-5.f},{x,length-.36f,-.917f},.322f,slate,8);
}

void bollard(Mesh &m,V p,Mat color,float h){
    m.pipe(p,p+up*.047f,.149f,iron,12);
    m.pipe(p,p+up*h,.091f,color,12);
    m.oval(p+up*h,{.091f,.091f,.037f},color,12);
    m.pipe(p+up*(h-.161f),p+up*(h-.084f),.0925f,cream,12);
    for(int j=0;j<4;j++){
        V v=p+bearing(j*pi/2)*.119f;
        m.pipe(v,v+up*.071f,.014f,steel,6);
    }
}

void bench(Mesh &m,V p,float w,bool wood){
    for(int d:{-1,1}){
        V foot=p+east*(d*w*.36f);
        m.bevel(foot+up*.205f,{.157f,.482f,.41f},.024f,wood?green:salt);
        if(!wood)continue;
        m.beam(foot+V(0,.23f,.15f),foot+V(0,.383f,.914f),.056f,.058f,green);
        m.pipe(foot+V(0,-.172f,.384f),foot+V(0,-.172f,.634f),.023f,green);
        m.pipe(foot+V(0,-.172f,.634f),foot+V(0,.311f,.634f),.023f,green);
    }
    if(!wood){
        m.bevel(p+up*.422f,{w,.623f,.128f},.022f,chalk);
        return;
    }
    for(int j=0;j<5;j++){
        V a=p+V(0,.117f*j-.234f,.429f);
        m.bevel(a,{w,.108f,.059f},.009f,mat(j%2?0x987856:0x856647,WeatheredBench));
        for(int side:{-1,1}){
            V q=a+east*(side*w*.36f);
            m.pipe(q,q+up*.031f,.0094f,steel,6);
        }
        if(j<4)m.bevel(p+V(0,.272f+.021f*j,.56f+.101f*j),{w,.051f,.089f},.009f,oak);
    }
}

void lampString(Mesh &m,V a,V b,int count,float sag){
    V previous=a;
    for(int j=1;j<=count;j++){
        float u=float(j)/count;
        V p=mix(a,b,u)-up*(4*sag*u*(1-u));
        m.pipe(previous,p,.0082f,ink,5,false);
        if(j<count) {
            m.pipe(p,p-up*.083f,.022f,ink,7);
            m.oval(p-up*.102f,{.041f,.041f,.048f},mat(0xffce7e,Light),8);
        }
        previous=p;
    }
}

void canvas(Mesh &m,V p,float w,float run,Mat base,const string &label,Mat stripe){
    V front=p-V(0,run,run*.318f);
    int n=stripe?2*int(w/.41f)+1:1;
    for(int j=0;j<n;j++){
        V a=east*(w*(j/float(n)-.5f)),b=a+east*(w/n);
        Mat cloth=j%2?stripe:base;
        m.face(front+a,front+b,p+b,p+a,cloth);
        m.face(front+a-up*.328f,front+b-up*.328f,front+b,front+a,cloth);
    }
    for(int d:{-1,1}){
        V end=east*(d*w*.5f);
        m.triangle(front+end,p+end,p+end-up*(run*.318f),base);
        m.pipe(front+end,p+end-up*(run*.318f+.874f),.019f,iron,7);
    }
    m.pipe(front-east*(w*.5f),front+east*(w*.5f),.024f,base);
    m.pipe(front-east*(w*.5f)-up*.331f,front+east*(w*.5f)-up*.331f,.012f,base);
    if(!label.empty()){
        V sign=front-V(0,.018f,.161f);
        float size=min(.178f,w/(1.7f*label.size()));
        if(stripe)m.block(sign+north*.011f,{label.size()*size*1.29f,.012f,.308f},base);
        lettering(m,sign,east,up,label,size,cream,1.27f,.831f,3.04f,.003f);
    }
}

// Display recesses with independently glazed bays, a recessed entry and a
// merchandise shelf behind the transom. The glass leaves room for the reveal.
void shopfront(Mesh &m,V p,float width,float h,Mat jamb,Seed &s,bool door){
    auto local=m.place(Frame(p));
    int n=max(2,int(width/1.04f));
    if(door&&n%2==0)n++;
    float dx=width/n;
    m.block({0,2.53f,h*.5f},{width,.14f,h},mat(0x3d3026,PaintedSiding));
    m.block({0,1.292f,h-.084f},{width,2.61f,.168f},mat(0x5c4a39,Timber));
    for(int d:{-1,1})m.block({d*width*.5f,1.19f,h*.5f},{.17f,2.54f,h},jamb);
    for(int i=0;i<n;i++){
        float x=(i+.5f)*dx-.5f*width;
        bool entry=door&&i==n/2;
        float depth=entry?.746f:.086f;
        float sill=entry?.09f:.477f;
        if(entry) {
            for(int d:{-1,1}){
                m.block({x+d*dx*.5f,.39f,h*.5f},{.136f,.838f,h},jamb);
                m.block({x+d*dx*.403f,.592f,1.244f},{.033f,.034f,.674f},steel);
            }
            m.bevel({x,.397f,.018f},{dx,.895f,.042f},.008f,iron);
        }else{
            m.block({x,depth+.146f,.229f},{dx,.428f,.458f},jamb);
            m.block({x,0,.482f},{dx,.263f,.086f},tint(jamb,1.21f));
            m.block({x,.824f,.757f},{dx,.684f,.085f},oak);
            for(float level:{.814f,1.42f}){
                m.block({x,.94f,level},{dx,.384f,.048f},oak);
                for(int j=0;j<5;j++){
                    V q{x+(j-2)*dx*.17f,.883f+s.around(.064f),level};
                    Mat item=mat(s.choose<U>({0xac5736,0x415563,0x948359,0xedc595,0x693e2c,0x658587}),Enamel);
                    float ht=s.range(.144f,.381f);
                    m.pipe(q,q+up*ht,.064f,item,7);
                    m.pipe(q+up*ht,q+up*(ht+.066f),.037f,ink,7);
                }
            }
        }
        m.plane({x,depth,(sill+h)/2},east*dx,up*(h-sill),mat(0x546363,StoreGlass));
        m.block({x-dx*.5f,depth-.05f,h*.5f},{.061f,.119f,h},jamb);
        m.block({x,depth-.069f,h-.556f},{dx,.089f,.085f},jamb);
        m.pipe({x,1.02f,h-.181f},{x,1.02f,h-.462f},.013f,ink,6);
        m.oval({x,1.02f,h-.487f},{.131f,.131f,.108f},mat(0xffb569,Light),8);
    }
}

namespace {
struct Pier {
    int number;
    float station, setback, width, depth, height;
    const char *tenant;
};
constexpr Pier rows[]={
    {1,1639.2f,17.86f,74.11f,232,10.73f,"PORT OF SAN FRANCISCO"},
    {3,1742.3f,13.82f,68.22f,245,10.65f,"CITY CRUISES"},
    {5,1839.6f,13.16f,70.48f,197,9.96f,"COQUETA"},
    {9,1974.1f,11.94f,68.58f,241,10.08f,"AUTODESK"},
    {15,science,11.36f,65.63f,255,11.39f,"EXPLORATORIUM"},
    {17,2281.4f,16.39f,53.92f,231,9.36f,"SWISSNEX"},
    {19,2373.7f,12.51f,77.31f,251,10.53f,"PIER 19"},
    {23,2479.55f,12.11f,61.25f,268,10.25f,"PIER 23"},
    {29,2835.7f,13.08f,68.84f,282,11.19f,"PIER 29"},
    {31,2946.8f,14.32f,60.43f,239,10.19f,"PIER 31"},
    {33,3054.9f,19.86f,58.88f,249,11.73f,"ALCATRAZ CRUISES"},
    {35,3176.1f,17.82f,88.61f,313,12.31f,"PIER 35"}
};

void shed(Mesh &m,const Pier &pier){
    float width=min(48.72f,pier.width-10.41f);
    float len=pier.depth;
    finger(m,width+8.31f,len+4.1f,-.1f);
    Mat exterior=mat(pier.number==15?0x536266:0xa7a193,Panel);
    Mat roof=mat(pier.number==15?0x344554:0x797977,Metal);
    float h=pier.height-1.54f;
    float mid=.5f*(len+9);
    m.block({0,mid,h*.5f},{width,len-9,h},exterior);
    for(int d:{-1,1}){
        V ridge{0,mid,h+2.63f},eave{d*(width*.5f+.46f),mid,h};
        m.plane((ridge+eave)*.5f,eave-ridge,north*(len-8),roof);
        m.triangle(ridge+north*(mid-9),eave+north*(mid-9),V(0,len,h),exterior);
        for(float y=17;y<len-4;y+=6.09f){
            m.block({d*(width*.5f+.071f),y,h-2.312f},{.192f,5.71f,2.47f},seaglass);
            for(int j=-2;j<3;j++)
                m.block({d*(width*.5f+.194f),y+j*1.171f,h-2.312f},{.061f,.061f,2.511f},steel);
            m.block({d*(width*.5f+.1f),y+3,h*.5f},{.272f,.24f,h},salt);
            m.beam({0,y,h+2.63f},{d*width*.51f,y,h},.091f,.129f,iron);
            if(y>60)m.block({d*.24f*width,y,h+1.841f},{4.3f,4.31f,.726f},seaglass);
        }
    }
    m.block({0,mid,h+2.66f},{4.23f,len-8,.74f},exterior);
    m.block({0,mid,h+3.039f},{4.61f,len-7,.153f},roof);
}

void bayWindow(Mesh &m,V origin,float w,float h,int nx,int nz,Mat color,Mat metal){
    auto f=m.place(Frame(origin));
    m.block({0,.39f,h*.5f},{w,.146f,h},color);
    for(int d:{-1,1})m.block({d*w*.5f,.177f,h*.5f},{.111f,.366f,h+.15f},chalk);
    for(int i=0;i<=nx;i++){
        float x=w*(float(i)/nx-.5f);
        m.block({x,.236f,h*.5f},{i==nx/2?.077f:.043f,.096f,h},metal);
    }
    for(int i=0;i<=nz;i++)
        m.block({0,.224f,i*h/nz},{w,.121f,i==nz-1?.087f:.047f},metal);
    m.bevel({0,.047f,-.056f},{w+.327f,.544f,.112f},.015f,coping);
    m.block({0,.025f,h+.041f},{w+.261f,.166f,.109f},salt);
}

void sideBay(Mesh &m,float w,float h,int type,Mat wall,Seed &s){
    float window=w*(type==2?.482f:.57f);
    float split=type==1?h+.01f:.525f*h;
    float sill=type==2?1.19f:.832f;
    Mat trim=type==1?iron:mat(0x6b746b,Enamel);
    for(int d:{-1,1}){
        float x=(w+window)*.25f;
        m.block({d*x,.37f,h*.5f},{(w-window)*.5f+.02f,.74f,h},wall);
        if(type!=2)for(float z=.786f;z<h-.2f;z+=.727f)
            m.block({d*x,.009f,z},{(w-window)*.5f,.038f,.018f},slate);
    }
    auto fill=[&](float lo,float hi){
        m.block({0,.37f,(lo+hi)/2},{window,.74f,hi-lo},wall);
    };
    fill(0,sill);
    float upper=split-.886f;
    fill(upper,min(h,split+.88f));
    bayWindow(m,up*sill,window,upper-sill,4,type==1?9:5,
              s.chance(.29f)?mat(0x534638,DarkWindow):seaglass,trim);
    if(type!=1){
        fill(h-.82f,h);
        bayWindow(m,up*(split+.88f),window,h-split-1.7f,4,4,mat(0x39484a,SashGlass),trim);
    }
    m.block({0,-.039f,.22f},{w,.199f,.452f},salt);
    m.bevel({0,-.064f,.479f},{w,.221f,.098f},.009f,coping);
}

void wings(World &world,const Pier &pier,float gateway,Mat wall,Seed &s){
    Mesh &m=world.set();
    float wing=(pier.width-gateway)*.5f,h=pier.height;
    int cells=int(roundf(wing/4.116f));
    float dx=wing/cells;
    U bays[3];
    for(int i=0;i<3;i++){
        bays[i]=world.create();
        int type=pier.number==23||pier.number==19?1:pier.number==15?2:0;
        sideBay(world.parts[bays[i]],dx,h,type,tint(wall,s.range(.944f,1.032f)),s);
    }
    for(int d:{-1,1}){
        for(int j=0;j<cells;j++){
            V q{d*(gateway*.5f+dx*(j+.5f)),.94f,0};
            bool retail=(pier.number==5||pier.number==3||pier.number==1)&&d==-1&&j>=cells-3;
            if(retail){
                auto local=m.place(Frame(q));
                m.block({0,.41f,2.114f+h*.5f},{dx+.04f,.82f,h-4.228f},wall);
                shopfront(m,{},dx,4.23f,green,s,j==cells-2);
                canvas(m,{0,0,3.98f},dx,1.977f,mat(pier.number==5?0x724538:0x314a49,Fabric),
                    j==cells-2?pier.tenant:"");
                if(j==cells-1)waterfront::menuBoard(m,{1.82f,-2.43f,0},"LUNCH");
            }else world.use(bays[s.index(3)],m.pose.local(Frame(q)));
        }
        float x=d*(gateway+wing)*.5f;
        m.block({x,8.36f,h*.5f},{wing,11.47f,h},wall);
        m.block({x,6.4f,h-.819f},{wing+.071f,11.11f,.676f},wall);
        m.bevel({x,6.31f,h-.007f},{wing+.6f,11.39f,.427f},.048f,coping);
        m.block({x,.74f,h-.379f},{wing+.28f,.52f,.148f},chalk);
        m.bevel({x,6.46f,h+.209f},{wing+.153f,11.39f,.092f},.012f,salt);
        m.block({d*(pier.width*.5f-.15f),1.61f,h*.5f},{.576f,1.621f,h},wall);
        // Returns face the slips. Cut the sash into the short end elevations.
        {
            auto end=m.place(spin({d*(pier.width*.5f+.029f),6.581f,0},d*pi*.5f));
            for(int k=-1;k<=1;k++){
                for(float sill:{1.19f,5.922f}){
                    float rise=min(3.04f,h-sill-.894f);
                    bayWindow(m,{k*3.204f,-.442f,sill},2.066f,rise,4,4,seaglass,iron);
                }
            }
            m.block({0,-.154f,h*.47f},{11.196f,.46f,.274f},coping);
            m.block({0,-.089f,.32f},{11.196f,.41f,.641f},salt);
            for(int a:{-1,1})m.pipe({a*4.861f,-.312f,.21f},{a*4.861f,-.312f,h-.24f},.067f,steel);
        }
        // Tarnished inlet fittings and connected fire department risers.
        V inlet{d*(gateway*.5f+1.05f),.804f,.973f};
        m.bevel(inlet,{.652f,.192f,.309f},.019f,iron);
        for(int k=-1;k<=1;k++){
            V a=inlet+east*(k*.227f);
            m.pipe(a,a-north*.221f,.066f,brass);
            m.pipe(a-north*.23f,a-north*.31f,.077f,red);
        }
        m.block(inlet+up*.308f,{.291f,.124f,.12f},red);
        lettering(m,inlet+V(0,-.065f,.311f),east,up,"FDC",.071f,cream);
    }
}

void portal(Mesh &m,const Pier &pier,float w,Mat wall){
    bool museum=pier.number==15;
    bool open=museum||pier.number==1||pier.number==3||pier.number==5||pier.number==33;
    bool passenger=pier.number==35;
    bool stones=passenger||pier.number==3;
    float h=pier.height+.801f;
    float r=w*(passenger?.312f:.301f), spring=h-r-1.49f;
    waterfront::archBay(m,w,r,-1,spring,h,1.27f,wall,false);
    for(int d:{-1,1}){
        for(int j=0;j<2;j++){
            V p{d*(w*.5f-.48f-j*.594f),-.141f,h*.5f};
            m.block(p,{.602f,.362f,h},wall);
            m.bevel({p.x,-.183f,1.111f},{.718f,.471f,.213f},.016f,chalk);
            m.bevel({p.x,-.174f,.54f},{.729f,.477f,1.f},.019f,salt);
            m.block({p.x,-.172f,h-.311f},{.739f,.523f,.444f},chalk);
        }
        float pierWidth=w*.5f-r;
        float center=d*(r+pierWidth*.5f);
        for(float z=.26f;z<spring-.1f;z+=.716f)
            m.block({center,-.01f,z},{pierWidth-.01f,.024f,.02f},slate);
        for(float z:{.28f,1.23f,spring-.19f}){
            m.bevel({center,-.161f,z},{pierWidth+.131f,.468f,z<1?.48f:.17f},.015f,salt);
        }
        if(passenger){
            m.bevel({center,-.21f,1.925f},{.864f,.482f,1.617f},.077f,coping);
            m.block({center,-.46f,1.925f},{.591f,.06f,1.394f},iron);
            for(int j=0;j<11;j++)m.block({center,-.504f,1.344f+.113f*j},{.482f,.076f,.061f},slate);
            for(int i=0;i<21;i++) {
                V a{d*(.231f+.467f*i),-.462f,h+.105f+.336f+2.315f*(1-(.231f+.467f*i)/(w*.5f-1.19f))};
                m.block(a-up*.573f,{.274f,.268f,.341f},coping);
            }
        }else {
            V sign{center,-.158f,2.664f};
            m.bevel(sign,{2.13f,.251f,.556f},.032f,iron);
            lettering(m,sign-north*.129f,east,up,"PIER "+std::to_string(pier.number),.234f,cream,1.21f,.76f);
            m.block(sign+V(0,.109f,-1.574f),{1.402f,.13f,2.257f},mat(0x55524d,PaintedSiding));
            m.block(sign+V(.438f,-.021f,-1.606f),{.23f,.161f,.043f},steel);
        }
        V top{0,-.171f,h+2.315f},side{(w*.5f-1.19f)*d,-.171f,h};
        m.polygon({V(0,0,h-.02f),V(side.x,0,h-.02f),V(0,0,top.z)},north*1.451f,wall,wall);
        for(int i=0;i<3;i++)
            m.beam(side+up*(.168f*i),top+up*(.168f*i),.74f+.131f*i,.153f,chalk,north);
        if(stones)for(int i=0;i<8;i++){
            float z=spring/8;
            m.bevel({d*(r+.44f),-.091f,z*(i+.5f)},{.879f,.341f,z-.025f},.018f,wall);
        }
    }
    if(stones)for(int i=0;i<33;i++){
        if(passenger){
            auto at=[&](int k){return V((r+.264f)*cosf(k*pi/33),-.222f,spring+(r+.264f)*sinf(k*pi/33));};
            m.beam(at(i),at(i+1),.216f,.281f,chalk,north);
        }
        auto p=[&](float k,float radius){return V(radius*cosf(k*pi/33),passenger?-.514f:-.291f,spring+radius*sinf(k*pi/33));};
        m.polygon({p(i+.042f,r),p(i+.958f,r),p(i+.958f,r+1.17f),p(i+.042f,r+1.17f)},
                  north*.552f,coping,i%4?salt:wall);
    }
    string name="PIER "+std::to_string(pier.number);
    lettering(m,{0,-.094f,h+.386f},east,up,name,passenger?.821f:.64f,passenger?coping:stones?slate:iron,1.16f,.84f,3.55f,.102f);
    for(int d:{-1,1})m.pipe({d*2.551f,-.017f,h+.38f},{d*2.551f,-.124f,h+.38f},.067f,iron);
    m.pipe({0,.674f,h+1},{0,.674f,h+8.91f},.051f,steel);
    m.ball({0,.674f,h+8.93f},.113f,brass);
    m.block({0,9.4f,(h-1)/2},{w,2.34f,h-1},charcoal);
    for(int d:{-1,1})m.block({d*(r+.638f),4.71f,(h-1)/2},{1.422f,7.04f,h-1},wall);
    m.block({0,4.73f,h-.661f},{w,7.077f,1.348f},salt);
    float transom=passenger?spring:min(3.67f,spring-.273f);
    if(passenger){
        m.bevel({0,1.274f,transom},{2*r,.671f,1.195f},.066f,coping);
        for(float h:{-.582f,.582f})m.block({0,.893f,transom+h},{2*r,.151f,.104f},chalk);
        for(int j=-6;j<=6;j++){
            V p{1.05f*j,.904f,transom};
            m.ring(p,north,.357f,.044f,salt);
            for(int i=0;i<6;i++){
                float u=i*pi/3;
                m.oval(p+V(.217f*cosf(u),-.052f,.217f*sinf(u)),{.114f,.063f,.114f},salt);
            }
        }
    }
    m.plane({0,1.678f,(h+transom-.61f)/2},east*(2*r+.21f),up*(h-.61f-transom),seaglass);
    for(int j=-6;j<=6;j++){
        float x=j*r/6,z=spring+sqrtf(max(0.f,r*r-x*x));
        m.block({x,1.579f,(z+transom)/2},{.093f,.156f,z-transom},iron);
    }
    for(float z=transom;z<spring+r;z+=1.082f){
        float half=sqrtf(max(0.f,r*r-sqr(max(0.f,z-spring))));
        m.block({0,1.549f,z},{2*half,.169f,.083f},iron);
    }
    m.block({0,1.462f,transom},{2*r,.517f,.543f},iron);
    if(open){
        m.block({0,4.64f,.031f},{2*r,8.49f,.07f},slate);
        for(int i=-4;i<=4;i++){
            float span=2*r/9,x=span*i;
            m.block({x-span*.5f,1.54f,transom*.5f},{.081f,.163f,transom},charcoal);
            if(i==0)continue;
            m.plane({x,1.589f,transom*.5f},east*span,up*transom,mat(0x40515a,StoreGlass));
            m.block({x,1.567f,.145f},{span,.136f,.287f},iron);
            m.block({x+.29f,1.411f,1.21f},{.047f,.076f,.6f},steel);
            m.block({x,1.399f,1.468f},{.214f,.029f,.313f},i%3?cream:lemon);
            m.block({x,5.72f,2.8f},{.548f,.741f,.097f},mat(0xffda92,Light));
        }
        lettering(m,{0,1.19f,transom},east,up,pier.tenant,.276f,cream,1.46f,.817f);
    }else{
        for(int i=0;i<2;i++){
            V center{(i-.5f)*r,1.618f,transom/2};
            m.block(center,{r,.178f,transom},mat(0x585952,Metal));
            for(float z=.036f;z<transom;z+=.066f)
                m.block({center.x,1.517f,z},{r,.067f,.019f},iron);
            m.block(center-north*.131f,{.051f,.091f,transom},steel);
        }
        if(!passenger)lettering(m,{0,1.19f,transom},east,up,"PORT OF SAN FRANCISCO",.207f,steel,1.28f,.74f);
    }
    if(museum){
        for(int arc=0;arc<40;arc++){
            auto at=[&](int i){return V((r+.26f)*cosf(i*pi/40),-.082f,spring+(r+.26f)*sinf(i*pi/40));};
            m.beam(at(arc),at(arc+1),.281f,.481f,wall,north);
        }
        V center{0,.645f,spring+2.f};
        m.ring(center,north,2.202f,.148f,mat(0xedece3,Enamel),92,12);
        m.ring(center+north*.162f,north,2.247f,.142f,ink,92,9);
        for(int d:{-1,1})m.pipe(center+east*(d*1.37f)+up*1.6f,{d*1.37f,.64f,spring+r},.023f,ink);
        for(int d:{-1,1}){
            m.block({d*(r+1.432f),-.1f,spring+.511f},{.457f,.237f,3.196f},ink);
            m.block({d*(r+1.432f),-.237f,spring+.511f},{.264f,.06f,2.831f},cream);
        }
    }
}

void pierBuilding(World &world,const Pier &pier){
    Mesh &m=world.set();
    Seed s(69315+pier.number);
    auto frame=m.place(frontage(pier.station,pier.setback));
    float width=pier.number==35?22.5f:pier.number==15?19.96f:17.67f;
    Mat wall=tint(pier.number==3?mat(0xe2d2b8,Limewash):chalk,s.range(.916f,1.037f));
    shed(m,pier);
    wings(world,pier,width,wall,s);
    portal(m,pier,width,wall);
    for(int d:{-1,1}){
        if(pier.number==35||pier.number==29||pier.number==31)continue;
        V top{d*(width*.5f-1.19f),-.546f,8.71f};
        for(float z:{0.f,-3.18f})m.pipe(top+up*z,top+up*z-north*1.426f,.041f,iron);
        Mat banner=mat(pier.number==15?0x187a81:pier.number==3?0x1a5484:0x304859,Fabric);
        m.block(top-V(0,.78f,1.59f),{.027f,1.392f,3.141f},banner);
        for(int side:{-1,1}){
            V x=top+V(.016f*side,-.799f,-1.59f);
            string line=pier.number==15?"EXPLORATORIUM":pier.number==3?"CITY CRUISES":"PIER "+std::to_string(pier.number);
            lettering(m,x,up*side,north,line,.204f,cream,1.41f,.778f,2.844f);
        }
        for(int j=0;j<3;j++)bollard(m,{d*(3.16f+j*1.427f),-.862f,0},iron,.854f);
    }
}

void fishingPier(World &world){
    Mesh &m=world.set();
    Frame f=frontage(pier7,18.55f);
    auto frame=m.place(f);
    const float len=256.744f;
    finger(m,6.08f,len);
    for(int j=0;j<1283;j++){
        float y=.2f*j;
        m.block({0,y,.016f},{5.93f,.193f,.067f},tint(mat(0xa38059,Plank),.86f+.24f*random01(j+3489)));
    }
    U seat=world.create(),post=world.create();
    bench(world.parts[seat],{},2.36f);
    promenadeLight(world.parts[post],{},false);
    for(int d:{-1,1}){
        waterfrontRail(m,{d*2.927f,0,.038f},{d*2.927f,len,.038f},true);
        for(int j=0;j<17;j++){
            Frame station=f.local(spin({d*2.568f,1.026f+j*15.297f,.04f},-pi*.5f*d));
            world.use(post,station.local(scaled({},V(.69f))));
            world.use(seat,station.local(Frame({4.39f,-.324f,0})));
            world.use(seat,station.local(Frame({7.02f,-.324f,0})));
        }
        for(int j=0;j<3;j++){
            Frame seatFrame=frontage(pier7+d*(7.11f+j*4.21f),16.81f).local(spin({},pi));
            world.use(seat,seatFrame);
        }
    }
    auto toilet=m.place(Frame({-19.064f,-4.317f,0}));
    m.lathe({},{{1.139f,0},{1.153f,.22f},{1.087f,.28f},{1.087f,2.39f},
                {1.18f,2.456f},{1.204f,2.626f},{.91f,2.717f},{.05f,2.826f}},green,32);
    m.ring(up*2.61f,up,1.19f,.044f,brass,40);
    for(int i=1;i<15;i++){
        V p=bearing(tau*i/16)*1.089f;
        m.pipe(p+up*.246f,p+up*2.421f,.029f,green);
    }
    m.block({.217f,-1.171f,1.23f},{.118f,.083f,.38f},steel);
    m.bevel({0,-1.083f,1.211f},{.92f,.135f,2.229f},.031f,iron);
    lettering(m,{0,-1.19f,2.346f},east,up,"TOILET",.141f,cream);
}

void buckyball(Mesh &m){
    // Connect the vertices of the nested icosahedra along the truncated
    // edges. Each illuminated tube has its own dark joining ferrule.
    auto pose=m.place(frontage(2224.3f,27.11f));
    m.pipe({},up*.733f,2.135f,iron,32);
    float golden=1.618034f;
    vector<V> points;
    for(int d:{-1,1})for(int e:{-1,1}){
        points.emplace_back(d*golden,e,0);
        points.emplace_back(0,d*golden,e);
        points.emplace_back(e,0,d*golden);
    }
    for(float size:{1.126f,2.188f}){
        auto node=[&](V a,V b){return mix(a,b,1.f/3)*size+up*4.073f;};
        for(V a:points)for(V b:points){
            if(abs(length2(a-b)-4)>.001f)continue;
            V p=node(a,b);
            auto tube=[&](V end){
                m.pipe(p,end,.057f,iron);
                m.pipe(p,end,.063f,mat(0x8bb9bb,Enamel),8);
            };
            if(a.x+3*a.y+7*a.z<b.x+3*b.y+7*b.z)tube(node(b,a));
            m.ball(p,.104f,ink,8);
            for(V c:points)if(abs(length2(c-a)-4)<.001f&&abs(length2(b-c)-4)<.001f
                    &&b.x+3*b.y+7*b.z<c.x+3*c.y+7*c.z)tube(node(a,c));
        }
    }
}

void information(Mesh &m,float station,const string &text,Mat color){
    auto frame=m.place(roadFrame(station).local(spin({1.16f,0,quay},-.07f)));
    m.pipe({},up*2.37f,.184f,navy);
    for(int i=0;i<4;i++)m.pipe(up*(i*.56f),up*(i*.56f+.271f),.188f,cream);
    m.pipe(up*2.36f,up*2.74f,.229f,color);
    lettering(m,{0,-.233f,2.55f},east,up,"P",.233f,cream);
    m.bevel({0,0,1.44f},{.531f,.436f,.772f},.053f,steel);
    m.block({0,-.22f,1.571f},{.411f,.04f,.269f},ink);
    lettering(m,{0,-.246f,1.577f},east,up,text,.064f,cream);
}

}
void northPiers(World &world){
    Mesh &m=world.set();
    for(auto pier:rows) {
        pierBuilding(world,pier);
        information(m,pier.station-13.4f,"PARK",navy);
    }
    fishingPier(world);
    buckyball(m);
    pierTwentyThree(world);
    cruisePark(world);
    alcatrazLanding(world);
    pierMarket(world);
    marinaSlips(world);
    fishermansWharf(world);
}

void streamers(Mesh &m,const Params &p,float t){
    if(p.t>465)midwayFlags(m,t);
    if(p.t>526)turnWheel(m,t);
    for(auto pier:rows){
        V top=frontage(pier.station,pier.setback).point({0,.674f,pier.height+9.51f});
        if(length(p.open.pos-top)>408)continue;
        auto silk=[&](float u,float v){
            float wave=sinf(u*11.3f-t*5.16f+pier.number)+.32f*sinf(24.11f*u-10.16f*t+v*3);
            return top+V(2.91f*u,.542f*u+.29f*sqrtf(u)*wave,-1.72f*v-u*.25f+.109f*u*wave);
        };
        for(int j=0;j<13;j++){
            Mat cloth=mat(j%2?0xede7d9:0xb33327,Fabric);
            m.patch(23,1,cloth,[&](float u,float v){return silk(u,(j+v)/13);});
        }
        m.patch(11,6,mat(0x263e61,Fabric),[&](float u,float v){return silk(.425f*u,v*7/13)-north*.018f;});
    }
}
}
