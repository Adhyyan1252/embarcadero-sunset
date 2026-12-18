#include "basinpark.hpp"
#include "northern.hpp"
#include "profile.hpp"

namespace {
using profile::Key;
using profile::curve;
// Begin on the Great Lawn. Follow the slope down to the shared
// crossing and continue west on the pedestrian side of the trail.
V parkApproach(float t){
    using namespace basin;
    float x=curve(t,{{111,6.08f},{113.41f,8.64f},{114.08f,9.491f},{114.71f,11.93f},
                     {115.89f,19.14f},{117.72f,35.48f},{119.46f,52.84f},
                     {121.16f,65.19f},{122.33f,72.03f},{124.26f,91.83f},
                     {126.65f,119.39f},{129.12f,141.58f},{130.73f,155.99f},
                     {131.48f,160.46f},{132.46f,164.13f},{133.97f,168.25f},
                     {135.82f,172.51f},{138.76f,175.92f},{139.68f,176.46f},
                     {141.55f,174.66f},{143.8f,168.23f},{145.34f,163.42f},
                     {146.34f,159.62f},{147.28f,155.138f},{148.56f,141.81f},
                     {150.82f,114.08f},{154.14f,63.81f},{157.03f,22.42f},
                     {158.27f,12.71f},{159.01f,9.34f},{160.14f,7.57f}});
    float offset=curve(t,{{112.43f,.02f},{113.63f,-1.537f},{114.61f,-2.097f},
                          {116.46f,-2.121f},{118.63f,-2.094f},{122.05f,-2.177f},
                          {124.36f,-2.136f},{126.73f,-2.162f},{130.32f,-2.091f},
                          {130.78f,-1.88f},{131.51f,.41f},{132.21f,4.314f},
                          {133.91f,10.88f},{135.93f,15.186f},{138.33f,18.39f},{139.77f,18.92f},
                          {141.71f,16.91f},{143.83f,12.497f},{145.39f,6.74f},
                          {146.33f,1.187f},{147.27f,-2.032f},{148.63f,-2.184f},
                          {151.28f,-1.944f},{153.89f,-2.18f},{156.6f,-2.13f},
                          {158.64f,-2.247f},{159.37f,-2.408f},{160.14f,-4.159f}});
    V ground=trail(x,offset);
    if(offset>3.91f){
        float z=lawnHeight(x,ground.y);
        ground.z=mix(ground.z,z,smooth(3.91f,4.38f,offset));
    }
    return creek::southBank().point(ground+up*1.646f);
}
V deckPosition(float station,float side){
    float u=station-creek::landing;
    float elevation=creek::rise(station)*(1-smooth(-creek::apron,creek::apron,u));
    return creek::exitFrame(u).point({side,0,1.646f+elevation});
}

// The way back follows the granite rail past the right-field gates.
// The turn east at the abutment keeps the entire camera on the sidewalk.
V coveWalk(float t){
    float s=curve(t,{{158,241.51f},{159.07f,239.55f},{160.04f,234.71f},
                     {161.86f,216.88f},{164.14f,185.39f},{165.97f,164.63f},
                     {167.09f,154.26f},{167.91f,148.37f},{168.62f,146.81f},{169.43f,146.44f}});
    float side=curve(t,{{158,-10.39f},{159.09f,-9.83f},{160.61f,-9.463f},
                        {163.72f,-9.421f},{166.39f,-9.418f},{167.41f,-9.46f},
                        {167.91f,-10.218f},{168.72f,-13.881f},{169.8f,-20.23f}});
    V position=deckPosition(s,side);
    if(t<160.12f)return mix(parkApproach(t),position,smooth(158.57f,160.12f,t));
    if(t<=167.85f)return position;
    float station=curve(t,{{167.62f,-2.93f},{168.29f,-.693f},{169.38f,5.408f},
                           {171.27f,17.76f},{172.73f,32.81f},{174.84f,63.31f},
                           {177.43f,99.637f},{179.47f,122.13f},{181.18f,138.77f},
                           {184.43f,182.17f},{187.26f,217.59f},{188.91f,232.54f},
                           {190.64f,245.14f},{192.32f,252.92f}});
    float inland=curve(t,{{167.23f,3.88f},{168.28f,9.04f},{169.21f,10.07f},
                          {170.17f,9.226f},{171.39f,6.57f},
                          {174.29f,5.47f},{179.31f,5.096f},{181.72f,5.39f},
                          {184.89f,5.87f},{187.48f,6.27f},{188.68f,7.43f},
                          {190.66f,12.283f},{192.41f,23.192f}});
    V rail=creek::portwalk().point({station,inland,1.651f});
    return mix(position,rail,smooth(167.85f,169.28f,t));
}

V marinaWalk(float t){
    float x=curve(t,{{188,17.58f},{189.12f,25.63f},{190.72f,37.34f},
                     {192.18f,46.433f},{194.72f,52.879f},
                     {197.34f,48.19f},{199.64f,45.347f},{201.25f,42.93f},
                     {204.43f,36.659f},{206.17f,32.762f},{207.78f,28.325f},
                     {208.97f,22.48f},{210.31f,11.791f},{211.51f,6.435f},
                     {213.89f,4.978f},{215.67f,3.649f},{217.73f,3.57f},
                     {220.32f,3.411f},{222.37f,4.34f},
                     {224.92f,4.104f},{227.73f,4.73f},{230.84f,4.35f}});
    float y=curve(t,{{188,-636.68f},{189.12f,-628.46f},{190.61f,-606.52f},
                     {192.18f,-578.27f},
                     {194.53f,-530.17f},{197.48f,-483.78f},{199.64f,-457.21f},
                     {201.36f,-432.36f},{204.17f,-378.42f},{206.17f,-339.31f},
                     {207.71f,-311.98f},{208.94f,-297.06f},{210.32f,-289.61f},
                     {211.74f,-278.41f},{213.17f,-254.29f},{216.76f,-188.73f},
                     {219.47f,-142.12f},{221.46f,-112.27f},{224.76f,-59.13f},
                     {226.77f,-26.19f},{228.9f,5.28f},{231,32.72f}});
    // Stay in the middle of the harbor walk, east of the row of lights.
    float path=(30.774f-.112f*(y+294.f))-3.34f;
    x=mix(x,path,smooth(-479,-442,y)*smooth(-312,-335,y));
    float h=.02f*smooth(-450,-421,y)*smooth(-285,-298,y);
    V pos{x,y,quay+h+1.646f};
    return t>=190.1f?pos:mix(coveWalk(t),pos,smooth(188.69f,190.1f,t));
}

}

// Path samples and scheduled passes remain in scene seconds. Roll into
// each turn before accelerating out along the next straight.
float wharf::sceneTime(float elapsed){
    return curve(elapsed,{{-.5f,139.31f},{0,140},{1.19f,142.35f},{2.66f,146.62f},
        {3.98f,150.37f},{5.03f,154.12f},{5.81f,157.11f},{6.77f,159.47f},
        {7.69f,161.54f},{8.99f,164.45f},{10.28f,166.83f},
        {11.19f,167.69f},{12.44f,168.09f},{13.88f,169.89f},
        {14.83f,172.53f},{16.33f,180.03f},{17.87f,187.82f},{18.73f,190.65f},
        {19.51f,193.04f},{20.73f,198.72f},{22.18f,205.07f},{23.54f,209.46f},
        {24.32f,211.94f},{25.75f,218.12f},{26.71f,223.35f},{28.25f,227.38f},
        {29.38f,231.16f},{30.51f,238.15f},{31.79f,244.83f},{33.49f,253.19f},
        {35.23f,262.13f},{36.55f,268.01f},{37.63f,273.22f},{38.99f,279.88f},
        {39.96f,283.46f},{40.91f,288.22f},{41.89f,295.14f},{42.58f,299.52f},
        {43.36f,302.93f},{44.32f,307.18f},{44.91f,309.55f},
        // Ease out to the Howard Street balustrade and look across the bay.
        {45.38f,310.72f},
        {45.67f,311.02f},{46.59f,311.16f},{47.f,311.44f},
        {47.61f,313.78f},{48.57f,317.48f},{50.08f,323.81f},{51.13f,327.53f},
        {52.68f,331.77f},{54.06f,334.5f},{55.37f,335.83f},
        {56.94f,336.51f},{57.83f,336.648f},{58.1f,336.648f}});
}

float walkCycle(float t) {
    return curve(t,{{-1,-.85f},{0,0},{2.68f,2.55f},{7.4f,7.314f},
                    {11.05f,10.991f},{12.49f,12.187f},{16,15.697f},
                    {23.51f,23.124f},{27.68f,27.41f},{37,36.651f},
                    {43.28f,43.046f},{52.53f,52.37f},{55.64f,55.172f},
                    {56.92f,56.12f},{57.61f,56.4f},{58.1f,56.4f}})
         + .017f*sinf(1.784f*t)*smooth(57.75f,56.94f,t);
}
V bayOffset(float) {return {};}
namespace {
float waterfrontStation(float t){
    return curve(t,{{224.76f,-59.13f},{226.77f,-26.19f},{228.9f,5.28f},{231,32.72f},
                    {234.27f,81.39f},{237.73f,147.55f},{242.06f,229.38f},{245.74f,295.21f},
                    {248.81f,331.18f},{251.33f,350.97f},{253.84f,362.73f},
                    {255.49f,375.82f},{257.94f,406.27f},{261.03f,445.39f},{264.57f,499.38f},
                    {267.53f,533.44f},{269.62f,555.28f},{273.98f,629.38f},
                    {276.44f,674.44f},{280.33f,736.45f},{283.78f,789.7f},
                    {286.92f,827.59f},{289.33f,850.12f},{292.12f,866.4f},
                    {294.71f,880.24f},{296.92f,896.42f},{301,952.81f},
                    {305.12f,1023.57f},{308.85f,1091.47f},{311.4f,1130.68f},
                    {314.15f,1153.48f},{317.17f,1174.27f},{320.82f,1225.36f},
                    {325.23f,1281.48f},{330.27f,1330.91f},{333.91f,1362.1f},
                    {338.52f,1386.96f},{343.62f,1409.71f}});
}
V northWalk(float t){
    float s=waterfrontStation(t);
    float x=curve(s,{{-41,4.46f},{-1,4.709f},{29.72f,4.18f},{64.3f,3.67f},{120,4.23f},
                     {176,4.124f},{251,3.72f},{315,4.35f},{338,5.796f},{357,6.29f},
                     {376,4.4f},{402,3.842f},{435,4.57f},{499.24f,4.02f},{564,4.35f},
                     {620,3.49f},{697,4.18f},{775,4.41f},{821,4.56f},
                     {878,4.2f},{969,4.73f},{1042,4.99f},{1098,5.683f},
                     {1109,6.334f},{1126,8.302f},{1134,8.16f},{1157,5.928f},{1179,5.73f},{1207,4.89f},{1259,4.53f},
                     {1312,4.263f},{1339,4.524f},{1367,4.735f},{1398,4.69f},
                     {1420,4.928f}});
    V p=wharf::roadPoint(x,s,quay+1.646f);
    if(t<230.81f)return mix(marinaWalk(t),p,smooth(227.76f,230.81f,t));
    return p;
}
V stationPosition(float t){
    if(t>=227.76f)return northWalk(t);
    if(t>=188.69f)return marinaWalk(t);
    if(t>158.57f)return coveWalk(t);
    return parkApproach(t);
}

// Center the smoothing window on the exposed instant. Symmetric weights
// keep the view aligned with moving subjects, even through a change of pace.
template<class Sample>
auto stabilized(float t,float sigma,Sample sample){
    auto center=sample(t);
    decltype(center) offset{};
    float weight=1;
    for(int i=1;i<=16;i++){
        float u=i*.2f,w=expf(-.5f*u*u);
        offset+=w*((sample(t+sigma*u)-center)+(sample(t-sigma*u)-center));
        weight+=2*w;
    }
    return center+offset/weight;
}

float framing(float t,float sigma,std::initializer_list<Key> keys){
    return stabilized(t,sigma,[&](float time){ return curve(time,keys); });
}
}

V cameraPath(float elapsed){
    // The shorter translation window rounds the turns without cutting
    // across the rails. Blend to a stop at the market.
    float sigma=.181f-.065f*smooth(5.12f,6.42f,elapsed)*smooth(8.71f,7.02f,elapsed);
    sigma*=smooth(58.f,57.29f,elapsed);
    return stabilized(elapsed,sigma,[](float t){
        return stationPosition(wharf::sceneTime(t));
    });
}

Camera camera(float t) {
    // Aim in playback time. The eyes lead the bends at the bridge
    // and the marina, then follow the clock tower up from the plaza.
    float az=framing(t,.393f,{{-.48f,-50.17f},{.82f,-56.56f},{1.94f,-68.19f},
        {2.96f,-88.11f},{3.94f,-102.76f},{4.61f,-110.39f},{5.08f,-107.58f},
        {6.15f,-71.71f},{7.21f,-36.64f},{8.06f,-24.49f},{9.37f,-17.32f},
        {11.43f,-5.14f},{12.26f,-4.21f},{13.08f,20.53f},
        {14.33f,57.56f},{16.66f,62.53f},{17.53f,52.41f},
        {18.66f,16.81f},{19.85f,-6.28f},{21.62f,-4.62f},
        {22.53f,-6.13f},{23.55f,-24.66f},{24.74f,-3.82f},{25.41f,-1.94f},
        {26.42f,-17.88f},{27.65f,-53.13f},{28.17f,-51.7f},{30.17f,1.39f},
        {30.98f,6.23f},{32.09f,11.14f},{33.34f,27.64f},{34.58f,10.01f},
        {36.18f,-5.61f},{37.66f,-39.99f},
        {38.89f,-78.62f},{39.27f,-78.18f},{40.72f,-32.61f},
        {42.08f,6.42f},{42.72f,20.2f},{44.19f,73.88f},
        {45.37f,89.03f},{46.47f,90.68f},{47.17f,75.91f},
        {48.32f,31.32f},{49.64f,-16.99f},{50.88f,-42.56f},
        {51.38f,-39.62f},{53.54f,-25.17f},
        {55.65f,-23.63f},{57.87f,-21.44f},{58.1f,-21.44f}});
    float elevation=framing(t,.281f,{{0,4.42f},{1.36f,2.59f},{2.72f,-1.27f},{3.77f,3.25f},
        {4.84f,13.84f},{5.36f,10.14f},{6.67f,1.24f},{8.03f,4.81f},{9.21f,7.56f},
        {10.5f,3.26f},{11.48f,3.43f},{12.68f,3.16f},{14.57f,5.13f},
        {16.1f,2.57f},{17.31f,3.49f},{18.83f,5.31f},{20.87f,2.77f},
        {22.74f,1.11f},{23.88f,1.03f},{25.67f,4.23f},{27.82f,6.12f},
        {29.38f,3.82f},{31.64f,6.83f},{33.49f,3.12f},{35.11f,11.85f},
        {36.23f,19.82f},{36.95f,13.53f},{37.88f,5.27f},{39.19f,12.73f},
        {40.66f,6.04f},{42.28f,16.45f},{43.44f,12.96f},
        {45.42f,6.58f},{46.54f,6.65f},{47.77f,5.21f},
        {48.84f,6.61f},{49.7f,10.54f},{50.96f,13.429f},{52.82f,16.64f},
        {54.21f,20.84f},{56.33f,22.78f},{57.83f,23.21f}});
    float field=framing(t,.31f,{{0,72.13f},{2.11f,81.35f},{4.94f,92.81f},{7.38f,87.43f},
        {9.26f,83.17f},{11.55f,77.41f},{12.21f,77.21f},{14.43f,87.91f},
        {17.85f,89.31f},{20.63f,82.91f},{23.77f,88.19f},{25.94f,84.73f},
        {27.66f,76.23f},{30.34f,81.24f},{33.32f,85.19f},{36.38f,95.63f},
        {39.17f,80.44f},{41.13f,86.31f},{42.37f,95.32f},
        {44.13f,85.1f},{45.68f,66.24f},{46.57f,66.17f},
        {48.34f,86.89f},{49.61f,87.63f},{51.25f,85.56f},{54.16f,87.31f},
        {57.88f,91.49f}});
    float focus=curve(t,{{0,52},{3,18},{6,26},{9,24},{11.9f,21},{15,22},
        {19,36},{23,24},{27.8f,52},{34,28},{37,58},{40,46},{43,31},
        {46,246},{48,48},{51,79},{55,43},{58,38}});
    float phase=tau*walkCycle(t);
    float moving=.21f+.5f*smooth(3,.6f,t)+.26f*smooth(6.8f,10.82f,t)*smooth(14,12.14f,t)
                 +.47f*smooth(53.31f,56.01f,t);
    moving*=smooth(57.82f,56.88f,t);
    float breath=sinf(t*1.39f+.36f*sinf(t*.7f));
    V pos=cameraPath(t);
    V heading=unit(cameraPath(t+.13f)-cameraPath(t-.13f));
    float stride=sinf(phase),step=cosf(2*phase+.33f);
    pos+=moving*(cross(heading,up)*(.0047f*stride)+heading*(.0024f*sinf(2*phase+.44f)));
    pos+=up*(.0021f*breath+moving*(.0051f*step+.0011f*cosf(phase+.5f)));
    az+=.026f*sinf(t*1.3f)+.011f*breath+moving*.009f*stride;
    elevation+=.031f*sinf(t*1.7f)+.038f*breath+moving*.016f*step;
    float yaw=setting("AZ",az)*deg,tilt=setting("TILT",elevation)*deg;
    float roll=deg*(.038f*sinf(.86f*t)+.017f*breath+moving*.027f*cosf(phase-.76f));
    float halfWidth=tanf(deg*setting("FOV",field)*.5f);
    V forward=bearing(yaw,tilt);
    V right=rotate(unit(cross(forward,up)),forward,roll);
    V top=cross(right,forward);
    float rise=setting("RISE",.16f)*tilt;
    top=rotate(top,right,-rise)/cosf(rise);
    pos=V(setting("X",pos.x),setting("Y",pos.y),setting("Z",pos.z));
    return {pos,right*halfWidth,top*halfWidth,forward,setting("FOCUS",focus),setting("STOP",.0045f)};
}

void staticSet(World &world){
    Mesh &m=world.set();
    m.reserve(3500000);
    bridge(m);
    background(world);
    piers(m);
    wharfPiles(m);
    embankment(world);
    if(!getenv("BAY_ONLY")) {
        waterfront::ferryBuilding(world);
        waterfront::pierCafes(world);
        waterfront::pierBulkheads(world);
        waterfront::fireboatStation(world);
        waterfront::restaurants(world);
        waterfront::agricultureBuilding(world);
        waterfront::ferryTerminal(world);
        waterfront::ferrySquare(world);
        port::northPiers(world);
        wharfPark(world);
        parkFurniture(world);
        promenadeFurniture(world);
        bulkhead(world);
        street(world);
        railway(world);
        stations(world);
        architecture(world);
        planting(world);
        harbor(world);
        ballpark(world);
        thirdStreet(world);
        maysPlaza(world);
        missionBay(world);
        odoulBridge(world);
        parkedTraffic(world);
        parkedBikes(world);
    }
}
void animate(Mesh &m,Params &p,float elapsed){
    float t=wharf::sceneTime(elapsed);
    float wind=wharf::firstSecond+elapsed;
    bridgeVehicles(m,t,p.t);
    p.shipCount=0;
    boats(m,p,t,elapsed);
    gulls(m,p,t);
    if(!getenv("BAY_ONLY")){
        p.gate=wharf::kingFront();
        p.market=waterfront::marketFront();
        p.postOffice=waterfront::postOffice();
        p.train=wharf::roadFrame(wharf::trainNose(p.t)).local(spin({wharf::southTrack,0,wharf::trackage},pi));
        pennants(m,wind);
        if(p.t>242)waterfront::ferryFlags(m,wind);
        if(p.t>300)port::streamers(m,p,wind);
        if(p.t>193&&p.t<277)waterfront::portFlags(m,wind);
        if(p.t>234&&p.t<289)waterfront::stationFlag(m,wind);
        if(p.t>193&&p.t<217)harborFlags(m,wind);
        gateTripods(m,t);
        people(m,p,elapsed);
        cyclists(m,p,t);
        lightRail(m,p,t);
        animatedStreet(m,p,t);
        bridgeTraffic(m,p,t);
    }
}
