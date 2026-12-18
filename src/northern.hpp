#pragma once
#include "quayside.hpp"

namespace port {
using namespace wharf;
using waterfront::frontage, waterfront::stall;
constexpr float pier7=1908.5f, science=2179.7f, cafe=2522.6f;
constexpr float landing=3005.5f, aquarium=3472.f, midway=3513.72f;
constexpr float mason=3881, taylor=4039, wheel=4021.5f;
constexpr float signOffset=11.13f, skyStar=3853.6f;
inline Frame observationWheel(){
    return frontage(skyStar,24.76f).local(spin({},.018f));
}
inline Frame crabSign(){
    return roadFrame(wheel).local(spin({signOffset,0,quay},-143.39f*deg));
}
void fishermansWharf(World &world);
void jefferson(World &world);
void shops(World &world);
void cafeTable(Mesh &m,V p,int id);
void signals(Mesh &m,const Frame &f,const string &name);
void turnWheel(Mesh &m,float t);
inline Frame inland(float s,float x) {
    return roadFrame(s).local(spin({x,0,quay},pi*.5f));
}
inline const Mat chalk=mat(0xd7d1c2,Limewash),salt=mat(0xc9c4ba,CutStone);
inline const Mat coping=mat(0xbaaF9e,ConcreteCap),slate=mat(0x645e59,Aggregate);
inline const Mat cream=mat(0xf3ead5,Enamel),ink=mat(0x1d2526,Enamel);
inline const Mat steel=mat(0x878583,Galvanized),navy=mat(0x233f62,Enamel);
inline const Mat iron=mat(0x404846,Metal),seaglass=mat(0x375158,SashGlass);
inline const Mat red=mat(0xb2321c,Enamel),oak=mat(0x795337,Timber);
inline const Mat green=mat(0x2b504f,Rail),brass=mat(0xb28e4f,Brass);
inline const Mat charcoal=mat(0x282b2c,Panel),lemon=mat(0xf3b649,Enamel);
void northPiers(World &world);
void pierMarket(World &world);
void marinaSlips(World &world);
void midwayFlags(Mesh &m,float t);
void streamers(Mesh &m,const Params &p,float t);
void finger(Mesh &m,float width,float length,float back=0);
void canvas(Mesh &m,V p,float w,float run,Mat base,const string &label="",Mat stripe=0);
void shopfront(Mesh &m,V p,float width,float h,Mat jamb,Seed &s,bool door=false);
void lampString(Mesh &m,V a,V b,int count,float sag);
void bollard(Mesh &m,V p,Mat color,float h=1.04f);
void bench(Mesh &m,V p,float w,bool wood=true);
void boxGarden(World &world,const Frame &f,float width,bool flowers);
void pierTwentyThree(World &world);
void cruisePark(World &world);
void alcatrazLanding(World &world);
}
