#include "wharf.hpp"

namespace {
const Mat dark=mat(0x212e32,Rail),paint=mat(0x3e4d51,Rail),bar=mat(0x566366,Rail);
const Mat screw=mat(0xafafaa,Metal),graphite=mat(0x2d3739,Enamel);
const Mat alloy=mat(0x979797,Galvanized);
const Mat topPaint=mat(0x48595b,Handrail);
}
void waterfrontRail(Mesh &m,V from,V to,bool full){
    float length0=length(to-from);
    int count=roundf(length0/1.9812f);
    float spacing=length0/count;
    V x=unit(to-from);
    auto rail=m.place(Frame(from,x,cross(up,x),up));
    Seed s(251682);
    for(int i=0;i<=count;i++){
        float a=spacing*i;
        V p{a,0,0};
        bool detail=full && (length0<42 || abs(m.pose.point(p).y+50)<31);
        m.bevel(p+up*.027f,{.213f,.289f,.051f},.007f,dark);
        for(int sign:{-1,1}){
            for(int d:{-1,1}) {
                V bolt=p+V(.072f*d,.096f*sign,.047f);
                m.cone(bolt,bolt+up*.029f,.017f,.017f,alloy,6,true,false);
            }
            V joint=p+V(.037f*sign,0,0);
            m.beam(joint+up*.051f,joint+up*.996f,.014f,.124f,paint,north,detail?.0025f:0);
            m.face(joint+V(0,.095f,.966f),joint+V(0,.055f,1.06f),
                   joint+V(0,-.06f,1.061f),joint+V(0,-.089f,.951f),dark);
            for(float z:{.164f,.894f}){
                V tap=joint+up*z;
                m.pipe(tap-north*.067f,tap+north*.064f,.012f,screw,6);
            }
        }
        m.block(p+up*.517f,{.064f,.047f,.97f},dark);
        m.bevel(p+up*.091f,{.11f,.166f,.087f},.009f,paint);
        m.bevel(p+up*1.022f,{.139f,.133f,.044f},.005f,graphite);
        V mid=p+up*1.071f;
        m.pipe(mid-east*.052f,mid+east*.053f,.057f,paint,18);
        if(detail){
            for(int d:{-1,1}){
                V q=mid+east*(d*.045f);
                m.ring(q,east,.0574f,.0021f,bar,21,5);
                m.pipe(q+north*.053f,q+north*.061f,.0061f,screw,6);
            }
        }
        if(i==count) break;
        V next=p+east*spacing;
        m.pipe(mid+.037f*east,next+up*1.071f-east*.037f,.052f,tint(topPaint,s.range(.954f,1.042f)),detail?28:12,false);
        for(float z:{.143f,.923f}){
            m.beam(p+V(.04f,0,z),next+V(-.04f,0,z),.046f,.047f,paint,up,detail?.004f:0);
            m.beam(p+V(.041f,0,z+.02f),next+V(-.041f,0,z+.02f),.056f,.009f,bar);
        }
        int bars=ceilf((spacing-.08f)/.115f);
        for(int k=1;k<bars;k++) {
            float x=a+.036f+(spacing-.072f)*k/bars;
            V q{x,0,.162f};
            m.pipe(q,q+up*.747f,.0107f,tint(paint,s.range(.9f,1.06f)),detail?8:5,false);
            if(detail) {
                m.pipe(q,q+up*.019f,.015f,dark,7,false);
                m.pipe(q+up*.71f,q+up*.74f,.014f,dark,7,false);
            }
        }
    }
}
