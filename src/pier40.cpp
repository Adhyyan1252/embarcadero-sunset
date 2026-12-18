#include "pier40.hpp"
#include "vehicles.hpp"

namespace {
using namespace wharf;
using namespace pier40;
const Mat navy=mat(0x243555,Enamel),white=mat(0xe6e3d7,Enamel),slate=mat(0x384348,CarTrim);
const Mat steel=mat(0x89939a,Galvanized),polished=mat(0xb4b7b4,Metal),rubber=mat(0x242327,Rubber);
const Mat orange=mat(0xdf5826,Enamel),powder=mat(0x28498a,MarinePaint),timber=mat(0x825037,WeatheredBench);
const Mat cement=mat(0xb2a895,Aggregate),earth=mat(0x493426,Earth),sand=mat(0xbca47a,Stucco);
const Mat cream=mat(0xe4dfc8,Letter),ink=mat(0x1e2833,Letter),yellow=mat(0xf3be44,Enamel);

// Follow a row of cast concrete edging from the promenade out to the
// marina. Both margins follow the tangents to keep the width consistent.
void trailBand(Mesh &m,V a,V bend,V b,float width,int panels){
    Mat cement=mat(0xa99c88,Aggregate),seam=mat(0x736b5e,Aggregate);
    auto edge=[&](float t,int side){
        V tangent=mix(bend-a,b-bend,t);
        return bezier(a,bend,b,t)+unit(cross(up,tangent))*(side*width*.5f);
    };
    for(int i=0;i<panels;i++){
        float u=i/float(panels),v=(i+1)/float(panels);
        float gap=.011f/length(bezier(a,bend,b,v)-bezier(a,bend,b,u));
        float cut=v-(v-u)*gap;
        Mat face=tint(cement,.994f+.044f*sinf(i*2.276f));
        m.face(edge(u,-1),edge(cut,-1),edge(cut,1),edge(u,1),face);
        m.face(edge(cut,-1),edge(v,-1),edge(v,1),edge(cut,1),seam);
    }
}

void planter(Mesh &m,V p,Seed &s);

void forecourt(Mesh &m) {
    Mat block=mat(0x8b7f6b,ApronPaver),drive=mat(0x786e5e,ApronPaver);
    Mat border=mat(0xa89982,Aggregate),seam=mat(0x716557,Aggregate);
    // The paved fork is flush with the promenade. A pair of pale strips
    // cross the pier driveway and continue diagonally down the Bay Trail.
    m.polygon({{5.19f,grassStart,quay-1.3f},{seaEdge(grassStart),grassStart,quay-1.3f},
               {26.31f,-239.09f,quay-1.3f},{20.681f,-229.741f,quay-1.3f},
               {5.19f,-229.741f,quay-1.3f}},up*1.308f,cement,block);
    // The Bay Trail starts at the fork. The sloping paver bed south of
    // this joint is part of the continuous lawn and marina cross section.
    constexpr float fork=-241.501f;
    m.plane({5.221f,(grassStart+fork)*.5f,apron+.001f},east*.681f,north*(fork-grassStart),border);
    m.plane({2.73f,-242.38f,apron+.001f},east*4.33f,north*.597f,border);
    // The service lane slopes up to the lot. Use the same two axes
    // for the border joints, flower tubs and guards beside the landing.
    V a{5.57f,-243.294f,apron+.0012f},b{33.19f,-255.413f,apron+.022f};
    V forward=unit(b-a);
    V side=unit(cross(up,forward));
    constexpr float half=3.717f;
    m.face(a+side*half,a-side*half,b-side*half,b+side*half,drive);
    Mat edge=mat(0xd1c9b8,Aggregate);
    Seed seed(39826);
    for(int d:{-1,1}){
        V strip=side*(d*half)+up*.0028f;
        int panels=21;
        for(int j=0;j<panels;j++){
            V first=mix(a,b,j/float(panels))+strip;
            V last=mix(a,b,(j+1.f)/panels)+strip;
            m.beam(first,last-forward*.012f,.652f,.004f,tint(edge,seed.range(.871f,1.132f)));
            m.beam(last-forward*.012f,last,.652f,.0035f,seam);
            if((j+2*d+1)%4==0){
                for(int k:{-1,1}){
                    V plug=first+forward*.198f+side*(.092f*k);
                    m.pipe(plug,plug+up*.003f,.047f,slate,12);
                    m.pipe(plug+up*.003f,plug+up*.004f,.039f,tint(cement,.712f),12);
                }
            }
        }
        float start=d>0 ? 17.14f : 7.147f;
        for(float s=start;s<length(b-a)-.65f;s+=seed.range(3.238f,4.146f)){
            V foot=a+strip+forward*s+side*seed.around(.052f);
            planter(m,foot+up*.002f,seed);
        }
    }
    for(auto [p,q]:vector<pair<V,V>>{
        {{5.16f,-231.71f,0},{23.42f,-240.36f,0}},
        {{5.3f,-237.12f,0},{20.61f,-229.8f,0}},
        {{5.2f,-255.25f,0},{19.9f,-255.08f,0}},
        {{5.2f,-265.93f,0},{16.62f,-271.49f,0}},
        {{5.18f,-279.981f,0},{16.052f,-275.414f,0}},
        {{14.586f,-280.41f,0},{20.354f,-286.433f,0}},
        {{5.19f,grassStart+.61f,0},{lawnEdge(grassStart)+.207f,grassStart,0}},
        {{5.2f,-253.f,0},{13.46f,-262.41f,0}}}) {
        V side=unit(cross(up,q-p))*.217f;
        V start=p.y==grassStart?east*.235f:side;
        V z=up*(apron+(p.y<-260.f?.0016f:.009f));
        int cuts=ceilf(length(q-p)/1.23f);
        for(int i=0;i<cuts;i++){
            V u=mix(p,q,i/float(cuts))+z,v=mix(p,q,(i+1.f)/cuts)+z;
            V gap=unit(v-u)*.012f;
            V left=i?side:start;
            Mat panel=tint(border,1.f+.061f*sinf(i*1.92f+p.y*.719f));
            m.face(u-left,v-gap-side,v-gap+side,u+left,panel);
            m.face(v-gap-side,v-side,v+side,v+side-gap,seam);
        }
    }
    float stone=apron+.0033f;
    V join{lawnEdge(grassStart)+4.4f,grassStart,stone};
    float turn=4.12f;
    V control=join+V(-turn*(lawnEdge(grassStart-.01f)-lawnEdge(grassStart))*100,turn,0);
    // The last control point sets the same direction as the edge of
    // South Beach Park. The following section continues around the lawn.
    control.x=max(control.x,5.21f);
    trailBand(m,{5.19f,-273.19f,stone},control,join,.412f,13);
    trailBand(m,{5.19f,-281.51f,stone-.0009f},{5.2f,-284.35f,stone-.0009f},
              {lawnEdge(grassStart)+.19f,grassStart,stone-.0009f},.336f,5);
    for(int i=0;i<3;i++){
        V p{16.981f-2.17f*i,-261.31f+.864f*i,apron};
        m.lathe(p,{{.93f,.002f},{.966f,.016f},{.966f,.379f},{.939f,.416f},{0,.416f}},cement,42);
        m.lathe(p,{{.932f,.411f},{.924f,.426f},{0,.426f}},tint(cement,1.141f),42);
    }
    for(int i=0;i<8;i++){
        V p{8.671f+1.563f*i,-237.762f-.278f*i,apron};
        if(i==2 || i==5)continue;
        m.cone(p,p+up*.889f,.107f,.088f,steel);
        m.pipe(p+up*.798f,p+up*.827f,.096f,yellow);
        m.pipe(p+up*.617f,p+up*.645f,.109f,yellow);
        m.oval(p+up*.86f,{.091f,.091f,.067f},slate);
    }
    for(int i=0;i<5;i++){
        V p{18.76f+.37f*i,-233.55f,apron};
        m.bend(p,p+up*1.086f,p+up*1.086f-north*.4f,.029f,steel,8);
        m.bend(p-north*.8f,p+up*1.086f-north*.8f,p+up*1.086f-north*.4f,.029f,steel,8);
    }
}

void accessCover(Mesh &m,V center) {
    auto local=m.place(spin(center,.212f));
    const Mat foundry=mat(0x776352,WearPlate);
    const Mat iron=mat(0x403932,CarTrim);
    m.pipe(-up*.014f,up*.004f,.373f,iron,60);
    m.ring(up*.002f,up,.353f,.017f,foundry,64,7);
    m.pipe({},up*.007f,.329f,foundry,64);
    m.ring(up*.008f,up,.309f,.006f,iron,48,5);
    for(int j=0;j<4;j++){
        int count=14+4*j;
        float radius=.136f+j*.044f;
        for(int i=0;i<count;i++){
            auto dimple=m.place(spin(up*.009f,(i+.5f*(j%2))*tau/count));
            V p=east*radius;
            m.plane(p,east*.026f,north*.046f,iron);
            m.block(p-east*.016f+up*.001f,{.008f,.049f,.003f},steel);
            m.block(p+north*.026f+up*.001f,{.028f,.008f,.003f},steel);
        }
    }
    m.ring(up*.008f,up,.105f,.007f,steel,32,5);
    lettering(m,up*.012f,east,north,"SF",.095f,iron,1.641f);
    for(float d:{-1.f,1.f})m.pipe({d*.29f,0,.008f},{d*.29f,0,.013f},.017f,rubber,10);
}

void planter(Mesh &m,V p,Seed &s){
    Mat glaze=mat(0xbeb9aa,Planter);
    m.lathe(p,{{.292f,0},{.368f,.076f},{.428f,.372f},{.419f,.482f},{.371f,.524f},
               {.343f,.508f},{.333f,.433f},{0,.431f}},glaze,23,true);
    m.pipe(p+up*.436f,p+up*.453f,.34f,earth,20);
    for(int j=0;j<71;j++){
        V d=s.circle();
        V q=p+d*s.range(.043f,.39f)+up*s.range(.471f,.697f);
        V l=cross(d,up)*s.range(.012f,.057f);
        V tip=q+d*.126f-up*.083f;
        Mat green=mat(s.choose<U>({0x5a822e,0x426026,0x8c912d}),Foliage);
        m.face(q-d*.146f-up*.064f,q+l,tip,q-l,green);
        if(j%3==0){
            V bud=q+up*.041f;
            Mat flower=mat(s.chance(.7f)?0xf9cc30:0xed7929,Foliage);
            m.oval(bud,{.044f,.047f,.026f},flower,6,3);
        }
    }
}

// Vented utility cabinets at the end of the rail facing the north slip.
void serviceLanding(Mesh &m){
    auto site=m.place(spin({16.72f,-239.331f,apron},-.362f));
    Mat zinc=mat(0xb4b4ab,Galvanized), grille=mat(0x454b4c,CarTrim);
    Mat enamel=mat(0xcfcbc1,Enamel);
    m.bevel(up*.086f,{4.612f,1.931f,.176f},.039f,cement);
    for(int i=0;i<3;i++){
        V base{-1.456f+1.456f*i,0,.175f};
        float h=i==1?1.429f:1.214f;
        V c=base+up*(h*.5f);
        m.bevel(c,{1.392f,1.54f,h},.026f,enamel);
        m.bevel(base+up*h,{1.456f,1.628f,.063f},.015f,zinc);
        for(int d:{-1,1}){
            V latch=c+V(.327f*d,-.781f,0);
            m.bevel(latch,{.637f,.026f,h-.089f},.011f,zinc);
            m.block(latch+V(-d*.276f,-.023f,.028f),{.031f,.036f,.161f},grille);
            for(int j=0;j<6;j++)
                m.block(latch+V(0,-.017f,.176f+.054f*j),{.467f,.018f,.024f},slate);
            m.block(latch+V(0,-.023f,-.211f),{.184f,.016f,.124f},cream);
            m.block(latch+V(0,-.033f,-.174f),{.132f,.007f,.036f},orange);
        }
        if(i!=0) continue;
        V edge=c-east*.703f;
        m.block(edge,{.047f,1.42f,1.065f},grille);
        for(int k=-10;k<=10;k++){
            V a=edge-east*.051f+north*(.067f*k);
            m.beam(a-up*.553f,a+up*.539f,.018f,.126f,zinc,east);
        }
    }
    for(int i=0;i<10;i++){
        V p{-3.32f+1.065f*i,-1.823f,0};
        if(i>6)p.y+=.052f*(i-6);
        if(i==2||i==5||i==9){
            m.cone(p,p+up*.748f,.113f,.092f,slate);
            m.oval(p+up*.745f,{.093f,.093f,.074f},slate);
            m.pipe(p+up*.041f,p+up*.084f,.131f,steel);
        }else{
            m.pipe(p,p+up*1.131f,.065f,zinc);
            m.pipe(p,p+up*.073f,.111f,steel);
            for(int k=0;k<3;k++){
                V band=p+up*(.698f+k*.177f);
                m.pipe(band,band+up*.055f,.067f,yellow);
            }
            m.oval(p+up*1.134f,{.066f,.066f,.037f},steel);
        }
    }
}

void visitorSigns(Mesh &m){
    // Blue parking placard and the smaller hours board beside the pots.
    V post{24.487f,-244.135f,apron+.013f};
    m.pipe(post,post+up*3.094f,.052f,steel);
    m.pipe(post,post+up*.148f,.104f,cement);
    V c=post+up*2.814f;
    m.bevel(c,{.083f,.672f,.537f},.019f,cream);
    m.bevel(c-east*.043f,{.017f,.647f,.503f},.008f,powder);
    lettering(m,c-east*.054f+up*.044f,-north,up,"P",.267f,white,1.93f);
    lettering(m,c-east*.054f-up*.16f,-north,up,"VISITORS",.049f,white);
    auto frame=m.place(spin({15.832f,-253.678f,apron},-2.19f));
    Mat rim=mat(0x413d37,CarTrim);
    for(int d:{-1,1}){
        V p{.414f*d,0,0};
        m.bevel(p+up*.031f,{.079f,.724f,.061f},.013f,rim);
        m.beam(p,p+up*1.662f,.051f,.054f,rim);
        m.pipe(p+up*.102f,p+north*.278f+up*.043f,.012f,steel);
    }
    m.beam({-.413f,0,.37f},{.413f,0,.37f},.043f,.041f,rim);
    m.bevel(up*1.248f,{.916f,.119f,.893f},.016f,rim);
    m.block({0,-.062f,1.23f},{.824f,.017f,.227f},cream);
    for(int d:{-1,1}){
        V cap{.39f*d,-.06f,1.611f};
        m.pipe(cap,cap-north*.018f,.013f,steel);
    }
    lettering(m,{0,-.063f,1.51f},east,up,"PIER 40",.088f,white,1.645f);
    lettering(m,{0,-.074f,1.23f},east,up,"PARKING",.078f,ink);
    lettering(m,{0,-.063f,.985f},east,up,"PAY AT LOT",.056f,cream);
}

void loadingLot(Mesh &m){
    auto lot=m.place(spur());
    Mat surface=mat(0x979587,Bitumen),paint=mat(0xe6dfcb,Striping),glass=mat(0x344752,Office);
    float z=.021f;
    m.block({41.931f,0,z-.065f},{70.62f,38.26f,.13f},surface);
    // Loading is on the south side of the access drive, alongside the boats.
    motors::deliveryTruck(m,spin({24.456f,-6.416f,z},-1.963f),true);
    for(float x:{19.6f,51.3f}){
        V foot{x,17.83f,z};
        m.cone(foot,foot+up*8.021f,.104f,.061f,steel,9);
        m.pipe(foot,foot+up*.91f,.259f,cement);
        for(int d:{-1,1}){
            V head=foot+V(d*.422f,0,7.886f);
            m.beam(foot+up*7.722f,head,.068f,.056f,steel);
            m.bevel(head,{.459f,.738f,.177f},.032f,slate);
            m.bevel(head-up*.093f,{.408f,.724f,.046f},.018f,cream);
        }
    }
    for(int i=0;i<8;i++){
        V post{9.31f+1.932f*i,-18.79f,z};
        m.pipe(post,post+up*1.116f,.038f,steel,8);
        if(i==7)break;
        for(float h:{.124f,.648f,1.098f})
            m.pipe(post+up*h,post+east*1.932f+up*h,.035f,steel,8);
    }
    Seed s(853319);
    for(int row=0;row<3;row++){
        float y=14.716f-row*13.57f;
        for(int i=0;i<16;i++){
            float x=16.07f+i*2.799f;
            // The angled driveway enters between the two long strips of
            // parking. Leave the first bays open for turning vehicles.
            if(row==1 && i<5)continue;
            m.plane({x,y,z+.002f},east*.11f,north*5.51f,paint);
            if(i==15 ||s.chance(.273f))continue;
            V p{x+1.374f+s.around(.13f),y+s.around(.21f),z};
            auto space=m.place(spin(p,(s.chance(.497f)?pi:0)+s.around(.048f)));
            motors::Car v(s.next(),true);
            v.model(m,0,i<6);
        }
    }
    for(int k=0;k<5;k++){
        V p{13.7f+k*2.4f,5.5f,z+.004f};
        m.beam(p,p+V(2.11f,.931f,0),.114f,.003f,paint);
    }
    for(int row:{-1,1})for(int i=0;i<4;i++){
        float y=row>0?10.25f:-8.12f;
        V p{23.17f+i*9.69f,y,z+.003f};
        lettering(m,p,row*east,row*north,"VISITOR",.419f,tint(paint,.862f),1.436f,.71f);
    }
    // The warehouse is at the far end of a surface lot. Its upper glazed
    // lantern extends out above the wide loading entrance.
    auto wall=m.place(Frame({71.083f,.38f,0},-north,east,up));
    m.block({0,0,4.379f},{31.168f,.396f,8.758f},mat(0xb0a894,Stucco));
    m.block({0,-.294f,2.898f},{17.432f,.376f,5.795f},mat(0x231f19,Timber));
    for(int k=-1;k<=1;k++){
        float x=5.55f*k;
        m.block({x,-.494f,2.396f},{5.342f,.085f,4.782f},rubber);
        for(int i=-2;i<=2;i++)m.block({x+.941f*i,-.543f,2.419f},{.028f,.025f,4.726f},slate);
    }
    // Apron canopy, vertical mullions and access lights.
    m.bevel({0,-1.113f,5.98f},{21.072f,1.944f,.269f},.041f,steel);
    for(int i=-3;i<=3;i++){
        V strut{2.79f*i,-1.929f,5.832f};
        m.beam(strut,strut+north*1.643f-up*.612f,.094f,.094f,slate);
        m.block(strut+up*.194f,{.078f,.311f,.227f},white);
    }
    m.bevel({0,-.71f,8.34f},{10.23f,1.341f,3.488f},.171f,slate);
    for(int i=-7;i<=7;i++)m.block({i*.669f,-1.411f,8.379f},{.617f,.074f,2.951f},glass);
    lettering(m,{0,-1.496f,8.21f},east,up,"40",1.616f,cream,1.69f,1.156f);
    for(int d:{-1,1}){
        m.bevel({d*11.91f,-.306f,4.827f},{4.894f,.246f,1.607f},.029f,d>0?navy:orange);
        lettering(m,{d*11.91f,-.442f,4.818f},east,up,d>0?"HARBOR":"MARINE",.48f,white);
    }
}

void bikeHut(Mesh &m){
    auto pad=m.place(spin({28.494f,-246.116f,quay+.021f},-.194f));
    auto kiosk=m.place(scaled({},{1.224f,.616f,.915f}));
    m.block(up*1.43f,{3.012f,4.279f,2.847f},sand);
    for(int d:{-1,1}){
        V p{1.51f*d,0,0};
        for(int i=0;i<13;i++)m.block(p+up*(.156f+.216f*i),{.042f,4.296f,.033f},tint(sand,.722f));
        for(int e:{-1,1})m.block(p+north*(e*2.13f)+up*1.437f,{.173f,.159f,2.887f},navy);
    }
    m.beam({-2.23f,0,2.872f},{2.226f,0,3.31f},5.022f,.123f,slate);
    for(int j=-2;j<=2;j++)m.beam({-2.016f,j*.937f,2.726f},{2.04f,j*.937f,3.133f},.127f,.174f,steel);
    V transmitter{.018f,1.477f,3.236f};
    m.pipe(transmitter-up*.235f,transmitter+up*.587f,.051f,steel);
    m.oval(transmitter+up*.488f,{.114f,.412f,.324f},mat(0xc3c6c6,MarinePaint),14);
    m.beam(transmitter-up*.036f,transmitter-east*.629f+up*.413f,.033f,.032f,slate);
    m.ball(transmitter-east*.629f+up*.413f,.079f,white,9);
    for(int d:{-1,1}){
        V c{0,d*2.166f,1.614f};
        m.bevel(c,{2.869f,.063f,2.377f},.014f,navy);
        m.bevel(c+north*(d*.037f),{2.683f,.049f,2.21f},.016f,mat(0x3c423f,Office));
        for(int i=-3;i<=3;i++)m.block(c+V(i*.393f,.077f*d,0),{.033f,.051f,2.21f},steel);
        m.beam({-1.386f,d*2.604f,2.651f},{1.3f,d*2.604f,2.957f},1.214f,.098f,navy);
        m.bevel(c+V(0,.191f*d,-.557f),{2.839f,.526f,.097f},.015f,timber);
    }
    for(int i=0;i<7;i++)
        m.block({-1.554f,0,.074f+.084f*i},{.061f,4.225f,.065f},timber);
    // Painted board, restrained lettering and the little frame bicycle
    // over the roof-side edge. Local north points left on this face.
    m.bevel({-1.58f,0,1.611f},{.097f,3.93f,1.884f},.027f,navy);
    m.block({-1.64f,0,1.612f},{.048f,3.831f,1.793f},mat(0xd3b777,PaintedSiding));
    lettering(m,{-1.681f,0,2.135f},-north,up,"BIKE HUT",.172f,navy,1.71f,1.597f);
    lettering(m,{-1.681f,0,1.745f},-north,up,"RENTALS",.168f,ink,1.34f,1.41f);
    lettering(m,{-1.681f,0,1.42f},-north,up,"SALES",.158f,ink,1.37f,1.41f);
    lettering(m,{-1.681f,0,1.097f},-north,up,"REPAIRS",.162f,ink,1.4f,1.41f);
    m.block({-1.669f,0,2.597f},{.461f,4.354f,.092f},slate);
    m.bevel({-1.702f,.104f,.797f},{.027f,1.516f,.071f},.004f,cream);
    V center{-1.761f,0,2.579f};
    for(int d:{-1,1}){
        V hub=center+north*(d*.507f);
        m.oval(hub,{.04f,.338f,.227f},cream,18,6);
        m.ring(hub-east*.02f,east,.314f,.037f,navy,26);
        m.pipe(hub-east*.049f,center-east*.05f+up*.169f,.033f,navy);
        m.pipe(hub-east*.049f,center-east*.05f-up*.04f,.029f,navy);
    }
    m.pipe(center-up*.056f,center+up*.285f,.047f,navy);
    m.pipe(center+north*.396f,center+north*.486f+up*.356f,.044f,navy);
    m.pipe(center+north*.486f+up*.356f,center+north*.142f+up*.321f,.04f,navy);
}

void dockPlumbing(Mesh &m) {
    auto site=m.place(spin({18.434f,-263.518f,apron},.358f));
    Mat red=mat(0xb02e31,MarinePaint);
    for(int d:{-1,1}){
        V p{0,.648f*d,0};
        m.pipe(p,p+up*1.162f,.093f,red,16);
        m.bend(p+up*1.162f,p+up*1.353f,p+up*1.353f-north*(.22f*d),.096f,red,10,12);
        for(float h:{.062f,.539f,.897f,1.031f}){
            V flange=p+up*h;
            m.pipe(flange,flange+up*.048f,.139f,red,16);
            for(int k=0;k<9;k++) {
                V bolt=flange+bearing(k*tau/9)*.119f;
                m.pipe(bolt-up*.009f,bolt+up*.057f,.012f,steel,6);
            }
        }
        V stem=p+up*.759f;
        m.pipe(stem,stem-east*.326f,.061f,red,12);
        m.ring(stem-east*.331f,east,.149f,.022f,red);
        for(int i=0;i<4;i++)
            m.pipe(stem-east*.331f,stem-east*.331f+V(0,.148f*cosf(i*pi/2),.148f*sinf(i*pi/2)),.012f,red,6);
        for(float x:{-.563f,.558f}){
            V guard{x,.952f*d,0};
            m.pipe(guard,guard+up*.916f,.074f,yellow,12);
            m.oval(guard+up*.916f,{.074f,.074f,.052f},yellow,10,5);
        }
    }
    m.pipe({0,-.438f,1.353f},{0,.438f,1.353f},.094f,red,12);
    m.pipe(up*1.353f,up*1.683f,.067f,red);
    m.pipe(up*1.671f,up*1.729f,.153f,red);
}

void kayakRack(Mesh &m) {
    auto storage=m.place(spin({26.213f,-267.07f,quay+.021f},.043f));
    Seed s(8712);
    for(int i=0;i<4;i++){
        V p{0,4.337f-i*2.89f,0};
        for(int d:{-1,1}){
            m.block(p+V(d*.527f,0,1.212f),{.097f,.102f,2.423f},steel);
            for(int j=0;j<4;j++)
                m.beam(p+V(0,0,.231f+.578f*j),p+V(d*1.28f,0,.266f+.578f*j),.084f,.061f,timber);
        }
    }
    for(int k=0;k<2;k++)for(int j=0;j<4;j++){
        V p{-.941f,(k-.5f)*4.478f,.442f+j*.572f};
        auto cradle=m.place(spin(p,s.around(.044f)));
        Mat hull=s.choose<Mat>({yellow,orange,powder,white,mat(0x3e8174,MarinePaint)});
        m.oval({},{.399f,2.13f,.186f},hull,26,8,1.253f);
        m.oval({0,.05f,.129f},{.274f,.608f,.081f},slate,20);
    }
    for(int i=0;i<14;i++)m.block({1.22f,0,.143f+i*.168f},{.063f,9.677f,.138f},tint(timber,s.range(.82f,1.37f)));
    for(int d:{-1,1}) {
        m.block({1.217f,d*4.828f,1.248f},{.131f,.178f,2.583f},steel);
        m.block({1.217f,d*4.828f,1.994f},{.231f,.175f,.217f},orange);
    }
}

// Small boat hoist on the outer apron behind the paddle racks.
void launchHoist(Mesh &m) {
    auto deck=m.place(spin({29.308f,-266.472f,quay+.021f},-2.001f));
    Mat enamel=mat(0xc1bdb1,MarinePaint),dark=mat(0x414341,CarTrim);
    m.bevel(up*.132f,{1.147f,1.187f,.264f},.032f,cement);
    m.pipe(up*.259f,up*.329f,.433f,steel,22);
    m.pipe(up*.328f,up*5.669f,.241f,enamel,18);
    for(float z:{.354f,4.417f,5.346f})
        m.pipe(up*z,up*(z+.127f),.304f,steel,19);
    m.bevel({2.313f,0,5.557f},{5.747f,.396f,.524f},.022f,enamel);
    m.beam({0,0,4.376f},{1.314f,0,5.411f},.262f,.189f,enamel);
    for(int i=0;i<7;++i){
        V bulb{i*.71f+.372f,0,5.552f};
        m.pipe(bulb-north*.204f,bulb+north*.204f,.039f,steel,7);
    }
    m.bevel({4.48f,0,5.119f},{.681f,.487f,.394f},.055f,dark);
    for(int d:{-1,1}){
        m.pipe({4.48f,d*.107f,5.019f},{4.48f,d*.039f,4.146f},.016f,steel);
        m.block({4.48f,d*.174f,4.964f},{.173f,.067f,.317f},yellow);
    }
    m.ring({4.48f,0,4.084f},north,.107f,.029f,orange,12,6);
    for(int d:{-1,1}) {
        m.beam({-.523f,d*.179f,5.338f},{5.172f,d*.179f,5.338f},.101f,.046f,steel);
        for(int k=0;k<5;k++){
            float x=.84f*k+.08f;
            m.bend({x,d*.207f,5.407f},{x+.42f,d*.218f,5.048f},
                   {x+.84f,d*.207f,5.407f},.009f,dark,8,4);
        }
        V plate{2.152f,d*.202f,5.551f};
        m.block(plate,{1.478f,.014f,.319f},mat(0x94816b,MarinePaint));
        lettering(m,plate+north*(d*.012f),-d*east,up,"PIER 40",.156f,dark);
    }
}

// Blue perforated steel picnic tables line the short apron between the
// south end of the cafe and the first gated ramp down to the slips.
void bluePicnic(Mesh &m,V p){
    auto table=m.place(spin(p,-1.4593f));
    Mat enamel=mat(0x1b4a93,Enamel);
    Mat frame=mat(0x273446,Enamel);
    for(int i:{-1,1}){
        float x=.899f*i;
        for(int d:{-1,1}){
            V foot{x,.544f*d,.044f};
            V seat{x,.741f*d,.443f};
            m.bend(foot,{x,.741f*d,.028f},seat,.027f,frame,9);
            m.pipe(foot,{x,0,.044f},.029f,frame);
            m.pipe(foot,{x,.242f*d,.711f},.029f,frame);
            m.beam({x,0,.711f},{x,.38f*d,.711f},.059f,.039f,frame);
            m.beam(seat+east*.059f,seat-east*.059f,.249f,.027f,frame);
            m.pipe({x,.208f*d,.034f},{x,.208f*d,.073f},.051f,steel,8);
        }
    }
    for(int d=-1;d<=1;d++){
        V mid{0,.741f*d,d?.473f:.755f};
        float w=d?.308f:.776f;
        for(int k:{-1,1}) {
            m.bevel(mid+north*(w*k*.5f),{2.453f,.026f,.051f},.009f,enamel);
            m.bevel(mid+east*(1.215f*k),{.028f,w,.05f},.009f,enamel);
        }
        for(int i=-73;i<=73;i++)
            m.block(mid+V(i*.01637f,0,.013f),{.011f,w,.021f},enamel);
        for(float t=-w*.49f;t<w*.5f;t+=.019f)
            m.block(mid+V(0,t,.003f),{2.407f,.013f,.021f},enamel);
    }
}

void trailFurniture(Mesh &m) {
    for(float y:{-295.27f,-299.208f,-303.4f,-307.38f,-311.49f})
        bluePicnic(m,dockEdge(y)-east*1.682f+up*.0091f);
    for(int i=0;i<9;i++){
        float y=-312.94f-i*12.452f;
        V p{lawnEdge(y)+.53f,y,apron+.011f};
        auto standard=m.place(spin(p,.093f));
        m.lathe({},{{.181f,0},{.18f,.089f},{.114f,.139f},{.091f,.211f},
                    {.059f,.284f},{.056f,3.821f},{.038f,3.883f},{0,3.883f}},polished,13,true);
        for(int row=0;row<4;row++){
            V head=up*(3.178f+.172f*row);
            m.pipe(head-east*.241f,head+east*.241f,.022f,steel,8);
            for(int side:{-1,1}){
                auto hood=m.place(Frame(head+east*(.167f*side)));
                m.cone(-up*.056f,up*.008f,.086f,.085f,mat(0xecdbb2,Glass),10);
                m.cone({},up*.041f,.114f,.056f,mat(0x915338,MarinePaint),10);
                m.pipe(-up*.069f,-up*.056f,.089f,steel,9);
            }
        }
        if(i%3==0){
            m.bevel(up*2.361f,{.61f,.064f,.626f},.016f,navy);
            m.ring({0,.038f,2.421f},north,.142f,.022f,white,18);
            lettering(m,{0,.046f,2.147f},-east,up,"HARBOR",.068f,white);
        }
        if(i==0){
            m.bevel({-.522f,0,.223f},{1.749f,.785f,.421f},.046f,cement);
            for(int j=0;j<3;j++){
                V foot{-1.874f,.511f*j,0};
                m.bend(foot,foot+up*.938f,foot+up*.938f-east*.297f,.03f,steel,10);
                m.bend(foot-east*.594f,foot+up*.938f-east*.594f,foot+up*.938f-east*.297f,.03f,steel,10);
            }
        }
    }
}

// Information pylon set upright at the pedestrian fork.
void guide(Mesh &m){
    auto frame=m.place(spin({10.824f,-252.86f,apron},-2.367f));
    m.bevel(up*.045f,{1.027f,.317f,.083f},.017f,steel);
    m.bevel(up*1.282f,{.816f,.149f,2.527f},.021f,orange);
    for(int side:{-1,1}){
        auto face=m.place(spin({0,0,0},side<0?0:pi));
        m.block({.015f,-.078f,1.221f},{.765f,.014f,2.392f},navy);
        lettering(m,{-.165f,-.089f,2.293f},east,up,"PIER 40",.072f,white,1.917f,.728f);
        for(int j=0;j<4;j++){
            float z=2.12f-.139f*j;
            const char *name[]={"HARBOR OFFICE","BIKE RENTALS","WATER TAXI","JAVA HOUSE"};
            lettering(m,{-.057f,-.089f,z},east,up,name[j],.036f,cream,1.578f);
            m.plane({0,-.0893f,z-.067f},east*.653f,up*.0027f,steel);
            m.pipe({-.306f,-.086f,z},{-.306f,-.093f,z},.016f,orange,6);
        }
        m.plane({.013f,-.09f,1.018f},east*.737f,up*1.041f,mat(0x517888,Letter));
        m.face({-.358f,-.091f,.725f},{.381f,-.091f,1.176f},{.381f,-.091f,1.536f},
               {-.358f,-.091f,1.536f},mat(0xa3a08c,Letter));
        for(int k=0;k<5;k++){
            V p{-.313f+.139f*k,-.092f,.753f+.084f*k};
            m.beam(p-up*.116f,p+up*.41f,.012f,.002f,navy,north);
        }
        lettering(m,{0,-.09f,.342f},east,up,"SOUTH BEACH HARBOR",.034f,cream);
    }
}
}
void pierForty(World &world){
    Mesh &m=world.set();
    forecourt(m);
    accessCover(m,{10.814f,-278.043f,apron-.003f});
    // Small recessed water meter and cast lid just outside the counter.
    V meter{12.364f,-276.301f,apron};
    auto surround=spin(meter,-.396f);
    {
        auto local=m.place(surround);
        m.bevel({0,0,-.013f},{.441f,.431f,.034f},.004f,cement);
        m.bevel({0,0,.005f},{.211f,.252f,.01f},.003f,slate);
        m.bevel({0,0,.009f},{.189f,.231f,.012f},.003f,polished);
        m.pipe(up*.012f,up*.017f,.049f,steel);
        lettering(m,{0,-.082f,.016f},east,north,"WATER",.026f,slate);
    }
    accessCover(m,{8.753f,-264.759f,apron+.007f});
    accessCover(m,{15.839f,-250.217f,apron+.017f});
    trailFurniture(m);
    loadingLot(m);
    bikeHut(m);
    serviceLanding(m);
    visitorSigns(m);
    kayakRack(m);
    dockPlumbing(m);
    launchHoist(m);
    guide(m);
}
