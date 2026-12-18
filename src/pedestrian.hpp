#pragma once
#include "wharf.hpp"

namespace passersby {
enum Outfit { Local, Supporter, RoadJersey, HomeJersey, Orange, Coach, Business, WalkClub };
enum Action { Stroll, Listen, Talk, CheckPhone, Coffee, Seated, Lunch, Lean, FoldArms, HipRest, Picnic };
enum Hairdo { Crop, Pony, Bun, Loose, Curls, Shaven };

// Dimensions and joint landmarks below are in a 1.75 m character space.
// Straight ahead is +Y. The floor is Z = 0. World scaling comes last.
struct Style {
    U id;
    float scale,width,build,waist,shoulder,hip,arm,leg,head;
    float bias,phase,tempo;
    bool woman,cap,shades,shorts,pack,hood,beard,longSleeve,printed;
    Hairdo hairdo;
    Outfit outfit;
    Mat skin,hair,shirt,sleeve,edging,trousers,shoes,sole,hat,bag,mark;
    Style(U id,Outfit fashion);
};

// One finite move in a ticket line, including the closing step when
// both shoes come to rest. The actor, foot IK and sound use one clock.
struct QueueMove {
    float release=-1,distance=0,angle=0;
    float readerOffset=0;
    bool active() const { return release>=0; }
    float travel(float t) const {return wharf::queueTravel(t-release,distance);}
    float yaw(float t) const {return angle*smooth(release+.394f,release-.19f,t);}
    float phase(float t,int steps) const {
        float duration=distance/wharf::queueSpeed+wharf::queueRamp;
        return (steps+1)*sat((t-release)/duration);
    }
    V offset(float along,const Style &s) const {
        float drift=.032f*(sinf(along*3.8f+s.phase*tau)-sinf(s.phase*tau));
        if(readerOffset>0)
            drift=drift*.58f-.072f*smooth(0,.42f,along)*smooth(1.14f,.47f,along);
        return {drift,along,0};
    }
};

struct Limb {
    V hip,knee,ankle,shoulder,elbow,wrist;
    Frame foot,hand;
};
struct Pose {
    Limb right,left;
    V hips;
    Frame upper,head;
    float time,step,bend,breath,glance,speaking,grip;
    bool sitting,phone,cup;
    int phoneHand=1;
    float scanning=0;
    V phoneOffset() const {
        return {-.047f*phoneHand,.035f+.04f*scanning,.059f-.065f*scanning};
    }
    Pose(const Style &body,Action action,float speed,float turn,float t,
         float distance=-1,QueueMove queue={});
    const Limb &side(int d) const { return d==1?right:left; }
};
struct Figure {
    Mesh &m;
    const Style &s;
    const Pose &p;
    int lod; // 0 horizon, 1 opposite pavement, 2 middle distance, 3 near.
    bool near() const {return lod>=2;}
    bool close() const {return lod==3;}
    void body();
    void clothes();
    void leg(int d);
    void trainer(int d);
    void arm(int d);
    void fingers(int d);
    void backpack();
    void portrait();
    void hair();
    void baseballCap();
    void glasses();
    void render();
};

inline Mat cotton(U c){return mat(c,Fabric);}
inline const Mat obsidian=cotton(0x16181b), cream=cotton(0xede6d7), orange=cotton(0xf25721);
inline const Mat metal=mat(0x888788,Metal);

// Interpolate the section radii between anatomical landmarks without
// imposing a fixed tessellation on a distant pedestrian.
struct Section {
    float height,halfWidth,front,back;
};
template<size_t N>
V profile(const Section (&levels)[N],float z) {
    int j=0;
    while(j<int(N)-2 && levels[j+1].height<z) ++j;
    auto point=[&](int i){
        auto row=levels[max(0,min(int(N)-1,i))];
        return V(row.halfWidth,row.front,row.back);
    };
    float u=sat((z-levels[j].height)/(levels[j+1].height-levels[j].height));
    return spline(point(j-1),point(j),point(j+1),point(j+2),u);
}
inline float blob(float value,float radius) {
    float x=value/radius;
    return expf(-x*x);
}
inline V joint(V a,V b,float lengthA,float lengthB,V pole) {
    float span=length(b-a);
    V axis=unit(b-a),normal=unit(pole-axis*dot(pole,axis));
    float along=(span*span+lengthA*lengthA-lengthB*lengthB)/(2*span);
    float offset=sqrtf(max(0.f,sqr(lengthA)-sqr(along)));
    return a+axis*along+normal*offset;
}
}
