#include "facades.hpp"

namespace frontage {
namespace {
using namespace wharf;
const Mat pearl=mat(0xd8d2c1,Limewash),grey=mat(0x78848c,Enamel);
const Mat rust=mat(0xa0583b,Brick),sand=mat(0xd2bc9b,Limewash),smoke=mat(0x5c655e,Enamel);
const Mat teal=mat(0x315351,Enamel),wood=mat(0x6c4930,WeatheredBench);
void bayWindow(Mesh &m,V base,float width,float height,Mat wall,Mat trim,Seed &s) {
    auto f=m.place(Frame(base));
    float slope=width*.179f,span=width*.5f;
    vector<V> outline={{-span,0,0},{-span+slope,-slope,0},{span-slope,-slope,0},{span,0,0}};
    m.polygon(outline,up*height,wall,wall);
    m.polygon(outline,up*.181f,tint(wall,.854f),trim);
    m.beam({slope-span,-slope,height-.154f},{span-slope,-slope,height-.154f},.149f,.147f,trim);
    glazing(m,{0,-slope,height*.534f},width-2*slope-.327f,height-.91f,3,trim,s);
    for(int d:{-1,1}){
        auto angle=m.place(spin({(span-slope*.5f)*d,-slope*.5f,0},pi*.25f*d));
        glazing(m,{0,-.011f,height*.531f},slope*1.414f-.182f,height-.972f,1,trim,s);
        m.block({0,-.077f,height-.142f},{slope*1.414f,.124f,.112f},trim);
    }
}
void terraceScreen(Mesh &m,float x,float z,float w,Seed &s) {
    guard(m,{x,-.07f,z+.07f},w-.176f,1.356f,sash,false);
    if(s.chance(.652f)){
        int d=s.sign();
        pot(m,{x+w*.346f*d,-.996f,z+.077f},.246f,s);
        if(s.chance(.53f))pot(m,{x+w*.206f*d,-.968f,z+.082f},.286f,s);
    }
    if(s.chance(.24f)){
        V center{x,-.779f,z+.131f};
        m.pipe(center,center+up*.65f,.039f,bronze,7);
        m.pipe(center+up*.619f,center+up*.68f,.411f,wood,11);
    }
    if(s.chance(.165f)) {
        Mat towel=mat(s.choose<U>({0xe6ca9a,0x647681,0xaa7247,0x9e977e}),Fabric);
        m.block({x-.417f,-1.45f,z+.827f},{.62f,.067f,.591f},towel);
        m.block({x-.417f,-1.493f,z+.651f},{.62f,.011f,.051f},cream);
    }
}
void lowRise(Mesh &m,V center,float yaw,Mat wall,Mat frame,int n,int floors,bool shops,Seed &s){
    auto f=m.place(spin(center,yaw));
    const float cell=4.976f,width=n*cell,depth=15.68f,story=3.027f,first=4.211f;
    float h=first+story*floors;
    m.block({0,depth*.5f,first*.5f},{width,depth,first},tint(wall,.951f));
    for(int k=0;k<n;k++){
        float x=cell*(k+.5f)-width*.5f;
        float setback=abs(k-(n-1)*.5f);
        float maximum=h-story*(setback>n*.33f&&floors>3);
        float edge=sin(k*1.41f+.312f)*.314f+.391f;
        Mat face=(k==2||k==n-2)?blend(pearl,wall,.36f):tint(wall,s.range(.92f,1.049f));
        m.block({x,.5f*(depth+edge),.5f*(first+maximum)},{cell,depth-edge,maximum-first},face);
        m.block({x,-.019f,first-.19f},{cell+.051f,.373f,.339f},pearl);
        if(k==0||k==n-1){
            float side=k==0?-1.f:1.f;
            V end{x+side*(cell*.5f-.079f),edge-.092f,first};
            m.pipe(end,end+up*(maximum-first),.077f,smoke,8);
            for(int j=0;j<floors-1;j++)
                m.pipe(end+up*(story*j+.11f),end+up*(story*j+.17f),.097f,metal);
        }
        m.block({x,depth*.5f,maximum+.181f},{cell,depth,.362f},face);
        m.block({x,depth*.5f,maximum+.363f},{cell+.078f,depth+.251f,.111f},frame);
        m.block({x,edge,maximum-.091f},{cell+.056f,.371f,.078f},tint(pearl,.857f));
        if(shops){
            glazing(m,{x,0,2.02f},cell-.567f,3.337f,4,teal,s,true);
            canvasHood(m,{x,0,3.687f},cell-.144f,teal,"");
        }else{
            glazing(m,{x,0,2.183f},cell-.897f,2.463f,4,frame,s);
        }
        m.block({x-cell*.5f,.061f,2.016f},{.413f,.689f,4.034f},limestone);
        m.block({x-cell*.5f,-.043f,.482f},{.551f,.664f,.963f},ash);
        for(int j=0;j<floors;j++){
            float z=first+story*j;
            if(z>maximum-.827f) break;
            auto faceFrame=m.place(Frame({x,edge,z}));
            if(k%3==1){
                glazing(m,{0,0,1.469f},cell-.916f,2.518f,4,frame,s);
                terraceScreen(m,0,0,cell-.48f,s);
            }else if(k%3==0){
                bayWindow(m,{},cell-.416f,story-.018f,face,frame,s);
            }else{
                for(int d:{-1,1})glazing(m,{1.002f*d,0,1.519f},1.541f,1.958f,2,frame,s);
                m.block({0,-.061f,2.597f},{cell-.41f,.256f,.157f},pearl);
            }
        }
        if(k%2==0){
            V p{x,7.418f,maximum+.41f};
            m.block(p+up*.369f,{1.762f,2.131f,.737f},ash);
            m.pipe(p+up*.714f,p+up*.969f,.562f,metal,12);
        }
    }
    for(int d:{-1,1}){
        auto side=m.place(spin({d*.5f*width,depth*.5f,0},d*pi*.5f));
        for(int i=0;i<4;i++){
            float x=(i-1.5f)*depth*.25f;
            glazing(m,{x,0,2.012f},3.291f,3.243f,3,teal,s,true);
            for(int j=0;j<min(3,floors);j++)glazing(m,{x,0,first+story*(j+.5f)},2.282f,1.89f,3,frame,s);
        }
    }
}
void bayside(Mesh &m,Seed &s) {
    lowRise(m,{-45.04f,91.169f,quay},pi*.5f,pearl,grey,7,3,true,s);
    lowRise(m,{-46.49f,123.39f,quay},pi*.5f,sand,smoke,6,3,true,s);
    lowRise(m,{-67.11f,74.21f,quay},-.14f,limestone,ivory,6,4,true,s);
    lowRise(m,{-105.11f,77.3f,quay},-.14f,sage,ivory,7,4,false,s);
    lowRise(m,{-89.59f,112.66f,quay},pi*.28f,stucco,smoke,8,4,false,s);
    // Projecting corner facing Brannan. The vertical bays sit behind a
    // parapet, with dark green transoms over a recessed grocery storefront.
    {
        auto corner=m.place(spin({-45.1f,73.919f,quay},pi*.25f));
        m.block({0,1.28f,6.561f},{7.37f,5.116f,13.122f},pearl);
        for(int j=0;j<3;j++){
            V sill{0,-1.311f,4.218f+j*2.954f};
            glazing(m,sill+up*1.422f,5.966f,2.087f,6,grey,s);
            m.block(sill,{7.473f,.284f,.148f},ivory);
        }
        glazing(m,{0,-1.309f,2.076f},6.57f,3.78f,6,teal,s,true);
        canvasHood(m,{0,-1.332f,3.792f},7.63f,canvas,"BAYSIDE MARKET");
        m.block({0,.491f,13.177f},{7.71f,4.121f,.311f},limestone);
        m.block({0,.491f,13.394f},{7.85f,4.29f,.126f},sash);
    }
    {
        auto f=m.place(spin({-45.026f,88.21f,quay},pi*.5f));
        m.block({0,-.234f,4.074f},{9.67f,.281f,.763f},teal);
        lettering(m,{0,-.387f,4.084f},east,up,"BAYSIDE VILLAGE",.418f,white,1.42f,.98f,4.31f,.067f);
    }
    {
        auto f=m.place(spin({-67.11f,74.21f,quay},-.14f));
        m.block({0,-.23f,4.101f},{9.487f,.278f,.728f},teal);
        lettering(m,{0,-.389f,4.102f},east,up,"BAYSIDE MARKET",.441f,white,1.61f,.89f,4.241f,.042f);
    }
}
void highRise(Mesh &m,V base,int floors,float width,float depth,float angle,Mat wall,Seed &s){
    auto f=m.place(spin(base,angle));
    float floor=3.046f,height=floor*floors+1.89f;
    m.block({0,0,height*.5f},{width,depth,height},wall);
    m.block({0,0,height+.312f},{width+.171f,depth+.171f,.624f},pearl);
    m.block({0,0,height+1.821f},{width*.61f,depth*.74f,3.64f},wall);
    m.block({1.42f,-.79f,height+3.981f},{8.25f,8.339f,1.251f},ash);
    for(int d=0;d<4;d++){
        float span=d%2?depth:width;
        float distance=.5f*(d%2?width:depth);
        int count=roundf(span/4.55f);
        float pitch=span/count;
        auto side=m.place(spin({},d*pi*.5f));
        auto origin=m.place(Frame({0,-distance,0}));
        for(int k=0;k<count;k++){
            float center=(k+.5f)*pitch-span*.5f;
            float off=((k==0 || k==count-1)?.841f:(k%3==0?.463f:0));
            Mat color=(k==2||k==count-3)?tint(limestone,1.024f):wall;
            if(off)m.block({center,-off*.5f,height*.5f},{pitch,off,height+.18f},color);
            m.block({center-pitch*.5f,-.228f,height*.5f},{.326f,.748f,height+.31f},pearl);
            m.block({center,-off-.03f,height-.01f},{pitch+.091f,.532f,.244f},pearl);
            for(int level=0;level<floors;level++){
                V p{center,-off,1.15f+floor*level};
                bool balcony=(k==1||k==count-2) && (level>2 || k==1);
                if(balcony){
                    glazing(m,p+up*1.486f,pitch-.84f,2.496f,4,sash,s);
                    if(d==0||d==1)terraceScreen(m,p.x,p.z,pitch-.423f,s);
                    else m.block(p-north*.57f+up*.189f,{pitch-.411f,1.121f,.341f},pearl);
                }else{
                    glazing(m,p+up*1.707f,pitch-.668f,1.901f,3,grey,s);
                    m.block(p+up*2.746f-north*.133f,{pitch-.382f,.371f,.227f},pearl);
                    if(level%4==3) m.block(p-north*.026f+up*.398f,{pitch,.22f,.139f},limestone);
                }
            }
        }
    }
    for(int d:{-1,1}){
        V p{width*.341f*d,depth*.28f,height+3.321f};
        m.pipe(p,p+up*.998f,.572f,metal,10);
        m.block(p+up*.989f,{1.49f,1.52f,.159f},ash);
    }
}
void warehouse(Mesh &m,V base,float width,int floors,int bays,Mat brick,float angle,Seed &s) {
    auto f=m.place(spin(base,angle));
    float height=4.281f+floors*3.39f;
    m.block({0,10.25f,height*.5f},{width,20.5f,height},brick);
    m.block({0,10.25f,height+.236f},{width+.516f,21.01f,.482f},limestone);
    m.block({0,10.25f,height+.553f},{width+.141f,20.71f,.238f},tint(brick,.746f));
    m.block({0,10.25f,height+1.04f},{width*.71f,9.131f,2.101f},ash);
    for(int side:{-1,0,1}){
        float w=side==0?width:20.5f;
        int count=side==0?bays:4;
        float pitch=w/count;
        auto place=m.place(spin({side*width*.5f,side?10.25f:0,0},side*pi*.5f));
        for(int j=0;j<count;j++){
            float x=(j+.5f)*pitch-.5f*w;
            m.block({x-pitch*.5f,-.073f,height*.5f},{.62f,.407f,height},tint(brick,1.111f));
            m.block({x-pitch*.5f,-.109f,2.003f},{.774f,.512f,4.073f},ash);
            glazing(m,{x,-.016f,1.952f},pitch-.871f,3.234f,5,iron,s,true);
            if(j%3==1)canvasHood(m,{x,-.182f,3.839f},pitch-.437f,canvas,"");
            for(int k=0;k<floors;k++){
                float h=4.281f+k*3.39f;
                glazing(m,{x,0,h+1.731f},pitch-1.081f,2.373f,4,iron,s);
                m.block({x,-.063f,h+.513f},{pitch-.831f,.247f,.191f},limestone);
                m.block({x,-.029f,h+3.011f},{pitch-.914f,.151f,.173f},tint(brick,.693f));
            }
        }
    }
}
}
void marinas(Mesh &m,Seed &s){
    bayside(m,s);
    lowRise(m,{-59.49f,-121.69f,quay},pi*.5f,pearl,sash,6,2,false,s);
    lowRise(m,{-62.93f,-149.44f,quay},pi*.5f,sand,grey,5,2,false,s);
    highRise(m,{-145.326f,-165.11f,quay},13,36.317f,23.39f,pi*.48f,ivory,s);
    highRise(m,{-164.479f,-82.23f,quay},12,32.541f,29.48f,pi*.29f,tint(ivory,.929f),s);
    warehouse(m,{-45.73f,-205.84f,quay},31.23f,4,7,rust,pi*.5f,s);
    lowRise(m,{-45.17f,-225.93f,quay},pi*.5f,stucco,sash,2,3,false,s);
    lowRise(m,{-44.28f,-267.95f,quay},pi*.5f,tint(clay,.783f),pearl,6,3,true,s);
    highRise(m,{-176.967f,-226.498f,quay},13,40.32f,28.68f,.778f,stucco,s);
    highRise(m,{-144.412f,-257.1f,quay},14,38.59f,26.26f,.814f,limestone,s);
    warehouse(m,{-131.f,-152.322f,quay},47.36f,6,9,tint(rust,.861f),.684f,s);
    highRise(m,{-162.21f,25.486f,quay},16,33.713f,24.5f,.735f,limestone,s);
    highRise(m,{-224.912f,-11.236f,quay},16,33.713f,24.5f,.735f,limestone,s);
    highRise(m,{-267.91f,52.339f,quay},16,33.713f,24.5f,.735f,limestone,s);
    for(int k=0;k<4;k++){
        float y=-297.f-41.7f*k;
        Frame f=roadFrame(y);
        V base=f.point({-46.7f,0,quay});
        float yaw=pi*.5f-atan2f(f.y.x,f.y.y);
        if(k%2==0)warehouse(m,base,26.9f,4,6,tint(rust,s.range(.81f,1.33f)),yaw,s);
        else lowRise(m,base,yaw,pearl,paint,5,4,true,s);
    }
    // The taller pale apartment block precedes the low restaurant frontage
    // on King. The gap between the two gives Second a clear view inland.
    float angle=pi*.5f-kingAngle;
    highRise(m,roadPoint(-63.3f,-462.21f,quay),14,43.67f,28.13f,angle,tint(limestone,1.096f),s);
    lowRise(m,roadPoint(-46.18f,-492.17f,quay),angle,pearl,smoke,3,3,true,s);
    lowRise(m,roadPoint(-45.8f,-541.19f,quay),angle,sand,smoke,5,2,true,s);
    warehouse(m,roadPoint(-46.653f,-581.09f,quay),48.62f,5,10,tint(rust,.87f),angle,s);
    lowRise(m,roadPoint(-45.7f,-622.16f,quay),angle,stucco,teal,6,4,true,s);
    warehouse(m,roadPoint(-46.051f,-684.4f,quay),57.57f,5,12,tint(rust,1.14f),angle,s);
    highRise(m,roadPoint(-92.65f,-628.19f,quay),10,45.07f,30.23f,angle,sand,s);
}
}
void architecture(World &world){
    Seed s(290198);
    frontage::oldTown(world.set(),s);
    frontage::marinas(world.set(),s);
    frontage::downtown(world);
    frontage::cityFront(world);
}
