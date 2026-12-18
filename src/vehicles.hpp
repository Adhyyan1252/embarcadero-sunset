#pragma once
#include "wharf.hpp"

namespace motors {
void deliveryTruck(Mesh &m, const Frame &position, bool dockside);
enum BodyStyle { Sedan, Fastback, Crossover, Wagon, Utility, Van, Compact, Pickup, Sport };
struct Blueprint {
    BodyStyle shape;
    float length,width,height,axles,radius;
    float rearGlass,backRoof,frontRoof,frontGlass;
    float sill,brow,window,inset;
    float rim;
};
// Axle stations are in metres. The four glazing stations are expressed
// as fractions of the distance from the wheelbase midpoint to either end.
constexpr Blueprint designs[]={
    {Sedan,4.893f,1.839f,1.45f,2.826f,.332f,-.74f,-.348f,.134f,.596f,.159f,.804f,.917f,.207f,.224f},
    {Fastback,4.712f,1.854f,1.439f,2.875f,.337f,-.871f,-.339f,.115f,.604f,.144f,.767f,.879f,.216f,.247f},
    {Crossover,4.679f,1.872f,1.669f,2.686f,.362f,-.962f,-.649f,.188f,.648f,.198f,.921f,1.02f,.168f,.246f},
    {Wagon,4.861f,1.854f,1.586f,2.744f,.352f,-.944f,-.733f,.209f,.634f,.213f,.849f,.981f,.144f,.23f},
    {Utility,5.023f,1.996f,1.854f,2.911f,.392f,-.96f,-.823f,.206f,.57f,.244f,1.014f,1.109f,.157f,.269f},
    {Van,5.334f,2.024f,2.286f,3.328f,.364f,-.982f,-.949f,.343f,.813f,.254f,.987f,1.193f,.103f,.209f},
    {Compact,4.16f,1.758f,1.53f,2.582f,.302f,-.94f,-.631f,.113f,.668f,.158f,.78f,.944f,.167f,.201f},
    {Pickup,5.759f,2.039f,1.919f,3.673f,.414f,-.369f,-.317f,.194f,.493f,.279f,1.093f,1.193f,.167f,.254f},
    {Sport,4.549f,1.934f,1.307f,2.587f,.335f,-.823f,-.302f,.06f,.542f,.127f,.748f,.861f,.235f,.261f}
};

struct Car {
    U serial;
    BodyStyle style;
    Mat color;
    bool parked;
    bool runningLights;
    bool electric;
    const Blueprint &b;
    float x,y,axle,arch;
    explicit Car(U id,bool still=false);
    V flank(int sign,float along,float u) const;
    V glass(int sign,float along,float v) const;
    V top(float across,float along,float v) const;
    V apron(int end,float across,float u) const;
    void coachwork(Mesh &m,int detail) const;
    void glazing(Mesh &m,int detail) const;
    void bumpers(Mesh &m,int detail) const;
    void cabin(Mesh &m,int detail) const;
    void wheel(Mesh &m,int sign,float roll,int detail) const;
    void model(Mesh &m,float distance,int detail) const;
};
const Mat black=mat(0x141618,CarTrim),gasket=mat(0x232526,Rubber),glassPane=mat(0x303b47,AutoGlass);
const Mat polished=mat(0xb8b9b5,Chrome),wheelMetal=mat(0x959c9d,Metal),brushed=mat(0x73777b,Metal);
const Mat outside=mat(0x1e2021,TireWall),reflector=mat(0xdbdcd9,VehicleGlass),whiteLed=mat(0xfff9ef,Headlamp);
const Mat tail=mat(0xb40d15,TaillightLens),redLed=mat(0xff2411,TailLamp),amber=mat(0xf18a20,TaillightLens);
}
