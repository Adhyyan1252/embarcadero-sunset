#pragma once
#include "wharf.hpp"

namespace creek {
// King is measured southwest from the Second Street tower. Third Street
// starts at the curb and bends toward the axis of the movable span.
// In both frames x points right across the road and y runs toward the bay
// along Third. Heights are relative to the promenade.
inline Frame king() {
    return wharf::kingFront().local(Frame({0,-wharf::gateSetback,0}));
}
inline Frame plazaGate() {
    return king().local(spin({197.231f,28.411f,0},.767f));
}
constexpr float thirdStation=-776.1f;
constexpr float roadTurn=8.02f*deg;
constexpr float bendStart=109.3f;
constexpr float bendEnd=148.2f;
constexpr float spanTurn=-5.81f*deg;
constexpr float bendRadius=(bendEnd-bendStart)/(roadTurn-spanTurn);
constexpr float hinge=169.65f;
constexpr float spanLength=43.586f;
constexpr float spanEnd=hinge+spanLength;
constexpr float landing=239.6f;
constexpr float walkEdge=-10.91f;
constexpr float walkInside=-8.06f;
constexpr float deck=.052f;
constexpr float road=-.155f;
inline Frame third(float distance) {
    Frame start=king().local(spin({wharf::gateStation-thirdStation,0,0},roadTurn));
    if(distance<=bendStart)return start.local(Frame({0,distance,0}));
    float travel=min(bendEnd,distance)-bendStart;
    float a=travel/bendRadius;
    V p{(1-cosf(a))*bendRadius,bendStart+sinf(a)*bendRadius,0};
    Frame f=start.local(spin(p,-a));
    f.p+=f.y*max(0.f,distance-bendEnd);
    return f;
}
inline Frame odoulFront(){
    Frame wing=third(42.368f).local(spin({-37.78f,0,0},pi*.5f));
    return wing.local(spin({77.461f,3.321f,0},.411f));
}
// Third Street turns south again at the end of the fixed span. Facing
// Mission Bay, x increases toward the west and y down the new street grid.
inline Frame southBank(){
    return third(landing).local(spin({},-29.25f*deg));
}
// Seawall from the north abutment to the South Beach marina. X runs
// along the Portwalk. The right field arcade stands inland (+Y).
inline Frame portwalk(){
    return third(156.27f).local(spin({-10.77f,0,0},pi-.1774f));
}
constexpr float portwalkLength=276.47f;
inline V at(float x,float distance,float z=0){
    return third(distance).point({x,0,z});
}
inline float rise(float s) {
    return deck*smooth(133.f,147.f,s);
}
// Ease the direction change into Third on the fixed south abutment.
// A quadratic tangent at both ends keeps the painted buffers, curbs
// and the paths of the cars parallel even at the inside of the turn.
constexpr float apron=9.54f;
inline Frame exitFrame(float u) {
    if(u<=-apron)return third(landing+u);
    Frame end=southBank();
    if(u>=apron)return end.local(Frame({0,u,0}));
    float v=.5f+.5f*u/apron;
    Frame start=third(landing);
    V axis=unit(mix(start.y,end.y,v));
    V center=start.p+(end.y*(v*v)-start.y*((1-v)*(1-v)))*apron;
    return Frame(center,cross(axis,up),axis,up);
}
inline float exitLevel(float u){
    return mix(road+deck-.0035f,-.127f,smooth(-apron,apron,u));
}
inline float exitX(float u,float x,float endX){
    return mix(x,endX,smooth(-apron,apron,u));
}
// Both the render and the stereo mix use the same vehicle trajectories.
struct BridgeCar {
    U id;
    int direction, index;
    float when, speed;

    float station(float t) const {
        return hinge+(t-when)*speed*direction;
    }

    Frame frame(float t) const {
        float s=station(t);
        float x=direction*1.619f+.036f*sinf(t*1.21f+index);
        float u=s-landing;
        Frame lane=exitFrame(u);
        float h=u<=-apron?road+rise(s)-.004f:exitLevel(u);
        float spread=exitX(u,0,.811f);
        x+=direction*spread;
        return lane.local(spin({x,0,h},direction<0?pi:0));
    }

    bool onStreet(float t) const {
        return station(t)>-13 && station(t)<landing+151;
    }
};

inline vector<BridgeCar> crossings(){
    vector<BridgeCar> cars;
    for(int dir:{-1,1}){
        Seed traffic(dir>0?82991:673258);
        for(int j=0;j<28;j++){
            float when=65.27f+j*4.697f+traffic.around(1.096f)+1.1f*dir;
            float speed=7.274f+traffic.around(.371f);
            cars.push_back({traffic.next(),dir,j,when,speed});
        }
    }
    return cars;
}
inline float curb(float s) {
    return mix(8.547f,7.927f,smooth(99.f,136.f,s));
}
}
void cycleStencil(Mesh &m,Frame pose);
void thirdStreet(World &world);
void maysPlaza(World &world);
void missionBay(World &world);
void chinaBasinPark(World &world);
void missionRockBuildings(Mesh &m);
void odoulBridge(World &world);
void bridgeTraffic(Mesh &m,Params &p,float t);
