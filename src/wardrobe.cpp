#include "pedestrian.hpp"

namespace passersby {
void Figure::clothes() {
    float shape=s.woman?.938f:1.f;
    float depth=.42f+.58f*s.build;
    float ease=s.hood || s.outfit==Coach?.028f:s.printed?.014f:.006f;
    float hem=p.sitting?.016f:(s.woman?-.033f:-.059f)+.017f*sinf(s.phase*tau);
    float waist=.164f*s.waist+.47f*ease;
    float pelvis=(s.woman?.177f:.187f)*s.hip+.74f*ease;
    float chest=.185f*s.shoulder+ease;
    float shoulder=.204f*s.shoulder+.38f*ease;
    const Section shirt[]={
        {-.075f,pelvis+.002f,.145f,.164f},{.027f,pelvis,.138f,.158f},
        {.107f,mix(pelvis,waist,.67f),.144f*shape,.143f},
        {.187f,waist,.139f*shape,.126f},
        {.276f,.58f*waist+.42f*chest,.125f,.13f},
        {.351f,chest,.137f,.137f},
        {.411f,chest+.006f,.146f,.138f},
        {.46f,shoulder,.12f,.122f},
        {.497f,shoulder*.913f,.097f,.111f},
        {.524f,shoulder*.682f,.087f,.084f},
        {.552f,shoulder*.422f,.073f,.066f},
        {.573f,.058f,.067f,.06f}};
    float phase=s.phase*tau;
    auto cloth=[&](float a,float z,float outset=0.f){
        V width=profile(shirt,z);
        float c=sinf(a),q=cosf(a);
        float x=signedPower(c,.861f),y=signedPower(q,.88f);
        float bottom=smooth(.291f,-.038f,z);
        float tuck=blob(z-.104f,.098f);
        float ripple=.57f*sinf(9.24f*z+3.21f*q+p.time*2.91f+phase);
        float compress=.0062f*tuck*sinf(67*z+3.5f*x+1.51f*q+phase+ripple);
        float shoulderAttenuation=smooth(.572f,.306f,z);
        float wrinkle=.0046f*cosf(14*a+8.3f*z+phase+ripple)+.0031f*sinf(21*a-6.3f*z+phase);
        wrinkle+=.0027f*sinf(43*z+14.7f*x-8.7f*y+phase)*blob(z-.28f,.18f);
        wrinkle+=.0037f*blob(z-.411f,.08f)*sinf(z*72-9.4f*abs(x)+ripple);
        wrinkle+=.0037f*blob(z-.015f,.17f)*sinf(112*z-9.8f*q+5.75f*x);
        wrinkle*=.19f+.66f*shoulderAttenuation;
        // Diagonal tension radiates out from the active shoulder. The number
        // patch resists folding more than the knit at the waist and flanks.
        float stride=sinf(p.step-.4f);
        float diagonal=z+.237f*x*(1+.139f*stride)+.038f*q;
        float flank=blob(abs(x)-.74f,.39f);
        float pull=.0037f*sinf(67*diagonal+phase)*blob(z-.261f,.171f);
        pull+=.0043f*sinf(107*z+9.7f*x-4.1f*q+phase+.57f*stride)*blob(z-.144f,.109f);
        wrinkle+=flank*pull;
        if(s.printed)wrinkle*=1-.49f*smooth(-.49f,-.86f,q)*blob(z-.302f,.123f);
        float volume=(s.woman?.024f*blob(z-.382f,.087f)*blob(abs(x)-.398f,.604f):0);
        // Compression folds gather under the arm and across the lower back.
        float underarm=blob(abs(x)-.897f,.23f)*blob(z-.361f,.13f);
        wrinkle+=underarm*.0072f*sinf(98*z+15*x+7*y+phase);
        wrinkle+=.0059f*blob(z-.057f,.132f)*sinf(46*z+3.7f*x+2.2f*y+phase+stride*.471f);
        float across=width.x+compress+wrinkle+outset;
        float forward=(q>0?width.y+volume:width.z)*depth;
        float extra=compress+wrinkle*(.51f+.47f*bottom)+outset+.62f*ease+.003f*p.breath;
        float flap=bottom*(.006f*cosf(4*a+phase)+.007f*sinf(2*a-.83f*p.time+phase));
        flap+=bottom*(.007f*x*stride+.008f*abs(x)-.008f*q*q);
        V pt{x*across,y*(forward+extra),z+flap};
        if(p.sitting)pt.y+=.022f*bottom;
        pt.y+=.018f*smooth(.33f,.573f,z);
        return rotate(pt,up,bottom*(.051f*sinf(p.step+1.3f)+.05f*s.bias));
    };
    int n=close()?72:near()?32:lod?16:8;
    int h=close()?60:near()?29:lod?13:7;
    auto neck=[&](float a){
        float v=cosf(a);
        // A baseball jersey ends in a shallow V along the button placket.
        float notch=1-smooth(0,.53f,abs(sinf(a)));
        return .558f-(s.printed?.054f*notch*max(0.f,v):.031f*powf(max(0.f,v),11.f));
    };
    m.patch(n,h,s.shirt,[&](float a,float t){
        float angle=tau*a;
        return cloth(angle,mix(hem,neck(angle),t));
    });
    m.patch(n,2,tint(s.shirt,.71f),[&](float a,float t){
        return mix(cloth(a*tau,hem),up*(hem+.044f),t);
    });
    auto collar=[&](float a,float t) {
        float top=neck(a);
        float z=mix(top-.007f,top+.003f,t);
        V outer=cloth(a,z,.0075f);
        V inner{.061f*sinf(a),.019f+.057f*cosf(a),.571f-.031f*sat(cosf(a))};
        return mix(outer,inner,smooth(.29f,.99f,t));
    };
    m.patch(n,5,tint(s.shirt,.874f),[&](float a,float t){return collar(tau*a,t);});
    m.patch(n,2,s.printed?obsidian:s.skin,[&](float u,float t){
        float a=u*tau;
        return mix(collar(a,1),V(.047f*sinf(a),.019f+.045f*cosf(a),.565f),t);
    });
    if(s.pack && !p.sitting) for(int d:{-1,1}) {
        // The padded harness lies on the shirt. Follow its deforming surface
        // down the chest, then slip under the arm and into the side of the bag.
        auto strap=[&](float u,float v) {
            float lateral=u-.5f;
            float bulge=.012f+.006f*sinf(pi*u);
            auto chestPanel=[&](float t) {
                float a=.696f+.348f*t+.092f*cosf(t*tau)+lateral*.322f;
                float z=.488f-.243f*t-.023f*lateral;
                return cloth(d*a,z,bulge);
            };
            if(v<.32f){
                V a{d*(.091f+.051f*lateral),-.157f*s.build,.45f};
                V b{d*(.106f+.047f*lateral),-.077f,.615f-.023f*lateral};
                V c{d*(.115f+.048f*lateral),.054f,.549f-.021f*lateral};
                return bezier(a,b,c,chestPanel(0),v/.32f);
            }
            if(v<.73f)return chestPanel((v-.32f)/.41f);
            float z=.034f*lateral;
            V a{d*.199f*s.width,.04f,.17f+z};
            V b{d*.211f*s.width,-.115f,.145f+z};
            V end{d*.131f,-.19f*s.build,.159f+z};
            return bezier(chestPanel(1),a,b,end,(v-.73f)/.27f);
        };
        m.patch(near()?6:3,near()?36:14,s.bag,strap);
        if(near()){
            for(float edge:{.03f,.97f}){
                m.sweep(36,5,tint(s.bag,1.29f),[&](float t){
                    return pair{strap(edge,t),.0037f};
                },east);
            }
            V buckle=strap(.5f,.693f);
            auto keeper=m.place(spin(buckle,-.87f*d));
            m.bevel({},{.047f,.013f,.038f},.004f,mat(0x292822,Rubber));
            m.block({0,.007f,0},{.033f,.004f,.021f},tint(s.bag,1.31f));
        }
    }
    if(!lod) return;
    m.patch(n,1,tint(s.shirt,.931f),[&](float a,float t){
        return cloth(tau*a,hem+.002f+t*.016f,.0019f);
    });
    if(s.printed){
        m.sweep(n,4,orange,[&](float t){return pair{collar(tau*t,.29f),.0037f};},up);
        m.sweep(n,4,obsidian,[&](float t){return pair{collar(tau*t,.46f),.0032f};},up);
        m.patch(3,h,tint(s.shirt,1.065f),[&](float a,float t){
            return cloth((a-.5f)*.186f,mix(hem+.006f,neck(0),t),.003f);
        });
    }
    if(s.hood){
        // A hanging hood folds toward the centre seam. Its edge curls
        // outward around the neck and falls in a loose U down the back.
        auto fabric=[&](float u,float v){
            float a=(2*u-1)*2.386f;
            float q=cosf(a),x=sinf(a);
            float sag=smooth(-.72f,.97f,q);
            float seam=.019f*blob(x,.116f)*sag;
            float wrinkle=.008f*sinf(9*a+.86f*sinf(7*v+phase)+phase);
            float tuck=.011f*cosf(16*v-3.3f*x+phase)*sag;
            float hem=.566f-.218f*sag+.025f*x+.013f*cosf(3*a+phase);
            float width=mix(.097f,.145f,v)+.016f*sinf(pi*v)+wrinkle;
            float depth=mix(.071f,.157f,v)+.025f*sinf(pi*v)+tuck+wrinkle;
            return V(x*width-.016f*sag*v,-.031f-q*depth+seam,
                     mix(.535f+.016f*x,hem,v)+.047f*sinf(pi*v)-.009f*q*wrinkle);
        };
        int columns=close()?64:near()?35:16;
        m.patch(columns,near()?19:8,s.shirt,fabric);
        auto rolled=[&](float u,float v){
            V a=fabric(u,1);
            float angle=(2*u-1)*2.386f;
            V b=V(sinf(angle),-cosf(angle),0);
            return a+b*(.012f*sinf(v*pi)-.034f*v)+up*(.012f-.022f*sinf(pi*v));
        };
        m.patch(columns,6,tint(s.shirt,.825f),rolled);
        m.patch(columns,5,tint(s.shirt,.536f),[&](float u,float v){
            return mix(rolled(u,1),fabric(u,.226f),v);
        });
        if(near()){
            m.sweep(columns,5,tint(s.shirt,1.14f),[&](float u){
                return pair{rolled(u,.281f),.0027f};
            });
            m.sweep(18,4,tint(s.shirt,.74f),[&](float v){
                return pair{fabric(.5f,v)-north*.0017f,.0021f};
            });
        }
    }
    if(s.hood && near())for(int d:{-1,1}){
        m.sweep(17,5,cream,[&](float u){
            float z=.522f-u*(.204f+d*.018f);
            V point=cloth((.243f+.05f*u)*d,z,.009f);
            point.x+=.009f*u*sinf(6.21f*p.time+phase);
            return pair{point,.00261f};
        });
    }
    if(!near())return;
    if(close()){
        for(float height:{.006f,.013f}){
            m.sweep(n,4,tint(s.shirt,.83f),[&](float t){
                return pair{cloth(t*tau,hem+height,.0026f),.00076f};
            },up);
        }
        m.sweep(n,5,tint(s.shirt,.78f),[&](float t){
            float a=t*tau;
            return pair{cloth(a,neck(a)-.014f,.0018f),.00133f};
        },up);
    }
    for(int d:{-1,1}){
        m.sweep(h,4,tint(s.shirt,.79f),[&](float t){
            return pair{cloth(d*1.612f,mix(hem,.481f,t),.002f),.00233f};
        },east);
        m.sweep(15,4,tint(s.shirt,.81f),[&](float t){
            return pair{cloth(d*(1.39f+t*.073f),mix(.56f,.472f,t),.0033f),.00211f};
        },east);
    }
    if(s.printed || s.outfit==Coach || s.outfit==Business){
        for(int i=0;i<7;i++){
            float z=mix(hem+.039f,.456f,float(i)/6);
            V q=cloth(.016f,z,.006f);
            m.pipe(q,q+north*.004f,.0067f,s.outfit==Coach?metal:tint(s.shirt,.847f),9);
        }
    }
    if(!s.printed)return;
    // Sewn lettering follows the curvature and folds of the individual
    // shirt. Subdivide longer strokes before wrapping them over the fabric.
    auto applique=[&](string text,float level,float height,bool back,Mat ink,float weight,float thickness){
        Mesh transfer;
        bool numeral=back && height>.1f;
        lettering(transfer,{},east,up,text,height,ink,weight,numeral?.843f:.875f,numeral?4.42f:3.01f);
        auto wrap=[&](V pt){
            float angle=pt.x/(back?.194f:.19f);
            float z=level+pt.z-.28f*pt.x*pt.x;
            return cloth((back?pi:0.f)-angle,z,thickness);
        };
        for(size_t i=0;i<transfer.v.size();i+=4){
            auto get=[&](int k){return transfer.v[i+k].pos;};
            float step=close()?.0041f:.007f;
            int rows=max(1,int(ceilf(max(length(get(2)-get(1)),length(get(3)-get(0)))/step)));
            int columns=max(1,int(ceilf(length(get(0)-get(1))/step)));
            m.patch(columns,rows,ink,[&](float u,float v){
                return wrap(mix(mix(get(0),get(1),u),mix(get(3),get(2),u),v));
            },false);
        }
    };
    string front=s.outfit==RoadJersey?"SF":"GIANTS";
    string number=std::to_string(2+(s.id*11u+3)%48);
    float height=s.outfit==RoadJersey?.092f:.053f;
    Mat outline=s.mark==orange?cream:orange;
    applique(front,.404f,height,false,outline,2.52f,.0067f);
    applique(front,.404f,height,false,s.mark,1.66f,.0086f);
    applique(number,.281f,.161f,true,outline,2.39f,.0037f);
    applique(number,.281f,.161f,true,s.mark,1.774f,.0055f);
    applique("SF",.487f,.028f,true,s.mark,1.82f,.0051f);
}

void Figure::backpack() {
    Mat side=tint(s.bag,.719f),thread=tint(s.bag,1.346f);
    V center{0,-.195f*s.build,.312f};
    center.z+=.0032f*sinf(2*p.step-1.13f);
    auto bag=m.place(::turn(center,north,s.bias+.012f*sinf(p.step-.94f)));
    m.oval({},{.151f,.104f,.221f},s.bag,near()?21:10,near()?14:6,.57f);
    m.oval({0,-.086f,-.054f},{.139f,.052f,.117f},side,near()?28:9,near()?15:5,.526f);
    if(near()) {
        for(int d:{-1,1}){
            m.sweep(25,4,thread,[&](float t){
                float a=t*pi;
                return pair{V(d*.119f*signedPower(cosf(a),.59f),-.073f,.177f*signedPower(sinf(a),.58f)),.0038f};
            });
            m.bevel({.027f*d,-.073f,.174f},{.013f,.01f,.044f},.004f,metal);
            m.bend({d*.138f,0,-.103f},{d*.174f,-.037f,-.057f},{d*.117f,-.072f,-.119f},.017f,side);
        }
        m.bend({-.048f,0,.19f},{0,.054f,.28f},{.048f,0,.19f},.011f,side);
        m.bevel({0,-.139f,-.012f},{.049f,.005f,.034f},.0021f,mat(0x966b48,Leather));
        if(close()){
            // Raised welt follows the superelliptical front compartment.
            for(float inset:{.002f,.008f}) {
                m.sweep(55,5,inset<.005f?thread:side,[&](float t) {
                    float a=t*tau;
                    return pair{V((.131f-inset)*signedPower(cosf(a),.526f),-.123f-inset,
                                  -.054f+(.11f-inset)*signedPower(sinf(a),.526f)),.0026f};
                },north);
            }
            for(int d:{-1,1}){
                m.sweep(27,5,tint(thread,1.25f),[&](float t) {
                    float a=t*pi;
                    return pair{V(.144f*signedPower(cosf(a),.57f),-.061f+.0062f*d,
                                  .211f*signedPower(sinf(a),.57f)),.0022f};
                },north);
                V clip{d*.027f,-.073f,.2f};
                m.ring(clip,north,.008f,.0018f,metal,12,5);
                V end=clip+V(.0061f*sinf(p.step+1.f)+.009f*d,-.021f,-.052f);
                m.pipe(clip,end,.0024f,thread,6);
                m.bevel(end,{.01f,.006f,.019f},.002f,mat(0x3d4143,Rubber));
                m.block({0,-.142f,-.012f+d*.013f},{.042f,.001f,.001f},mat(0xbb8a62,Leather));
            }
        }
    }
}
}
