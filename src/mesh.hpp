#pragma once
#include "common.hpp"
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <string>
#include <vector>
#include <utility>
#include <cassert>
#include <deque>

using std::vector, std::array, std::string, std::pair;
using std::min, std::max, std::abs;

inline float setting(const char* name,float fallback) {
    auto *s=getenv(name);
    return s ? std::atof(s) : fallback;
}

// Local metric tangent plane, aligned 3.8 degrees clockwise of true north.
inline V survey(double lat,double lng,float elevation=0) {
    float x=(lng+122.387921)*88086, y=(lat-37.78373)*110994;
    return {x*.99780f-y*.06627f,x*.06627f+y*.99780f,elevation};
}

struct Seed {
    U state;
    explicit Seed(U n):state(hash32(n)){}
    U next(){ return hash32(state+=0x9e3779b9u); }
    float operator()(){ return unorm(next()); }
    float range(float a,float b){ return mix(a,b,(*this)()); }
    float around(float a=1){ return range(-a,a); }
    int index(int n){ return int(n*(*this)()); }
    float gaussian(){ return sqrtf(-2*logf(max(.0000001f,(*this)())))*cosf(tau*(*this)()); }
    bool chance(float p){ return (*this)()<p; }
    int sign(){ return next()&1?1:-1; }
    template<typename T> T choose(std::initializer_list<T> list) {
        return *(list.begin()+index(list.size()));
    }
    V circle(){ return bearing(tau*(*this)()); }
};

inline Mat roomGlass(Seed &light){
    Mat glass=mat(light.choose<U>({0xffc786,0xffd19d,0xfde3c2,0xffedda,0xd6e3e8}),LitWindow);
    return tint(glass,light.range(.643f,1.031f));
}

inline Frame spin(V pos,float angle) {
    float c=cosf(angle),s=sinf(angle);
    return {pos,V(c,s,0),V(-s,c,0),up};
}
inline Frame pitch(V pos,float angle) {
    float c=cosf(angle),s=sinf(angle);
    return {pos,east,V(0,c,s),V(0,-s,c)};
}
inline Frame turn(V pos,V axis,float angle) {
    return {pos,rotate(east,axis,angle),rotate(north,axis,angle),rotate(up,axis,angle)};
}
inline Frame facing(V pos,V forward,V top=up) {
    V x=unit(cross(forward,top)), y=unit(forward);
    return {pos,x,y,unit(cross(x,y))};
}
inline Frame stand(V pos,V z,V guide=east) {
    z=unit(z);
    V y=unit(cross(z,guide));
    if(length2(y)<.5f) y=perpendicular(z);
    return {pos,cross(y,z),y,z};
}
inline Frame scaled(V pos,V scale) {
    return {pos,scale.x*east,scale.y*north,scale.z*up};
}
inline V bezier(V a,V b,V c,float t){ return mix(mix(a,b,t),mix(b,c,t),t); }
inline V bezier(V a,V b,V c,V d,float t){ return mix(bezier(a,b,c,t),bezier(b,c,d,t),t); }
inline V spline(V a,V b,V c,V d,float t) {
    return b+.5f*t*((c-a)+t*((2*a-5*b+4*c-d)+t*(3*(b-c)+d-a)));
}
inline float signedPower(float a,float p){ return copysignf(powf(fabsf(a),p),a); }
inline V productNormal(const Frame &f,V n) {
    return unit(f.x*(n.x/length2(f.x))+f.y*(n.y/length2(f.y))+f.z*(n.z/length2(f.z)));
}
inline Mat blend(Mat a,Mat b,float t) {
    return (a&0xff000000)|pack(mix(rgb(a),rgb(b),t));
}

struct Mesh {
    vector<Vertex> v;
    vector<Face> f;
    Frame pose;

    struct Scope {
        Mesh &mesh;
        Frame old;
        Scope(Mesh &m,const Frame &q):mesh(m),old(m.pose){ m.pose=old.local(q); }
        ~Scope(){ mesh.pose=old; }
        Scope(const Scope&)=delete;
    };
    Scope place(Frame t){ return Scope(*this,t); }
    void clear(){ v.clear(); f.clear(); pose=Frame{}; }
    void reserve(size_t n){ v.reserve(n); f.reserve(n*3/2); }
    U vertex(V p,V n={},float u=0,float r=0) {
        U i=v.size();
        v.push_back({pose.point(p),length2(n)>1e-14f?encodeNormal(productNormal(pose,n)):0,u,r});
        return i;
    }
    void tri(U a,U b,U c,Mat m){ f.push_back({a,b,c,m}); }
    void quad(U a,U b,U c,U d,Mat m){ tri(a,b,c,m); tri(c,d,a,m); }
    void triangle(V a,V b,V c,Mat m){ tri(vertex(a),vertex(b),vertex(c),m); }
    void face(V a,V b,V c,V d,Mat m) {
        quad(vertex(a,{},0,0),vertex(b,{},1,0),vertex(c,{},1,1),vertex(d,{},0,1),m);
    }
    void plane(V center,V wide,V high,Mat m) {
        V x=wide*.5f,y=high*.5f;
        face(center-x-y,center+x-y,center+x+y,center-x+y,m);
    }
    void append(const Mesh &src) {
        U count=v.size();
        for(auto &a:src.v) vertex(a.pos,a.normal?normalOf(a.normal):V{},a.u,a.v);
        for(auto &a:src.f) tri(count+a.a,count+a.b,count+a.c,a.m);
    }

    // Extrusions use full dimensions. Bottom and top can have different footprints.
    void block(V p,V size,Mat m) {
        U k=v.size();
        V a=.5f*size;
        for(int i=0;i<8;i++) vertex(p+V(i&1?a.x:-a.x,i&2?a.y:-a.y,i&4?a.z:-a.z));
        quad(k,k+2,k+3,k+1,m); quad(k+4,k+5,k+7,k+6,m);
        quad(k,k+1,k+5,k+4,m); quad(k+1,k+3,k+7,k+5,m);
        quad(k+3,k+2,k+6,k+7,m); quad(k+2,k,k+4,k+6,m);
    }
    void bevel(V p,V size,float radius,Mat m,int steps=1) {
        if(radius<=0){ block(p,size,m); return; }
        radius=min(radius,.4999f*min({size.x,size.y,size.z}));
        V core=size*.5f-V(radius);
        V axis[]={east,north,up};
        for(int d=0;d<3;d++) for(int sign:{-1,1}) {
            V a=axis[d]*sign,b=axis[(d+1)%3],c=axis[(d+2)%3]*sign;
            int n=2*steps+2;
            auto edge=[&](int i){
                return i<=steps ? -float(steps-i)/steps : float(i-steps-1)/steps;
            };
            for(int j=0;j<n;j++) for(int i=0;i<n;i++) {
                V corner=a+b*(i<=steps?-1:1)+c*(j<=steps?-1:1);
                V normal=unit(a+edge(i)*b+edge(j)*c);
                U k=vertex(p+corner*core+normal*radius,normal);
                if(i && j) quad(k-n-1,k-n,k,k-1,m);
            }
        }
    }
    void beam(V a,V b,float w,float h,Mat m,V guide=up,float bevelRadius=0) {
        V axis=b-a;
        float len=length(axis);
        if(len<.000001f) return;
        V side=unit(cross(axis,guide));
        if(length2(side)<.25f) side=east;
        auto scope=place(stand((a+b)*.5f,axis,side));
        bevel({},V(w,h,len),bevelRadius,m);
    }
    void polygon(const vector<V> &loop,V rise,Mat side,Mat top) {
        U start=v.size(), count=loop.size();
        for(auto p:loop) vertex(p);
        for(auto p:loop) vertex(p+rise);
        for(U i=0;i<count;i++){
            U a=start+i,b=start+(i+1)%count;
            quad(a,b,b+count,a+count,side);
            if(i>0 && i+1<count) {
                tri(start,b,a,side);
                tri(start+count,a+count,b+count,top);
            }
        }
    }
    // Radius at each end, optional end caps. Facets are useful for spun machined details.
    void cone(V a,V b,float r0,float r1,Mat m,int steps=12,bool caps=true,bool smoothSides=true) {
        V delta=b-a;
        float len=length(delta);
        if(len<.000001f) return;
        V axis=delta/len, x=perpendicular(axis), y=cross(axis,x);
        float tilt=(r0-r1)/len;
        U start=v.size();
        for(int i=0;i<steps;i++) {
            float theta=tau*i/steps;
            V radial=x*cosf(theta)+y*sinf(theta);
            V n=smoothSides?unit(radial+axis*tilt):V{};
            vertex(a+r0*radial,n,float(i)/steps,0);
            vertex(b+r1*radial,n,float(i)/steps,len);
        }
        for(int i=0;i<steps;i++) {
            U j=start+2*i,k=start+2*((i+1)%steps);
            quad(j,k,k+1,j+1,m);
        }
        if(caps) {
            U k=v.size();
            for(int i=0;i<steps*2;i++) {
                V p=v[start+i].pos;
                v.push_back({p,0,0,0});
            }
            for(int i=1;i+1<steps;i++) {
                if(r0>0) tri(k,k+2*i+2,k+2*i,m);
                if(r1>0) tri(k+1,k+2*i+1,k+2*i+3,m);
            }
        }
    }
    void pipe(V a,V b,float r,Mat m,int steps=10,bool caps=true) {
        cone(a,b,r,r,m,steps,caps);
    }
    void lathe(V base,const vector<pair<float,float>> &profile,Mat m,int n=20,bool soft=false) {
        U start=v.size();
        for(int i=0;i<(int)profile.size();i++) {
            auto [r,h]=profile[i];
            auto [r0,h0]=profile[max(0,i-1)];
            auto [r1,h1]=profile[min(i+1,int(profile.size()-1))];
            for(int j=0;j<n;j++) {
                V radial=bearing(tau*j/n);
                V normal=soft?unit(radial*(h1-h0)+up*(r0-r1)):V{};
                vertex(base+radial*r+up*h,normal,float(j)/n,h);
                if(i) {
                    U k=start+(i-1)*n+j, l=start+(i-1)*n+(j+1)%n;
                    quad(k,k+n,l+n,l,m);
                }
            }
        }
    }

    template<class Func>
    void patch(int columns,int rows,Mat m,Func surface,bool normals=true) {
        float du=1.f/columns,dv=1.f/rows;
        U start=v.size();
        for(int j=0;j<=rows;j++) for(int i=0;i<=columns;i++) {
            float u=i*du,r=j*dv;
            V p=surface(u,r);
            vertex(p,{},u,r);
        }
        int stride=columns+1;
        for(int j=0;j<=rows;j++) for(int i=0;i<=columns;i++) {
            U k=start+j*stride+i;
            if(normals){
                V dx=v[i<columns?k+1:k].pos-v[i?k-1:k].pos;
                V dy=v[j<rows?k+stride:k].pos-v[j?k-stride:k].pos;
                V n=cross(dx,dy);
                if(length2(n)>1e-22f) v[k].normal=encodeNormal(n);
            }
            if(i&&j) quad(k-stride-1,k-stride,k,k-1,m);
        }
    }
    void oval(V center,V radii,Mat m,int n=12,int rows=0,float exponent=1) {
        if(!rows) rows=max(5,n/2);
        U start=v.size();
        for(int i=0;i<=rows;i++) {
            float theta=pi*(float(i)/rows-.5f);
            float c=max(0.f,cosf(theta));
            for(int k=0;k<n;k++){
                float a=tau*k/n;
                V p{c*cosf(a),c*sinf(a),sinf(theta)},normal=p;
                if(exponent!=1) {
                    p=V(signedPower(p.x,exponent),signedPower(p.y,exponent),signedPower(p.z,exponent));
                    normal=V(signedPower(normal.x,2-exponent),signedPower(normal.y,2-exponent),signedPower(normal.z,2-exponent));
                }
                vertex(center+radii*p,unit(normal/radii),float(k)/n,float(i)/rows);
                if(i) {
                    U a0=start+(i-1)*n+k,b0=start+(i-1)*n+(k+1)%n;
                    if(i>1) tri(a0,b0,b0+n,m);
                    if(i<rows) tri(b0+n,a0+n,a0,m);
                }
            }
        }
    }
    void ball(V p,float r,Mat m,int n=12){ oval(p,V(r),m,n); }
    void ring(V center,V axis,float radius,float thick,Mat m,int n=24,int sides=8) {
        auto scope=place(stand(center,axis));
        U start=v.size();
        for(int i=0;i<n;i++) {
            V radial=bearing(tau*i/n);
            for(int j=0;j<sides;j++) {
                float a=tau*j/sides;
                V normal=radial*cosf(a)+up*sinf(a);
                vertex(radial*radius+normal*thick,normal);
            }
        }
        for(int i=0;i<n;i++) for(int j=0;j<sides;j++) {
            U k=start+i*sides,l=start+(i+1)%n*sides;
            int jj=(j+1)%sides;
            quad(k+j,k+jj,l+jj,l+j,m);
        }
    }
    template<class Func>
    void sweep(int segments,int sides,Mat m,Func path,V guide=north) {
        V reference=guide;
        U start=v.size();
        for(int i=0;i<=segments;i++) {
            float u=float(i)/segments;
            auto [center,radius]=path(u);
            V dir=unit(path(min(1.f,u+.001f)).first-path(max(0.f,u-.001f)).first);
            V y=unit(cross(dir,reference));
            if(length2(y)<.1f) y=perpendicular(dir);
            reference=cross(y,dir);
            for(int j=0;j<sides;j++) {
                float a=tau*j/sides;
                V radial=cosf(a)*reference+sinf(a)*y;
                vertex(center+radial*radius,radial,u,float(j)/sides);
                if(i) {
                    U a=start+(i-1)*sides+j,b=start+(i-1)*sides+(j+1)%sides;
                    quad(a,b,b+sides,a+sides,m);
                }
            }
        }
    }
    void bend(V p,V q,V r,float radius,Mat m,int n=10,int sides=8) {
        sweep(n,sides,m,[&](float f){return pair{bezier(p,q,r,f),radius};});
    }
};

// Keep the fronds instanced like the rest of the street. A cluster pivots
// where its stems join the trunk, so the tree wells and bark stay planted.
struct PalmSpray {
    U mesh;
    Frame rest;
    V pivot;
    float phase;

    Frame pose(float t) const {
        float swell=1.57f*t-.244f*pivot.x+.081f*pivot.y;
        float gust=.013f*sinf(swell)+.009f*sinf(.59f*swell+.48f*phase);
        float twist=.008f*sinf(2.31f*swell+phase)+.003f*sinf(3.73f*swell+phase*2.52f);
        Frame sway=turn(pivot,unit(north+east*.364f),gust+twist);
        Frame lateral=turn({},east,.48f*gust-.69f*twist);
        return sway.local(lateral).local(Frame(-pivot)).local(rest);
    }
};
struct World {
    std::deque<Mesh> parts;
    vector<pair<U,Frame>> items;
    vector<PalmSpray> palms;
    U farShore=invalid;
    U create(){ parts.emplace_back(); return parts.size()-1; }
    void use(U id,const Frame &f){ items.emplace_back(id,f); }
    World(){ use(create(),Frame{}); }
    Mesh &set(){ return parts[0]; }
};
void staticSet(World &world);
V bayOffset(float t);
void animate(Mesh &m,Params &params,float t);
Camera camera(float t);
void sunLight(Params &p);
void skyTexture(Params &p);
void ocean(Params &p);
void saveFrame(const vector<Pixel>&,const Params &,const string &file);
void bridge(Mesh &m);
void bridgeVehicles(Mesh &m,float t,float sample);
void island(Mesh &m);
void background(World &world);
void street(World &world);
void promenade(World &world);
void boats(Mesh &,Params &,float,float);
void actors(Mesh &,float);
void traffic(Mesh &,float);
void lettering(Mesh &m,V center,V right,V top,const string &str,float height,Mat ink,
               float weight=1.55f,float ratio=.91f,float spacing=3.17f,float extrusion=0);
