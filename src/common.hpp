#pragma once
#ifndef __CUDACC__
#include <cmath>
#include <cstdint>
#define INLINE inline
#else
#define INLINE __forceinline__ __device__
#endif

using U = unsigned int;
using Handle = unsigned long long;
constexpr float pi = 3.141592653589793f, tau = 2*pi, deg = pi/180;
constexpr float seaLevel = 0, quay = 3.35f;
constexpr U invalid = ~0u;

// Right-handed local survey frame, in metres: east, north, elevation over the bay.
struct V {
    float x, y, z;
    constexpr V() : x(0), y(0), z(0) {}
    constexpr explicit V(float k) : x(k), y(k), z(k) {}
    constexpr V(float a, float b, float c) : x(a), y(b), z(c) {}
    INLINE V operator-() const { return V(-x,-y,-z); }
    INLINE V& operator+=(V b){ x+=b.x; y+=b.y; z+=b.z; return *this; }
    INLINE V& operator-=(V b){ x-=b.x; y-=b.y; z-=b.z; return *this; }
    INLINE V& operator*=(V b){ x*=b.x; y*=b.y; z*=b.z; return *this; }
    INLINE V& operator*=(float a){ x*=a; y*=a; z*=a; return *this; }
};
constexpr V east{1,0,0}, north{0,1,0}, up{0,0,1}, one{1}, zero{};
INLINE V operator+(V a, V b){ return V(a.x+b.x,a.y+b.y,a.z+b.z); }
INLINE V operator-(V a, V b){ return V(a.x-b.x,a.y-b.y,a.z-b.z); }
INLINE V operator*(V a, V b){ return V(a.x*b.x,a.y*b.y,a.z*b.z); }
INLINE V operator*(V a, float b){ return V(a.x*b,a.y*b,a.z*b); }
INLINE V operator*(float b, V a){ return a*b; }
INLINE V operator/(V a, V b){ return V(a.x/b.x,a.y/b.y,a.z/b.z); }
INLINE V operator/(V a, float b){ return a*(1/b); }
INLINE float dot(V a, V b){ return a.x*b.x+a.y*b.y+a.z*b.z; }
INLINE V cross(V a, V b){ return V(a.y*b.z-a.z*b.y,a.z*b.x-a.x*b.z,a.x*b.y-a.y*b.x); }
INLINE float sqr(float x){ return x*x; }
INLINE float pow5(float x){ return sqr(sqr(x))*x; }
INLINE float length2(V a){ return dot(a,a); }
INLINE float length(V a){ return sqrtf(dot(a,a)); }
INLINE V unit(V v){ return v/sqrtf(fmaxf(1e-29f,length2(v))); }
INLINE float avg(V a){ return (a.x+a.y+a.z)*(1.f/3); }
INLINE float lum(V a){ return dot(a,V(.2126f,.7152f,.0722f)); }
INLINE V reflect(V v,V n){ return v-2*dot(v,n)*n; }
INLINE float clamp(float x,float a,float b){ return fminf(fmaxf(x,a),b); }
INLINE float sat(float x){ return clamp(x,0,1); }
INLINE float fract(float x){ return x-floorf(x); }
INLINE float mix(float a, float b, float t){ return a+(b-a)*t; }
INLINE V mix(V a, V b, float t){ return a+(b-a)*t; }
INLINE V mix(V a, V b, V t){ return a+(b-a)*t; }
INLINE float smooth(float a,float b,float v){ float f=sat((v-a)/(b-a)); return f*f*(3-2*f); }
INLINE V darker(V x, float a){ return V(fminf(x.x,a),fminf(x.y,a),fminf(x.z,a)); }
INLINE V lighter(V x, float a){ return V(fmaxf(x.x,a),fmaxf(x.y,a),fmaxf(x.z,a)); }
INLINE V positive(V x){ return lighter(x,0); }
INLINE V saturate(V x){ return darker(positive(x),1); }
INLINE V vexp(V x){ return V(expf(x.x),expf(x.y),expf(x.z)); }
INLINE float largest(V a){ return fmaxf(a.z,fmaxf(a.x,a.y)); }
INLINE V rotate(V v, V axis, float a) {
    float c=cosf(a),s=sinf(a);
    return v*c+cross(axis,v)*s+axis*dot(axis,v)*(1-c);
}
INLINE V bearing(float az, float el=0) {
    return V(sinf(az)*cosf(el),cosf(az)*cosf(el),sinf(el));
}
INLINE V perpendicular(V n){ return unit(cross(fabsf(n.z)<.9f?up:north,n)); }
INLINE U hash32(U v) {
    v^=v>>16; v*=0x7feb352du; v^=v>>15; v*=0x846ca68bu; return v^(v>>16);
}
INLINE float unorm(U v){ return (v>>8)*(1.f/16777216); }
INLINE float random01(U v){ return unorm(hash32(v)); }
INLINE V rgb(U c){ return V((c>>16)&255,(c>>8)&255,c&255)*(1.f/255); }
INLINE V decode(U c){
    V a=rgb(c);
    return a*(a*(a*.305306f+V(.682171f))+V(.0125229f));
}
INLINE U pack(V c) {
    c=saturate(c)*255+V(.5f);
    return U(c.x)<<16|U(c.y)<<8|U(c.z);
}
INLINE U encodeNormal(V n) {
    V f=n/(fabsf(n.x)+fabsf(n.y)+fabsf(n.z)+1e-22f);
    if(n.z<0) f=V(copysignf(1-fabsf(f.y),f.x),copysignf(1-fabsf(f.x),f.y),0);
    return U(f.x*32766+32768.5f)|(U(f.y*32766+32768.5f)<<16);
}
INLINE V normalOf(U v){
    float x=(int(v&65535)-32768)*(1.f/32766), y=(int(v>>16)-32768)*(1.f/32766);
    V f{x,y,1-fabsf(x)-fabsf(y)};
    if(f.z<0) f=V(copysignf(1-fabsf(y),x),copysignf(1-fabsf(x),y),f.z);
    return unit(f);
}

enum Finish : U {
    Matte, BridgePaint, Cable, Caisson, Metal, Chrome, Brass, Galvanized, Rail, Rubber,
    Concrete, ConcreteCap, Paving, Brick, Stucco, Asphalt, PaintMark, Pebble,
    Glass, Office, DarkWindow, VehicleGlass, CarPaint, Light, Beacon, Neon,
    Bark, Wood, Plank, Leaf, Pine, Palm, Grass, Hedge, Earth, Rock, Distant,
    Fabric, Jersey, Leather, Denim, Shoe, Hair, Skin, Lip, Sail, Foam, Enamel, Letter,
    RoadStripe, Marble, Tile, Panel, Tinted, Placard, Pier, Timber, EndGrain, Feathers,
    Foundation, TowerPlate, TowerWeb, Gusset, Fastener, Handrail,
    MarinePaint, VesselWindow, GlassBlock, Ceramic, Granite, WeatheredBench,
    Groundcover, Aggregate, WearPlate, TidalRed, Walkway, Grating, PaverEdge,
    Bitumen, Striping, Cobble, TrackSteel, TrackSlab, WarningTile, StopGlass,
    SashGlass, StoreGlass, Limewash, ClayRoof, Balcony, Planter, CurtainWall,
    Frond, PalmBark, Bud, Foliage, Ornamental, Lichen, Turf, Moss, Twigs, TreeTrunk,
    SafetyGlass, AutoGlass, Headlamp, TailLamp, TaillightLens, CarTrim, TireWall, TransitPanel,
    CastBronze, EntranceGlass, PlazaSlab, ApronPaver, PaintedSiding, CafeGlass,
    MownGrass, GrassTip, Mulch, BeachSand, CutStone, LitWindow, PerforatedAluminum
};
using Mat = U;
INLINE Mat mat(U hex,Finish f=Matte){ return (hex&0xffffff)|(U(f)<<24); }
INLINE Finish finish(Mat m){ return Finish(m>>24); }
INLINE Mat tint(Mat m,float factor){ return (m&0xff000000)|pack(rgb(m)*factor); }

struct Frame {
    V p,x,y,z;
    constexpr Frame(V pos={}, V xx=east,V yy=north,V zz=up):p(pos),x(xx),y(yy),z(zz){}
    INLINE V dir(V d) const { return x*d.x+y*d.y+z*d.z; }
    INLINE V point(V q) const { return p+dir(q); }
    INLINE Frame local(Frame a) const { return {point(a.p),dir(a.x),dir(a.y),dir(a.z)}; }
};
struct Vertex { V pos; U normal; float u,v; };
struct Face { U a,b,c; Mat m; };
struct Instance {
    const Vertex *verts, *moving;
    const Face *faces;
    Frame world;
};
struct Camera {
    V pos,right,top,forward;
    float focus, pupil;
};
struct OceanMap { Handle field; float size, res; };
struct Vessel { V pos,axis; float width,length,speed; };
struct Pixel {
    V value,indirect,albedo;
    float distance;
    U normal;
    float variance, samples;
};
struct Params {
    Handle root;
    Instance *models;
    Pixel *pixels;
    int width, height, spp, adapt, frame, mode, pass;
    Camera open,close;
    Frame gate,train,market,postOffice;
    V sun,solar,skyIrradiance,bayOrigin;
    float t,elapsed,exposure,shutter,haze;
    OceanMap water[4];
    Vessel boats[12];
    int shipCount;
    Handle sky,stencil;
};
