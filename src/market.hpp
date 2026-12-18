#pragma once
#include "wharf.hpp"

namespace waterfront {
// Local front elevation: +x towards the Bay Bridge, +y towards the water.
inline Frame frontage(float station,float setback){
    return wharf::roadFrame(station).local(spin({setback,0,quay},-.5f*pi));
}
constexpr float towerStation=1441.03f;
constexpr float towerFront=16.81f;
constexpr float pavilion=48.06f;
constexpr float arcadeDepth=7.72f;
constexpr float depotLength=659*.3048f;
constexpr float arcadePitch=(depotLength-pavilion)/30;
inline Frame marketFront(){return frontage(towerStation,towerFront);}
inline const Mat sandstone=mat(0xb6b1a5,CutStone),trim=mat(0xc7c2b7,Limewash);
inline const Mat ashlar=mat(0xa6a196,CutStone),base=mat(0x857e70,Granite);
inline const Mat bronze=mat(0x48453c,CastBronze),black=mat(0x222728,Enamel);
inline const Mat transom=mat(0x606461,Metal),sash=mat(0x8a897e,Metal);
inline const Mat glass=mat(0x334044,SashGlass),spandrel=mat(0x77796e,Panel);

// Opening from sill to spring, then a semicircular head. A negative sill
// leaves a through passage under the arch.
void archBay(Mesh &m,float pitch,float radius,float sill,float spring,
             float crown,float depth,Mat surface,bool lattice);
inline Frame stall(float station,float setback,float yaw=0){
    return frontage(station,setback).local(spin({},yaw));
}
constexpr float farmBooths[]={1375.59f,1379.18f,1382.887f,1386.68f,1390.417f,1394.12f,
                               1398.18f,1401.984f,1405.759f,1410.46f,1414.212f};
constexpr float cafeTables[]={1473.66f,1477.69f,1481.681f,1485.667f,1489.763f,1493.78f,1497.851f,1501.913f};
constexpr float forecourtBenches[]={1293.706f,1307.536f,1320.911f,1343.379f,1449.37f,1464.21f,1511.778f};
inline Frame plazaBench(float s){return frontage(s,s<1400?10.152f:8.856f).local(spin({},pi));}
void belfry(World &world);
void ferrySquare(World &world);
void menuBoard(Mesh &m,V origin,const char *name);
void ferryBuilding(World &world);
void ferryFlags(Mesh &m,float t);
}
