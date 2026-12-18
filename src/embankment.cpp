#include "wharf.hpp"

namespace {
using namespace wharf;
const Mat foundation=mat(0x938573,Pier),cap=mat(0xa49b89,Aggregate);
const Mat joint=mat(0x635f57,Concrete),iron=mat(0x625a4f,WearPlate);
const Mat glass=mat(0x64695d,GlassBlock),concrete=mat(0xaea392,Walkway);

// The promenade widens into the two pier aprons, Rincon Park and the
// ferry plazas. The street-side glass ribbon follows the historical seawall.
float deckWidth(float s){
    if(s<366)return 11.6f;
    if(s<371)return 26.8f;
    if(s<408)return 11.6f;
    if(s<640)return 12.35f+11.f*smooth(394,424,s)*smooth(638,612,s);
    if(s<661)return 12.35f-1.54f*smooth(640,645,s);
    if(s<664)return 10.81f+(s-661.f)*7.69f;
    if(s<713)return 33.88f+(s-664.f)*.332f;
    if(s<715)return 50.148f-8.98f*(s-713);
    if(s<800)return 32.188f+(s-715)*.435f;
    if(s<1029){
        // Project each section onto the straight Bay Trail seawall.
        Frame frame=roadFrame(s);
        const V normal{.712881f,.701285f,0};
        float projected=dot(V(-169.21f,789.263f,0)-frame.p,normal)/dot(frame.x,normal)+1.82f;
        return mix(projected,9.916f,smooth(1001,1029,s));
    }
    if(s<1144)return 9.916f;
    if(s<1147)return mix(9.916f,19.01f,(s-1144)/3);
    if(s<1207)return 19.01f;
    if(s<1622)return 19.01f+33.481f*smooth(1207,1213,s)*smooth(1622,1544,s);
    if(s<2534)return 19.01f-5.62f*smooth(1952,1998,s)*smooth(2474,2421,s)
                 +8.37f*smooth(2182,2221,s)*smooth(2299,2283,s);
    if(s<2780)return 19.01f+62.42f*smooth(2534,2554,s)*smooth(2780,2756,s);
    if(s<3284)return 19.01f+11.39f*smooth(2894,2965,s);
    if(s<3600)return 30.4f+16.f*smooth(3284,3336,s);
    if(s<3760)return 46.4f-23.82f*smooth(3600,3655,s);
    return 22.58f+21.87f*smooth(3791,3864,s);
}
void retainingWall(Mesh &m){
    for(float a=166;a<quayEnd;a+=1.5f) {
        float b=a+1.5f;
        V p=roadPoint(deckWidth(a),a,quay-.027f),q=roadPoint(deckWidth(b),b,quay-.027f);
        m.face(p-up*6.2f,q-up*6.2f,q,p,foundation);
        m.face(roadPoint(-.06f,a,quay-.027f),p,q,roadPoint(-.06f,b,quay-.027f),cap);
        if(a<=northBend)continue;
        // Inland fill below the street and building foundations.
        V u=roadPoint(-46,a,streetLevel-.17f),v=roadPoint(-46,b,streetLevel-.17f);
        V a0=roadPoint(-435,a,streetLevel-.17f);
        V b0=roadPoint(-435,b,streetLevel-.17f);
        m.face(a0,u,v,b0,foundation);
        m.triangle(a0,b0,V(-1530,698,streetLevel-.17f),foundation);
    }
    for(auto range:vector<pair<float,float>>{{371,408},{642,660.92f},{696,712},{716,795},{803,1029},
                                                {1156,1192.34f},{1195.82f,1207},{1548,1591},{1688,1707},{1779,1808},
                                                {1875,1905},{1911,1938},{2101,2124},{2211,2249},
                                                {2306,2323},{2893,2901},{3104,3117},{3227,3275},
                                                {3637,3676},{3752,3772},{3801,3884}}){
        float s=range.first;
        while(s<range.second){
            float stop=min(s+(s>790&&s<1030?6.2f:19.81f),range.second);
            V a=roadPoint(deckWidth(s)-.263f,s,quay);
            V b=roadPoint(deckWidth(stop)-.263f,stop,quay);
            if(length(b-a)>1)waterfrontRail(m,a,b,true);
            s=stop;
        }
    }
}
void pavement(World &world) {
    Mesh &m=world.set();
    Seed seed(94228);
    constexpr float bay=1.524f;
    for(int panel=107;panel*bay<quayEnd;panel++){
        float a=panel*bay,b=a+bay;
        float half=panel%8==0?.009f:.0042f;
        auto panelFace=[&](float x,float y,float height,Mat finish){
            float start=a+half,end=b-.004f;
            m.face(roadPoint(x,start,height),roadPoint(y,start,height),
                   roadPoint(y,end,height),roadPoint(x,end,height),finish);
        };
        if(panel>=123){
            panelFace(.006f,.278f,quay+.002f,tint(cap,seed.range(.917f,1.061f)));
            Mat path=mat(0x978c7b,Walkway);
            if(a>3409&&a<3575)path=mat(0x837367,ApronPaver);
            for(auto [x,y]:vector<pair<float,float>>{{.287f,1.441f},{1.449f,2.967f},{2.976f,4.411f},{5.949f,8.975f}})
                panelFace(x,y,quay-seed.range(0,.0014f),tint(x>5?concrete:path,seed.range(.917f,1.06f)));
            panelFace(.02f,8.981f,quay-.004f,joint);
            V curb=roadPoint(.012f,a,quay),other=roadPoint(.012f,b,quay);
            m.face(curb,other,other-up*.17f,curb-up*.17f,cap);
        }
        if(panel>=108){
            panelFace(4.417f,5.943f,quay+.002f,tint(cap,seed.range(.918f,1.064f)));
            panelFace(5.066f,5.294f,quay+.0024f,joint);
        }
        float width=deckWidth(a),next=deckWidth(b);
        float z=quay-.011f;
        if(a>389){
            int n=1+int((max(width,next)-8.98f)/3.048f);
            for(int i=0;i<n;i++){
                float minX=8.98f+3.048f*i;
                Mat surface=tint(concrete,seed.range(.916f,1.054f));
                m.face(roadPoint(min(width,minX+.005f),a+half,z),roadPoint(min(width,minX+3.04f),a+half,z),
                    roadPoint(min(next,minX+3.04f),b-.004f,z),roadPoint(min(next,minX+.005f),b-.004f,z),surface);
            }
        }
    }
    for(int i=802;i*.2032f<powell;i++){
        float s=(i+.5f)*.2032f;
        Frame p=roadFrame(s).local(Frame({ribbonX,0,quay+.0027f}));
        m.plane(p.p,p.x*.195f,p.y*.192f,tint(glass,seed.range(.79f,1.16f)));
    }
    for(float a=3409.4f;a<3574.5f;a+=2.5f){
        float b=a+2.5f,z=quay+.006f;
        m.face(roadPoint(1.54f,a,z),roadPoint(45,a,z),roadPoint(45,b,z),roadPoint(1.54f,b,z),
               mat(0x9c856e,ApronPaver));
        for(float off:{3.79f,5.943f}){
            m.face(roadPoint(off,a,z+.004f),roadPoint(off+.062f,a,z+.004f),
                 roadPoint(off+.062f,b,z+.004f),roadPoint(off,b,z+.004f),cap);
        }
    }
    U grate=world.create();
    Mesh &detail=world.parts[grate];
    detail.pipe(-up*.007f,up*.004f,.392f,iron,36);
    for(float r:{.11f,.248f,.349f,.368f})detail.ring(up*.006f,up,r,.004f,joint,32,5);
    for(int j=0;j<24;j++){
        V arm=bearing(tau*j/24);
        detail.beam(arm*.129f+up*.004f,arm*.343f+up*.004f,.014f,.007f,joint);
    }
    lettering(detail,up*.008f,east,north,"SF",.087f,iron);
    U bin=world.create();
    trashCan(world.parts[bin],{},false);
    for(float s=193;s<quayEnd;s+=seed.range(13.4f,36.2f)){
        world.use(grate,roadFrame(s).local(spin({seed.range(1.16f,4.01f),0,quay},seed.around(2))));
        if(!atCrossing(s,5)&&seed.chance(.394f))
            world.use(bin,roadFrame(s).local(Frame({.856f,0,quay})));
    }
}
}
void embankment(World &world){
    retainingWall(world.set());
    pavement(world);
}
