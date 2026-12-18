#include "pedestrian.hpp"

namespace passersby {
namespace {

// Rings follow the angle bisector of the two bones near a joint. This
// keeps the cloth continuous as the inside of a bent knee compresses.
struct LimbAxis {
    V start,mid,end,upper,lower,left;
    LimbAxis(V a,V b,V c):start(a),mid(b),end(c),upper(unit(b-a)),lower(unit(c-b)){
        V axis=unit(upper+lower);
        left=unit(east-axis*axis.x);
    }
    Frame at(float t) const {
        float k=smooth(.39f,.59f,t);
        V joint=unit(mix(upper,lower,k));
        V front=unit(cross(left,joint));
        V side=cross(joint,front);
        V a=mix(start,mid,t*2),b=mix(mid,end,2*t-1);
        V point=mix(a,b,smooth(.432f,.568f,t));
        return {point,side,front,joint};
    }
};
}

void Figure::body() {
    auto pose=m.place(p.upper);
    m.oval({0,-.009f,.011f},{s.hip*.159f,s.build*.118f,.121f},s.trousers,near()?18:8,near()?10:5,.829f);
    if(!near()){
        m.cone({0,.006f,.489f},{0,.029f,.696f},.076f*s.shoulder,.055f*s.head,s.skin,9);
        return;
    }
    // Flared clavicular base, soft throat and a pair of tendons that
    // turn with the face. The back rises into the occipital hairline.
    const Section neck[]={{.476f,.094f,.054f,.075f},{.529f,.079f,.053f,.066f},
                          {.573f,.059f,.051f,.059f},{.614f,.052f,.05f,.057f},
                          {.66f,.054f,.05f,.06f},{.709f,.061f,.05f,.067f}};
    m.patch(close()?34:18,close()?19:10,s.skin,[&](float u,float v) {
        float z=mix(.476f,.71f,v);
        V section=profile(neck,z);
        float angle=tau*(u-.5f);
        float a=angle-p.glance*smooth(.507f,.704f,z);
        float muscle=.0048f*blob(abs(angle)-(.29f+1.397f*v),.211f);
        muscle+=.0037f*blob(angle,.35f)*blob(z-.598f,.018f);
        float depth=cosf(angle)>0?section.y:section.z;
        float width=s.head*(s.woman?.913f:1.043f);
        float center=mix(.008f,.029f,smooth(.496f,.688f,z));
        return V(sinf(a)*(section.x+muscle)*width,
                 center+cosf(a)*(depth+muscle)*width,z);
    });
}

void Figure::leg(int d){
    const Limb &limb=p.side(d);
    LimbAxis bone(limb.hip,limb.knee,limb.ankle);
    float fill=s.woman?.972f:1.f;
    bool tights=!s.shorts && finish(s.trousers)==Fabric;
    float loose=tights?.21f:s.shorts?1.43f:1;
    float phase=s.phase*tau+d*1.73f;
    // Cross section from the pelvis to the cuff (horizontal radius,
    // forward radius, rear radius). Positive offsets follow the leg.
    const Section shape[]={
        {-.076f,.069f,.077f,.082f},{.005f,.094f,.114f,.13f},
        {.093f,.094f,.113f,.112f},{.219f,.084f,.104f,.09f},
        {.354f,.067f,.079f,.073f},{.478f,.058f,.068f,.059f},
        {.554f,.056f,.058f,.056f},{.689f,.056f,.044f,.068f},
        {.791f,.048f,.037f,.061f},{.914f,.034f,.036f,.041f},
        {1.024f,.033f,.037f,.039f}};
    float cuff=s.shorts?.356f+.091f*s.phase:s.woman?.946f:1.003f;
    auto surface=[&](float a,float t,bool clothed){
        V rad=profile(shape,t);
        Frame cross=bone.at(t);
        float c=cosf(a),q=sinf(a);
        float front=rad.y*q,back=rad.z*q;
        float sag=0,fold=0,seam=0;
        if(clothed){
            float k=smooth(.41f,.91f,t);
            float room=s.shorts?.015f+.017f*smooth(.07f,.36f,t):.004f+.024f*k;
            float bend=1-dot(bone.upper,bone.lower);
            float joint=(.72f+.74f*bend)*blob(t-.52f,.094f)+.79f*blob(t-.961f,.068f)+.67f*blob(t-.143f,.071f);
            float arg=77.41f*t+5.61f*c+3.1f*q+phase+.61f*bend+.61f*d*sinf(p.step)*t;
            float ridge=sinf(arg+.87f*sinf(6.84f*a+phase+12.37f*t));
            float wrinkles=joint*(.0067f*ridge-.0041f*sinf(1.63f*arg+2.79f*c));
            float vertical=.0036f*sinf(7*a+phase+8.96f*t)+.0021f*sinf(16*a-4.57f*t);
            vertical-=.0047f*blob(q+.83f,.31f)*blob(t-.37f,.091f);
            fold=loose*(room+vertical+wrinkles);
            seam=.0025f*blob(q,.092f);
            sag=loose*smooth(cuff-.053f,cuff,t)*(.0041f*c+.0094f*q+.0047f*cosf(5*a+phase));
        }
        V point=cross.point({c*(rad.x*s.leg*fill+fold+seam),
                             (q>0?front:back)*s.leg+q*fold,sag});
        // Keep the upper leg tucked under the hem even at heel strike.
        if(t<.232f && !p.sitting) {
            V r=point-p.upper.p;
            float x=dot(r,p.upper.x),y=dot(r,p.upper.y);
            float width=s.hip*.176f,depth=(y>0?.116f:.138f)*(.42f+.58f*s.build);
            float excess=sqrtf(sqr(x/width)+sqr(y/depth));
            float retain=1.f-1.f/max(1.f,excess);
            point-=(p.upper.x*x+p.upper.y*y)*(retain*smooth(-.139f,-.061f,dot(r,p.upper.z)));
        }
        return point;
    };
    int sides=close()?29:near()?17:lod?10:6;
    int rows=close()?47:near()?23:lod?11:6;
    if(lod){
        // Cover the moving ankle between a cropped cuff and the shoe tongue.
        auto sock=m.place(stand(limb.ankle,unit(limb.knee-limb.ankle)));
        Mat knit=s.id%2?obsidian:cream;
        m.cone({0,0,-.042f},{0,0,.086f},.038f,.036f,knit,near()?15:8);
        if(s.shorts)m.pipe({0,0,.077f},{0,0,.089f},.043f,knit,near()?15:8);
    }
    if(s.shorts) {
        m.patch(sides,rows/2+2,s.skin,[&](float a,float t){
            return surface(a*tau,mix(cuff-.046f,1.036f,t),false);
        });
        rows=rows/2+2;
    }
    m.patch(sides,rows,s.trousers,[&](float a,float t){
        return surface(a*tau,mix(-.057f,cuff,t),true);
    });
    if(!lod) return;
    Mat thread=tint(s.trousers,1.27f);
    m.patch(sides,2,tint(s.trousers,.77f),[&](float a,float t){
        V rim=surface(a*tau,cuff,true);
        return mix(rim,bone.at(cuff).p,.45f*t);
    });
    if(!near())return;
    float angle=d==1?0.f:pi;
    auto path=[&](float x,float t){
        return surface(angle+x*d,t,true)+bone.at(t).x*(d*.0021f);
    };
    for(int e:{-1,1}){
        m.sweep(rows,4,e>0?thread:tint(s.trousers,.63f),[&](float t){
            return pair{path(.052f*e,mix(.045f,cuff,t)),.00133f};
        },east);
    }
    m.sweep(sides,5,thread,[&](float t){
        V q=surface(t*tau,cuff-.012f,true);
        return pair{q,.00183f};
    },up);
    if(tights || p.sitting)return;
    // Yoke, pocket welt, and double row of contrasting topstitching.
    m.sweep(13,5,thread,[&](float t){return pair{path(.09f+.876f*t,.164f-.133f*t*t),.00214f};},north);
    if(!close())return;
    auto pocket=[&](float x,float y){
        float a=mix(.589f,1.93f,x);
        return path(-a,.056f+y*(.122f+.041f*(1-abs(2*x-1))))-north*.005f;
    };
    m.patch(14,9,tint(s.trousers,1.092f),pocket);
    for(float offset:{.036f,.083f}){
        for(int j=0;j<2;++j) {
            m.sweep(16,4,thread,[&](float t){
                return pair{pocket(t,j?1-offset:offset)-north*.0015f,.0011f};
            },north);
            m.sweep(10,4,thread,[&](float t){
                return pair{pocket(j?1-offset:offset,t)-north*.0015f,.0011f};
            },north);
        }
    }
}

void Figure::trainer(int d){
    auto foot=m.place(p.side(d).foot);
    float size=s.woman?.925f:1;
    auto fit=m.place(scaled({},V(size,size,1)));
    if(!lod){
        m.oval({0,.062f,.052f},{.052f,.139f,.052f},s.shoes,7,4,.79f);
        return;
    }
    int n=close()?24:near()?16:10;
    // The last is widest over the ball of the foot and lower at the toe.
    auto sole=[&](float theta,float t){
        float x=cosf(theta),y=sinf(theta);
        float u=.5f*(1+y);
        float width=.055f+.015f*blob(u-.764f,.245f)-.005f*blob(u-.412f,.121f);
        float toe=smooth(.75f,.99f,u);
        V point{signedPower(x,.671f)*width-.009f*d*toe,.061f+.139f*signedPower(y,.77f),
                -.002f+toe*.021f+.006f*blob(u,.07f)+t*(.04f-.01f*u)};
        return point;
    };
    auto upper=[&](float angle,float t){
        float x=cosf(angle),y=sinf(angle);
        V edge=sole(angle,1);
        float rise=t*(.091f-.043f*smooth(-.25f,.38f,y));
        V collar{.041f*x,.044f*y,edge.z+.083f};
        V mid=mix(edge,collar,.18f)+up*(rise*.57f+.017f);
        V pt=mix(bezier(edge,mid,collar,t),edge+up*rise,.18f*sin(pi*t));
        pt.z-=.028f*smooth(.014f,.114f,pt.y)*sin(pi*t);
        pt.z+=.017f*smooth(.034f,.048f,pt.y)*smooth(.098f,.067f,pt.y)*t;
        return pt;
    };
    m.patch(n,2,s.sole,[&](float a,float t){return sole(tau*a,t);});
    m.patch(n,1,mat(0x353332,Rubber),[&](float a,float t){
        return mix(sole(tau*a,0),V(0,.061f,0),t);
    });
    m.patch(n,lod==1?4:9,s.shoes,[&](float a,float t){return upper(tau*a,t);});
    m.patch(n,1,tint(s.shoes,.52f),[&](float a,float t){return mix(upper(tau*a,1),up*.081f,t);});
    if(!near())return;
    Mat accent=blend(s.shoes,cream,.5f);
    for(int side:{-1,1}){
        float root=side>0?0:pi;
        m.patch(9,2,accent,[&](float u,float v){
            V p=upper(root+side*(-.326f+1.01f*u),.105f+.207f*(1-u)+v*.104f);
            return p+east*(side*.0012f);
        });
        m.sweep(12,5,accent,[&](float u){
            return pair{upper(root+side*(-1.3f+.96f*u),.68f-.48f*u),.0017f};
        },north);
    }
    m.sweep(n,5,s.sole,[&](float t){return pair{sole(t*tau,.901f),.00244f};},up);
    if(!close())return;
    Mat lace=tint(blend(s.shoes,cream,.636f),.94f);
    for(int j=0;j<5;++j){
        float t=.44f+.112f*j;
        for(int e:{-1,1})m.sweep(6,4,lace,[&](float u){
            return pair{upper(.5f*pi+e*(u-.5f)*1.28f,t+u*.073f)+up*.0018f,.00269f};
        },up);
    }
    for(int i=0;i<12;i++){
        float y=i*.017f-.052f;
        m.beam({-.051f,y,0},{.051f,y+.005f,0},.009f,.005f,mat(0x393637,Rubber));
    }
}

void Figure::arm(int d) {
    auto &arm=p.side(d);
    LimbAxis bone(arm.shoulder,arm.elbow,arm.wrist);
    const Section dimensions[]={{-.105f,.011f,.015f,.012f},{-.072f,.045f,.049f,.044f},
        {.026f,.068f,.071f,.067f},{.151f,.063f,.061f,.066f},{.289f,.055f,.057f,.061f},
        {.431f,.043f,.052f,.049f},{.5f,.043f,.044f,.044f},{.631f,.047f,.049f,.044f},
        {.782f,.039f,.041f,.037f},{.956f,.026f,.031f,.027f},{1.037f,.024f,.027f,.026f}};
    float cuff=s.longSleeve?.948f:s.printed?.415f:s.woman?.239f:.298f;
    auto shape=[&](float x,float t,float cloth){
        Frame a=bone.at(t);
        V rad=profile(dimensions,t);
        float angle=tau*x;
        float c=cosf(angle),q=sinf(angle);
        float roll=.003f*cosf(7*angle+5*t+s.phase*tau)*sinf(13*t)+.002f*cosf(11*angle-7*t);
        roll+=.0061f*blob(t-.55f,.178f)*sinf(76*t+4.73f*c+3.27f*q+6*s.phase);
        float room=mix(.009f,.017f,smooth(.112f,.398f,t));
        if(s.longSleeve) {
            room-=.011f*smooth(.81f,.932f,t);
            roll+=.0041f*sinf(86*t+5.22f*c+3.7f*q)*blob(t-.799f,.122f);
        }
        float radius=cloth*(room+roll)*smooth(-.107f,.011f,t);
        float bend=q<0?rad.z:rad.y;
        V point=a.point({c*(rad.x*s.arm+radius),q*(bend*s.arm+radius),0});
        return point-p.upper.x*(d*.039f*smooth(.104f,-.109f,t));
    };
    int n=close()?20:near()?14:lod?9:6;
    int k=close()?24:near()?15:lod?8:5;
    m.patch(n,k,s.skin,[&](float a,float v){return shape(a,mix(cuff-.05f,1.024f,v),0);});
    m.patch(n,k,s.sleeve,[&](float a,float v){return shape(a,mix(-.104f,cuff,v),1);});
    if(s.printed && s.longSleeve) {
        cuff=.426f;
        m.patch(n,k/2,s.shirt,[&](float a,float v){return shape(a,mix(-.104f,cuff,v),1.33f);});
    }
    if(!lod)return;
    float amount=s.printed && s.longSleeve?1.33f:1.f;
    float band=s.longSleeve && !s.printed?.082f:.023f;
    Mat trim=s.printed?s.edging:tint(s.sleeve,.917f);
    m.patch(n,2,trim,[&](float a,float v){
        return shape(a,cuff-band+v*band,amount+.14f);
    });
    m.patch(n,1,tint(s.sleeve,.566f),[&](float a,float v){
        return shape(a,cuff,v*(amount+.14f));
    });
    if(s.printed) m.patch(n,1,obsidian,[&](float a,float v){
        return shape(a,cuff-.051f+v*.022f,amount+.09f);
    });
    if(close()){
        Mat thread=tint(trim,1.132f);
        for(float offset:{.009f,.017f})
            m.sweep(n,4,thread,[&](float t){
                return pair{shape(t,cuff-offset,amount+.148f),.00084f};
            },up);
        m.sweep(17,4,tint(s.sleeve,.83f),[&](float t){
            return pair{shape(d==1?.79f:.71f,mix(.004f,cuff-.061f,t),amount+.04f),.00149f};
        },east);
    }
    if(d==-1 && s.id%4==1 && near()){
        auto frame=m.place(bone.at(.946f));
        m.pipe({},up*.031f,.0381f,obsidian,13);
        m.bevel({-.038f,0,.016f},{.015f,.039f,.044f},.005f,metal);
        m.bevel({-.045f,0,.016f},{.005f,.036f,.041f},.002f,mat(0x11191e,DarkWindow));
    }
}

void Figure::fingers(int d){
    auto &arm=p.side(d);
    bool held=(d==1 && p.cup) || (d==p.phoneHand && p.phone);
    if(held && p.cup){
        V base=arm.wrist+V(-.054f,.084f,-.061f);
        m.cone(base,base+up*.138f,.032f,.045f,cream,13);
        m.cone(base+up*.043f,base+up*.097f,.038f,.043f,mat(0x977047),13);
        m.pipe(base+up*.137f,base+up*.152f,.047f,obsidian,14);
    }
    if(held && p.phone){
        auto q=m.place(pitch(arm.wrist+p.phoneOffset(),mix(-.31f,.214f,p.scanning)));
        m.bevel({},{.078f,.013f,.158f},.006f,obsidian);
        m.block({0,-.006f,0},{.072f,.003f,.148f},mat(0x1e2731,DarkWindow));
        m.bevel({.017f,.007f,.059f},{.032f,.007f,.036f},.003f,metal);
        for(int side:{-1,1})m.pipe({.018f,.009f,.058f+.008f*side},{.018f,.014f,.058f+.008f*side},.007f,obsidian,7);
    }
    auto hand=m.place(arm.hand);
    auto size=m.place(scaled({},V(s.woman?.914f:1)));
    m.oval({0,0,.042f},{.023f,.042f,.057f},s.skin,lod<2?7:14,0,.761f);
    if(!near()){
        m.oval({-.013f*d,0,.101f},{.022f,.038f,.047f},s.skin,6,4);
        return;
    }
    float grip=d==1?p.grip:0;
    m.oval({-.012f*d,-.018f,.038f},{.017f,.024f,.039f},s.skin,11,7);
    for(int j=0;j<4;j++){
        float u=j-1.5f;
        float scale=1-.053f*abs(j-1)-(j==3?.123f:0);
        V root{.002f*d,.0171f*u,.081f-.0047f*abs(j-1)};
        float relax=held?1.01f:.526f+.121f*sinf(p.step-.57f*d)+.069f*p.breath;
        float curl=mix(relax+.096f*j,1.201f+.026f*j,grip);
        float spread=u*(1-grip)*.041f;
        auto direction=[&](float angle){return V(-d*sinf(angle),spread,cosf(angle));};
        V knuckle=root+direction(.48f*curl+.241f*grip)*(.036f*scale);
        V joint=knuckle+direction(1.09f*curl+.778f*grip)*(.024f*scale);
        V tip=joint+direction(1.49f*curl+1.24f*grip)*(.0184f*scale);
        m.cone(root,knuckle,.0101f,.0091f,s.skin,7);
        m.ball(knuckle,.0093f,s.skin,6);
        m.cone(knuckle,joint,.0091f,.0083f,s.skin,7);
        m.ball(joint,.0083f,s.skin,6);
        m.cone(joint,tip,.0083f,.0075f,s.skin,7);
        m.ball(tip,.0076f,s.skin,7);
        if(close()) {
            V along=unit(tip-joint);
            V out=unit(cross(north,along))*d;
            auto nail=m.place(stand(tip-along*.0036f+out*.0063f,along,out));
            m.oval({},{.0018f,.0058f,.0065f},blend(s.skin,cream,.283f),7,5);
        }
    }
    V base{-.009f*d,-.019f,.018f};
    V middle{-.021f*d,-.047f,.046f};
    V thumb=mix(V(-.034f*d,-.043f,.087f),V(-.047f*d,-.006f,.067f),grip);
    m.bend(base,middle+V(.003f*d,-.016f,-.002f),thumb,.0121f,s.skin,8,8);
    m.ball(thumb,.0121f,s.skin,8);
}
}
