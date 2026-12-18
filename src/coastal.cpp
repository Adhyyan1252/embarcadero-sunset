#include "basinpark.hpp"

namespace {
using namespace basin;

// Build several different quadrats of recently cut fine turf. Roots
// sit below the relief mesh. Tips lean with the direction of mowing.
void cutGrass(Mesh &m,Seed &s){
    for(int i=0;i<1384;i++){
        V clump{s.around(.501f),s.around(.501f),0};
        float height=s.range(.034f,.057f);
        Mat blade=mat(s.choose<U>({0x657732,0x647931,0x657736,0x678038,0x5b7028,
                                   0x748033,0x7b8238,0x617731,0x849241}),GrassTip);
        if(s.chance(.045f))blade=mat(0xa59147,GrassTip);
        float tilt=s.range(.009f,.025f);
        V dir=s.circle();
        for(int j=0;j<4;j++){
            V base=clump+dir*s.range(.001f,.009f)-up*.017f;
            V across=cross(dir,up)*s.range(.0017f,.0041f);
            V tip=base+dir*s.range(.003f,.027f)+up*height*s.range(.74f,1.19f)-north*tilt;
            V point=across*s.range(0,.52f);
            Mat color=tint(blade,s.range(.774f,1.145f));
            if(j==1)m.face(base-across,base+across,tip+point,tip-point,color);
            else m.triangle(base-across,base+across,tip,color);
            dir=rotate(dir,up,1.57f+s.around(.46f));
        }
    }
}

void turfCover(World &world){
    Seed s(44827461);
    U squares[8];
    for(auto &id:squares){
        id=world.create();
        cutGrass(world.parts[id],s);
    }
    Frame bank=creek::southBank();
    for(float x=134.38f;x<224;x+=.758f){
        float start=lawnEdge(x),end=lawnBack(x);
        int n=int(ceilf((end-start)/.728f));
        for(int i=0;i<n;i++){
            float t=(i+.5f)/n,y=mix(start,end,t);
            float dx=lawnHeight(x+.267f,y)-lawnHeight(x-.267f,y);
            float dy=lawnHeight(x,y+.267f)-lawnHeight(x,y-.267f);
            // Shear the strips into the curve of the lawn on the outside
            // rows. Away from the edge keep a consistent cut direction.
            float edge=lawnEdge(x-.376f)-lawnEdge(x+.376f);
            float rear=lawnBack(x-.376f)-lawnBack(x+.376f);
            float offset=edge*smooth(3.1f,0.f,y-start)+rear*smooth(3.1f,0.f,end-y);
            float w=.779f,depth=(end-start)/n+.019f;
            V pos=green(x,y)-up*.002f;
            V a{w,offset,(dy*offset-dx*w)/.534f};
            V b{0,depth,dy*depth/.534f};
            if(sinf(.23f*x+1.317f*y+.9f)<0){a=-a;b=-b;}
            float length=s.range(.89f,1.11f)+.102f*cosf(.68f*x+.63f*y);
            length*=1+.12f*cosf(1.54f*x-.44f*y+.56f*sinf(y*.71f));
            world.use(squares[s.index(8)],bank.local(Frame(pos,a,b,up*length)));
        }
    }
}

// Flexible blades share a root crown and bend towards the cove in the
// sea breeze. Coarser warm outer blades curl around the newer growth.
void sedge(Mesh &m,Seed &s,int kind){
    bool reed=kind==3;
    bool silver=kind==2;
    U base[]={0x727436,0x536331,0x788059,0x3d5830};
    U tip[]={0xb2a05e,0x92903d,0xb2b17b,0x7b813b};
    Mat leaf=mat(base[kind],Ornamental),top=mat(tip[kind],Ornamental);
    Mat straw=mat(0xab8a51,Ornamental);
    int count=reed?364:silver?288:392;
    float sweep=s.range(.052f,.136f);
    for(int i=0;i<count;i++){
        float r=sqrtf(s());
        V axis=bearing(i*2.39996f+s.around(.31f));
        V p=axis*(r*(reed?.22f:.132f))-up*s.range(.042f,.109f);
        V side=(unit(cross(axis,up))+up*s.around(.172f))*s.range(.0027f,silver?.0093f:.0068f);
        float h=s.range(.34f,.64f)*(1.12f-.48f*r*r);
        if(reed)h=s.range(.69f,1.08f)*(1.17f-.314f*r);
        if(silver)h*=.87f;
        float arc=(.09f+.304f*r*r)*s.range(.74f,1.272f);
        float fall=reed?.135f:.624f;
        V bend=axis*arc-east*sweep;
        V middle=p+up*h*.816f+bend*.236f;
        V end=p+bend+up*h*(1-fall*r*r);
        V elbow=bezier(middle,middle+up*.139f+bend*.232f,end,.49f);
        Mat color=blend(leaf,top,s.range(.03f,.41f));
        if(s.chance(.06f+r*r*.125f))color=straw;
        color=tint(color,s.range(.744f,1.194f));
        m.face(p-side,p+side,middle+side*.783f,middle-side*.783f,tint(color,.57f));
        m.face(middle-side*.783f,middle+side*.783f,elbow+side*.49f,elbow-side*.49f,color);
        m.triangle(elbow-side*.49f,elbow+side*.49f,end,blend(color,top,.438f));
        if(i%(reed?14:31)==0 && r<.8f){
            V spike=p+up*h*1.35f+bend*.84f;
            V dir=unit(spike-middle);
            m.cone(middle,spike,.0024f,.0012f,color,4,false);
            Mat head=reed?mat(0x68472b,Foliage):mat(0xc5ac6b,Ornamental);
            m.cone(spike,spike+dir*s.range(.076f,.178f),reed?.009f:.006f,.0019f,head,5,false);
        }
    }
}

// Sage, flowering ground cover and wind-shaped shrubs. Several
// leaders share a crown, with an open silhouette at their tips.
void groundCover(Mesh &m,Seed &s,int kind){
    bool sage=kind==1,low=kind==2;
    U foliage[]={0x425332,0x66765b,0x47572e,0x60693e};
    Mat leaf=mat(foliage[kind],Foliage);
    Mat stem=mat(0x664b34,Twigs);
    Mat petal=mat(s.choose<U>({0x7c6896,0x77609e,0x8b6994,0x6e72a9,0xd8cead}),Foliage);
    int clusters=low?64:sage?54:45;
    for(int i=0;i<clusters;i++){
        V dir=s.circle();
        float d=sqrtf(s());
        float r=(low?.487f:.371f)*d;
        float h=s.range(.56f,.918f)*(1-.621f*d*d);
        if(sage)h*=1.423f;
        if(low)h*=.51f;
        V root=dir*r*.3f-up*.067f;
        V mid=dir*r*.44f+up*h*.51f-east*.028f;
        V tip=dir*r+up*h-east*.124f;
        m.cone(root,mid,.012f,.0078f,stem,4,false);
        m.cone(mid,tip,.008f,.0018f,stem,4,false);
        Mat color=tint(leaf,s.range(.84f,1.253f));
        int leaves=sage?29:36;
        for(int j=0;j<leaves;j++){
            float t=sqrtf(s());
            V p=mix(mid,tip,t);
            V axis=s.circle();
            V fin=p+(axis+up*s.range(-.261f,.681f))*s.range(.057f,.172f);
            V side=unit(cross(axis,up))*s.range(.012f,sage?.022f:.039f);
            V shoulder=mix(p,fin,.51f)+up*s.around(.017f);
            Mat ink=tint(color,s.range(.76f,1.25f)*(.83f+.302f*t));
            m.face(p,shoulder+side,fin,shoulder-side,ink);
        }
        if(low && s.chance(.42f)){
            V head=tip+up*s.range(.047f,.142f)+dir*.048f;
            m.pipe(tip,head,.0028f,leaf,4);
            for(int j=0;j<9;j++){
                V q=head+s.circle()*.021f+up*(j*.007f);
                V v=s.circle()*.014f;
                m.face(q-v,q+up*.017f,q+v,q-up*.01f,tint(petal,s.range(.783f,1.342f)));
            }
        }
    }
}
}

void coastalPlanting(World &world,const U *bushes){
    using namespace basin;
    turfCover(world);
    Seed s(9184391);
    Frame bank=creek::southBank();
    U rush[4][3],cover[4][3];
    for(int i=0;i<4;i++){
        for(int j=0;j<3;j++){
            rush[i][j]=world.create();
            sedge(world.parts[rush[i][j]],s,i);
            cover[i][j]=world.create();
            groundCover(world.parts[cover[i][j]],s,i);
        }
    }
    auto plant=[&](U id,V p,float scale,float aspect){
        Frame pose=bank.local(spin(p,s.around(pi)));
        world.use(id,pose.local(scaled({},V(scale,scale,scale*aspect))));
    };
    auto shrub=[&](V p,float size,int kind){
        plant(cover[kind][s.index(3)],p,size,s.range(.773f,1.187f));
    };
    auto grass=[&](V p,float size,int kind){
        plant(rush[kind][s.index(3)],p,size,s.range(.816f,1.277f));
    };
    auto group=[&](V p,float size){
        if(s.chance(.26f))plant(bushes[s.index(6)],p-up*.083f,size,s.range(.735f,1.11f));
        else shrub(p,size,s.chance(.54f)?1:3);
    };
    // Islands of taller shrubs at the two ends of the beach and beside
    // the driftwood leave the central water view open from the benches.
    for(float x:{18.6f,22.41f,29.6f,34.88f,41.74f,46.85f,62.46f,78.19f,
                 93.61f,116.7f,129.17f,135.37f,150.4f,159.7f}){
        float y=crestY(x)+1.64f;
        float width=s.range(1.68f,3.02f);
        for(int j=0;j<23;j++){
            V offset=s.circle()*sqrtf(s());
            float a=x+offset.x*width,b=y+offset.y*1.36f;
            V p=site(a,b,sandHeight(a)-.127f);
            float growth=(1.47f-.82f*length2(offset))*(x>134?.764f:1.f);
            if(j%3)group(p,s.range(.64f,1.436f)*growth);
            else grass(p,s.range(.731f,1.19f)*growth,s.index(3));
        }
    }
    for(float x=12.31f;x<210;x+=.383f){
        if(x>43 && x<144)continue;
        float width=bedToe(x).y-crestY(x);
        for(float t=.279f;t<width;t+=.429f){
            float a=x+s.around(.169f),across=sat((t+s.around(.164f))/width);
            float z=sandHeight(a)-.185f*(1-across);
            V p=site(a,crestY(a)+across*width,z-.038f);
            float zone=sinf(.77f*x+.47f*t)+cosf(1.346f*t-.216f*x);
            if(zone>1.411f && s.chance(.64f))continue;
            float swath=smooth(.03f,1.98f,sinf(.28f*x)+cosf(.67f*t+.62f*x));
            float size=s.range(.53f,1.29f)*(.872f-.161f*zone)*mix(1.f,.53f,swath);
            if(zone<-.45f||s.chance(.21f))group(p,size);
            else grass(p,size,s.index(3));
        }
    }

    // Plant in irregular drifts across the slope, with clipped openings
    // at the steps, beach ramp and the path to the overlook.
    for(float x=11.54f;x<210;x+=.384f){
        if((x>83.57f&&x<90.31f)||(x>124.8f&&x<133.61f)||(x>136&&x<144.46f))continue;
        float width=length(bedTop(x)-bedToe(x));
        int count=int(ceilf(width/.436f));
        for(int k=0;k<count;k++){
            float t=(k+s.range(.18f,.86f))/count;
            float a=x+s.around(.184f);
            V p=shoreBed(a,t)-up*.033f;
            float mass=sinf(.62f*x+1.34f*p.y)+.687f*cosf(1.73f*p.y-.36f*x);
            float band=sinf(.31f*x+.621f*p.y)+.93f*cosf(1.256f*p.y-.049f*x);
            float size=s.range(.625f,1.143f)*(.689f+.224f*sinf(t*pi)-.122f*mass);
            float cove=smooth(124.f,156.f,a);
            float height=smooth(-.94f,1.26f,sinf(a*.393f)+.621f*cosf(t*5.64f+a*.26f));
            size*=mix(1.f,.48f+.63f*height,cove);
            if(cove>.85f && height<.36f && t<.75f)continue;
            if(mass>1.254f&&s.chance(.791f))continue;
            if(t>.92f || band>.468f)grass(p,size,band>.911f?2:0);
            else if(band<-.917f)shrub(p,size,2);
            else if(mass<-.7f)group(p,size);
            else if(mass<.27f)shrub(p,size,s.chance(.58f)?0:3);
            else grass(p,size,s.index(3));
        }
    }
    auto edgePlant=[&](V p){
        float w=s.range(.564f,1.363f);
        if(s.chance(.35f))shrub(p,w,3);
        else grass(p,w,s.index(3));
    };
    for(float a=.012f;a<pi*.5f;a+=.014f){
        V center=site(210,22.44f+trailY(210),trailHeight(210));
        V out{-sinf(a),-cosf(a),0};
        for(float r=4.23f;r<7.78f;r+=.467f){
            V p=center+out*(22.44f+r+s.around(.213f));
            p.z-=mix(.061f,.61f,smooth(4.11f,5.2f,r))+.209f*smooth(5.2f,7.96f,r);
            edgePlant(p);
        }
    }
    // The swale is damp at its base. Rushes run up to the stringers,
    // with low-flowering ground cover along the dry shoulders.
    for(float x=143.41f;x<227.99f;x+=.422f){
        float edge=x>224?8.88f:lawnBack(x);
        float extent=27.93f+.1f*x;
        for(float y=edge+.14f;y<extent;y+=.44f){
            float a=x+s.around(.211f),b=y+s.around(.204f);
            if(fabsf(b-36+.038f*max(a-187.5f,0.f))<1.24f&&a<214)continue;
            if(fabsf(a-187.52f-.12f*(b-36))<1.22f&&b>35.f)continue;
            if(fabsf(a-213.01f+.332f*(b-35))<1.21f&&b<36.f&&b>16.4f)continue;
            if(fabsf(b-17-.462f*(a-219))<1.36f&&a>218.f)continue;
            if(fabsf(b-36+.57f*(a-166))<1.23f&&a<166&&a>150.f)continue;
            float form=cosf(.517f*x+.189f*y)+sinf(.683f*y-.283f*x);
            V p=site(a,b,.256f);
            float scale=s.range(.648f,1.237f);
            if(form<-.837f)shrub(p,scale,2);
            else if(form>1.271f)group(p,scale*1.24f);
            else grass(p,scale,form>-.244f?3:s.index(3));
        }
    }
    for(float x=146;x<224;x+=.45f){
        for(float offset=.21f;offset<1.311f+.91f*sinf(.287f*x);offset+=.451f){
            float y=lawnBack(x)-offset;
            if(x<165 && y>34)continue;
            edgePlant(green(x+s.around(.21f),y));
        }
    }
    for(float x=224;x<228.1f;x+=.422f){
        for(float y=lawnEdge(224)+2.295f;y<10;y+=.447f){
            edgePlant(site(x+s.around(.176f),y+s.around(.19f),.352f));
        }
    }
}
