#include "northern.hpp"
#include "vehicles.hpp"

namespace port {
namespace {
constexpr float sideCurb=-9.87f;
const Mat tar=mat(0x494746,Bitumen),pavers=mat(0x695f52,ApronPaver);
const Mat white=mat(0xdbd7c8,Striping),yellow=mat(0xc89136,Striping);
const Mat groove=mat(0x302c27,Bitumen),railTop=mat(0xc0bfb8,TrackSteel);
const Mat overhead=mat(0x2e322b,Cable);
float track(float s) {return mix(northTrack,-1.918f,smooth(powell,powell+58.7f,s));}
float edge(float s) {return mix(westCurb,sideCurb,smooth(powell,powell+58.f,s));}
bool crossing(float s,float clear=0){
    return abs(s-mason)<6.19f+clear||abs(s-taylor-3.95f)<6.38f+clear;
}
void streetSurface(Mesh &m) {
    Seed s(81671);
    for(float a=powell;a<quayEnd;a+=1.f){
        float b=a+1;
        auto strip=[&](float x1,float x2,float offset,float width,float rise,Mat finish){
            float z=streetLevel+rise;
            m.face(roadPoint(x1+offset,a,z),roadPoint(x1+offset+width,a,z),
                   roadPoint(x2+offset+width,b,z),roadPoint(x2+offset,b,z),finish);
        };
        strip(-101,-101,0,101.02f,-.013f,tar);
        float left=edge(a),right=edge(b);
        bool open=crossing(a+.5f);
        if(!open){
            strip(left,right,-28.f,28.f,.139f,pavers);
            strip(left,right,-.391f,.398f,.153f,coping);
            strip(left,right,-1.13f,.733f,.151f,salt);
            for(int i=0;i<6;i++){
                float dx=1.152f+i*1.568f;
                strip(left,right,-dx-1.559f,1.549f,.147f,tint(salt,s.range(.809f,1.12f)));
            }
            V p=roadPoint(left,a,quay),q=roadPoint(right,b,quay);
            m.face(p,q,q-up*.198f,p-up*.198f,coping);
            if(crossing(a,5.5f))strip(left,right,-.251f,.253f,.157f,red);
        }
        strip(left,right,0,.404f,-.005f,slate);
        strip(0,0,-.421f,.433f,-.004f,slate);
        float u=track(a),v=track(b);
        strip(u,v,-1.668f,3.336f,.0002f,mat(0x68615b,Cobble));
        for(float sign:{-1.f,1.f}){
            float rail=sign*.750f;
            strip(u,v,rail-.113f,.226f,.0013f,groove);
            strip(u,v,rail-.052f,.104f,.0024f,railTop);
            m.beam(roadPoint(u+rail,a,streetLevel-.038f),roadPoint(v+rail,b,streetLevel-.038f),
                   .069f,.095f,railTop);
            strip(u,v,1.534f*sign-.04f,.08f,.0015f,slate);
        }
        if(a>3768&&!crossing(a,3.3f)){
            if(a<3881&&int(a)%6<3)strip(0,0,-3.725f,.104f,.004f,white);
            if(a>3881)strip(0,0,-3.785f,.076f,.003f,tint(yellow,.858f));
            if(int(a)%7==1)strip(0,0,-7.676f,.127f,.001f,white);
        }
        if(a>3768){
            V p=roadPoint(.016f,a,quay+.006f),q=roadPoint(.016f,b,quay+.006f);
            m.face(p,q,q+roadFrame(b).x*.169f,p+roadFrame(a).x*.169f,crossing(a,5.64f)?red:coping);
        }
    }
    // Raised crossing from the end of the wharf to the seafood stalls.
    auto apron=m.place(roadFrame(taylor+4));
    m.plane({26,0,quay+.017f},east*52,north*12.975f,tar);
    for(int d:{-1,1}){
        m.block({25,d*6.526f,quay+.042f},{41.79f,.384f,.116f},salt);
        m.block({25,d*6.314f,quay+.037f},{41.79f,.061f,.131f},red);
        m.bevel({3.04f,d*6.881f,quay+.027f},{3.4f,1.034f,.042f},.021f,mat(0xe1af5c,WarningTile));
    }
    for(int i=-6;i<=6;i++)m.plane({2.48f,i*.963f,quay+.025f},east*3.96f,north*.514f,white);
    for(int i=-5;i<=5;i++)m.plane({-12.65f,i*1.086f,streetLevel+.001f},east*4.05f,north*.521f,white);
}
void trolleyPoles(Mesh &m) {
    float previous=powell;
    for(float s:{3738.f,3761.f,3783.f,3813.f,3847.f,3873.f,3904.f,3937.f,3969.f,4000.f,
                 4034.26f,4061.f,4093.f,4123.f,4152.f,4181.f,4217.f}){
        float z=quay+5.79f;
        V a=roadPoint(track(previous),previous,z),b=roadPoint(track(s),s,z);
        for(int j=0;j<12;j++){
            auto contact=[&](float x){return mix(a,b,x)-up*(x*(1-x)*.271f);};
            V p=contact(j/12.f),q=contact((j+1)/12.f);
            m.pipe(p,q,.0142f,overhead,5);
            m.pipe(p+up*(.342f+.194f*sqr(j/6.f-1)),q+up*(.342f+.194f*sqr((j+1)/6.f-1)),.011f,overhead,5);
            if(j%4==0)m.pipe(p,p+up*.451f,.007f,overhead,5);
        }
        previous=s;
        V near=roadPoint(.746f,s,quay),far=roadPoint(edge(s)-1.398f,s,quay);
        for(V p:{near,far}){
            m.cone(p,p+up*8.74f,.124f,.073f,iron,11);
            m.lathe(p,{{.221f,0},{.224f,.254f},{.168f,.311f},{.152f,1.29f},{.124f,1.331f}},green,12);
            for(float h:{2.36f,5.28f,6.524f,8.447f})m.pipe(p+up*h,p+up*(h+.071f),.13f,steel);
        }
        V c=near+up*7.71f,d=far+up*7.71f;
        m.pipe(c,d,.018f,overhead,6);
        m.pipe(near+up*6.296f,far+up*6.296f,.016f,overhead,6);
        m.pipe(b,b+up*.554f,.019f,overhead);
        m.pipe(b+up*.52f,b+up*.626f,.066f,salt);
        m.pipe(c,b+up*.529f,.014f,overhead);
        V arm=near+up*8.559f;
        V v=roadFrame(s).x;
        m.pipe(arm,arm-v*2.921f+up*.388f,.047f,iron,8);
        m.pipe(arm-up*.683f,arm-v*1.52f+up*.204f,.03f,iron,8);
        m.oval(arm-v*3.032f+up*.361f,{.428f,.144f,.116f},iron,10,5);
        {
            auto permit=m.place(frontage(s,.913f));
            m.bevel({0,-.369f,2.513f},{.452f,.062f,.671f},.025f,cream);
            lettering(m,{0,-.409f,2.745f},east,up,"NO",.11f,red);
            lettering(m,{0,-.409f,2.574f},east,up,"STOPPING",.057f,red);
            lettering(m,{0,-.409f,2.384f},east,up,"ANY TIME",.055f,ink);
        }
    }
}
void crossroads(Mesh &m,float center,const string &label){
    for(int d:{-1,1}){
        float y=center+d*7.383f;
        auto road=m.place(roadFrame(y));
        for(int i=0;i<=8;i++){
            V p{-.738f-i*1.04f,0,streetLevel+.012f};
            m.plane(p,east*.534f,north*3.033f,white);
        }
        m.plane({d>0?-5.817f:-1.912f,d*2.422f,streetLevel+.016f},east*3.21f,north*.34f,white);
        V point{d>0?.887f:sideCurb-.812f,1.661f*d,quay};
        signals(m,spin(point,d>0?0:pi),label);
        V side{d>0?sideCurb-1.047f:.713f,d*1.139f,quay};
        signals(m,spin(side,d>0?pi*.5f:-pi*.5f),"JEFFERSON");
        m.bevel({sideCurb-.597f,0,quay},{1.092f,2.971f,.071f},.024f,mat(0xc99a37,WarningTile));
    }
}
void parkedFleet(Mesh &m){
    Seed s(76308);
    for(float station:{3778.f,3786.f,3811.f,3819.f,3837.f,3862.f,3899.f,3907.f,3932.f,3950.f,3962.f,
                       3971.f,3998.f,4018.f,4061.f,4078.f,4109.f,4141.f}){
        U id=s.next();
        if(station==3786||station==3932||station==4018)while(motors::Car(id,true).style!=motors::Van)++id;
        motors::Car car(id,true);
        if(car.style==motors::Van)car.color=mat(0xc5c7ca,CarPaint);
        auto space=m.place(roadFrame(station).local(spin({-8.617f+s.around(.079f),0,streetLevel-.01f},pi+s.around(.016f))));
        car.model(m,0,1);
    }
    for(int d:{-1,1}){
        for(int j=0;j<12;j++){
            auto frame=m.place(roadFrame(taylor+4.f).local(spin({-25.f-7.12f*j,d*4.866f,streetLevel-.008f},-pi*d*.5f)));
            motors::Car(s.next(),true).model(m,0,0);
        }
    }
    for(int j=0;j<4;j++){
        auto space=m.place(roadFrame(taylor+4.f).local(spin({13.916f+7.89f*j,-4.774f,quay+.021f},-pi*.5f)));
        motors::Car(s.next(),true).model(m,0,1);
    }
}
}
void jefferson(World &world){
    Mesh &m=world.set();
    streetSurface(m);
    trolleyPoles(m);
    crossroads(m,mason,"MASON");
    crossroads(m,taylor+4,"TAYLOR");
    parkedFleet(m);
}
}
