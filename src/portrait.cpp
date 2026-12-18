#include "pedestrian.hpp"

namespace passersby {
namespace {
// The asymmetry in these transverse sections leaves space behind the
// jaw for the neck. Z=0 lies just below the base of the nose.
constexpr Section skull[]={
    {-.057f,.004f,.069f,-.061f},{-.051f,.027f,.082f,-.032f},
    {-.039f,.043f,.089f,.002f},{-.022f,.054f,.091f,.029f},
    {.003f,.063f,.093f,.059f},{.026f,.067f,.09f,.081f},
    {.048f,.072f,.089f,.096f},{.062f,.073f,.087f,.104f},
    {.081f,.075f,.092f,.108f},{.104f,.076f,.088f,.104f},
    {.125f,.073f,.08f,.096f},{.146f,.063f,.065f,.082f},
    {.163f,.042f,.042f,.057f},{.173f,.014f,.013f,.024f},
    {.174f,.001f,.001f,.001f}};

V skinPoint(const Style &s,float a,float z) {
    V sizes=profile(skull,z);
    float side=sinf(a),f=cosf(a);
    float jaw=smooth(.038f,-.051f,z);
    float width=(s.woman?.942f:1.008f)+.11f*(s.build-.9f)+.49f*s.bias;
    width*=1+jaw*(s.woman?-.074f:.031f)+.069f*jaw*cosf(tau*s.phase);
    float x=side*sizes.x*width;
    float y=mix(-sizes.z,sizes.y,.5f+.5f*signedPower(f,.875f));
    if(f>0) {
        float ax=abs(x);
        float cheek=.0076f*blob(z-.038f,.021f)*blob(ax-.041f,.021f);
        float socket=.0091f*blob(z-.055f,.013f)*blob(ax-.031f,.019f);
        float brow=.004f*blob(z-.072f,.008f)*blob(ax-.028f,.022f);
        float crease=.0027f*blob(ax-.029f+.453f*(z+.012f),.006f)*blob(z+.004f,.018f);
        float bridge=(.017f+.039f*s.bias)*blob(x,.011f)*blob(z-.038f,.031f);
        float nose=.018f*blob(x,.0121f)*blob(z-.016f,.011f);
        float ala=.0093f*blob(ax-.012f,.006f)*blob(z-.011f,.006f);
        float muzzle=.0036f*blob(z+.013f,.016f)*blob(x,.026f);
        float chin=.0046f*blob(z+.038f,.012f)*blob(ax,.021f);
        float lowerLip=.0028f*blob(z+.025f,.005f)*blob(ax,.019f);
        float philtrum=.0016f*blob(ax-.004f,.0022f)*blob(z,.0072f);
        y+=cheek-socket+brow-crease+muzzle+chin-lowerLip+philtrum+(bridge+nose+ala)*(s.woman?.874f:1.f);
        x+=.0017f*blob(z-.024f,.039f)*sinf(s.phase*tau);
    }
    return {x,y,z};
}
}
void Figure::portrait(){
    Mat pupil=mat(0x151519),eyelashes=mat(0x372422,Hair);
    Mat eyeball=mat(0xd4c3aa),iris=mat(s.id%4==0?0x57605c:0x50372a);
    Mat lips=blend(mat(s.skin,Lip),mat(0x922f28,Skin),s.woman?.42f:.31f);
    if(!lod){
        m.oval({0,-.006f,.064f},{.075f,.098f,.112f},s.skin,8,6);
        return;
    }
    int n=close()?69:near()?40:17;
    int rows=close()?61:near()?32:16;
    m.patch(n,rows,s.skin,[&](float a,float t){
        return skinPoint(s,(a-.5f)*tau,mix(-.057f,.174f,t));
    });
    for(int d:{-1,1}){
        m.oval({d*.0687f,.001f,.032f},{.013f,.018f,.032f},blend(s.skin,lips,.26f),near()?14:7,near()?10:5);
        if(near()){
            m.oval({d*.079f,.002f,.033f},{.003f,.012f,.021f},tint(lips,.758f),11,7);
            m.sweep(15,6,s.skin,[&](float u){
                float a=u*4.57f;
                return pair{V(d*.08f,.014f*cosf(a),.033f+.026f*sinf(a)),.00286f};
            },east);
            if(s.woman && s.id%3) m.ball({d*.078f,.006f,.007f},.0033f,mat(0xbc9b67,Brass),8);
            m.oval({.009f*d,.102f,.008f},{.0042f,.0036f,.0021f},tint(lips,.42f),8);
            if(close()){
                m.sweep(12,5,tint(s.skin,.96f),[&](float u){
                    float a=-1.31f+3.21f*u;
                    return pair{V(.082f*d,-.006f*cosf(a),.034f+.015f*sinf(a)),.0021f};
                },east);
                m.oval({.082f*d,.006f,.027f},{.002f,.005f,.007f},s.skin,7);
            }
        }
        if(!s.shades){
            float blink=smooth(.997f,1.f,cosf(2.56f*p.time+46*s.phase));
            auto eye=[&](float u,float v) {
                float a=d*(.248f+u*.401f);
                float b=sinf(pi*u);
                float z=.054f+.0018f*u+.0089f*(v-.36f)*(1-blink)*b;
                return skinPoint(s,a,z)+north*(.0013f+.0058f*b);
            };
            m.patch(near()?12:5,3,eyeball,eye);
            m.sweep(near()?14:6,4,eyelashes,[&](float u){
                return pair{eye(u,1)+north*.00035f,.0012f};
            });
            if(near()){
                m.sweep(12,4,tint(lips,1.13f),[&](float u){
                    return pair{eye(u,0)-up*.001f,.0013f};
                });
                auto mark=[&](float u,float v){
                    float x=.482f+.18f*cosf(tau*u);
                    float z=.244f+.716f*v;
                    return eye(x,z)+north*.00041f;
                };
                m.patch(6,3,iris,mark);
                m.patch(4,3,pupil,[&](float u,float v){
                    return eye(.382f+u*.191f,.103f+v*.856f)+north*.00091f;
                });
                if(close())m.ball(eye(.412f,.641f)+north*.0013f,.00099f,cream,6);
            }else m.oval(eye(.47f,.54f),{.0049f,.002f,.0041f},pupil,7);
        }
        m.sweep(near()?11:5,5,tint(s.hair,.926f),[&](float t){
            float a=d*(.207f+.65f*t);
            V pt=skinPoint(s,a,.071f+.0049f*sinf(t*3.21f)-.003f*t);
            return pair{pt+north*.0019f,.0007f+(s.woman?.0021f:.0031f)*sinf(pi*powf(t,.63f))};
        },up);
    }
    float smile=.0017f+.0014f*sinf(p.time*1.31f+31*s.phase)+.0012f*sinf(9*s.phase);
    float opening=.0005f+.0022f*p.speaking*sqr(sinf(9.71f*p.time+10*s.phase));
    auto lip=[&](float t,float high){
        float x=2*t-1;
        float z=-.012f+smile*x*x+.0012f*x*cosf(53*s.phase);
        z+=high*(1-x*x)*(.0051f+.0021f*blob(abs(x)-.32f,.196f));
        return skinPoint(s,x*.403f,z)+north*(.0014f+.0033f*(1-x*x));
    };
    m.patch(near()?19:6,4,lips,[&](float u,float v){return lip(u,2*v-1);});
    m.sweep(near()?16:6,4,tint(lips,.51f),[&](float t){
        return pair{lip(t,0)+north*.00053f,opening*sinf(pi*t)+.00051f};
    },up);
    if(s.beard){
        m.patch(near()?37:12,near()?12:4,tint(s.hair,1.14f),[&](float a,float v){
            float angle=(a-.5f)*3.121f;
            float c=abs(angle);
            float hi=-.024f+.071f*smooth(.24f,1.74f,c);
            float z=mix(-.056f,hi+.001f*sinf(a*167),v);
            V pt=skinPoint(s,angle,z);
            return pt+V(.0044f*sinf(angle),.0074f*cosf(angle),-.009f*(1-v));
        });
        m.sweep(15,6,s.hair,[&](float t){
            float a=(t-.5f)*.904f;
            return pair{skinPoint(s,a,-.001f-.038f*a*a)+north*.0033f,.00529f};
        },up);
    }
}

void Figure::hair() {
    if(s.hairdo==Shaven)return;
    Seed r(s.id+923415);
    bool curls=s.hairdo==Curls;
    float depth=s.cap?.006f:curls?.023f:s.woman?.016f:.011f;
    auto strand=[&](float angle,float v){
        float back=.5f-.5f*cosf(angle);
        float hairline=.124f-.141f*smooth(.059f,.713f,back)+.011f*sinf(4*angle);
        hairline+=.0034f*sinf(angle*11+2*s.phase)+.0018f*sinf(17*angle);
        hairline-=.031f*blob(abs(angle)-1.273f,.139f);
        float z=mix(hairline,.174f,v);
        V q=skinPoint(s,angle,z);
        float swell=depth*(.941f+.129f*cosf(angle*18+v*2.82f)+.117f*sinf(33*angle+v*7));
        return q+V(sinf(angle)*(1-v*v),cosf(angle)*(1-v*v),v)*swell;
    };
    int n=close()?50:near()?25:lod?15:8;
    m.patch(n,n/2,s.hair,[&](float u,float v){return strand((u-.5f)*tau,v);});
    if(close() && s.cap){
        // Loose hairs and shorter ends at the nape break up the edge
        // between the cap, the hair passing through it, and the neck.
        Seed ends(s.id+21445);
        for(int i=0;i<91;++i) {
            float a=pi+ends.around(1.953f);
            if(a>pi)a-=tau;
            float fall=ends.range(.009f,s.hairdo==Pony?.041f:.017f);
            float curl=ends.around(.011f);
            V start=strand(a,.172f),end=strand(a,0);
            m.sweep(6,4,tint(s.hair,ends.range(.71f,1.52f)),[&](float u){
                V q=bezier(start,end,end+V(curl,-.004f,-fall),u);
                return pair{q,.00128f*(1.06f-u*u)};
            },east);
        }
    }
    if(near() && !s.cap){
        for(int i=0;i<(close()?94:27);i++){
            float a=r.around(pi),radius=r.range(.0004f,.0026f);
            Mat streak=tint(s.hair,r.range(.638f,1.47f));
            m.sweep(close()?13:7,4,streak,[&](float v){
                return pair{strand(a+.061f*sinf(4*v+3*a),v),radius*(1.01f-v)};
            },east);
        }
    }
    if(curls){
        for(int i=0;i<(near()?96:17);i++){
            float a=r.around(pi),v=r.range(.021f,.78f);
            if(s.cap){a=pi+a*.671f;v*=.31f;}
            V q=strand(a,v);
            m.ball(q,r.range(.009f,.022f),tint(s.hair,r.range(.658f,1.28f)),near()?8:5);
        }
    }
    if(s.hairdo==Pony || s.hairdo==Bun){
        V tie{0,-.107f,s.cap?.074f:.097f};
        m.oval(tie,{.039f,.043f,.042f},s.hair,n,9);
        if(s.hairdo==Bun){
            m.oval(tie+V(0,-.031f,.026f),{.062f,.051f,.055f},s.hair,n,9);
            return;
        }
        float swing=.031f*sinf(p.step-.81f)+.009f*sinf(p.time*4.39f+s.phase*tau);
        float bounce=.016f*cosf(2*p.step-.96f)+.008f*sinf(3*p.time);
        V knot=tie-north*.036f;
        m.ring(knot,north,.025f,.006f,obsidian,16,6);
        m.ring(knot-north*.007f,north,.026f,.004f,tint(obsidian,1.44f),16,6);
        // Give sections of the tail different lag, curl and length. The
        // smaller flyaways pick up grazing sun without a solid outline.
        int count=close()?132:near()?38:8;
        float nominal=.178f+.039f*sinf(s.phase*44);
        for(int i=0;i<count;i++){
            bool fly=i>=38;
            float a=r()*tau,spread=sqrtf(r())*(fly?.049f:.032f);
            float x=spread*sinf(a),y=spread*cosf(a);
            float len=nominal+r.around(.033f)+.018f*cosf(a*2);
            float radius=fly?r.range(.00029f,.0016f):near()?r.range(.0059f,.012f):.016f;
            float curve=r.around(.019f),seed=r()*tau;
            Mat lock=tint(s.hair,r.range(.622f,fly?1.66f:1.32f));
            m.sweep(close()?17:near()?11:6,fly?3:6,lock,[&](float v){
                float lag=p.step-v*(1.11f+.13f*curve);
                V root=knot+V(.47f*x,0,y*.45f);
                V top=knot+V(x,-.049f,.038f+y);
                V mid=knot+V(x+swing+.007f*sinf(lag),y-.086f+bounce,-len*.72f);
                V end=knot+V(x+curve+.037f*sinf(lag)+swing*.432f,
                             y-.045f+.017f*cosf(2*lag+seed*.12f)+bounce,-len+.42f*bounce);
                V pt=bezier(root,top,mid,end,v);
                pt.x+=v*(fly?.009f:.006f)*sinf(10*v+seed+.29f*p.time);
                pt.y+=v*.006f*cosf(11*v+seed);
                return pair{pt,radius*(1.06f-powf(v,2.53f))};
            },east);
        }
    }
    if(s.hairdo==Loose){
        int locks=near()?34:14;
        for(int i=0;i<locks;i++){
            float a=mix(1.167f,tau-1.167f,i/float(locks-1));
            V axis=bearing(a);
            float len=r.range(.239f,.341f),seed=r()*pi;
            V root=axis*.085f+up*.098f;
            V end=axis*.128f-up*(len-.094f)-north*.044f;
            m.sweep(near()?12:6,near()?7:5,tint(s.hair,r.range(.675f,1.24f)),[&](float v){
                V c=bezier(root,root+axis*.037f-up*.112f,end,v);
                c.x+=.015f*v*sinf(13*v+seed)+.023f*v*v*sinf(p.step);
                return pair{c,.022f*(1-.89f*powf(v,5.f))};
            },east);
        }
    }
}

void Figure::baseballCap() {
    auto cap=m.place(pitch({0,-.006f,.088f},s.shades?-.017f:-.069f));
    auto shell=[&](float a,float v){
        float r=powf(max(.0001f,cosf(.5f*pi*v)),.64f);
        r+=.011f*sinf(6*a+1.7f)*sinf(pi*v)+.0053f*cosf(14*a+.72f)*sinf(pi*v*2);
        return V(.087f*sinf(a)*r,.114f*cosf(a)*r,.109f*sinf(.5f*pi*v));
    };
    auto opening=[&](float angle) {
        return .206f*sqrtf(max(.0f,1-sqr((angle-pi)/.446f)));
    };
    int n=close()?60:near()?32:13;
    m.patch(n,near()?15:6,s.hat,[&](float a,float v){
        return shell(tau*a,mix(opening(tau*a),1,v));
    });
    auto brim=[&](float u,float v){
        float x=2*u-1;
        float y=.074f+.108f*v-(.048f+.003f*v)*x*x;
        return V(.083f*x,y,-.019f*x*x-.013f*v);
    };
    m.patch(near()?22:8,5,s.hat,brim);
    if(!near())return;
    Mat hem=tint(s.hat,1.31f);
    m.sweep(n,5,hem,[&](float t){
        return pair{shell(tau*t,opening(tau*t)),.0019f};
    },up);
    m.patch(13,2,tint(s.hat,.8f),[&](float u,float v){
        return shell(pi+.983f*(u-.5f),v*.07f)-north*.0012f;
    });
    m.bevel({-.024f,-.112f,.005f},{.011f,.003f,.013f},.0013f,metal);
    if(close()){
        m.patch(28,7,tint(s.hat,.61f),[&](float u,float v){
            return brim(u,v)-up*.0022f;
        });
        for(int j=1;j<=5;j++){
            m.sweep(19,4,tint(s.hat,1.19f),[&](float u){
                return pair{brim(u,1-.039f*j)+up*.0003f,.00058f};
            },up);
        }
    }
    m.sweep(20,5,tint(s.hat,1.28f),[&](float t){return pair{brim(t,1),.0026f};},up);
    for(int i=0;i<6;i++) {
        float a=i*tau/6;
        m.sweep(14,5,hem,[&](float v){return pair{shell(a,mix(opening(a),1,v)),.00147f};},east);
        m.ball(shell(a+.47f,.424f),.0032f,tint(s.hat,.58f),7);
    }
    m.ball({0,0,.109f},.007f,s.hat,9);
    if(s.printed || s.outfit==Coach) {
        Mat thread=s.hat==orange?obsidian:orange;
        lettering(m,{-.004f,.117f,.052f},-east,up,"S",.036f,thread,1.94f,.97f,1,.004f);
        lettering(m,{.004f,.119f,.034f},-east,up,"F",.036f,thread,2.17f,.97f,1,.004f);
    }
}
void Figure::glasses(){
    Mat frame=mat(s.id%3?0x19191b:0x37261e,Enamel);
    Mat lens=mat(s.id%2?0x211b18:0x0e1819,DarkWindow);
    m.pipe({-.012f,.106f,.058f},{.012f,.106f,.058f},.0032f,frame,6);
    for(int d:{-1,1}){
        m.pipe({d*.072f,.082f,.057f},{d*.078f,-.02f,.049f},.0028f,frame,6);
        auto stand=m.place(spin({d*.039f,.093f,.053f},-d*.34f));
        float curve=s.woman?.816f:.647f;
        m.oval({},{.034f,.0049f,.0237f},frame,near()?23:9,11,curve);
        m.oval({0,.003f,0},{.0308f,.0047f,.0206f},lens,near()?24:8,10,curve);
        if(close())m.ball({d*.03f,.005f,.012f},.00184f,metal,6);
    }
}
}
