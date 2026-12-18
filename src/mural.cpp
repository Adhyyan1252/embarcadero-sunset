#include "mesh.hpp"

namespace {
// Painted strokes in wall space. The small depth offsets keep overlapping
// inks ordered without giving the painting a relief shadow.
const Mat indigo=mat(0x605365,PaintedSiding),sepia=mat(0x774e54,PaintedSiding),ink=mat(0x565368,PaintedSiding);
const Mat rust=mat(0xaa6b68,PaintedSiding),blush=mat(0xce8d7e,PaintedSiding),cream=mat(0xf0d4b6,PaintedSiding);
const Mat slate=mat(0x7b7c91,PaintedSiding),foam=mat(0xcac6ca,PaintedSiding),coral=mat(0xb9766b,PaintedSiding);

void ellipse(Mesh &m,V center,float a,float b,float angle,Mat color,int n=19){
    V u=V(cosf(angle),0,sinf(angle))*a;
    V v=V(-sinf(angle),0,cosf(angle))*b;
    U hub=m.vertex(center);
    for(int i=0;i<n;i++){
        float theta=tau*i/n;
        m.vertex(center+u*cosf(theta)+v*sinf(theta));
        m.tri(hub,hub+i+1,hub+(i+1)%n+1,color);
    }
}

struct Stroke {
    V p,tangent;
    float width;
};

// A strand tapers continuously along its centerline, including its curl.
// Sample the suckers by length so they follow the turns around the tips.
void arm(Mesh &m,const vector<pair<float,float>> &path,float width,float layer,int side){
    vector<V> knot;
    for(auto [x,z]:path)knot.push_back({x,-layer,z});
    vector<Stroke> line;
    float lengthSoFar=0,next=width*.93f;
    int segments=int(knot.size())-1;
    for(int i=0;i<segments;i++){
        V a=knot[max(0,i-1)],b=knot[i],c=knot[i+1],d=knot[min(segments,i+2)];
        for(int j=0;j<(i+1==segments?11:10);j++){
            float t=.1f*j;
            float f=(i+t)/segments;
            V p=spline(a,b,c,d,t);
            V tangent=unit(spline(a,b,c,d,t+.01f)-spline(a,b,c,d,t-.01f));
            V across=cross(tangent,north)*side;
            float radius=.016f+width*powf(1-f,1.134f)*(.943f+.113f*sinf(tau*1.58f*f));
            if(!line.empty())lengthSoFar+=length(p-line.back().p);
            if(lengthSoFar>=next && radius>.044f){
                V center=p+across*(radius*.393f)-north*.00041f;
                float angle=atan2f(tangent.z,tangent.x);
                if(radius>.083f){
                    V outer=p+across*(radius*.739f)-north*.00045f+tangent*(radius*.32f);
                    ellipse(m,outer,radius*.139f,radius*.115f,angle,indigo,10);
                    ellipse(m,outer-north*.00013f,radius*.101f,radius*.078f,angle,foam,9);
                    ellipse(m,outer-north*.00025f,radius*.059f,radius*.044f,angle,ink,8);
                }
                ellipse(m,center,radius*.35f,radius*.286f,angle,ink,11);
                ellipse(m,center-north*.00017f,radius*.274f,radius*.229f,angle,foam,11);
                ellipse(m,center-north*.00031f,radius*.162f,radius*.134f,angle,indigo,10);
                ellipse(m,center-north*.00043f+up*(radius*.16f),radius*.093f,radius*.032f,angle,cream,8);
                next=lengthSoFar+max(.044f,radius*.737f);
            }
            line.push_back({p,across,radius});
        }
    }
    const float boundary[]={-1,-.927f,-.73f,-.49f,-.347f,-.21f,-.118f,-.021f,.689f,.913f,1};
    const Mat colors[]={indigo,sepia,rust,blush,coral,sepia,ink,slate,foam,ink};
    for(size_t i=1;i<line.size();i++){
        auto at=[&](int j,int band){
            auto &s=line[j];
            return s.p+s.tangent*(s.width*boundary[band])-north*(.00021f*j/line.size());
        };
        for(int band=0;band<10;band++){
            float grain=.952f+.084f*sinf(i*1.827f+band*.32f);
            Mat color=tint(colors[band],grain);
            m.face(at(i-1,band),at(i,band),at(i,band+1),at(i-1,band+1),color);
        }
    }
}

void mantle(Mesh &m){
    V p{1.831f,-.0051f,1.204f};
    // A succession of glazes, with hatching across the rounded mantle.
    ellipse(m,p,.968f,.716f,.562f,indigo,45);
    for(int i=0;i<12;i++){
        float f=i/11.f;
        V c=p+V(-.133f*f,-.00021f-.000092f*i,.156f*f);
        ellipse(m,c,.925f-.493f*f,.662f-.399f*f,.562f,blend(sepia,coral,sqrtf(f)),44);
    }
    ellipse(m,{2.418f,-.0066f,1.224f},.565f,.708f,.237f,sepia,34);
    ellipse(m,{2.34f,-.0068f,1.313f},.489f,.571f,.279f,rust,33);
    Seed s(705016);
    for(int i=0;i<427;i++){
        V d=s.circle()*sqrtf(s());
        float x=d.x*.741f,z=d.y*.511f;
        V spot=p+V(x*.848f-z*.53f,-.0021f,x*.53f+z*.848f);
        ellipse(m,spot,s.range(.009f,.033f),s.range(.003f,.014f),.91f,s.chance(.8f)?rust:blush,6);
    }
    // Interrupted fan of darker contour strokes under the eye.
    for(int i=0;i<32;i++){
        float a=i*.095f;
        V origin{2.233f,-.00756f,1.523f};
        V radial{cosf(a),0,-sinf(a)};
        V tangent=cross(radial,north);
        V begin=origin+radial*s.range(.212f,.282f);
        V end=origin+radial*s.range(.284f,.461f);
        m.triangle(begin-tangent*.007f,end,begin+tangent*.006f,s.chance(.28f)?blush:sepia);
    }
    for(int i=0;i<22;i++){
        V base=p+V(-.648f+i*.046f,-.0023f,-.222f+i*.013f);
        V turn=base+V(-.112f,0,.117f);
        V end=turn+V(-.056f,0,.138f);
        m.triangle(base,turn-east*.012f,turn,sepia);
        m.triangle(turn-east*.012f,turn,end,sepia);
    }
    V eye{2.248f,-.0079f,1.614f};
    ellipse(m,eye,.295f,.263f,.551f,sepia,32);
    ellipse(m,eye-north*.00021f,.281f,.233f,.551f,coral,30);
    ellipse(m,eye-V(.013f,.00044f,.021f),.177f,.151f,.496f,indigo,32);
    ellipse(m,eye-north*.00061f,.133f,.108f,.496f,cream,30);
    ellipse(m,eye-north*.00081f,.102f,.089f,.496f,slate,30);
    ellipse(m,eye+V(.011f,-.001f,.014f),.092f,.047f,.434f,indigo,23);
    ellipse(m,eye+V(-.029f,-.0013f,.036f),.027f,.021f,.1f,cream,12);
}
}

void octopus(Mesh &m) {
    // Original dockside illustration in oxide red and blue-grey.
    arm(m,{{1.9f,.95f},{1.23f,1.37f},{.68f,2.09f},{.88f,2.76f},
            {1.35f,3.069f},{1.55f,2.86f},{1.364f,2.69f},{1.284f,2.83f}},.194f,.001f,1);
    arm(m,{{2.51f,1.31f},{3.01f,1.88f},{2.66f,2.583f},{2.78f,2.904f},
            {3.11f,2.769f},{3.14f,2.28f},{2.34f,2.43f},{2.196f,2.969f},
            {2.06f,3.153f},{1.953f,3.076f}},.225f,.0021f,-1);
    arm(m,{{2.39f,1.28f},{3.01f,1.12f},{3.36f,1.635f},{3.22f,1.902f},
            {3.057f,1.84f},{3.127f,1.65f}},.211f,.0032f,1);
    arm(m,{{1.826f,.816f},{1.091f,.732f},{.661f,1.269f},{.772f,1.898f},
            {1.219f,2.296f},{1.574f,2.226f},{1.583f,2.059f},{1.427f,2.055f}},.239f,.0043f,-1);
    mantle(m);
    ellipse(m,{.97f,-.014f,2.872f},.143f,.087f,.214f,sepia);
    ellipse(m,{.946f,-.0146f,2.883f},.114f,.073f,.214f,cream);
    ellipse(m,{.912f,-.0151f,2.912f},.029f,.022f,.39f,ink);
    m.triangle({.883f,-.0156f,2.908f},{.708f,-.0156f,2.832f},{.895f,-.0156f,2.859f},sepia);
    m.triangle({1.063f,-.0152f,2.902f},{.958f,-.0152f,3.11f},{.943f,-.0152f,2.941f},foam);
    arm(m,{{2.683f,1.013f},{3.107f,1.387f},{3.45f,2.07f},{4.212f,1.95f},
            {4.571f,2.215f},{4.751f,2.833f},{5.441f,2.9f},{5.573f,3.154f},
            {5.21f,3.207f},{5.142f,3.067f},{5.292f,3.039f}},.274f,.0095f,-1);
    arm(m,{{2.868f,1.084f},{2.72f,.572f},{3.22f,.355f},{3.611f,.622f},
            {3.68f,1.213f},{3.401f,1.299f},{3.33f,.86f},{3.53f,.619f},
            {3.87f,.635f},{4.15f,1.101f}},.201f,.0106f,1);
    arm(m,{{1.842f,.701f},{1.149f,.526f},{.434f,1.103f},{.329f,1.842f},
            {.621f,2.362f},{.489f,2.759f},{.258f,2.739f},{.241f,2.586f}},.238f,.0117f,1);
    arm(m,{{3.334f,.478f},{2.904f,.853f},{2.379f,.489f},{1.88f,.537f},
            {1.348f,.894f},{1.212f,.612f},{1.603f,.286f},{1.091f,.177f},
            {.653f,.404f},{.295f,.284f}},.223f,.0128f,-1);
}
