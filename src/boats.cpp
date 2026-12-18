#include "northern.hpp"
#include "mission.hpp"
#include "pedestrian.hpp"

namespace {
const Mat enamel=mat(0xf2f1e9,Enamel),white=mat(0xeaeae5,Enamel),streak=mat(0xc1c3be,Enamel);
const Mat chrome=mat(0xc4c7c9,Metal),metal=mat(0x817f79,Galvanized);
const Mat red=mat(0xcf3122,Enamel),silver=mat(0xd5d1be);
const Mat navy=mat(0x15365c,Enamel),blue=mat(0x086790,Enamel),black=mat(0x121922,Rubber);
const Mat dark=mat(0x0c1117,Rubber),glass=mat(0x16303a,VesselWindow);
const Mat bright=mat(0xfaf5db,Light),orange=mat(0xec5920,Enamel);

void safetyRail(Mesh &m,V a,V b,float height,float radius,int steps){
    for(int i=0;i<=steps;i++){
        V p=mix(a,b,float(i)/steps);
        m.pipe(p,p+up*height,radius,chrome,5,false);
    }
    for(float f:{.34f,.66f,1.f}) m.pipe(a+up*f*height,b+up*f*height,radius*.82f,chrome,5,false);
}

void catHull(Mesh &m,int side) {
    auto origin=m.place(Frame({side*4.14f,0,0}));
    for(int d:{-1,1}) {
        auto position=[&](float t,float height) {
            float length=18.87f+height*1.62f;
            float y=mix(-20.26f,length,t);
            float u=mix(1.58f,1.69f,height);
            float flare=1.f-powf(sat((t-.53f)/.47f),1.79f);
            float width=(u-.54f*(1-height)*(1-height))*flare;
            return V(d*width,y,mix(-1.06f,2.95f+.28f*t,height));
        };
        auto ribbon=[&](float a,float b,Mat color){
            m.patch(42,3,mat(color,MarinePaint),[&](float t,float k){return position(t,mix(a,b,k));});
        };
        ribbon(0,.23f,black);
        ribbon(.23f,.62f,tint(navy,1.08f));
        ribbon(.62f,.74f,blue);
        ribbon(.74f,.798f,white);
        ribbon(.798f,.95f,navy);
        ribbon(.95f,1,black);
        for(int i=0;i<20;i++){
            V a=position(i*.05f,1),b=position((i+1)*.05f,1);
            m.pipe(a,b,.133f,black,6,false);
            if(d==side && i>1 && i<14 && i%2==0){
                V p=position(i*.05f,.82f);
                m.oval(p+east*(.04f*d),V(.025f,.24f,.089f),dark,9);
            }
            if(d==side && i<14) {
                V bottom=position(i*.05f,.325f),top=position(i*.05f,.946f);
                m.pipe(bottom,top,.016f,tint(navy,.79f),5,false);
                if(i%5==1) {
                    for(int j=0;j<6;j++) {
                        V mark=position(i*.05f,.343f+.028f*j)+east*(.021f*d);
                        m.block(mark,{.019f,.068f+.046f*(j%2),.035f},white);
                    }
                }
            }
        }
    }
    m.block({0,-20.27f,1.21f},{3.04f,.08f,3.31f},navy);
    m.block({0,-20.32f,2.62f},{3.27f,.14f,.33f},black);
}

void ensign(Mesh &m,V hoist,V downwind,float width,float t) {
    auto mount=m.place(facing(hoist,-downwind));
    float draw=.74f+.132f*sinf(2.37f*t)+.063f*cosf(4.12f*t);
    auto flag=[&](float u,float v){
        float wave=sinf(9*u-8.14f*t+.51f*v);
        float ripple=sinf(17.4f*u-12.91f*t+2.3f*v);
        float sag=.069f+(.986f-draw)*.78f;
        return width*V(u*(.139f*wave+.027f*ripple),-u*draw,
                       -.5263f*v-u*sag+.047f*u*sinf(6*u-7.34f*t+.72f*ripple));
    };
    for(int i=0;i<13;i++){
        m.patch(14,2,mat(i%2?white:red,Sail),[&](float u,float v){
            return flag(mix(i<7?.4f:0.f,1.f,u),(i+v)/13);
        });
    }
    m.patch(9,7,mat(navy,Sail),[&](float u,float v){return flag(.4f*u,7*v/13);});
    for(int i=0;i<9;i++)for(int j=0;j<6-i%2;j++){
        V p=flag(.4f*(j+.5f+.5f*(i%2))/6.f,7*(i+.5f)/117.f);
        m.ball(p,.0096f*width,white,5);
    }
}
void ferry(Mesh &m,float t){
    // 135 by 38 ft commuter catamaran with a raised wheelhouse.
    for(int d:{-1,1}) catHull(m,d);
    m.block({0,-1.57f,2.63f},{8.51f,37.61f,1.01f},navy);
    m.block({0,-1.57f,3.04f},{11.19f,37.61f,.218f},white);
    m.block({0,-2.12f,4.36f},{10.08f,29.8f,2.43f},white);
    m.block({0,-2.27f,5.22f},{10.22f,29.66f,1.59f},black);
    m.bevel({0,-2.34f,6.18f},{10.4f,30.74f,.48f},.125f,enamel);
    m.block({0,-.44f,6.49f},{9.46f,22.31f,.53f},enamel);
    m.block({0,1.56f,7.23f},{8.75f,16.53f,1.309f},navy);
    m.block({0,1.23f,7.99f},{8.91f,16.04f,1.13f},black);
    m.bevel({0,1.03f,8.69f},{9.64f,18.28f,.42f},.115f,white);
    m.block({0,5.52f,9.23f},{6.82f,5.02f,1.21f},white);
    m.block({0,5.55f,9.98f},{6.98f,5.08f,.97f},black);
    m.bevel({0,5.73f,10.69f},{8.02f,6.74f,.47f},.14f,enamel);
    for(int side:{-1,1}) {
        // Angled windscreen, narrow aluminum frames and a row of tinted cabin windows.
        for(int j=0;j<3;j++){
            float z=4.14f+j*2.52f;
            float lower=j==0?13.99f:j==1?11.21f:8.09f,upper=lower+(j==2?.48f:-1.26f);
            float a=j==0?4.99f:j==1?4.32f:3.42f;
            float h=j==0?1.87f:j==1?1.82f:1.52f;
            auto pane=[&](float u,float k){
                return V(a*side*u,mix(lower,upper,k)-.43f*sqr(u),z+h*k);
            };
            for(int i=0;i<3;i++){
                float u=i/3.f,v=(i+1)/3.f;
                m.face(pane(u,0),pane(v,0),pane(v,1),pane(u,1),glass);
                m.beam(pane(u,0),pane(u,1),.124f,.089f,white);
            }
            m.beam(pane(1,0),pane(1,1),.18f,.22f,white);
            m.beam(pane(0,0),pane(1,0),.21f,.26f,white);
            m.face(pane(1,0),pane(1,1),{a*side,upper-1,z+h},{a*side,lower-2,z},glass);
        }
        for(int j=0;j<3;j++){
            int n=j==0?15:j==1?9:3;
            float x=(j==0?5.14f:j==1?4.49f:3.52f)*side;
            float spacing=j==0?1.91f:j==1?1.71f:1.62f;
            float start=j==0?-15.97f:j==1?-5.84f:3.86f;
            for(int i=0;i<n;i++) {
                float h=j==0?1.19f:1.11f;
                V center{x,start+spacing*i,j==0?5.23f:j==1?7.99f:9.99f};
                auto pane=m.place(spin(center,.032f*(random01(j*60+i+9)-.5f)));
                m.bevel({},{.091f,spacing-.135f,h},.036f,tint(glass,.76f+.66f*random01(j*60+i)));
                V surface{.047f*side,0,0};
                m.plane(surface,north*(spacing-.187f),up*(h-.047f),tint(glass,.67f+.96f*random01(j*60+i)));
                for(int d:{-1,1}){
                    m.block(surface+up*(d*.49f*h),{.071f,spacing-.11f,.052f},j?metal:dark);
                }
                m.block({0,-.5f*spacing,0},{.114f,.054f,h+.04f},metal);
                if(i%4==2)m.block(surface-north*.29f,{.026f,.041f,h},black);
            }
        }
        m.beam({5.16f*side,-16.99f,5.94f},{5.16f*side,12.6f,5.94f},.13f,.13f,white);
        m.beam({5.11f*side,-16.99f,4.49f},{5.11f*side,12.71f,4.49f},.13f,.129f,blue);
        m.beam({5.14f*side,-16.99f,4.31f},{5.14f*side,12.71f,4.31f},.089f,.084f,navy);
        m.face({5.2f*side,10.09f,4.41f},{5.2f*side,12.83f,5.99f},{5.2f*side,13.54f,4.11f},{5.2f*side,9.97f,3.15f},white);
        m.face({5.2f*side,-16.99f,3.21f},{5.2f*side,-17.07f,5.86f},{5.2f*side,-14.95f,6.1f},{5.2f*side,-11.41f,3.21f},navy);
        m.face({5.19f*side,-11.3f,3.21f},{5.19f*side,-14.92f,6.1f},{5.19f*side,-14.1f,6.1f},{5.19f*side,-10.41f,3.21f},blue);
        for(float y:{-10.35f,8.31f}){
            m.block({5.18f*side,y,4.51f},{.22f,1.49f,2.63f},white);
            m.block({5.32f*side,y,4.51f},{.068f,1.31f,2.45f},black);
            m.block({5.36f*side,y,4.51f},{.032f,1.23f,2.39f},white);
            m.block({5.41f*side,y,5.02f},{.08f,.83f,1.21f},glass);
            m.block({5.44f*side,y-.48f,4.34f},{.093f,.18f,.079f},black);
            for(int d:{-1,1}){
                V foot{5.47f*side,y+.84f*d,3.16f};
                m.pipe(foot,foot+up*1.89f,.036f,chrome);
                m.pipe(foot+up,foot+up+east*.28f*side,.035f,metal);
            }
        }
        lettering(m,{5.043f*side,-1.39f-.6f*side,3.784f},north*side,up,"SAN FRANCISCO BAY FERRY",.493f,navy,1.72f,1.03f,3.72f);
        lettering(m,{5.836f*side,-15.17f,2.59f},north*side,up,"HYDRUS",.288f,white,1.37f,1.01f,4.04f);
        for(int k=0;k<3;k++){
            V p{5.044f*side,side*5.77f-1.39f,3.58f+.18f*k};
            m.patch(21,1,k==0?navy:k==1?blue:orange,[&](float u,float v){
                return p+V(0,(u-.5f)*1.24f*side,.107f*sinf(u*tau)+.137f*(v-.5f));
            });
        }
        m.block({4.59f*side,-7.45f,7.87f},{.67f,1.53f,2.8f},white);
        m.beam({4.91f*side,-10.61f,6.45f},{4.57f*side,-7.25f,8.67f},.52f,.51f,white);
        for(int sign:{-1,1}){
            m.beam({(4.22f+.48f*sign)*side,-14.6f,6.29f},{(3.95f+.48f*sign)*side,-10.11f,8.79f},.109f,.24f,metal);
            m.pipe({(4.22f+.48f*sign)*side,-14.6f,7.24f},{(3.95f+.48f*sign)*side,-10.11f,9.74f},.038f,chrome,6);
        }
        for(int step=0;step<13;step++){
            V a=mix(V(4.22f*side,-14.6f,6.33f),V(3.95f*side,-10.1f,8.84f),step/12.f);
            m.block(a,{1.03f,.401f,.072f},streak);
            if(step%4==0) for(int k:{-1,1}){
                V b=a+east*(k*.48f);
                m.pipe(b,b+up*.94f,.032f,chrome,6);
            }
        }
        m.block({3.21f*side,-8.88f,9.01f},{1.42f,2.48f,2.38f},navy);
        m.block({3.95f*side,-8.88f,9.02f},{.127f,2.18f,1.66f},dark);
        m.beam({3.22f*side,-8.88f,10.13f},{3.22f*side,-9.34f,10.59f},1.41f,2.35f,black);
        for(int i=0;i<9;i++) m.block({4.04f*side,-8.88f,8.41f+.17f*i},{.088f,2.09f,.078f},metal);
        for(int k=0;k<2;k++) {
            V p{3.18f*side,-8.31f-1.18f*k,10.17f};
            V d{0,-.4f,.55f};
            m.pipe(p,p+d,.323f,chrome,16);
            m.pipe(p+.94f*d,p+d*1.017f,.259f,black,16);
        }
        for(int j=0;j<6;j++) {
            V pos{4.03f*side,-5.98f+1.28f*j,9.26f};
            m.pipe(pos-east*.47f,pos+east*.47f,.431f,enamel,16);
            for(int d:{-1,1}){
                m.ring(pos+east*(d*.27f),east,.439f,.034f,black,13,4);
                m.oval(pos+east*(d*.462f),{.124f,.419f,.417f},white,12);
            }
            m.block(pos+east*.59f*side,{.016f,.245f,.108f},red);
        }
        m.ring({5.15f*side,-14.22f,6.82f},east,.38f,.102f,orange,16,5);
        m.ring({5.16f*side,10.49f,3.81f},east,.37f,.099f,orange,16,5);
        safetyRail(m,{5.19f*side,-19.96f,3.19f},{5.19f*side,-11.31f,3.19f},.95f,.044f,9);
        safetyRail(m,{5.15f*side,9.29f,3.19f},{5.03f*side,16.53f,3.19f},.95f,.044f,7);
        safetyRail(m,{5.03f*side,16.53f,3.19f},{0,17.46f,3.19f},.95f,.044f,5);
        safetyRail(m,{5.17f*side,-16.86f,6.41f},{5.17f*side,-7.12f,6.41f},1.01f,.045f,10);
        safetyRail(m,{4.77f*side,-7.65f,8.83f},{4.77f*side,3.45f,8.83f},.81f,.035f,9);
        m.pipe({2.49f*side,2.76f,10.95f},{2.49f*side,2.76f,13.31f},.042f,white);
        m.oval({2.49f*side,2.76f,11.69f},{.46f,.46f,.53f},enamel);
        m.ball({3.83f*side,8.96f,10.76f},.16f,side==1?mat(0x179c65,Light):red);
        for(int j=0;j<4;j++){
            V p{side*4.98f,-15.77f+j*.66f,6.43f};
            m.oval(p+up*.39f,{.23f,.28f,.41f},navy);
            m.block(p+V(0,-.16f,.72f),{.48f,.127f,.52f},black);
        }
        for(float y:{-13.58f,14.51f}){
            V p{4.56f*side,y,3.22f};
            m.block(p,{1.02f,.52f,.11f},metal);
            for(int d:{-1,1}){
                V f=p+north*(d*.147f);
                m.pipe(f,f+up*.43f,.119f,black,9);
                m.pipe(f+up*.39f,f+up*.47f,.146f,metal,9);
            }
        }
        V lamp{4.68f*side,7.99f,8.86f};
        m.pipe(lamp,lamp+up*.32f,.056f,chrome);
        m.block(lamp+up*.39f,{.301f,.35f,.221f},white);
        m.block(lamp+up*.39f+north*.178f,{.272f,.02f,.19f},bright);
        m.block({5.07f*side,-10.87f,6.43f},{.163f,1.48f,.36f},navy);
        m.pipe({1.56f*side,5.97f,10.91f},{1.59f*side,5.97f,13.81f},.036f,chrome,8);
        for(int i=0;i<4;i++) {
            V p{side*(.53f+.81f*i),8.18f,9.58f};
            m.pipe(p,p+V(-.07f*side,.211f,.744f),.044f,black,6);
        }
    }
    m.block({0,13.42f,3.78f},{9.9f,1.51f,1.31f},white);
    m.block({0,10.13f,7.03f},{8.21f,1.83f,1.24f},white);
    safetyRail(m,{-5.21f,-20.06f,3.17f},{5.21f,-20.06f,3.17f},.94f,.042f,11);
    safetyRail(m,{-5.16f,-16.84f,6.41f},{5.16f,-16.84f,6.41f},1.01f,.042f,11);
    m.cone({0,3.61f,10.89f},{0,3.19f,15.29f},.19f,.084f,white);
    m.pipe({0,3.19f,15.29f},{0,3.19f,16.58f},.034f,black);
    for(float z:{11.94f,13.82f}){
        auto spinRadar=m.place(spin({0,3.32f,z},1.71f*t+z));
        m.block({},{2.87f,.24f,.19f},white);
    }
    m.pipe({0,7.01f,10.89f},{0,7.01f,11.31f},.25f,metal);
    m.oval({0,7.01f,11.53f},{.367f,.467f,.33f},enamel);
    m.pipe({0,-16.68f,6.41f},{0,-16.68f,9.7f},.049f,metal);
    ensign(m,{0,-16.68f,9.62f},-north,1.78f,t);
    // Small, partially obscured passengers on the open after deck.
    Seed s(443);
    for(int i=0;i<14;i++){
        V p{s.range(-4.64f,4.64f),s.range(-16.2f,-10.7f),6.41f};
        float h=s.range(1.43f,1.86f);
        Mat jacket=mat(s.choose<U>({0x416480,0x7f2a22,0xcd9c41,0x3a322d,0xe4e2dc,0x724a4e}),Fabric);
        Mat skin=mat(0xb28166,Skin);
        V lean=east*.046f*sinf(2.31f*t+i);
        V head=p+up*(h-.115f)+lean;
        m.oval(p+up*h*.667f+lean*.67f,{.234f,.159f,.253f*h},jacket,9);
        m.oval(head,{.096f,.11f,.132f},skin,9);
        m.oval(head+up*.073f,{.107f,.117f,.077f},i%3?dark:navy,9);
        for(int d:{-1,1}){
            V shoulder=p+up*h*.782f+east*(.175f*d)+lean*.7f;
            V elbow=shoulder+V(.02f*d,.043f,-.294f);
            V hand=elbow+V(-.051f*d,.156f,.108f*sinf(t*3+i)-.11f);
            m.pipe(p+east*(.127f*d),p+up*h*.539f+east*(.073f*d),.089f,black,6);
            m.pipe(shoulder,elbow,.079f,jacket,7);
            m.pipe(elbow,hand,.056f,i%3?jacket:skin,7);
            m.ball(hand,.061f,skin,6);
        }
    }
}

void spray(Mesh &m,float t,float frameTime){
    Seed s(92617);
    // A standing bow wave rolls out from each demi-hull. The foam rides above the
    // wave, dissipates down the flank and reforms in a pair of turbulent jets aft.
    for(int d:{-1,1}){
        for(int k=0;k<3;k++){
            Mat color=k==0?mat(0x99bcc1,Foam):k==1?mat(0xe2eeee,Foam):mat(0x80a8b2,Foam);
            m.patch(226,9,color,[&](float u,float v){
                float dist=54*u;
                float w=(v+k)/3;
                float x=4.29f+sqrtf(u)*(2.31f+6.24f*w);
                float y=19.2f-dist;
                float wave=y+14.03f*t;
                float a=.128f*sinf(3.8f*wave+11*w)+.092f*sinf(7.2f*wave+2.61f*k+4*w)
                    +.067f*sinf(16.21f*wave+39*w)+.18f*sinf(.989f*wave+.47f*sinf(2.42f*wave+7*w)+24*w);
                float h=expf(-2.65f*u)*smooth(0,.077f,u);
                float z=.99f*h*sinf(pi*w)+a-.1f;
                return V(d*(x+.77f*w*a),y,z);
            });
        }
        m.patch(114,8,mat(0xdfecef,Foam),[&](float u,float v){
            float y=-20-76*u,angle=1.46f*y+17.5f*t;
            float x=d*(4.17f+(v-.5f)*(3.1f+u*5.25f));
            float z=(.48f-.69f*u)*sinf(v*pi)+.087f*sinf(angle+5*v)+.107f*sinf(angle*2.11f+31*v)
                +.099f*sinf(4.21f*angle+16*v);
            return V(x,y,z);
        });
    }
    for(int i=0;i<11380;i++){
        int d=s.sign();
        float rate=.48f+.065f*s();
        float u=sat(fract(s()+frameTime*rate)+(t-frameTime)*rate);
        float h=s.range(.03f,.49f)*(1-u);
        float z=4*h*u+.57f*(1-u)+.21f*s.gaussian();
        float x=(4.27f+4.94f*sqrtf(u)+.49f*s.gaussian())*d;
        float y=mix(18.71f,-10.2f,u)+1.26f*s.gaussian();
        float r=s.range(.014f,.089f)*mix(1.17f,.43f,sat((z-.36f)*1.87f));
        V pos{x,y,z},size{r,r*1.87f,r*.78f};
        if(i<3770) {
            x=(4.29f+2.31f*u+1.53f*s.gaussian())*d;
            pos=V(x,-20.1f-31*u+s.gaussian()*.82f,.28f-.18f*u+.21f*s.gaussian());
            size*=1.61f;
        }else if(i>=8310){
            float v=s.range(-.038f,.066f);
            pos=V(d*(4.331f+4.62f*sqrtf(u)+s.around(.43f)),19.77f-u*16.31f+s.around(.93f),
                  .47f+2.96f*u*(1-u)+s.gaussian()*.239f+v+.14f*sinf(t*8.2f+6.83f*u));
            size*=.52f;
        }
        // Hide the wrap in the hull; trajectories run aft at the vessel's speed.
        size*=.001f+smooth(.0f,.08f,u)*smooth(1,.66f,u);
        m.oval(pos,size,mat(s.choose<U>({0xcddee2,0xb0cdd1,0xe5edef,0xdae4e2}),Foam),5,3);
    }
}

void sloop(Mesh &m,float t,Seed &s,bool moored=false){
    Mat body=mat(s.choose<U>({0xecece1,0xe8e6dc,0x294760,0xced3cd}),Enamel);
    Mat sail=tint(mat(0xf2ebd5,Sail),s.range(.83f,1.07f));
    m.patch(23,12,body,[&](float u,float v){
        float y=2*u-1;
        float beam=1.73f*(1-.88f*sqr(u-.36f))*smooth(1,.75f,u);
        float a=pi*v;
        return V(beam*cosf(a),5.92f*y-.34f*sinf(a),.98f-1.89f*sinf(a)+.41f*sqr(u));
    });
    m.oval({0,-.38f,.82f},{1.51f,5.06f,.32f},white,14);
    m.oval({0,-.42f,1.07f},{1.21f,2.37f,.69f},enamel,16,8,.68f);
    for(int d:{-1,1}){
        m.block({1.16f*d,-.31f,1.42f},{.08f,2.55f,.19f},glass);
        m.pipe({1.32f*d,0,1},{0,.48f,16.09f},.018f,metal,4);
        m.pipe({1.32f*d,-1,1},{0,.48f,10.09f},.018f,metal,4);
        m.pipe({0,d*5.74f,1.33f},{0,.48f,16.19f},.019f,metal,4);
    }
    m.pipe({0,.48f,1},{0,.48f,16.37f},.081f,chrome,8);
    if(moored){
        m.pipe({0,.48f,2.55f},{0,-4.85f,2.59f},.127f,chrome,8);
        m.oval({0,-2.12f,2.78f},{.16f,2.672f,.219f},s.chance(.77f)?navy:blue,10,5,.52f);
        for(int d:{-1,1}) {
            for(int j=0;j<7;j++){
                float y=-4.71f+j*1.261f;
                float x=d*(1.59f-.043f*sqr(y+.929f));
                m.pipe({x,y,1.03f},{x,y,1.73f},.018f,chrome,5);
                if(j%3==0)m.oval({x,y,.736f},{.113f,.125f,.316f},enamel,7);
            }
        }
        return;
    }
    m.pipe({0,.48f,2.55f},{1.51f,-4.85f,2.59f},.113f,white,7);
    for(int d:{-1,1}) {
        auto site=[&](float a,float b){
            V clew=d==1?V(.89f,-2.04f,2.11f):V(1.52f,-4.86f,2.71f);
            V tack=d==1?V(0,5.89f,1.52f):V(.08f,.42f,2.69f);
            V apex{.06f,.5f,d==1?14.42f:16.06f};
            V p=mix(mix(tack,clew,a),apex,b);
            p.x+=(.97f+.036f*sinf(7*t+9*b))*sinf(a*pi)*powf(1-b,.79f);
            return p;
        };
        for(int i=0;i<12;i++){
            Mat panel=tint(sail,s.range(.967f,1.035f));
            if((i==8 || i==9) && d==-1 && s.chance(.44f))panel=navy;
            m.patch(9,2,panel,[&](float u,float v){return site(u,(v+i)/12.f);});
        }
    }
    for(int i=0;i<3;i++){
        V p{s.around(.98f),s.range(-4.73f,-2.81f),1.07f};
        m.oval(p+up*.38f,{.195f,.19f,.48f},s.chance(.5f)?red:navy,6);
        m.ball(p+up*.93f,.131f,mat(0xd0ac83,Skin),6);
    }
}

// Spectators wait for a splash hit just off the Portwalk. The hull
// coordinates are relative to the waterline, with the bow pointing +Y.
void kayak(Mesh &m,float t,U seed,U color,float cadence,int lod){
    Seed s(seed);
    Mat deck=mat(color,MarinePaint);
    float length=s.range(3.79f,4.67f);
    float width=s.range(.347f,.406f);
    auto hull=[&](float u,float v){
        float y=2*u-1;
        float a=tau*v;
        float beam=width*powf(max(.00001f,1-y*y),.764f)*(1-.135f*y);
        float sheer=.052f+.129f*y*y+.021f*y;
        return V(sinf(a)*beam,y*length*.5f,sheer+.161f*cosf(a)*(1.f-.38f*y*y));
    };
    m.patch(24,14,deck,hull);
    for(int side:{-1,1}){
        float v=side*.204f;
        for(int i=0;i<14;i++)
            m.pipe(hull(i/14.f,v),hull((i+1)/14.f,v),.013f,black,4,false);
    }
    m.oval({0,.064f,.203f},{.317f,.734f,.037f},black,18,6);
    m.oval({0,1.043f,.211f},{.144f,.227f,.033f},black,10);
    for(int i=0;i<3;i++){
        V p{0,-.79f-.215f*i,.229f};
        m.pipe(p-east*.224f,p+east*.224f,.009f,black,4,false);
    }
    m.bevel({0,-.831f,.324f},{.374f,.314f,.206f},.067f,s.chance(.5f)?navy:enamel);
    float cycle=t*cadence+seed*.52f;
    float stroke=sinf(cycle);
    float power=cadence>0?.493f:.064f;
    V center{0,.164f,.469f+power*.116f*cosf(2*cycle)};
    V axis=unit(east+north*(power*cosf(cycle))+up*(power*stroke));
    m.pipe(center-axis*.759f,center+axis*.759f,.019f,black,7);
    for(int d:{-1,1}){
        V a=center+axis*(.941f*d);
        auto blade=m.place(stand(a,axis*d,north));
        m.oval({},{.021f,.091f,.267f},seed%3?enamel:orange,9,6);
    }

    passersby::Style style(seed,s.chance(.5f)?passersby::HomeJersey:passersby::Coach);
    style.cap=true;
    style.pack=false;
    passersby::Pose person(style,passersby::Picnic,0,.64f,t);
    V seat{0,-.165f,.204f};
    for(int d:{-1,1}){
        auto &limb=d==1?person.right:person.left;
        limb.foot=spin({d*.123f,.712f,-.041f},-d*.18f);
        limb.ankle=limb.foot.point({0,0,.084f});
        limb.knee=passersby::joint(limb.hip,limb.ankle,.413f,.39f,up);
        V target=(center+axis*(.301f*d)-seat)/style.scale;
        limb.wrist=target;
        limb.elbow=passersby::joint(limb.shoulder,target,.305f,.258f,{d*.93f,-.616f,-.35f});
        limb.hand=stand(target,unit(target-limb.elbow),east);
    }
    auto seated=m.place(Frame(seat));
    passersby::Figure{m,style,person,lod}.render();
    auto body=m.place(scaled({},V(style.scale)).local(person.upper));
    Mat pfd=mat(s.choose<U>({0xe55612,0xf09a1d,0x193751,0xb32d21}),Fabric);
    m.bevel({0,0,.292f},{.423f,.327f,.346f},.091f,pfd,2);
    for(int d:{-1,1})
        m.bevel({d*.134f,0,.446f},{.096f,.287f,.143f},.046f,pfd,2);
    m.bevel({0,0,.227f},{.426f,.332f,.043f},.018f,black);
}

void splashHitFleet(Mesh &m,Params &p,float t){
    struct Fan {
        float along,offshore,heading,cadence;
        U paint;
    };
    constexpr Fan fans[]={
        {26,29,61,1.31f,0xe89e1a},{52.6f,21.8f,-19,0,0xdd4918},
        {61.7f,25,25,0,0xf8b32d},{84,46,68,1.57f,0x06798e},
        {96.8f,17.9f,-42,0,0xd13c1f},{110.1f,28.9f,13,0,0xeee4c4},
        {123.8f,14.1f,-15,0,0xcc4f14},{132.6f,17.6f,-52,0,0xe49625},
        {142.6f,41.3f,-79,1.08f,0xf6aa27},{165.1f,23.6f,-36,0,0x26768f}
    };
    Frame wall=creek::portwalk();
    int index=0;
    for(auto fan:fans){
        ++index;
        V origin=wall.point({fan.along,-fan.offshore,0});
        float distance=length(origin-p.open.pos);
        if(distance>340)continue;
        float drift=.132f*t+index*3.71f;
        float wave=t*.927f+2.71f*index;
        V bow=wall.dir(bearing(fan.heading*deg+.215f*sinf(drift)));
        V pos=origin+wall.x*(1.24f*sinf(drift))+wall.y*(1.354f*cosf(drift*.87f));
        if(fan.cadence>0)pos+=bow*(9.f*sinf(.088f*(t-120)+index));
        pos.z=.053f*sinf(wave)+.022f*sinf(2.37f*wave);
        auto pose=m.place(facing(pos,bow));
        auto heel=m.place(turn({},north,.046f*sinf(wave*1.48f)));
        auto rocker=m.place(pitch({},.018f*cosf(wave*1.1f)));
        kayak(m,t,6375+index,fan.paint,fan.cadence,distance<56?1:0);
        p.boats[p.shipCount++]={pos,bow,.74f,4.22f,fan.cadence>0?.94f:.13f};
    }
}

// A 400 m container carrier on the Oakland approach. Use playback time
// so it makes way even as the camera eases to a stop at the seawall.
void oaklandCarrier(Mesh &m,Params &p,float elapsed){
    constexpr float speed=5.32f;
    V bow=bearing(153.4f*deg);
    V position=V(1420,936,0)+bow*(speed*(elapsed-46.f));
    p.boats[p.shipCount++]={position,bow,58.6f,400.f,speed};
    auto vessel=m.place(facing(position,bow));
    Mat paint=mat(0x17202b,MarinePaint),antifouling=mat(0x902f22,MarinePaint);
    Mat deck=mat(0x473e39),buff=mat(0xf2d7a5,Enamel);
    // The waterline pulls in under the transom and the bow flares out
    // to meet the raised forecastle. The cargo bays sit on hatch covers.
    auto shell=[](float u,float v){
        float fore=sat((u-.798f)/.202f),aft=sat((.115f-u)/.115f);
        float halfWidth=29.3f-(28.9f+9.f*(1-v)*(1-fore))*sqr(fore)
                        -(6+14*sqr(1-v))*sqr(aft);
        return V(halfWidth,-200+400*u+(21*sqr(1-v)*sqr(aft)-16*(1-v)*sqr(fore)),
                 -3+v*(19.8f+5.07f*sqr(fore)+2.7f*sqr(aft)));
    };
    for(int side:{-1,1}){
        V sign{float(side),1,1};
        m.patch(80,2,antifouling,[&](float u,float v){return sign*shell(u,v*.27f);});
        m.patch(80,3,paint,[&](float u,float v){return sign*shell(u,.27f+.73f*v);});
        lettering(m,{side*29.38f,54,9.53f},north*side,up,"MSC",11.9f,white,2.27f,1.38f,10.4f);
        for(int i=0;i<13;i++){
            float y=117.f-21.f*i;
            m.block({side*29.32f,y,15.36f},{.18f,3.76f,1.02f},black);
        }
        for(float y:{-182.f,-174.f,165.f,177.f}){
            V p=sign*shell((y+200.f)/400.f,.84f);
            m.ball(p,1.07f,black,7);
        }
        // A standing wave at the bow and breaking water under the counter.
        m.patch(36,4,mat(0xb7ced1,Foam),[&](float u,float v){
            float chop=.21f*sinf(61*u+14*v+elapsed*2.41f);
            float h=1.15f*(1-u)*sinf(v*pi)+chop;
            return V(side*(6+v*24+24*u),-176-109*u,h);
        });
        m.patch(42,5,mat(0xe4eeeb,Foam),[&](float u,float v){
            float phase=29*u+elapsed*2.2f;
            float crest=sinf(v*pi)*smooth(1,0,u)*(1.51f+.21f*sinf(phase));
            return V(side*(shell(1-.195f*u,.15f).x+v*(3+21*u)),187.6f-79*u,
                     crest+.18f*cosf(phase*2+16*v));
        });
    }
    m.patch(80,1,deck,[&](float u,float v){return shell(u,1)*V(2*v-1,1,1);});
    for(float end:{0.f,1.f}){
        m.patch(1,3,antifouling,[&](float u,float v){return shell(end,.27f*v)*V(2*u-1,1,1);});
        m.patch(1,6,paint,[&](float u,float v){return shell(end,.27f+.73f*v)*V(2*u-1,1,1);});
    }

    // Vary container colours within each tier. Individual container ends
    // are visible from the seawall behind the ship's starboard quarter.
    Seed cargo(5929);
    constexpr int tiers[]={5,7,7,8,7,7,0,8,8,7,9,9,8,9,9,7,8,9,8,8,0,7,7,7,6,5,6,4,4};
    auto container=[&]{
        U color=cargo.choose<U>({0xb5442a,0x9b2f26,0xcb4c29,0xb38a42,0xd8c16d,
                                 0x244365,0x23635e,0x497998,0xb8684c,0xeae9dd});
        return tint(mat(color),cargo.range(.66f,1.05f));
    };
    for(int j=0;j<29;j++){
        float y=-181.4f+12.54f*j;
        float half=min(shell((y+193.9f)/400.f,1).x,shell((y+206.1f)/400.f,1).x);
        int rows=int(half/1.232f);
        float beam=rows*2.464f;
        m.block({0,y,17.62f},{beam+.81f,12.3f,1.82f},deck);
        for(int k=0;k<tiers[j];k++){
            float z=19.98f+k*2.895f;
            for(int row=0;row<rows;row++){
                float x=(row-.5f*(rows-1))*2.464f;
                if(k==tiers[j]-1 && cargo.chance(.29f))continue;
                m.block({x,y,z},{2.41f,12.05f,2.77f},container());
            }
        }
        if(tiers[j]>=5){
            for(int d:{-1,1}){
                float x=d*(.5f*beam-.81f);
                m.block({x,y-6.22f,25.4f},{2.1f,.37f,14.7f},metal);
                m.block({x,y-6.22f,32.5f},{2.6f,.75f,.49f},silver);
            }
        }
    }
    // Navigation bridge forward, exhaust casing and uptakes abaft.
    constexpr float house=69.4f;
    m.block({0,house,33.9f},{39,12.24f,32},white);
    for(int i=0;i<6;i++)
        m.block({0,house,32.4f+3.02f*i},{39.3f,12.36f,1.01f},glass);
    m.block({0,house,49.93f},{60,14.1f,2.23f},streak);
    m.block({0,house,51.93f},{60.2f,13.8f,1.79f},glass);
    m.block({0,house,53.31f},{60.74f,14.32f,1.03f},white);
    m.pipe({0,house,53},{0,house,60.7f},.63f,white);
    m.block({0,house,58.63f},{12.5f,1,.68f},white);
    m.block({0,-106.18f,32.55f},{16.2f,11.84f,29.1f},buff);
    m.block({0,-106.18f,47.81f},{16.5f,12.01f,1.65f},black);
    for(float x:{-5.f,0.f,5.f})
        m.pipe({x,-106.18f,47},{x,-107.48f,51.52f},1.78f,dark);
    for(int d:{-1,1}){
        m.ball({d*15.f,house,54.9f},1.37f,enamel,8);
        m.block({d*30.17f,house,50.53f},{.71f,2.44f,.82f},bright);
        m.block({d*8.15f,-106.18f,41.6f},{.24f,7.5f,6.65f},black);
        for(int i=0;i<7;i++)
            m.block({d*30.14f,house-6+i*2,51.93f},{.27f,.34f,1.87f},white);
    }
    m.ball({0,house,60.69f},.59f,bright,6);
    m.pipe({0,185,19},{0,185,37},.62f,white);
    m.block({0,185,33},{8.81f,.91f,.72f},white);
}

void freighter(Mesh &m,Seed &s){
    Mat hull=mat(0x182831),keel=mat(0x813926);
    for(int d:{-1,1}){
        auto position=[&](float u,float v) {
            float beam=18*(1-.84f*powf(sat((u-.81f)/.19f),2));
            return V(beam*d,-139+281*u+5*v*powf(u,9),-2+16*v+2*powf(u,16));
        };
        m.patch(34,2,keel,[&](float a,float b){return position(a,b*.42f);});
        m.patch(34,2,hull,[&](float a,float b){return position(a,.42f+b*.58f);});
    }
    m.block({0,-139,6},{36,.44f,16},hull);
    for(int j=0;j<19;j++) for(int i=0;i<6;i++){
        int count=1+s.index(6);
        for(int k=0;k<count;k++){
            Mat container=mat(s.choose<U>({0x882816,0x28435d,0x965942,0x325143,0x765d43,0xd2d0c6,0x515553}));
            m.block({(i-2.5f)*5.16f,-93+12.3f*j,14.87f+2.63f*k},{5.03f,12.08f,2.5f},container);
        }
    }
    m.block({0,-112,22},{27,17,28},streak);
    m.block({0,-112,36.4f},{38,17.87f,4.8f},white);
    m.block({0,-112,37.46f},{38.56f,18.34f,1.63f},glass);
    m.block({0,-129,25},{8.97f,6,22},red);
    m.block({0,-129,36},{9,6.12f,3.12f},black);
    m.pipe({0,-112,37},{0,-112,49},.51f,white,6);
    m.pipe({0,141,16},{0,141,28},.34f,white,6);
}
}
void port::marinaSlips(World &world){
    Seed s(277106);
    Mesh &m=world.set();
    U sailboats[6];
    for(auto &boat:sailboats) {
        boat=world.create();
        sloop(world.parts[boat],0,s,true);
    }
    for(float site:{3375.f,3612.f}){
        Frame basin=frontage(site,51.2f).local(Frame({0,0,-quay}));
        auto harbor=m.place(basin);
        for(int i=0;i<4;i++){
            float x=-32.f+i*21.46f;
            m.block({x,74.21f,.37f},{2.43f,149.34f,.631f},mat(0x9d8d7a,Plank));
            for(int j=0;j<21;j++){
                V pile{x+.929f,6.82f*j,.68f};
                m.pipe(pile-up*3,pile+up*3.929f,.234f,mat(0x483b2d,Timber),8);
                m.cone(pile+up*3.91f,pile+up*4.379f,.263f,.009f,port::cream);
                if(s.chance(.163f))continue;
                float size=s.range(.71f,1.278f);
                Frame f=basin.local(spin({x+1.4f+6.341f*size,pile.y,s.around(.09f)},pi*.5f+s.around(.032f)));
                world.use(sailboats[s.index(6)],f.local(scaled({},V(size))));
                m.block({x+7.51f,pile.y+3.128f,.42f},{14.52f,.61f,.441f},mat(0x847971,Plank));
            }
        }
    }
    for(float site:{1689.f,2031.f,2102.f,3091.f,3653.f,3792.f}){
        Frame f=frontage(site,site>3400?51.31f:24.31f).local(Frame({0,0,-quay}));
        auto slip=m.place(f);
        m.block({0,37.f,.341f},{3.69f,74.23f,.792f},mat(0x977960,Plank));
        m.beam({0,-6.72f,quay},{0,12.64f,.81f},2.81f,.189f,port::steel);
        for(int i:{-1,1}){
            m.pipe({i*1.31f,-6.72f,quay+1.11f},{i*1.31f,12.64f,1.92f},.057f,port::steel);
            for(int j=0;j<14;j++){
                V bottom=mix(V(i*1.31f,-6.72f,quay),V(i*1.31f,12.64f,.81f),j/13.f);
                m.pipe(bottom,bottom+up*1.13f,.032f,port::steel,6);
            }
        }
        for(int j=0;j<10;j++)m.pipe({1.43f,5.71f+j*7,-3},{1.43f,5.71f+j*7,4.1f},.217f,port::iron);
    }
}

void boats(Mesh &m,Params &p,float t,float elapsed){
    if(p.t>342) {
        // Dockside ferries pitch gently on their lines. Keep geometry fixed
        // over both time samples even on the first frame of a pass.
        for(float site:{1689.f,2031.f,3091.f,3653.f,3792.f}){
            Frame gate=waterfront::frontage(site,site>3400?51.31f:24.31f);
            if(length2(p.open.pos-gate.p)>sqr(464.f))continue;
            float a=t*1.126f+site;
            V pos=gate.point({site==3653?-9.9f:9.9f,41.36f,-quay+.071f*sinf(a)});
            auto hull=m.place(facing(pos,-gate.y));
            auto roll=m.place(turn({},north,.01f*sinf(a)));
            auto angle=m.place(pitch({},.007f*cosf(a*1.261f)));
            ferry(m,t+site);
        }
        Seed breeze(17731);
        for(int j=0;j<5;j++){
            float station=1614+j*597;
            float dt=t-(385+j*49);
            V heading=wharf::roadFrame(station).y*(j%2?-1.f:1.f);
            V start=wharf::roadPoint(391.f+j*37,station,0);
            V pos=start+heading*(dt*3.8f);
            if(abs(p.t-(385+j*49))>68)continue;
            p.boats[p.shipCount++]={pos,heading,3.3f,11.8f,3.8f};
            auto vessel=m.place(facing(pos+up*(.116f*sinf(t*1.48f+j)),heading));
            auto list=m.place(turn({},north,.147f+.039f*cosf(t*1.38f+j)));
            sloop(m,t,breeze);
        }
    }
    V halyard{wharf::pierFront-.61f,wharf::pierCenter+.081f,quay+15.57f};
    ensign(m,halyard,unit(east+north*(.283f+.18f*sinf(.74f*t))),1.98f,t+.73f);
    // Both shutter samples share the camera's opening position. Keep
    // the moored boats in view throughout the approach and plaza walk.
    if(length2(p.open.pos-waterfront::landing(1).p)<sqr(862.f)){
        V flag=waterfront::postOffice().point(waterfront::postOfficeFinial);
        ensign(m,flag-up*.117f,unit(east+north*1.29f),2.041f,t);
        // Two catamarans ride on their lines at the outer pontoons.
        for(int j:{0,2}){
            Frame gate=waterfront::landing(j);
            float phase=t*1.03f+j;
            V position=gate.point({j?-9.73f:9.73f,68.09f,0});
            position.z=.071f*sinf(phase)+.028f*sinf(3.41f*phase);
            auto hull=m.place(facing(position,-gate.y));
            auto list=m.place(turn({},north,.0081f*sinf(phase*1.5f)));
            auto tip=m.place(pitch({},.0056f*cosf(phase)));
            ferry(m,t+j);
        }
    }
    if(p.t>26){
        splashHitFleet(m,p,t);
        oaklandCarrier(m,p,elapsed);
        return;
    }
    p.shipCount=0;
    auto shifted=m.place(Frame(p.bayOrigin));
    Seed s(517);
    {
        V heading=bearing(111.4f*deg);
        V pos=V(104.1f,111.68f,0)+heading*(t*10.04f);
        pos.z=.082f*sinf(1.82f*t)+.044f*sinf(3.33f*t+.54f);
        p.boats[p.shipCount++]={pos+p.bayOrigin,heading,11.54f,41.1f,10.04f};
        auto hull=m.place(facing(pos,heading));
        auto roll=m.place(turn({},north,.0078f*sinf(1.32f*t)));
        auto bow=m.place(pitch({},.012f+.0052f*cosf(2.27f*t)));
        ferry(m,t);
        spray(m,t,p.t);
    }
    for(int i=0;i<6;i++){
        V positions[]={{359,395,0},{656,550,0},{128,1241,0},{243,694,0},{723,-182,0},{1087,43,0}};
        float size=s.range(.77f,1.42f);
        V axis=bearing(s.range(.78f,2.13f));
        V p0=positions[i]+axis*(t*3.2f);
        p0.z=.121f*sinf(t*1.42f+i);
        p.boats[p.shipCount++]={p0+p.bayOrigin,axis,3.3f*size,11.8f*size,3.2f};
        auto vessel=m.place(facing(p0,axis));
        auto heel=m.place(turn({},north,s.range(-.23f,.11f)+.033f*sinf(t*1.67f+i)));
        auto scale=m.place(scaled({},V(size)));
        sloop(m,t,s);
    }
    for(V p0:{V(2920,340,0),V(1860,2380,0),V(3622,-1253,0)}){
        V heading=bearing(s.range(-.61f,.67f));
        auto hull=m.place(facing(p0+heading*t*3.84f,heading));
        freighter(m,s);
    }
}
