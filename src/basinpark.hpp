#pragma once
#include "mission.hpp"

namespace basin {
// Distances along the cove increase from Third Street toward Pier 48.
// The landward direction is +y in the Mission Rock grid. Heights are
// relative to the bridge landing, with the water surface 3.35 m below it.
inline V site(float x,float y,float height=0){ return {-x,y,height}; }

inline float trailHeight(float x){
    return .028f+.413f*smooth(13,69,x);
}

// The two walks converge near the center of the figure eight. Ease the
// change in direction at the plaza, then follow the lawn out to the point.
inline float trailY(float x){
    constexpr float y[]={-.74f,-.43f,.04f,.34f,.72f,1.14f,1.48f,2.12f,
                         3.04f,4.51f,6.13f,7.94f,8.49f,4.82f,-.52f,-5.37f,
                         -9.91f,-13.47f,-16.82f,-19.41f,-20.41f,-20.60f,-20.60f};
    int i=std::clamp(int(x*.1f),1,20);
    float t=sat(x*.1f-i);
    float a=y[i],b=y[i+1],c=(b-y[i-1])*.5f,d=(y[i+2]-a)*.5f;
    return mix(a,b,smooth(0,1,t))+t*(t-1)*((t-1)*c+t*d);
}
// The 8 ft clear footpath hugs the beach. A 2 ft cobble band
// separates it from the pair of 5 ft bicycle lanes on the inland side.
constexpr float walkStart=-3.64f;
constexpr float bikeStart=.015f;
constexpr float bikeWidth=3.048f;
constexpr float walkwayCenter=-2.118f;
inline V trail(float x,float offset=0) {
    return site(x,trailY(x)+offset,trailHeight(x));
}
inline float sandHeight(float x){
    return -.68f-.834f*smooth(18,51,x)*smooth(164,141,x);
}
inline float crestY(float x){
    return -14.265f-.061f*x-.87f*smooth(114,188,x);
}
constexpr float groveHeight=1.39f;
inline Frame kiosk(){
    return spin(site(128.54f,21.137f,.342f),.099f);
}
inline V coffeeTable(int i){
    return {8.46f+2.934f*(i%2),-5.57f+i*2.87f,.07f};
}

// The western high point is the roof terrace above the pavilion. Ground
// falls away to the east and rolls down to the garden on the south side.
inline float lawnEdge(float x){
    // Keep a narrow flush verge at the edge of the walking path. The
    // last 14 metres curve with the asphalt around the headland.
    float turn=max(0.f,x-210.f);
    return trailY(x)+3.918f+18.53f-sqrtf(max(.01f,18.53f*18.53f-turn*turn));
}
inline float lawnBack(float x){
    return 34.37f+3.17f*smooth(141,179,x)-16.56f*smooth(178,206,x)
           -8.12f*smooth(207,224,x)+.548f*sinf((x-161)*.19f);
}
inline float lawnHeight(float x,float y){
    float shoulder=3.12f-1.93f*smooth(146,198,x);
    float tier=smooth(128,136,x)*smooth(165,155,x);
    float setback=y-lawnEdge(x);
    float front=mix(smooth(0,8.93f,setback),smooth(4.f,12.74f,setback),tier);
    float back=smooth(0,10.47f,lawnBack(x)-y);
    float grade=front*back*(1-smooth(208,224,x));
    float roll=.104f*sinf(.193f*x+.081f*y)*cosf(.291f*y)
              +.047f*sinf(.447f*y+.088f*x)+.032f*sinf(.473f*x-.425f*y);
    float sod=.009f*sinf(1.775f*x+1.89f*y)+.006f*cosf(3.04f*y-1.323f*x);
    return .448f+(shoulder+roll)*grade+sod*smooth(0,1.1f,setback);
}
inline V green(float x,float y){
    return site(x,y,lawnHeight(x,y));
}
inline V ramp(float x){
    float z=mix(-1.507f,.45f,smooth(87,128,x));
    return site(x,trailY(x)-9.19f+.47f*smooth(93,132,x),z);
}
// The crest and the access ramp determine the planting slope. Use
// the same line for the earth surface and roots, including at the bend.
inline V bedToe(float x){
    if(x>=87 && x<130)return ramp(x)+north*1.457f;
    float start=trailY(x)-3.64f;
    float y=mix(crestY(x),start,.71f);
    y=mix(y,start-6.32f,smooth(22,51,x)*smooth(161,137,x));
    return site(x,y,sandHeight(x));
}
inline V bedTop(float x){
    return trail(x,-4.11f)-up*.061f;
}
inline V shoreBed(float x,float across){
    return mix(bedToe(x),bedTop(x),across);
}
}

void parkTrees(World &world,const U *trees);
void coastalPlanting(World &world,const U *bushes);
