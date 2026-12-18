#include "vehicles.hpp"

namespace {
using namespace wharf;
using motors::Car;
struct Passing {
    U id;
    int lane;
    float when,speed;

    int direction() const { return lane<2?1:-1; }
    float travel(float t) const {
        float dt=t-when;
        return speed*dt+.917f*sinf(.571f*dt)+.364f*sinf(1.27f*dt);
    }
    bool onStreet(float t) const {
        float s=station(t);
        return s>=-827 && s<=(lane%2==0?quayEnd-9:powell-13);
    }
    float offset(float t) const {
        float amount=smooth(powell-13,powell+48,station(t));
        float center=mix(lanePositions[lane],lane==0?-1.962f:-5.715f,amount);
        return center+.13f*sinf(.666f*t+.035f*id)+.044f*sinf(1.16f*t+.23f*id);
    }
    float station(float t) const {return -69.f+direction()*travel(t);}
};

vector<Passing> schedule(){
    vector<Passing> cars;
    Seed s(40636);
    constexpr float speeds[]={9.577f,10.971f,10.19f,8.415f};
    // When each axle pair passes the street lamp south of the wharf.
    const vector<float> arrivals[]={
        {12.16f,14.82f,17.16f,28.87f,34.13f,36.72f,38.81f,43.71f,47.43f,49.61f,53.99f,58.43f,61.89f},
        {11.89f,14.17f,17.93f,27.95f,34.72f,36.84f,40.04f,44.86f,50.44f,55.25f,60.99f},
        {17.51f,20.33f,24.17f,26.81f,32.51f,34.68f,38.12f,42.42f,46.81f,48.51f,52.33f,57.13f,62.98f},
        {15.17f,21.74f,25.41f,29.57f,31.41f,36.78f,41.31f,44.49f,48.27f,51.91f,55.56f,60.38f}
    };
    for(int lane=0;lane<4;lane++){
        auto add=[&](float t) {
            U id=100+s.index(64511);
            // Keep high-sided delivery traffic on the far side of the stop
            // during the short window when the driver is in view.
            if(lane<2 && t>2 && t<12 && Car(id).style==motors::Van) {
                do {id+=65536;} while(Car(id).style!=motors::Sedan);
            }
            float speed=speeds[lane]+s.around(.066f);
            if(lane<2 && t>=3.47f && t<=7.98f)return;
            cars.push_back({id,lane,t,speed});
        };
        for(float t:arrivals[lane])add(t);
        for(float t=arrivals[lane].back()+3.12f;t<122;t+=s.range(2.41f,6.19f))add(t);
        for(float t=arrivals[lane].front()-3.12f;t>-45;t-=s.range(2.49f,6.69f))add(t);
    }
    Seed late(751154);
    for(int lane=0;lane<4;lane++){
        float rate=speeds[lane];
        for(float when=124;when<wharf::endTime+465;when+=late.range(2.73f,6.81f)){
            U id=100U+late.next()%64131;
            // Leave a view through the northbound lanes into Delancey Street.
            if(lane<2 && when>218 && when<225 && Car(id).style==motors::Van)continue;
            cars.push_back({id,lane,when,rate});
        }
    }
    return cars;
}
}
// Box body on a short cab chassis unloading along the harbor curb.
void motors::deliveryTruck(Mesh &m, const Frame &position, bool dockside) {
    auto pose=m.place(position);
    U id=1465;
    while(Car(id,true).style!=motors::Van) ++id;
    Car truck(id,true);
    Mat aluminum=mat(0xb8bcc2,Metal),paint=mat(dockside?0xe3e3de:0xad2846,CarPaint);
    Mat white=mat(0xf2ece2,Enamel),tire=mat(0x232323,TireWall);
    truck.color=paint;
    truck.model(m,0,1);
    m.bevel({0,-1.61f,2.031f},{2.369f,4.137f,2.507f},.034f,paint);
    m.block({0,-2.818f,.629f},{1.816f,1.73f,.207f},tire);
    for(float h:{.832f,3.252f}){
        m.bevel({0,-1.61f,h},{2.394f,4.169f,.115f},.018f,aluminum);
        for(int d:{-1,1})for(int j=-2;j<=2;j++){
            V base{d*1.199f,-1.627f+.817f*j,h};
            m.block(base,{.011f,.431f,.059f},j%2?white:paint);
        }
    }
    for(int d:{-1,1}){
        for(float y:{.431f,-3.648f})
            m.bevel({d*1.153f,y,2.042f},{.107f,.102f,2.462f},.011f,aluminum);
        for(int k=0;k<7;k++)
            m.block({d*1.185f,.323f-.642f*k,2.069f},{.006f,.014f,2.284f},aluminum);
        auto side=east*(1.197f*d);
        if(!dockside){
            lettering(m,side+V(0,-1.62f,2.206f),north*d,up,"BAY CITY",.532f,white,1.66f,.854f);
            lettering(m,side+V(0,-1.62f,1.619f),north*d,up,"EVENT RENTALS",.197f,white,1.22f,.933f);
        }
        m.block({d*.859f,-2.191f,.412f},{.361f,.063f,.592f},tire);
        m.block({d*.93f,-3.725f,.673f},{.353f,.119f,.157f},mat(0x9c261a,TailLamp));
    }
    m.bevel({0,-3.831f,.469f},{2.371f,.293f,.156f},.024f,aluminum);
    if(dockside){
        m.bevel({0,-3.709f,2.021f},{2.13f,.087f,2.241f},.02f,tire);
        m.bevel({0,-3.764f,1.334f},{1.921f,.089f,.839f},.023f,mat(0x635748,Timber));
        for(int j=0;j<5;j++)
            m.block({0,-3.817f,1.012f+j*.154f},{1.846f,.013f,.12f},mat(0x907963,Timber));
        for(int d:{-1,1}){
            m.bevel({d*1.12f,-3.77f,2.012f},{.097f,.152f,2.347f},.009f,aluminum);
            m.block({d*.703f,-3.83f,1.324f},{.036f,.021f,.826f},mat(0x242933,Rubber));
        }
        for(int j=0;j<3;j++)
            m.bevel({0,-3.792f,3.09f-j*.186f},{2.105f,.085f,.181f},.01f,paint);
        m.bevel({0,-4.223f,.825f},{2.09f,.917f,.095f},.021f,aluminum);
        m.block({0,-4.681f,.822f},{2.091f,.011f,.066f},mat(0xd09633,Enamel));
    }
    for(int i=-2;i<=2;i++)
        m.block({.492f*i,.492f,3.223f},{.128f,.026f,.057f},mat(0xfd8325,Enamel));
}
void parkedTraffic(World &world) {
    auto truck=wharf::kingFront().local(spin({-14.38f,12.61f,.007f},pi-.018f));
    motors::deliveryTruck(world.set(),truck,false);
    Seed s(5277);
    auto parking=[&](float x,int d,float start,float end,float coverage){
        for(float y=start;y<end;y+=s.range(6.98f,9.19f)) {
            if(atCrossing(y,14) || abs(y-crossingY)<9 || !s.chance(coverage))continue;
            Car car(s.next(),true);
            Frame f=roadFrame(y).local(spin({x+s.around(.057f),0,streetLevel-.006f},(d<0?pi:0)+s.around(.029f)));
            auto space=world.set().place(f);
            car.model(world.set(),0,abs(y+61)<116?1:0);
        }
    };
    parking(-35.973f,-1,-435,298,.698f);
    parking(-35.973f,-1,-734,-446,.692f);
    for(int j=0;j<4;j++){
        U id=s.next();
        if(j<2)while(Car(id,true).style!=motors::Van)id=s.next();
        Car vehicle(id,true);
        auto f=world.set().place(kingFront().local(spin({-6.896f,16.77f+8.144f*j,.006f},pi+s.around(.046f))));
        if(j==0)vehicle.color=mat(0x20416c,CarPaint);
        if(j==1)vehicle.color=mat(0xd5dbdf,CarPaint);
        vehicle.model(world.set(),0,1);
    }
    // The open lot alongside the shed between Beale and Bryant.
    Seed lot(19023);
    for(float offset:{-49.f,-62.4f,-68.1f}){
        for(int i=-20;i<=20;i++){
            if(abs(i)==7||!lot.chance(.76f))continue;
            float y=271.09f+2.73f*i;
            auto stall=world.set().place(spin({offset+lot.around(.2f),y,quay+.012f},
                                             lot.sign()*pi*.5f+lot.around(.056f)));
            Car(lot.next(),true).model(world.set(),0,0);
        }
    }
    parking(-35.973f,-1,303,831,.62f);
    parking(-35.973f,-1,859,1320,.52f);
    parking(-35.973f,-1,1527,1777,.48f);
    parking(-35.973f,-1,1784,3660,.458f);
    for(float y:{brannan,townsend,secondStreet,bryant,harrison,folsom,howard,mission,market}){
        for(int d:{-1,1})for(int j=0;j<5;j++){
            Car car(s.next(),true);
            auto f=world.set().place(roadFrame(y).local(spin({-49.58f-j*8.1f,9.93f*d,streetLevel+.001f},d*pi*.5f)));
            car.model(world.set(),0,0);
        }
    }
}
void animatedStreet(Mesh &m,Params &p,float t) {
    static const vector<Passing> cars=schedule();
    for(auto &event:cars) {
        float station=event.station(p.t);
        if(!event.onStreet(p.t))continue;
        V delta=roadPoint(event.offset(p.t),station)-p.open.pos;
        float depth=length(delta);
        if(depth>375 || (depth>35 && dot(delta,p.open.forward)<-15)) continue;
        int detail=depth<46?2:depth<118?1:0;
        float along=event.station(t);
        float yaw=event.direction()==1?0:pi;
        if(along>powell-13&&along<powell+48){
            yaw-=atanf((event.offset(t+.113f)-event.offset(t-.113f))/
                        (event.station(t+.113f)-event.station(t-.113f)));
        }
        float pitchAngle=.0019f*sinf(t*5.31f+.417f*event.id);
        float deflection=.006f*cosf(t*.652f+event.id*.035f);
        Frame f=roadFrame(along).local(spin({event.offset(t),0,streetLevel-.009f},yaw-deflection));
        auto frame=m.place(f.local(pitch({},pitchAngle)));
        Car vehicle(event.id);
        vehicle.model(m,event.travel(t),detail);
    }
}
