#include "facades.hpp"
#include "profile.hpp"

namespace frontage {
namespace {
const Mat cool=mat(0x3d555f,CurtainWall),green=mat(0x546264,CurtainWall);
const Mat dark=mat(0x374347,CurtainWall),aluminum=mat(0x909791,Enamel);
const Mat spandrel=mat(0x68767c,Panel),sail=mat(0xdcdbcf,Concrete);
// The two slender residential towers at the summit of Rincon Hill have a
// rounded glass face and a solid light-colored service spine.
void rincon(Mesh &m,V base,float h,int floors,bool north,Seed &s){
    auto f=m.place(spin(base,.796f));
    float w=31.5f,depth=32.21f;
    float height=h-10.93f,step=height/floors;
    m.block({0,-4,height*.5f},{w,depth-8,height},cool);
    m.block({-w*.5f+.77f,-3.04f,h*.5f},{4.18f,26.041f,h},sail);
    for(int d:{-1,1}){
        float x=15.26f*d;
        m.block({x,-5.76f,height*.5f},{2.39f,21.93f,height},green);
        m.block({x,-14.66f,h*.5f},{2.875f,3.22f,h},ivory);
        m.block({x,-7.02f,height*.5f},{3.11f,1.789f,height},sail);
        for(int i=0;i<floors;i++){
            float z=step*i+.291f;
            m.block({x,-3.8f,z},{3.04f,23.58f,.423f},sail);
            m.block({x,-10.873f,z+.42f},{3.049f,6.72f,.644f},spandrel);
            if(i%3!=2)m.block({x+d*1.34f,1.84f,z},{3.31f,4.329f,.371f},sail);
        }
    }
    m.block({0,0,h-5.33f},{30.14f,29.12f,10.57f},sail);
    m.block({0,0,h-5.18f},{30.84f,30.2f,5.65f},spandrel);
    for(int i=0;i<9;i++)m.block({0,0,h-2.58f-.649f*i},{31.162f,30.451f,.192f},sail);
    for(int n=0;n<18;n++){
        float x=n*1.641f-14.f;
        m.block({x,-16.261f,height*.5f},{.098f,.31f,height},aluminum);
        if(n%5==1)m.block({x,10,h+.62f},{.19f,.18f,1.304f},metal);
    }
    for(int i=0;i<floors;i++){
        m.block({0,-16.212f,step*i+.19f},{w,.41f,.419f},aluminum);
        m.block({0,-16.184f,step*i+.544f},{w,.23f,.437f},spandrel);
        for(int j=-4;j<=4;j++){
            V center{j*3.285f,-16.263f,step*i+(step+.769f)*.5f};
            m.plane(center,east*3.161f,up*(step-.811f),tint(cool,s.range(.77f,1.26f)));
            if(j==1||j==-3){
                m.block(center+V(0,-.414f,-step*.5f),{3.17f,1.492f,.176f},sail);
                m.block(center+V(0,-1.079f,-step*.5f+.674f),{3.11f,.088f,1.161f},green);
            }
        }
    }
    for(int i=0;i<25;i++){
        V a{16.7f*cosf(pi*i/25),6.65f+10.67f*sinf(pi*i/25),0};
        V b{16.7f*cosf(pi*(i+1)/25),6.65f+10.67f*sinf(pi*(i+1)/25),0};
        for(int j=0;j<floors;j++){
            V v=up*(j*step);
            m.face(a+v,b+v,b+v+up*step,a+v+up*step,tint(north?green:cool,s.range(.818f,1.174f)));
            m.beam(a+v,b+v,.631f,.391f,j%5==1?sail:aluminum);
        }
        m.pipe(a,a+up*height,.109f,aluminum,5,false);
    }
    if(!north) {
        m.block({.19f,-2.61f,h+.724f},{18.61f,15.7f,1.448f},sail);
        for(int n=-3;n<=3;n++)m.pipe({4.2f*n,-7.07f,h},{4.2f*n,-7.07f,h+3.2f},.063f,metal,5);
    }
}
// Salesforce Tower. Floor widths follow the design dimensions in
// Çelebi et al. (17WCEE, C000029). The taper starts above level 26.
void salesforceTower(Mesh &m,Seed &s) {
    auto site=m.place(spin(survey(37.7899,-122.3969,5.1f),.784f));
    const Mat pearl=mat(0xd6d9da,Enamel),screen=mat(0x515f70,PerforatedAluminum);
    const Mat blue=mat(0x39556b,CurtainWall);
    constexpr float corner=5.43f;
    // The double-height lobby leads to level 3. Above 61 there are
    // three glazed service levels and six open bands of screen.
    auto height=[](int level) {
        if(level==1)return 0.f;
        if(level<=64)return 274.62f+(level-61)*4.4958f;
        return mix(288.1074f,326.14f,(level-64)/6.f);
    };
    auto width=[](int level) {
        return profile::curve(level,{{1,50.9f},{26,50.9f},{50,48.5f},{56,46.f},
                                     {62,41.1f},{64,38.4f},{70,27.7f}});
    };
    // Walk one face and its quarter-circle return in twelve bays.
    auto point=[&](float bay,float half,float z,float out=0.f) {
        float tangent=half-corner;
        if(bay<=8)return V(tangent*(bay*.25f-1),-half-out,z);
        float a=(bay-8)*(pi/8);
        return V(tangent,-tangent,z)+V(sinf(a),-cosf(a),0)*(corner+out);
    };
    for(int level=3;level<=70;level++){
        int below=level==3?1:level-1;
        float bottom=height(below),top=height(level);
        float lo=.5f*width(below),hi=.5f*width(level);
        for(int side=0;side<4;side++){
            auto face=m.place(spin({},side*pi*.5f));
            for(int i=0;i<12;i++){
                Mat panel=tint(blue,s.range(.872f,1.087f));
                V a=point(i,lo,bottom),b=point(i+1,lo,bottom);
                V c=point(i+1,hi,top),d=point(i,hi,top);
                if(level<=64){
                    V sill=mix(a,d,.134f),end=mix(b,c,.134f);
                    m.face(sill,end,c,d,panel);
                    m.face(a,b,end,sill,spandrel);
                }else{
                    m.face(a,b,c,d,screen);
                    m.beam(point(i,lo,bottom,-.38f),point(i+1,lo,bottom,-.38f),
                           .54f,.624f,dark);
                    if(i<8 && i%2==0)
                        m.beam(point(i,lo,bottom,-.32f),point(i,hi,top,-.32f),
                               .45f,.42f,aluminum,north);
                    if(i<8 && i%4==0){
                        V p=point(i,lo,bottom,-.67f),q=point(i+4,hi,top,-.67f);
                        if((level+i/4)%2){
                            p=point(i+4,lo,bottom,-.67f);
                            q=point(i,hi,top,-.67f);
                        }
                        m.beam(p,q,.27f,.29f,aluminum);
                    }
                }
                float shade=i<8?.73f:.356f;
                m.beam(point(i,lo,bottom,shade*.38f),point(i+1,lo,bottom,shade*.38f),
                       shade,level>64?.393f:.243f,pearl);
                if(level>=57 && (i==0 || i==8)){
                    m.beam(point(i,lo,bottom,.215f),point(i,hi,top,.215f),
                           .704f,.261f,pearl,north);
                }
                int fins=i<8?3:1;
                for(int k=0;k<fins;k++){
                    float bay=i+float(k)/fins;
                    m.beam(point(bay,lo,bottom,.097f),point(bay,hi,top,.097f),
                           .156f,.291f,pearl,north);
                }
                if(level==70){
                    m.beam(d,c,.27f,.274f,pearl);
                    if(i==9)m.ball(d+up*.116f,.121f,mat(0xe1301e,Beacon));
                }
            }
        }
    }
}
void glassTower(Mesh &m,V base,float width,float depth,float height,int floors,Seed &s){
    auto f=m.place(spin(base,.784f));
    constexpr float exponent=.817f;
    auto point=[&](int i,float level,float extra=0.f) {
        float ratio=level/floors;
        float a=tau*i/48;
        float scale=1-.034f*cosf(1.74f*ratio);
        return V((.5f*width*scale+extra)*signedPower(cosf(a),exponent),
                 (.5f*depth*scale+extra)*signedPower(sinf(a),exponent),ratio*height);
    };
    for(int j=0;j<floors;j++){
        for(int i=0;i<48;i++) {
            V a=point(i,j),b=point(i+1,j),c=point(i+1,j+1),d=point(i,j+1);
            Mat glass=tint(green,s.range(.77f,1.217f));
            m.face(a,b,c,d,glass);
            m.beam(point(i,j,.2f),point(i+1,j,.2f),.781f,.383f,aluminum);
            m.beam(point(i,j,.352f),point(i,j+1,.352f),.154f,.301f,spandrel,east);
            if(i%13<7)
                m.beam(point(i,j,.587f),point(i+1,j,.587f),1.334f,.264f,ivory);
        }
    }
    for(int i=0;i<48;i++)m.beam(point(i,floors),point(i+1,floors),.331f,.587f,sash);
}
void cityBlock(Mesh &m,Seed &s,int levels,bool modern) {
    float step=s.range(3.261f,4.079f);
    float h=levels*step;
    float w=s.range(27,47),d=s.range(22,49);
    Mat inset=modern?cool:dark;
    Mat wall=tint(s.choose<Mat>({limestone,stucco,ivory,ash,coolGrey,spandrel}),s.range(.77f,1.041f));
    m.block({0,0,h*.5f},{w,d,h},inset);
    m.block({0,0,h+1.76f},{w*.61f,d*.66f,3.524f},wall);
    m.block({0,0,h+4.22f},{w*.47f,d*.43f,1.594f},ash);
    for(int i=0;i<levels;i++){
        float z=i*step;
        m.block({0,0,z+.57f},{w+.47f,d+.436f,modern?.572f:1.374f},wall);
    }
    for(float k=-.46f;k<.51f;k+=.092f){
        m.block({k*w,0,h*.5f},{modern?.187f:.837f,d+.631f,h},wall);
        m.block({0,k*d,h*.5f},{w+.57f,modern?.226f:.772f,h},wall);
    }
    for(int n=0;n<3;n++){
        V p{s.around(.4f*w),s.around(.4f*d),h};
        m.pipe(p,p+up*s.range(1.62f,4.81f),s.range(.31f,1.37f),metal,7);
    }
}
}
void downtown(World &world) {
    Mesh &m=world.set();
    Seed s(229881);
    rincon(m,survey(37.785778,-122.392139,31.7f),195.1f,60,false,s);
    rincon(m,survey(37.78636,-122.39201,27.48f),164.91f,49,true,s);
    salesforceTower(m,s);
    glassTower(m,survey(37.7887,-122.3919,8.1f),38.82f,43.5f,121.7f,42,s);
    glassTower(m,survey(37.7886,-122.39112,6.8f),40.83f,32.1f,107.f,37,s);
    glassTower(m,survey(37.7894,-122.391,6.7f),44.16f,35.f,128.9f,42,s);
    glassTower(m,survey(37.78909,-122.39042,6.7f),43.f,37.f,106.7f,37,s);
    for(int n=0;n<25;n++){
        auto id=world.create();
        cityBlock(world.parts[id],s,3+s.index(10),n%3==1);
        for(int i=n;i<250;i+=25){
            float u=-(i%18)*64.9f-104;
            float v=(i/18)*71.873f-572.74f;
            V p{u-.491f*v,v-.217f*u,quay};
            if(p.x> -49 || (p.x>-256 && p.y<180 && p.y>-286))continue;
            if(p.y<0 && p.x>p.y*.75f-86)continue;
            if(length(p-V(-385,221,0))<78)continue;
            float hill=32.61f*smooth(358,11,length(p-V(-385,221,0)));
            p.z+=hill;
            float height=1+.31f*s();
            if(p.y>413 && p.x<-418 && i%3==0)height*=3.54f;
            world.use(id,spin(p,.747f).local(scaled({},V(1.17f,1.17f,height))));
        }
    }
    for(int j=0;j<19;j++){
        float station=764+56.f*j;
        V p=wharf::roadPoint(-195.1f-s.range(0,133.f),station,1.44f);
        auto f=m.place(spin(p,.759f));
        cityBlock(m,s,12+s.index(38),true);
    }
    for(int j=0;j<38;j++){
        V p{-217-j*32.1f,-893.6f+s.around(51),0};
        if(j<4)continue;
        auto f=m.place(spin(p,.788f));
        cityBlock(m,s,3+s.index(15),s.chance(.781f));
    }
}
}
