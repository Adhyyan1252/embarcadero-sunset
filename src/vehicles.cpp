#include "vehicles.hpp"

namespace motors {
namespace {
void plate(Mesh &m,int end,U id,int detail){
    m.block({},{.349f,.034f,.185f},black);
    m.block({0,end*.017f,0},{.314f,.012f,.157f},mat(0xdedbd5,Enamel));
    if(!detail)return;
    Seed s(id+98);
    string number=std::to_string(5+s.index(5));
    for(int i=0;i<3;i++)number+='A'+s.index(26);
    number+=std::to_string(100+s.index(900));
    V face=north*(end*.026f);
    lettering(m,face-up*.017f,-east*end,up,number,.061f,mat(0x1c3256,Enamel),1.223f,.604f,3.49f);
    if(detail>1) {
        lettering(m,face+up*.047f,-east*end,up,"CALIFORNIA",.018f,mat(0xb83023,Enamel),1.47f,.793f,2.79f);
        for(int d:{-1,1}){
            m.block(face+up*.055f+east*(d*.127f),{.037f,.003f,.023f},d>0?amber:mat(0x214586,Enamel));
            m.pipe(face+east*d*.092f+up*.052f,face+east*d*.092f+up*.052f+north*end*.004f,.006f,polished,8);
        }
    }
}
}
void Car::bumpers(Mesh &m,int detail) const {
    bool tall=style==Pickup||style==Utility||style==Van;
    bool fascia=serial%4==0 && style!=Van;
    Mat grille=electric?black:gasket;
    for(int e:{-1,1}){
        bool front=e==1;
        auto layer=[&](float u,float v,float k) {
            return apron(e,u,v)+north*(k*e);
        };
        m.patch(detail?26:12,detail?13:6,color,[&](float u,float v){return apron(e,u*2-1,v);});
        m.patch(14,2,black,[&](float u,float v){
            float a=2*u-1;
            return layer(a,v*(.136f+.096f*a*a),.009f);
        });
        float belt=tall?.729f:.771f;
        if(front) {
            m.patch(11,detail?6:2,grille,[&](float u,float v){
                float span=(fascia?.452f:.572f)-v*(fascia?-.113f:.121f);
                return layer((2*u-1)*span,mix(.132f,tall?.541f:.394f,v),.012f);
            });
            if(!electric){
                m.patch(13,4,black,[&](float u,float v){
                    float span=.411f+.091f*v;
                    return layer((2*u-1)*span,mix(tall?.47f:.623f,.883f,v),.014f);
                });
                m.patch(12,1,polished,[&](float u,float v){
                    return layer(1.131f*(u-.5f),.869f+.033f*v,.017f);
                });
            }
            if(detail && !electric) {
                int n=tall?6:3;
                for(int i=0;i<n;i++){
                    float station=mix(tall?.498f:.643f,.843f,float(i)/n);
                    m.patch(11,1,brushed,[&](float u,float v){
                        return layer(.858f*(u-.5f),station+.0122f*v,.021f);
                    });
                }
            }
            if(detail>1){
                for(int i=-9;i<=9;i++) {
                    float pos=i*.0461f;
                    m.patch(1,4,black,[&](float u,float v){
                        return layer(pos+.008f*u,.142f+.242f*v,.016f);
                    });
                }
            }
        } else {
            m.patch(15,2,serial%3==2?black:tint(color,.73f),[&](float u,float v){
                return layer(u*1.86f-.93f,.362f+.033f*v,.011f);
            });
            if(detail){
                for(int d:{-1,1}) {
                    m.patch(2,5,gasket,[&](float u,float v){
                        return layer(d*(.761f-.123f*v+.009f*u),.396f+.591f*v,.014f);
                    });
                    if(!electric && (d==1 || style==Sport)){
                        V p=layer(.714f*d,.081f,.012f);
                        m.pipe(p+north*.122f,p-north*.026f,.054f,brushed,13);
                        m.pipe(p-north*.024f,p-north*.031f,.042f,gasket,13);
                    }
                }
            }
            if(electric || serial%6==1){
                m.patch(15,1,tail,[&](float u,float v){
                    return layer(u*1.32f-.66f,.787f+.057f*v,.014f);
                });
            }
        }
        for(int d:{-1,1}) {
            float slope=(front?.117f:.049f)+(serial%5)*.011f;
            if(tall)slope*=.23f;
            auto lamp=[&](float u,float v,float depth){
                float edge=(tall?.566f:.458f)+.076f*(1-v);
                float x=mix(edge,.999f,u);
                float span=(tall?.298f:electric?.132f:.169f)*(.761f+.239f*sinf(pi*u));
                float contour=!tall?.055f*sinf(3.46f*u):0;
                return layer(d*x,belt+span*(v-.581f)+slope*(u-.43f)-contour,depth);
            };
            m.patch(7,3,front?black:tail,[&](float u,float v){return lamp(u,v,.021f);});
            Mat running=runningLights?(front?whiteLed:redLed):(front?reflector:tail);
            m.patch(7,1,running,[&](float u,float v){return lamp(.039f+.923f*u,.741f+.171f*v,.027f);});
            if(detail) {
                m.patch(7,2,front?reflector:tail,[&](float u,float v){return lamp(.071f+.8f*u,.166f+.55f*v,.024f);});
                m.patch(3,2,running,[&](float u,float v){return lamp(.724f+.081f*u,.13f+.721f*v,.033f);});
                for(float u:{.271f,.528f}) {
                    V bulb=lamp(u,.416f,.036f);
                    m.pipe(bulb,bulb+north*e*.016f,tall?.052f:.039f,polished,10);
                    m.pipe(bulb+north*e*.015f,bulb+north*e*.019f,tall?.043f:.034f,
                           front?(runningLights && u>.4f?whiteLed:reflector):tail,10);
                }
                float reach=front?.079f:.121f;
                auto sideLamp=[&](float u,float v){
                    float station=e*(1-reach*u);
                    float width=(tall?.239f:.143f)*(1-.918f*u);
                    float z=belt+slope*.531f+.051f*u+width*(v-.521f);
                    return flank(d,station,z)+east*d*.011f;
                };
                m.patch(6,3,front?black:tail,sideLamp);
                m.patch(6,1,front?brushed:redLed,[&](float u,float v){
                    return sideLamp(.869f*u,.702f+.171f*v)+east*d*.004f;
                });
                m.patch(4,1,front?amber:redLed,[&](float u,float v){
                    return sideLamp(.245f+.655f*u,.061f+.342f*v)+east*d*.006f;
                });
                float center=.78f;
                m.patch(4,3,gasket,[&](float u,float v){
                    return layer((center+.286f*(u-.5f))*d,.234f+.163f*(1.3f-u)*v,.021f);
                });
                m.patch(4,1,front?brushed:tail,[&](float u,float v){
                    return layer((center+.192f*(u-.5f))*d,.278f+.033f*v,.027f);
                });
            }
        }
        if(detail) {
            V pos=layer(0,front?.783f:.862f,.022f);
            m.oval(pos,{.071f,.017f,.041f},polished,11,6);
            m.oval(pos+north*e*.016f,{.057f,.009f,.034f},black,10,6);
            m.ring(pos+north*e*.023f,north,.02f,.0041f,polished,12,4);
        }
        if(tall && detail) {
            m.patch(18,2,style==Pickup?wheelMetal:brushed,[&](float u,float v){
                return layer((2*u-1)*.948f,.113f+.069f*v,.027f);
            });
        }
        if(e<0 || serial%6!=0) {
            auto mount=m.place(Frame(layer(0,front?.395f:.575f,.047f)));
            plate(m,e,serial,detail);
        }
    }
}

void Car::cabin(Mesh &m,int detail) const {
    Seed s(serial+3427);
    const Mat fabric=mat(s.choose<U>({0x262829,0x181819,0x434243,0xb4a28c,0x24282b,0x393a3b}),Leather);
    const Mat driver=mat(s.choose<U>({0x3e4256,0x393434,0xcac3af,0xa82713,0x7e8182}),Jersey);
    const Mat skin=mat(s.choose<U>({0x8b543b,0xd2a37d,0xb58465,0x734730,0xe4b590}),Skin);
    const Mat hair=mat(s.choose<U>({0x342a25,0x231e1c,0x493427,0x777570}),Hair);
    float height=b.height-.29f,base=b.window-.13f,front=b.frontRoof*y+.161f;
    m.block({0,.202f,base-.113f},{b.width-.17f,b.length*.611f,.207f},black);
    m.block({0,mix(front,y*b.frontGlass,.577f),base+.034f},{b.width-.227f,y*b.frontGlass-front,.193f},black);
    V axis{-.387f,front+.223f,base+.139f};
    m.ring(axis,unit(north-up*.271f),.172f,.018f,black,14,4);
    m.beam(axis,axis+north*.227f,.114f,.121f,black);
    for(int d:{-1,1}){
        for(int row=0;row<(style==Sport||style==Van?1:2);row++){
            float y0=front-.389f-row*.784f;
            V seat{.41f*d,y0,height-.314f};
            m.oval(seat,{.247f,.116f,.31f},fabric,10,6,.518f);
            m.oval(seat+up*.348f,{.161f,.092f,.123f},fabric,9,5,.571f);
        }
        if(parked || (d>0 && !s.chance(.315f)))continue;
        V head{d*.413f,front-.114f,height+.014f+s.around(.03f)};
        m.oval(head-up*.379f,{.213f,.144f,.261f},driver,10,6);
        m.pipe(head-up*.198f,head,.064f,skin,8);
        m.oval(head,{.092f,.119f,.123f},skin,11,6);
        m.oval(head-north*.034f+up*.059f,{.096f,.113f,.091f},hair,10,6);
        if(detail>1) {
            m.oval(head+north*.109f,{.019f,.024f,.028f},skin,7);
            m.oval(head+north*.092f+up*.019f,{.091f,.031f,.026f},black,9,5);
        }
        for(int sign:{-1,1}){
            V shoulder=head+east*(.172f*sign)-up*.231f;
            V elbow=shoulder-up*.17f+north*.143f;
            V hand=d<0?axis+east*(.157f*sign)+up*.051f:elbow+north*.215f;
            m.pipe(shoulder,elbow,.068f,driver,7);
            m.cone(elbow,hand,.049f,.032f,skin,7);
            m.ball(hand,.049f,skin,7);
        }
    }
}

void Car::wheel(Mesh &m,int sign,float roll,int detail) const {
    float radius=b.radius,rim=b.rim;
    V center{sign*(x-.153f),0,radius};
    auto axleFrame=m.place(pitch(center,-roll).local(Frame({},north,up*sign,east*sign)));
    if(!detail){
        m.pipe(-up*.107f,up*.107f,radius,outside,16);
        m.pipe(up*.107f,up*.117f,rim,wheelMetal,11);
        return;
    }
    int n=detail==2?36:24;
    m.lathe({},{{rim-.019f,-.112f},{radius-.038f,-.113f},{radius-.009f,-.088f},{radius,-.073f},
               {radius,.073f},{radius-.009f,.096f},{radius-.031f,.114f},{radius-.047f,.118f},
               {rim+.004f,.109f},{rim,.103f}},outside,n,true);
    Mat spoke=serial%7<4?wheelMetal:serial%7==5?polished:brushed;
    m.lathe({},{{rim,.102f},{rim,.118f},{rim-.013f,.112f},{rim-.013f,.016f}},spoke,n);
    m.pipe(up*.011f,up*.02f,rim-.008f,gasket,n);
    m.pipe(up*.023f,up*.043f,rim*.723f,brushed,n);
    if(detail==2){
        m.ring(up*.116f,up,radius-.041f,.0027f,black,36,4);
        m.ring(up*.114f,up,rim+.017f,.0047f,outside,36,4);
    }
    m.pipe(up*.057f,up*.113f,rim*.287f,spoke,16);
    m.pipe(up*.111f,up*.119f,rim*.161f,black,11);
    int count=5+serial%3;
    for(int i=0;i<count;i++) {
        auto f=m.place(spin({},i*tau/count));
        V root{0,rim*.227f,.087f};
        V spokeTop{.013f,rim-.007f,.102f};
        m.beam(root,spokeTop,.049f,.021f,spoke);
        if(serial%3!=1)
            m.beam(root,spokeTop-east*.062f,.022f,.019f,spoke);
        if(detail==2) m.pipe({0,.051f,.112f},{0,.051f,.123f},.009f,polished,6);
    }
}
void Car::model(Mesh &m,float distance,int detail) const {
    coachwork(m,detail);
    glazing(m,detail);
    bumpers(m,detail);
    if(detail)cabin(m,detail);
    for(int e:{-1,1}){
        auto f=m.place(Frame({0,axle*e,0}));
        for(int d:{-1,1})wheel(m,d,distance/b.radius,detail);
    }
}
}
