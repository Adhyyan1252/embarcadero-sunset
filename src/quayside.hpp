#pragma once
#include "market.hpp"
namespace waterfront {
// Looking at a building from the promenade, local X runs south, Y toward the bay.
inline Frame reds(){return frontage(363.62f,19.529f);}
inline Frame hiDive(){return frontage(418.32f,10.576f);}
inline Frame pierPortal(int number){
    float s=number==28?457.23f:552.861f;
    return frontage(s,10.624f);
}
void pierCafes(World &world);
void pierBulkheads(World &world);
inline Frame waterbarFront(){return stall(746.61f,12.997f,-7.14f*deg);}
inline Frame epicFront(){return stall(790.38f,16.787f,-16.48f*deg);}
inline Frame postOffice(){return frontage(1245.02f,10.831f);}
constexpr V postOfficeFinial{0,-3.721f,8.863f};
void agricultureBuilding(World &world);
void ferryTerminal(World &world);
inline Frame pierGate(){return stall(1150.81f,34.35f,-7.59f*deg);}
inline Frame landing(int gate){
    return stall(1194.08f+gate*46.72f,55.86f,-7.59f*deg);
}
void restaurants(World &world);
void rinconPark(World &world,const U *trees,const U *grove,const U *shrubs);
void fireboatStation(World &world);
void stationFlag(Mesh &m,float t);
void portFlags(Mesh &m,float t);
}
