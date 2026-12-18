#pragma once
#include "wharf.hpp"

namespace pier40 {
// The two sides of the cafe meet at the break in the roofline. The longer
// wall is on the diagonal toward the lawn, the entry follows the seawall.
constexpr float apron=quay+.008f;
constexpr float barLength=10.28f;
constexpr float entryLength=7.492f;
inline Frame barWall() {return spin({17.793f,-275.612f,apron},-62.35f*deg);}
inline Frame entryWall() {return spin(barWall().point({barLength,0,0}),-82.56f*deg);}
inline Frame spur() {return spin({16.1f,-258.31f,quay},.064f);}
inline float seaEdge(float y){return 30.774f-.112f*(y+294.f);}
inline V dockEdge(float y){return {seaEdge(y),y,quay};}
constexpr V patioTrees[]={{14.23f,-255.645f,apron},{18.47f,-258.387f,apron},{12.67f,-265.55f,apron}};
constexpr float deckTop=.149f;
constexpr V picnicTables[]={{-5.21f,.919f,deckTop},{-5.21f,3.365f,deckTop},
                           {-2.696f,1.04f,deckTop},{-2.696f,3.539f,deckTop}};
constexpr V sculpture{12.66f,-333.641f,wharf::harborLawnTop};
// The triangular north end of the lawn comes almost to a point. Leave a
// broad paved fork beside the door and a smaller path along the water.
constexpr float grassStart=-286.437f;
constexpr V marker{4.839f,-282.562f,quay};
inline float lawnEdge(float y) {
    float u=clamp((grassStart-y)/29.f,0,1);
    float bend=u*(2.f-u);
    return seaEdge(y)-7.25f-16.34f*(1-bend);
}
inline float plantingWidth(float station){
    return 5.19f+4.341f*smooth(-329.f,-335.f,station)+3.762f*smooth(-391.f,-398.f,station);
}
}
