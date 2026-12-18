#pragma once
#include "mesh.hpp"

namespace wharf {
// The camera uses clip seconds. Keep the street schedule on its original
// clock so the trains, cyclists and traffic meet the camera at each stop.
constexpr int seconds=58;
constexpr int firstSecond=140;
constexpr int endTime=337;
float sceneTime(float elapsed);
// Stations are measured along the promenade. The south end of Brannan
// Wharf turns back into the seawall about 42 m north of the pier apron.
constexpr float northLimit=165.81f;
constexpr float wharfTip=-58.18f, cornerY=-61.37f, inletY=-77.31f;
constexpr float tipX=48.81f,cornerX=31.94f;
constexpr float slope=(tipX-13.96f)/(northLimit-wharfTip);
inline float coast(float y) { return tipX-(y-wharfTip)*slope; }
inline V edgeAt(float y,float fromSea=0,float h=0) { return {coast(y)-fromSea,y,quay+h}; }
constexpr float streetLevel=quay-.155f;
constexpr float promenadeWidth=8.978f;
constexpr float pierApron=-119.16f;
constexpr float pierCenter=-157.31f;
constexpr float pierBack=pierCenter-20.18f;
constexpr float shedWidth=32.54f;
constexpr float pierFront=6.31f,pierDepth=12.12f;
constexpr float shedX=pierFront+pierDepth;
constexpr float shedAngle=8.24f*deg;
constexpr float pierOfficeEnd=pierCenter+23.27f;
constexpr float markerY=-92.36f;
constexpr float westCurb=-37.12f;
constexpr float northTrack=-12.78f,southTrack=-18.71f;
constexpr float median=(northTrack+southTrack)*.5f;
constexpr float eastMedian=-8.61f,westMedian=-22.88f;
constexpr float trackage=streetLevel+.064f,stationLevel=trackage+.898f;
constexpr float brannan=59.65f,townsend=-241.71f;
// Fit the arc to the Brannan and Second & King platform centers, then
// extend the straight portion southwest along the ballpark frontage.
constexpr float kingBend=-302.f,kingRadius=137.16f,kingAngle=46.28f*deg;
constexpr float secondStreet=-513.86f,kingPlatform=-563.6f;
constexpr float thirdCrossing=-778.32f;
constexpr float gateStation=secondStreet-9.29f,gateSetback=15.24f;
constexpr float ballparkBay=8.323f;
constexpr float gateCenter(int portal){return 3.14f+16.33f*portal;}
constexpr float ticketLane=1.067f;
constexpr float cornerAxis=(gateCenter(0)+gateCenter(1))*.5f;
constexpr float cornerDepth=3.716f;
constexpr float secondDepth=54.94f;
constexpr float brannanStop=-38.12f;
constexpr float arrival=6.89f,departure=14.31f;
// Constant traction between short ramps of linearly changing acceleration.
// Time reversal gives the same gentle run into the platform under braking.
inline float trainTravel(float seconds, float duration, float speed) {
    if(seconds<=0) return 0;
    if(seconds>=duration) return speed*(seconds-.5f*duration);
    // Short pedestrian starts use the same envelope. The rising and falling
    // ramps must fit inside the acceleration interval without overlapping.
    float ramp=min(.91f,duration*.5f);
    float a=speed/(duration-ramp);
    if(seconds<ramp) return a*seconds*seconds*seconds/(6*ramp);
    if(seconds>duration-ramp){
        float tail=duration-seconds;
        return speed*(seconds-.5f*duration)+a*tail*tail*tail/(6*ramp);
    }
    return a*(.5f*seconds*(seconds-ramp)+ramp*ramp/6);
}
inline float brannanTrain(float t) {
    return brannanStop+trainTravel(arrival-t,11.08f,10.18f)-trainTravel(t-departure,10.19f,10.33f);
}
// The second southbound N is calling at Folsom as the camera passes
// northbound. Both stops use the same two-car consist, braking and dwell.
constexpr float folsomPlatform=778.38f;
constexpr float folsomDwell=271.53f;
constexpr float folsomStop=folsomPlatform+brannanStop;
inline bool atFolsom(float t){return t>174;}
inline float stopTime(float t){return atFolsom(t)?t-folsomDwell:t;}
inline float trainNose(float t){
    return brannanTrain(stopTime(t))+(atFolsom(t)?folsomPlatform:0.f);
}
inline float doorOpening(float t) {
    return smooth(arrival+.29f,arrival+1.49f,t)*smooth(departure-.49f,departure-1.98f,t);
}
// The four entry lanes clear at different times. The turnstile and the
// entrance line use the same clock, including the pause to scan tickets.
inline float gateRelease(int portal,int side) {
    return (portal ? 51.75f : 54.28f)+(side>0 ? 3.14f : 0.f);
}
constexpr float queueSpeed=1.075f,queueRamp=.66f,firstFan=.91f;
constexpr float scanDelay=.734f;
inline float queueTravel(float elapsed,float distance) {
    return trainTravel(elapsed,queueRamp,queueSpeed)-
           trainTravel(elapsed-distance/queueSpeed,queueRamp,queueSpeed);
}
constexpr float curveEnd=kingBend-kingRadius*kingAngle;
// Curb stationing at the north end of the Embarcadero. Successive
// circular arcs preserve a common tangent through each change of radius.
// Positive offset is on the bay side of the northbound gutter.
constexpr float northBend=360, broadway=1972, powell=3712, quayEnd=4300;
constexpr float beale=201.7f,bryant=348.1f,harrison=655.7f,folsom=836.72f;
constexpr float howard=1019.f,mission=1235.f,ferryPlaza=1331.4f,market=1443.8f;
struct Crossing { float station; const char *name; };
constexpr Crossing northCrossings[]={
    {beale,"BEALE"},{bryant,"BRYANT"},{harrison,"HARRISON"},
    {folsom,"FOLSOM"},{howard,"HOWARD"},{mission,"MISSION"},
    {ferryPlaza,"FERRY PLAZA"},{market,"MARKET"},{1563,"CLAY"},
    {1658,"WASHINGTON"},{1768,"JACKSON"},{1885,"PACIFIC"},
    {broadway,"BROADWAY"},{2079,"VALLEJO"},{2228,"GREEN"},
    {2353,"UNION"},{2461,"FILBERT"},{2575,"SANSOME"},
    {2697,"BATTERY"},{2857,"CHESTNUT"},{2973,"LOMBARD"},
    {3124,"BAY"},{3264,"KEARNY"},{3367,"BEACH"},
    {3558,"STOCKTON"},{powell-33,"POWELL"}
};
struct RoadTangent {float station,degrees;};
constexpr RoadTangent shoreline[]={
    {northBend,0},{420,7},{494,13},{565,26},{662,48.8f},{823,48.8f},
    {880,28},{919,17.3f},{955,17.3f},{1019,47.6f},{1250,47.6f},
    {1351,41.65f},{1512,41.65f},{1610,33.8f},{1775,39},{2370,39.3f},
    {2555,40},{2690,45.2f},{2780,51.7f},{2930,51.7f},{3040,62.4f},
    {3314,62.4f},{3478,84.5f},{3685,84.5f},{3780,102.4f},{4300,102.4f}
};
inline Frame northRoad(float s) {
    auto arc=[](V start,int i,float station) {
        auto a=shoreline[i],b=shoreline[i+1];
        float span=station-a.station;
        float delta=(b.degrees-a.degrees)*deg*span/(b.station-a.station);
        float chord=abs(delta)<.0001f?span:span*sinf(.5f*delta)/(.5f*delta);
        float mid=a.degrees*deg+.5f*delta;
        V p=start+V(-sinf(mid),cosf(mid),0)*chord;
        return spin(p,a.degrees*deg+delta);
    };
    static const auto starts=[&]{
        array<V,std::size(shoreline)> origins;
        origins[0]=north*northBend;
        for(size_t i=1;i<origins.size();i++)
            origins[i]=arc(origins[i-1],i-1,shoreline[i].station).p;
        return origins;
    }();
    size_t i=0;
    while(i+2<starts.size()&&s>shoreline[i+1].station)i++;
    return arc(starts[i],i,s);
}
inline Frame roadFrame(float y) {
    if(y>northBend)return northRoad(y);
    float angle=clamp((kingBend-y)/kingRadius,0,kingAngle);
    V right{cosf(angle),-sinf(angle),0},along{sinf(angle),cosf(angle),0};
    V bend=V(-kingRadius,kingBend,0)+right*kingRadius;
    V p=bend+along*(max(0.f,y-kingBend)+min(0.f,y-curveEnd));
    return {p,right,along,up};
}
inline V roadPoint(float x,float y,float z=streetLevel) {return roadFrame(y).point({x,0,z});}
inline Frame kingFront(){
    return roadFrame(gateStation).local(spin({gateSetback,0,quay},-pi*.5f));
}
constexpr V leftFieldCorner{-21.81f,-495.24f,quay};
inline Frame leftFieldFront() {
    V start=kingFront().p, along=unit(leftFieldCorner-start);
    return Frame(start,along,cross(up,along),up);
}
constexpr float harborLawnEnd=-451.003f;
constexpr float harborLawnTop=quay+.053f;
constexpr V harborTables[]={{-56.28f,-453.31f,quay},{-51.91f,-453.31f,quay},
                            {-47.55f,-453.31f,quay}};
constexpr V harborBenches[]={{-72.49f,-451.89f,quay},{-69.8f,-451.89f,quay},
                             {-60.63f,-451.89f,quay}};
inline bool atCrossing(float y,float margin=0) {
    if(y>100)for(auto cross:northCrossings)
        if(abs(y-cross.station)<11+margin)return true;
    return abs(y-brannan)<13.f+margin || abs(y-townsend)<14.f+margin || abs(y-secondStreet)<11.f+margin || abs(y-thirdCrossing)<11.f+margin;
}
constexpr float lanePositions[]={-3.65f,-6.9f,-24.56f,-27.89f};
constexpr float palmPositions[]={eastMedian-.967f,westMedian+.96f};
constexpr float cycleLane=-1.073f;
struct Ride {
    float when, speed;
    U id;
    float site;
    float travel(float t) const {return (t-when)*speed;}
    Frame position(float t) const {
        float distance=travel(t);
        float x=cycleLane+.109f*id/9600.f+.133f*sinf(distance*.118f);
        float yaw=.001008f*sinf(.56f*distance);
        return roadFrame(site+distance).local(spin({x,0,streetLevel-.009f},yaw));
    }
};
constexpr Ride rides[]={{8.55f,5.19f,33,-69},{15.13f,5.14f,8642,-69},
    {29.63f,5.62f,621,-69},{46.38f,5.18f,3624,-69},{60.21f,5.427f,9543,-69},
    {229.91f,5.814f,4429,39.48f},{240.63f,5.25f,5471,209.61f},
    {255.08f,5.12f,7439,389.9f},{257.94f,5.31f,9062,411.71f},
    {271.98f,4.86f,2811,629.12f},{279.52f,5.2f,951,755.14f},
    {294.13f,4.57f,8915,913.11f},{305.2f,5.41f,7338,1086.44f},
    {318.63f,5.28f,867,1264.61f},{336.38f,4.89f,8436,1376.16f},
    {374.31f,5.35f,8537,1602},{381.18f,5.31f,8439,1697},
    {394.24f,5.95f,6349,1843},{408.67f,4.89f,3723,2047},
    {418.04f,5.24f,2423,2155},{434.19f,5.31f,2235,2318},
    {437.31f,5.4f,1934,2379},{447.26f,5.3f,1554,2500},
    {461.02f,5.6f,2185,2648},{469.39f,5.18f,3537,2736},
    {481.87f,4.8f,5737,2891},{494.18f,5.27f,5165,3018},
    {505.43f,4.67f,6439,3142},{513.21f,5.09f,1663,3237},
    {525.3f,5.53f,8339,3385},{545.31f,4.91f,351,3522},
    {558.01f,5.07f,8026,3640}};
constexpr float crossingY=-56.92f;
inline bool stopZone(float y){return y> -107 && y<51;}
constexpr V northPier{89.48f,586.29f,0};
constexpr float ribbonX=5.18f;
constexpr float grassHeight=.431f;
inline float lawnSurface(float x,float y){
    return quay+grassHeight+.009f*sinf(.81f*x+.12f*y)*sinf(1.52f*y)
        +.004f*cosf(2.4f*x-1.16f*y)+.002f*cosf(7.7f*y);
}
constexpr float lawnWest=6.98f;
constexpr float lawnEnd=-51.17f,lawnStart=67.25f;
constexpr float lawnRadius=12.08f;
constexpr float lawnTurn=lawnEnd+lawnRadius, lawnAxis=lawnWest+lawnRadius;
inline float lawnArc(float y) {
    return sqrtf(max(0.f,sqr(lawnRadius)-sqr(min(0.f,y-lawnTurn))));
}
inline float lawnLeft(float y){return lawnAxis-lawnArc(y);}
inline float lawnEast(float y){
    return lawnAxis+lawnArc(y)-10.61f*smooth(-32.f,73.f,y);
}
constexpr V tideSites[]={{13.67f,76.95f,quay},{16.1f,82.23f,quay},{18.52f,87.26f,quay}};
inline Frame picnicSite(int i){
    float y=-48.26f+4.29f*i;
    if(i>=3)y=91.13f+(i-3)*6.68f;
    return facing(edgeAt(y,3.263f),unit(east+north*slope));
}
inline Frame baySeat(int i) {
    float y=-30.52f+8.26f*i;
    return facing(edgeAt(y,i<5?2.227f:3.816f),unit(east+north*slope));
}
constexpr float docksStart=-83.32f,dockStep=1.151f;
inline float dockY(int i){return docksStart-i*dockStep;}
}
void piers(Mesh &m);
void pierForty(World &world);
void javaHouse(Mesh &m);
void harborFlags(Mesh &m,float t);
void bulkhead(World &world);
void wharfPiles(Mesh &m);
void waterfrontRail(Mesh &m,V from,V to,bool full);
void embankment(World &world);
void wharfPark(World &world);
void promenadeFurniture(World &world);
void parkFurniture(World &world);
void trashCan(Mesh &m,V origin,bool recycle);
void promenadeLight(Mesh &m,V origin,bool banner);
void architecture(World &world);
void ballpark(World &world);
void secondStreetGate(Mesh &m);
void oracleLetters(Mesh &m,float height,float width,float arch,bool lit,
                   Mat enamel=mat(0xb73a1a,Enamel));
void homeLetters(Mesh &m,V center,float height,float width);
void kingPlaza(World &world);
void gateTripods(Mesh &m,float t);
void harbor(World &world);
void pennants(Mesh &m,float t);
void planting(World &world);
void railway(World &world);
void stations(World &world);
void animatedStreet(Mesh &m,Params &p,float t);
void parkedTraffic(World &world);
void lightRail(Mesh &m,Params &p,float t);
void people(Mesh &m,Params &p,float t);
void parkedBikes(World &world);
void cyclists(Mesh &m,Params &p,float t);
void gulls(Mesh &m,Params &p,float t);
V cameraPath(float elapsed);
float walkCycle(float t);
