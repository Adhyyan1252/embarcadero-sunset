#pragma once
#include "basinpark.hpp"

namespace waterfront {
// The outer track runs north, toward King. The southbound riders
// merge at the plaza opening before the counterweight.
inline V bikePath(float station,int direction){
    using namespace creek;
    float u=station-creek::landing;
    float center=-6.039f-.422f*smooth(145,163,station);
    center=mix(center,-7.802f,smooth(-apron,apron,u));
    float x=center+direction*.76f;
    if(direction<0)x=mix(-7.251f,x,smooth(105,122,station));
    else x-=4.873f*smooth(121,106,station);
    float level=u<=-apron?road+rise(station):exitLevel(u);
    if(direction>0)level+=.154f*smooth(114,109,station);
    return exitFrame(u).point({x,0,level});
}


// The renderer and the spatial audio mixer sample the same routes.
// Distance is signed relative to the time the cyclist crosses the hinge
// or passes the 108 m marker on the Bay Trail.
struct WaterfrontRide {
    U id;
    float speed,passage;
    bool bridge;
    float travel(float t) const { return (t-passage)*fabsf(speed); }
    float station(float t) const {
        return (bridge?creek::hinge:108.f)+speed*(t-passage);
    }
    bool active(float t) const {
        float s=station(t);
        if(bridge)return t>64 && s>=(speed>0?104.5f:1.f) && s<=creek::landing+78;
        return t>85 && s>=12 && s<=213;
    }
    V point(float s) const {
        if(bridge)return bikePath(s,speed>0?1:-1);
        float offset=basin::bikeStart+.5f*basin::bikeWidth+(speed>0?.738f:-.738f);
        return creek::southBank().point(basin::trail(s,offset));
    }
    Frame pose(float t) const {
        float s=station(t);
        float step=bridge?.341f:.182f;
        V front=unit(point(s+step)-point(s-step))*(speed>0?1.f:-1.f);
        V side=unit(cross(front,up));
        V center=point(s);
        if(bridge)center+=side*(.047f*sinf(.367f*s));
        float lean=bridge?travel(t)*1.39f:2.31f*t;
        Frame pose(center,side,front,cross(side,front));
        return pose.local(turn({},north,.024f*sinf(lean)));
    }
};
constexpr WaterfrontRide riders[]={
    {92642,-4.431f,112.83f,false},{83674,4.246f,124.48f,false},
    {92724,-4.94f,132.88f,false},{97815,4.156f,151.42f,false},
    {47026,-4.561f,85.18f,true},{37651,5.514f,90.74f,true},
    {71311,-5.076f,106.81f,true},{61104,4.636f,154.78f,true},
    {43751,-5.541f,166.163f,true}
};
}
