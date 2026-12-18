#pragma once
struct Paint {
    V color,reflectance,glow;
    float roughness;
    float through; // fraction of incident light transmitted in thin material
    float shine;
};
INLINE V roughNormal(V n,float u,float v,float scale) {
    V axis=perpendicular(n);
    return unit(n+scale*((u-.5f)*axis+(v-.5f)*cross(n,axis)));
}
// Exposed aggregate, fine sand and broom marks on the waterfront deck. Keep
// the cast-in grains fixed in world space through movement and lens changes.
INLINE void pavement(Paint &m,Surface &s,Finish kind,float footprint) {
    V p=s.p;
    bool wall=fabsf(s.face.z)<.707f;
    V tangent=unit(cross(up,s.face));
    float x=wall?dot(tangent,p):p.x,y=wall?p.z:p.y;
    float near=smooth(.031f,.003f,footprint);
    float salt=fbm(x*.8f,y*.75f);
    float worn=fbm(x*4.12f+.21f*salt,y*3.9f);
    float spot=noise(x*19.31f,y*20.7f);
    float coarse=noise(x*77.1f,y*87.7f);
    float fine=noise(x*273.4f,y*267.6f);
    float sand=noise(x*583.81f,y*543.09f);
    float mineral=smooth(.698f,.878f,coarse+.106f*(fine-.5f));
    float holes=smooth(.175f,.04f,coarse+.18f*(sand-.5f));
    float grime=smooth(.39f,.135f,salt*.61f+worn*.33f+spot*.16f);
    float polish=smooth(.7f,.54f,spot*.25f+salt*.69f);
    float facet=kind==Granite?.65f:.31f;
    float brightness=.584f+.318f*salt+.279f*worn+.14f*spot;
    brightness+=near*(facet*(coarse-.5f)+.417f*(fine-.5f)+.27f*(sand-.5f)+.18f*mineral-.53f*holes);
    if(kind==Walkway){
        float u=fabsf(fract(x*1.72f+.4f*salt)-.5f);
        float brush=noise(x*.291f+u,y*811.f+salt*15.77f+x*4);
        float rub=fbm(x*.36f,y*1.61f);
        float stain=smooth(.68f,.838f,.61f*worn+.54f*spot+.1f*(coarse-.57f));
        brightness+=.159f*near*(brush-.5f)-stain*.139f+.23f*(rub-.5f);
        brightness*=1-.201f*smooth(.86f,.01f,x+.32f*(salt-.4f));
        float fleck=smooth(.067f,.02f,noise(x*33,y*34));
        brightness*=1-.62f*fleck;
    }
    if(kind==ApronPaver){
        // The apron is laid in courses of dog-bone pavers. Each neck
        // mates with the two shoulders in the next half-offset course.
        V along(.9219f,-.3874f,0), across(.3874f,.9219f,0);
        float settled=fbm(x*.211f,y*.223f)-.5f;
        float u=(dot(along,p)+.021f*settled+.005f*(worn-.5f))/.217f;
        float v=(dot(across,p)+.026f*(salt-.5f)+.004f*(spot-.5f))/.119f;
        int row=int(floorf(v));
        float b=fract(v)-.5f;
        float ramp=clamp((fabsf(fract(u)-.5f)-.187f)/.127f,0.f,1.f);
        float shoulder=.187f*(ramp*ramp*(3-2*ramp)-.5f);
        float halfWidth=.5f+(row&1?-shoulder:shoulder);
        if(fabsf(b)>halfWidth){
            row+=b>0?1:-1;
            b-=copysignf(1.f,b);
            halfWidth=1-halfWidth;
        }
        u+=.5f*(row&1);
        float a=fract(u)-.5f;
        U key=U(row)*49531u+U(int(floorf(u)))*22783u;
        float su=(.5f-fabsf(a))*.217f;
        float sv=(halfWidth-fabsf(b))*.119f;
        float corner=smooth(.011f,.002f,fmaxf(su,sv));
        float chip=smooth(.73f,.92f,.81f*coarse+.29f*spot);
        float gap=.0009f+.0011f*random01(key+19u)+.0026f*(coarse-.5f);
        float joint=fminf(su,sv)-gap-.0031f*corner-.0038f*chip;
        float bevel=smooth(.0054f,.0009f,joint);
        float cavity=smooth(.0025f,-.0012f,joint);
        float resolvable=smooth(.059f,.006f,footprint);
        float bias=random01(key)-.52f;
        float patched=smooth(.57f,.77f,.68f*salt+.43f*worn);
        float scuff=fbm(.71f*x,1.02f*y+.14f*salt);
        float stain=smooth(.324f,.127f,.75f*scuff+.32f*spot+.097f*settled);
        float grit=smooth(.75f,.936f,.63f*fine+.45f*coarse);
        brightness*=1.f+resolvable*(.223f*bias-.564f*cavity-.158f*bevel)
                   -.126f*patched-.372f*stain+.328f*(scuff-.5f);
        brightness+=near*(.198f*grit+.165f*(sand-.5f));
        float slope=4.84f*ramp*(1-ramp)*copysignf(1.f,a);
        V edge=su<sv?along*copysignf(1.f,a):unit(across*copysignf(1.f,b)-along*slope);
        s.n=unit(s.n+edge*(.56f*resolvable*bevel));
        // Weathering follows the paving joints. Pockets of sand absorb
        // the light along the cracks rather than outlining every block.
        float deposit=smooth(.44f,.74f,spot*.54f+.58f*scuff);
        brightness*=1.f-.377f*resolvable*deposit*bevel-.064f*deposit*patched;
        m.color*=V(1.f+bias*.098f,1.f,.991f-.131f*bias);
        float moss=smooth(.59f,.74f,.47f*salt+.32f*worn+.25f*spot)*bevel;
        m.color*=mix(one,V(.51f,.72f,.262f),moss*resolvable);
    }
    if(kind==PlazaSlab){
        V local=p-scene.gate.p;
        float a=dot(local,scene.gate.x),b=dot(local,scene.gate.y);
        float column=a/2.4384f, row=(b+.82f)/2.4384f;
        U cell=U(int(floorf(column)))*6173u+U(int(floorf(row)))*17437u;
        float seam=.5f-fmaxf(fabsf(fract(column)-.5f),fabsf(fract(row)-.5f));
        float joint=smooth(.033f,.002f,seam+.009f*(worn-.5f));
        float streak=fbm(a*.73f,2.87f*b);
        float splatter=smooth(.414f,.217f,.25f*streak+.47f*worn+.28f*spot);
        float abrasion=smooth(.813f,.636f,spot-.18f*(sand-.5f));
        float drips=smooth(.194f,.102f,.73f*noise(a*14.52f,b*14.52f)+.27f*spot);
        float traffic=smooth(1.03f,.06f,fabsf(b+1.18f)+.58f*(salt-.5f));
        brightness*=.847f+.251f*random01(cell)+.181f*(streak-.5f);
        brightness*=1-.17f*joint-.29f*splatter-.36f*drips*abrasion-.21f*traffic;
        brightness+=near*(noise(3.2f*a,558*b+1.4f*coarse)-.5f)*.194f;
        m.color*=mix(V(1.06f,.991f,.923f),V(.925f,1.014f,1.044f),random01(cell+137u));
    }
    if(fabsf(s.face.z)<.25f){
        float height=p.z-quay;
        float base=smooth(.417f,.017f,height+.21f*(salt-.52f));
        float runoff=smooth(.51f,.729f,fbm(x*5.3f,y*.72f)+.16f*(coarse-.5f));
        brightness*=1-.29f*base-.112f*runoff;
    }
    m.color*=fmaxf(.18f,brightness);
    m.color*=mix(one,V(.64f,.54f,.49f),grime);
    m.color=mix(m.color,V(.62f,.598f,.562f),mineral*near*.245f);
    m.roughness=.67f+.14f*salt-.191f*polish;
    m.reflectance=V(kind==ApronPaver?.0088f:.031f+.016f*polish);
    s.n=roughNormal(s.n,.61f*coarse+.39f*fine,.52f*sand+.48f*spot,(.103f+.202f*near)*(.82f+.44f*holes));
}
INLINE void asphalt(Paint &m,Surface &s,Finish kind,float footprint){
    V p=s.p;
    float u=p.x,v=p.y;
    float detail=smooth(.084f,.002f,footprint);
    float binder=fbm(u*.64f,v*.39f);
    float mineral=noise(81.12f*u,75.67f*v);
    float sand=noise(206.16f*u,199.5f*v);
    float dust=noise(28*u,29*v);
    float coarse=fbm(u*7.17f,v*8.76f);
    float shift=.13f*noise(v*.048f,0);
    float lateral=fminf(fabsf(u+5.28f+shift),fabsf(u+26.22f+shift));
    float tires=smooth(.449f,.039f,fabsf(fabsf(lateral-1.632f)-.79f));
    float polish=.39f*tires+.39f*noise(u*.61f,v*.035f)+.21f*dust;
    V road=m.color*(.52f+.67f*binder+.31f*coarse+.101f*(dust-.5f));
    road*=1-.399f*polish;
    road*=1+detail*(.574f*(mineral-.5f)+.443f*(sand-.5f));
    float fleck=smooth(.72f,.91f,mineral+.21f*(sand-.5f));
    road+=V(.086f,.083f,.079f)*fleck*detail;
    m.color=road;
    if(kind==Striping) {
        float chips=smooth(.37f,.173f,.39f*coarse+.287f*mineral+.319f*dust);
        float coverage=.79f-.55f*chips+.16f*sand-.21f*tires;
        if(u>-2.07f && u<0.f) {
            float grit=smooth(-.59f,-.11f,u+.29f*(coarse-.5f));
            float stripe=smooth(.058f,.027f,fabsf(u+1.974f));
            float wear=smooth(.41f,.263f,.34f*coarse+.34f*binder+.2f*dust+.12f*mineral);
            float joint=fabsf(fract(v/4.572f+.004f*(coarse-.5f))-.5f);
            float crack=smooth(.0034f,.0006f,joint)*smooth(.003f,.029f,u+2.01f);
            coverage*=1.f-.33f*grit-.46f*wear*(1.f-stripe);
            road*=1.f-.28f*grit-.19f*wear-.63f*crack;
        }
        m.color=mix(V(.092f,.084f,.073f),road*1.24f,coverage);
    }
    if(kind==TrackSlab){
        float joint=smooth(.497f,.5f,fabsf(fract(v/4.57f)-.5f));
        m.color*=1-.319f*joint;
    }
    if(kind==Cobble) {
        float row=floorf(v*5.5f);
        float x=u*3.8f+.5f*row,y=v*5.5f;
        float edge=fmaxf(fabsf(fract(x)-.5f),fabsf(fract(y)-.5f));
        float grime=smooth(.428f,.498f,edge+.04f*(dust-.5f));
        m.color*=.817f+.577f*random01(U(int(row)*117+int(floorf(x)))*3721u)-.491f*grime;
        s.n=roughNormal(s.n,fract(x),fract(y),.43f*grime);
    }
    s.n=roughNormal(s.n,.72f*mineral+.28f*dust,.63f*sand+.37f*coarse,.058f+.284f*detail);
    m.roughness=.802f-.49f*polish+.071f*detail*(mineral-.5f);
    m.reflectance=V(.024f+.029f*polish);
}
INLINE void masonry(Paint &m,Surface &s,Finish type,float footprint){
    V p=s.p;
    bool wall=fabsf(s.face.z)<.78f;
    V along=wall?unit(cross(up,s.face)):east;
    // Keep adjacent faces coplanar even when their normals are rounded
    // differently at the small scales of the brick reveals.
    if(fabsf(dot(along,scene.gate.x))>.99999f)along=scene.gate.x;
    if(fabsf(dot(along,scene.gate.y))>.99999f)along=scene.gate.y;
    float u=dot(along,p);
    float v=wall?p.z:p.y;
    float age=fbm(.32f*u,.18f*v);
    float weather=fbm(1.89f*u,1.03f*v);
    float aggregate=noise(u*79.7f,v*82.3f);
    float grain=noise(v*151.f,u*137.16f);
    float coarse=smooth(.14f,.021f,footprint);
    float fine=smooth(.043f,.004f,footprint);
    float stain=smooth(.324f,.124f,.39f*age+.42f*weather+.19f*aggregate);
    float damp=smooth(2.09f,.01f,p.z-quay+.371f*(weather-.5f));
    float streak=smooth(.741f,.96f,fbm(8.31f*u,v*.64f)+.19f*age);
    m.color*=.821f+.187f*age+.151f*weather+.21f*coarse*(aggregate-.5f)-.22f*stain;
    m.color*=1-.134f*damp-.23f*streak+.279f*fine*(grain-.5f);
    if(type==CutStone && wall) {
        // Large sandstone courses on the ferry headhouse. A recessed bed,
        // a thin lip and a few long runoff streaks break up the sunlit bays.
        float row=(v-quay)/.555f;
        float unitX=u/1.365f+.5f*floorf(row);
        float stone=noise(floorf(unitX)*9.31f,floorf(row)*11.1f);
        float side=fminf(fract(unitX),1-fract(unitX))*1.365f;
        float bed=fminf(fract(row),1-fract(row))*.555f;
        float groove=smooth(.0077f,.0011f,fminf(side,bed)+.002f*(aggregate-.5f));
        float rain=smooth(.557f,.849f,fbm(3.71f*u+.051f*age,.141f*v));
        m.color*=.943f+.124f*stone-.217f*rain-.326f*groove;
        m.color*=1+.111f*smooth(.008f,0.f,bed)*smooth(.92f,.99f,fract(row));
        m.color=mix(m.color,V(lum(m.color)),.166f);
    }
    if(type==Limewash){
        m.color=mix(m.color,V(lum(m.color)),.168f);
        float rain=smooth(.711f,.87f,fbm(2.29f*u+.117f*weather,.119f*v)+.24f*(age-.3f));
        m.color*=.986f-.159f*rain;
    }
    if(type==Brick){
        // Running bond with a recessed, rounded mortar joint. Use metres
        // along the wall so that turning the corner preserves brick size.
        float row=(v-quay)*14.06f+.011f*(weather-.5f)+.032f*(aggregate-.5f);
        float bed=floorf(row);
        float course=u*4.854f+.5f*bed+.021f*(noise(u*1.67f,bed)-.5f);
        U key=U(int(bed))*7331u+U(int(floorf(course)))*13477u;
        float fire=random01(key),kiln=random01(key+97);
        float mixClay=fbm(u*.47f,v*.68f);
        float bleed=smooth(.64f,.81f,weather+.19f*(mixClay-.5f));
        float blotch=smooth(.3f,.12f,.26f*age+.51f*weather+.23f*grain);
        float shade=.712f+.477f*fire+.118f*(mixClay-.5f);
        m.color*=mix(V(.902f,1.068f,1.092f),V(1.08f,.879f,.825f),kiln)*shade;
        m.color*=1-.19f*blotch-.17f*streak+.207f*bleed;
        float dx=fract(course)-.5f,dz=fract(row)-.5f;
        float head=(.5f-fabsf(dx))*.206f,bedJoint=(.5f-fabsf(dz))*.0711f;
        float joint=fminf(head,bedJoint)+.0022f*(grain-.5f);
        float mortar=smooth(.0068f,.0023f,joint);
        float lip=smooth(.0097f,.005f,joint)*smooth(.0016f,.0041f,joint);
        float shadow=smooth(.0048f,.0021f,bedJoint)*smooth(0.f,-.411f,dz);
        // Pale warm mortar picks up reflected light from the individual bricks.
        // Stochastic subpixel integration preserves the narrow horizontal beds.
        V lime=V(.384f,.28f,.207f)*(.728f+.35f*weather+.197f*grain);
        m.color=mix(m.color,lime,mortar*(.431f+.398f*coarse));
        m.color*=1-.192f*shadow*coarse-.119f*lip*coarse;
        V edge=head<bedJoint?along*copysignf(1.f,dx):up*copysignf(1.f,dz);
        s.n=unit(s.n+edge*(lip*coarse*.482f)+
                     (up*(fire-.48f)+along*(kiln-.5f))*(.052f*coarse));
    }else if(type==ClayRoof){
        float y=v*3.535f,x=u*4.12f;
        float tile=random01(U(int(floorf(y))*8191+int(floorf(x)))*641u);
        m.color*=.728f+.554f*tile;
        m.color*=.962f-.173f*cosf(tau*fract(x))-.34f*smooth(.85f,1.f,fract(y));
    }
    s.n=roughNormal(s.n,aggregate,grain,.037f+.191f*fine);
    m.reflectance=V(.028f);
    m.roughness=.625f+.143f*weather;
}
INLINE Paint evaluate(Surface &surf,float footprint) {
    V p=surf.p;
    Finish kind=finish(surf.m);
    Paint m{decode(surf.m),V(.036f),{},.74f,0,.0f};
    switch(kind) {
    case BridgePaint: {
        float patina=noise(p*.35f)*.21f+noise(p*2.61f)*.13f;
        m.color*=.754f+patina;
        m.reflectance=V(.067f);
        m.roughness=.395f;
        break;
    }
    case TowerPlate: case TowerWeb: case Gusset: case Fastener: {
        float a=p.x*.61566f+p.y*.78801f,b=p.x*.78801f-p.y*.61566f;
        float x=fabsf(surf.face.x*.61566f+surf.face.y*.78801f)>.64f?b:a;
        float z=p.z;
        float chalk=fbm(x*1.13f,z*.39f);
        float tiny=noise(p*47);
        float runs=fbm(x*7+.067f*chalk,z*.29f);
        float plate=noise(x*2.4f,z*.17f);
        float rust=smooth(.698f,.856f,runs+.096f*plate-.068f*chalk);
        float drips=smooth(.32f,.73f,runs);
        float pooled=1-smooth(11.2f,19.f,z+1.42f*chalk);
        float aged=.63f+.24f*plate+.359f*chalk+.14f*tiny;
        float grime=.171f*drips+.21f*pooled;
        m.color*=aged*(1-grime);
        m.color=mix(m.color,V(.196f,.098f,.058f),rust*(.47f+pooled*.31f));
        if(kind==TowerWeb) m.color*=.77f;
        m.roughness=.287f+.197f*chalk+.116f*rust;
        m.reflectance=V(.065f);
        if(kind==Fastener){
            m.roughness=.32f;
            m.reflectance=V(.129f);
        }
        break;
    }
    case Cable:
        m.roughness=.54f;
        m.reflectance=V(.076f);
        break;
    case Caisson: case Foundation:{
        float a=p.x*.61566f+p.y*.78801f, b=p.x*.78801f-p.y*.61566f;
        float x=fabsf(surf.face.x*.61566f+surf.face.y*.78801f)>.64f?b:a;
        float z=p.z;
        float moisture=fbm(x*.371f,z*.32f);
        float runoff=fbm(x*1.85f+.197f*moisture,z*.074f);
        float fine=fbm(x*8.77f+.26f*runoff,z*.401f);
        float grain=noise(x*28.71f,z*30.07f);
        float face=1-sat(fabsf(surf.face.z));
        float cell=noise(floorf(x/2.83f),floorf((z-3.1f)/1.316f)+381.7f);
        float board=noise(floorf(x*3.28f),floorf(z*.437f));
        float seams=1-smooth(.005f,.013f+.21f*footprint,fabsf(fract(x/2.83f+.5f)-.5f));
        float lifts=1-smooth(.003f,.029f,fabsf(fract((z-3.1f)*.75988f+.5f)-.5f));
        float color=.306f+.29f*moisture+.19f*runoff+.267f*fine+.21f*grain+.197f*cell+.126f*board+.124f*noise(p*6.47f);
        float catchment=.24f+.75f*smooth(5.48f,11.24f,z+1.87f*fine);
        float dark=smooth(.427f,.74f,.58f*runoff+.36f*fine+.06f*grain+.121f*moisture);
        float wet=smooth(3.75f,1.49f,z+1.11f*moisture-.32f*grain);
        float tide=smooth(1.91f,1.04f,z+.61f*runoff-.46f*grain+.22f*fine);
        float algae=smooth(1.31f,.87f,z+.39f*runoff-.42f*grain);
        float lime=smooth(.543f,.78f,.51f*runoff+.41f*fine+.25f*moisture-.48f*wet);
        float scale=smooth(.43f,.84f,fbm(x*6,z*7)+.224f*grain)*smooth(3.18f,2.23f,z);
        m.color*=color*(1-face*(.153f*seams+.146f*lifts+.67f*catchment*dark));
        m.color*=mix(one,V(.538f,.481f,.391f),wet);
        m.color*=mix(one,V(.42f,.51f,.48f),tide);
        m.color*=mix(one,V(.58f,.74f,.45f),algae);
        m.color=mix(m.color,V(.674f,.64f,.517f),.315f*lime*face);
        m.color=mix(m.color,V(.371f,.34f,.274f),.36f*scale);
        float rust=smooth(.632f,.86f,fbm(5.1f*x+3,z*.101f)+.227f*fine);
        m.color=mix(m.color,V(.219f,.097f,.037f),.42f*rust*face*catchment);
        float washed=fbm(x*1.28f+51,.041f*z+5);
        float drip=smooth(.54f,.71f,washed+.39f*(fine-.57f)+.21f*(moisture-.47f));
        float white=smooth(.592f,.784f,fbm(x*5.83f-.037f*z,22+.142f*z)+.089f*grain);
        float foot=smooth(4.76f,3.14f,z+.67f*(moisture-.5f)+.62f*(fine-.5f));
        float upright=smooth(2.41f,3.11f,z)*face;
        float black=drip*smooth(5.1f,11.56f,z+3.27f*(washed-.2f));
        m.color*=1-upright*(.52f*black+.34f*foot+.056f*seams);
        m.color=mix(m.color,V(.777f,.747f,.718f),.48f*upright*white*(1-.51f*foot));
        float freckle=smooth(.578f,.694f,fbm(4.18f*x,4.86f*z)+.23f*(grain-.51f));
        m.color*=1-.21f*freckle;
        m.roughness=.82f-.48f*wet;
        m.reflectance=V(.032f);
        V tangent=unit(cross(up,surf.face));
        surf.n=unit(surf.n+face*(tangent*(grain-.49f)+up*(noise(p*36.4f)-.5f))*.143f);
        break;
    }
    case Pier: {
        float x=p.x*surf.face.y-p.y*surf.face.x;
        float tide=smooth(1.67f,.18f,p.z+.6f*noise(x*2,p.z));
        float wet=smooth(1.91f,.52f,p.z+.7f*fbm(x*1.41f,p.z*.3f));
        m.color*=.41f+.46f*fbm(x*1.2f,p.z*.57f)+.43f*noise(x*9,p.z*8)+.214f*noise(p*40);
        m.color*=mix(one,V(.242f,.284f,.155f),tide);
        m.color*=1-.39f*wet;
        m.roughness=.67f-.35f*wet;
        break;
    }
    case Bitumen: case Striping: case TrackSlab: case Cobble:
        asphalt(m,surf,kind,footprint);
        break;
    case TrackSteel:{
        float rust=fbm(p.x*39.12f,p.y*1.24f);
        float crown=smooth(.42f,.96f,surf.n.z);
        m.roughness=.418f-.223f*crown+.14f*(rust-.5f);
        m.reflectance=mix(V(.082f,.07f,.063f),V(.524f,.539f,.519f),crown);
        m.color*=.574f+.731f*rust-.81f*crown;
        m.shine=1;
        break;
    }
    case WarningTile:{
        float grit=noise(p*51.f),wear=fbm(p.x*1.292f,p.y*1.79f);
        float a=p.x,b=p.y;
        if(p.y<-395.f){
            a=.691143f*p.x-.722718f*p.y;
            b=.722718f*p.x+.691143f*p.y;
        }
        float u=fract(a*19.69f)-.5f,v=fract(b*19.69f)-.5f;
        float r=sqrtf(u*u+v*v);
        float band=smooth(.068f,.143f,r)*smooth(.281f,.194f,r)*smooth(.032f,.002f,footprint);
        float dirt=smooth(.39f,.1f,.54f*wear+.46f*grit);
        if(surf.n.z>.7f) surf.n=unit(surf.n+V(u+v,v-u,0)*(2.23f*band));
        m.color*=.634f+grit*.224f+.19f*wear-.31f*dirt-.17f*band+.155f*smooth(.169f,.127f,r);
        m.roughness=.47f+grit*.19f;
        break;
    }
    case StopGlass:{
        float film=noise(p.y*6.41f,p.z*1.42f);
        m.color*=.067f+.069f*film;
        m.reflectance=V(.082f,.141f,.133f);
        m.roughness=.096f+.058f*film;
        m.shine=1;
        break;
    }
    case Brick: case ClayRoof: case Limewash: case CutStone: case Stucco:
        masonry(m,surf,kind,footprint);
        break;
    case CastBronze: {
        float tarnish=fbm(p.x*4.9f+p.y*2.36f,p.z*4.7f);
        float pit=noise(p*158);
        float streak=fbm(17.93f*p.y+14.33f*p.x,p.z*2.2f);
        float oxide=smooth(.482f,.776f,.69f*tarnish+.31f*streak-.115f*surf.n.z);
        float rubbed=smooth(.28f,.11f,.68f*tarnish+.32f*pit);
        m.color=mix(V(.086f,.067f,.049f),V(.059f,.119f,.083f),oxide);
        m.color*=.565f+.441f*streak+.534f*pit;
        m.roughness=.392f+.092f*oxide-.099f*rubbed+.134f*(pit-.5f);
        m.reflectance=mix(V(.157f,.138f,.106f),V(.411f,.253f,.118f),sat(rubbed+.079f+.229f*surf.n.z));
        surf.n=roughNormal(surf.n,pit,tarnish,.163f);
        m.shine=1;
        break;
    }
    case EntranceGlass: {
        // Faceted reflections from individual panes and a thin veil of
        // salt residue. A single large optical warp makes rows repeat.
        float phase=random01(surf.m);
        float x=dot(p,cross(up,surf.face));
        float ripple=noise(x*.96f,p.z*1.074f);
        float stain=fbm(x*3.35f,p.z*1.52f);
        float grime=smooth(.49f,.818f,stain+.1f*noise(p*119.29f));
        float seal=smooth(.071f,.013f,fminf(surf.v,fminf(surf.u,1-surf.u)));
        // Thin clear glass in the entrance doors, darker coated panes above.
        float coated=smooth(2.91f,5.171f,p.z-quay);
        float f0=mix(.041f,.094f,coated);
        m.reflectance=V(.943f,.993f,1.046f)*f0*(.759f+.206f*ripple+.254f*phase);
        m.color*=.178f+.46f*grime+.254f*seal;
        m.roughness=.027f+.033f*grime+.071f*seal;
        m.shine=1;
        surf.n=roughNormal(surf.n,ripple+.218f*(phase-.5f),
                           .56f*surf.u+.44f*surf.v+.26f*(phase-.5f),.021f);
        break;
    }
    case CafeGlass:{
        // Clear reflected silhouettes from the lawn, with slight distortion
        // where the glazing beds into the sash.
        float bow=noise(p*1.18f),ripple=noise(p*3.72f);
        m.roughness=.039f+.017f*ripple;
        m.reflectance=V(.309f,.354f,.332f);
        m.shine=1;
        surf.n=roughNormal(surf.n,bow,ripple,.0071f);
        break;
    }
    case LitWindow: case SashGlass: case StoreGlass: case CurtainWall: {
        float ripple=noise(p*.79f),fine=noise(p*3.41f);
        float fog=noise(p*23.71f);
        float reflectivity=kind==CurtainWall?.213f:kind==StoreGlass?.064f:.097f;
        m.reflectance=V(.811f,.974f,1.03f)*(reflectivity*(.73f+.49f*ripple));
        m.roughness=.076f+.045f*fog;
        m.shine=1;
        surf.n=roughNormal(surf.n,ripple,fine,.015f);
        break;
    }
    case Balcony: case Planter:
        m.roughness=kind==Balcony?.333f:.714f;
        m.reflectance=V(.036f);
        m.shine=kind==Balcony;
        break;
    case Walkway: case PaverEdge: case Aggregate: case Granite: case PlazaSlab: case ApronPaver:
        pavement(m,surf,kind,footprint);
        break;
    case GlassBlock:{
        float dots=noise(p.x*76.12f,p.y*94.46f);
        float core=fbm(p.x*15.12f,p.y*22);
        float dust=smooth(.68f,.948f,core+.237f*dots);
        float ridge=.5f+.5f*cosf(715*p.y);
        m.color*=.41f+.414f*dots+.38f*core+.231f*ridge;
        m.color=mix(m.color,V(.265f,.287f,.265f),dust*.64f);
        m.roughness=.147f+.21f*dust;
        m.reflectance=V(.068f,.074f,.071f);
        m.shine=1;
        surf.n=roughNormal(surf.n,core,dots,.117f);
        break;
    }
    case TidalRed:{
        float u=surf.u,v=p.z;
        float rough=noise(p*147.7f);
        float streak=fbm(66*u,v*.84f);
        float gloss=fbm(262*u+.71f*streak,v*5);
        float grime=smooth(4.1f,3.48f,v+.31f*(rough-.57f)+.46f*(gloss-.61f));
        float loss=smooth(.724f,.859f,streak+.27f*gloss-.13f*rough);
        m.color*=.813f+.223f*streak+.102f*rough+.1f*gloss;
        m.color=mix(m.color,V(.11f,.046f,.014f),loss*.44f+grime*.53f);
        m.roughness=.317f+.097f*gloss+.141f*grime;
        m.reflectance=V(.047f);
        m.shine=1;
        surf.n=roughNormal(surf.n,rough,gloss,.041f);
        break;
    }
    case Ceramic: {
        m.color*=.901f+.097f*noise(p*41);
        m.roughness=.256f;
        m.through=.321f;
        m.shine=1;
        break;
    }
    case WearPlate: case Grating:{
        float patina=fbm(p.x*2.3f+p.z*7,p.y*6.4f);
        float grit=noise(p*121.f);
        float polish=smooth(.417f,.754f,patina+.176f*(grit-.37f));
        m.color*=.279f+.66f*patina+.45f*grit;
        m.color=mix(m.color,V(.129f,.065f,.041f),.38f*(1-polish));
        m.reflectance=mix(V(.045f),V(.213f,.191f,.162f),polish);
        if(kind==WearPlate && p.y<-231.f && p.y>-290.f) {
            // Oxidized lids and tree grates in the pier apron. Small
            // corners of the raised lettering still catch the sun.
            polish*=.432f;
            m.reflectance*=.346f;
            m.color*=.872f;
        }
        m.roughness=.669f-.35f*polish;
        m.shine=1;
        surf.n=roughNormal(surf.n,patina,grit,.149f);
        break;
    }
    case WeatheredBench:{
        float x=p.x+fabsf(surf.face.x)*p.z;
        float y=p.y+fabsf(surf.face.y)*p.z;
        float lumber=fbm(x*1.1f,y*16.12f);
        float grain=noise(x*4+7.07f,y*234.5f+12.6f*lumber);
        float grain2=noise(x*217.21f+7*lumber,y*5+p.z*93.7f);
        float growth=.58f*grain+.42f*grain2;
        float fiber=noise(p*321.4f);
        float damage=smooth(.73f,.84f,growth+.164f*fiber);
        m.color*=.329f+.52f*lumber+.58f*growth+.218f*fiber;
        m.color=mix(m.color,V(.329f,.248f,.173f),.3f*lumber+.29f*damage);
        m.reflectance=V(.036f);
        m.roughness=.49f+.264f*lumber;
        surf.n=roughNormal(surf.n,growth,grain2,.17f);
        break;
    }
    case Groundcover:{
        float grass=fbm(p.x*.59f,p.y*.41f);
        float dry=smooth(.638f,.907f,grass+.22f*(noise(p*24.7f)-.39f));
        float thin=noise(p.x*18.07f,p.y*27.2f);
        float speck=noise(p.x*168.9f,p.y*231.7f);
        m.color=mix(m.color,V(.219f,.182f,.059f),dry*.409f);
        m.color*=.529f+.451f*grass+.28f*thin+.19f*speck+.024f*cosf(3.3f*p.x);
        if(p.y<-280.f) {
            float thatch=noise(p.x*7.51f,p.y*9.77f);
            float seedHeads=smooth(.663f,.768f,.736f*thatch+.454f*grass+.227f*(speck-.5f));
            m.color*=.924f+.591f*(thatch-.5f)+.37f*(speck-.5f);
            m.color=mix(m.color,V(.203f,.162f,.044f),seedHeads*.57f);
            float wear=fbm(.244f*p.x+.33f*thatch,.313f*p.y+.46f*grass);
            float bare=smooth(.749f,.862f,wear+.287f*(thin-.41f)+.124f*(speck-.39f));
            m.color=mix(m.color,V(.141f,.086f,.035f)*(.672f+.744f*thin),bare);
            m.color*=.891f+.529f*(wear-.46f);
        }
        m.reflectance=V(.025f);
        surf.n=roughNormal(surf.n,thin,speck,.54f);
        break;
    }
    case Handrail:{
        float f=fbm(p.x*8.74f+p.z*3,p.y*9.2f);
        float grit=noise(112*p);
        float wear=smooth(.57f,.88f,f+.28f*grit)*smooth(.53f,1,surf.n.z);
        float scratch=fbm(p.x*28+p.y*102,p.z*101);
        float flake=smooth(.723f,.814f,grit*.4f+f*.33f+scratch*.41f);
        m.color=mix(m.color,V(.207f,.224f,.211f),.53f*wear+.43f*flake);
        m.color*=.684f+.27f*grit+.29f*scratch;
        m.reflectance=V(.053f+.139f*wear);
        m.roughness=.239f+.13f*f+.079f*grit;
        m.shine=1;
        break;
    }
    case Chrome: case Brass: case Metal: case Galvanized: case Rail:{
        float rough=(kind==Chrome?.152f:kind==Metal?.315f:kind==Rail?.375f:.425f);
        if(kind==Galvanized || kind==Rail) {
            float g=noise(p*48)-.5f;
            rough+=g*.141f;
            m.color*=1+g*.31f;
        }
        m.reflectance=mix(V(.04f),m.color,kind==Rail?.13f:.88f);
        m.color*=kind==Rail?.875f:.09f;
        m.roughness=rough;
        m.shine=1;
        break;
    }
    case Rubber:
        m.reflectance=V(.024f);
        break;
    case Headlamp: case TailLamp: case TaillightLens: {
        float ridge=.77f+.291f*sinf(93.693f*surf.u)*sinf(23.71f*surf.v);
        m.glow=m.color*(kind==Headlamp?4.72f:kind==TailLamp?1.161f:.034f)*ridge;
        m.color*=.44f;
        m.shine=1;
        m.reflectance=V(.062f);
        m.roughness=.102f;
        break;
    }
    case TireWall: case CarTrim: {
        float flecks=noise(V(surf.u*68,surf.v*131,surf.v*13));
        m.color*=.836f+.29f*flecks;
        m.roughness=kind==TireWall?.68f:.379f;
        m.reflectance=V(kind==TireWall?.023f:.041f);
        m.shine=kind==CarTrim?1:0;
        break;
    }
    case SafetyGlass: case AutoGlass: {
        m.reflectance=kind==SafetyGlass?V(.072f,.094f,.113f):V(.054f,.061f,.064f);
        m.roughness=kind==SafetyGlass?.048f:.075f;
        m.color=V(.002f,.004f,.006f);
        if(kind==SafetyGlass){
            float u=surf.u,v=surf.v;
            float smear=fbm(11.27f*u,.7f+v*2.79f);
            float streak=fbm(143.f*u,5.31f*v);
            float edges=smooth(.125f,.017f,fminf(u,1-u))+smooth(.233f,.051f,v);
            float dust=smooth(.41f,.83f,smear*.69f+.31f*streak);
            m.color+=V(.004f,.0038f,.0029f)*dust*(.19f+edges);
            m.roughness+=dust*(.044f+.078f*edges);
            // A slight bow from the gasket breaks up otherwise coplanar
            // reflections. Work in glazing coordinates as the train moves.
            V lateral=cross(up,surf.n);
            surf.n=unit(surf.n+.0039f*lateral*sinf(6.28f*u)+.0024f*up*cosf(8.26f*v));
        }
        m.shine=1;
        break;
    }
    case TransitPanel: {
        float fine=smooth(.018f,.002f,footprint);
        float brush=noise(27.f*surf.u,2231.f*p.z);
        float streak=fbm(113.f*surf.u,2.5f*p.z);
        float deposit=smooth(4.95f,3.66f,p.z);
        float dust=deposit*smooth(.199f,.846f,streak);
        m.color*=.921f-.22f*dust+.136f*fine*(brush-.5f);
        m.reflectance=V(.117f,.122f,.129f);
        m.roughness=.209f+.104f*dust+.075f*brush;
        m.shine=1;
        break;
    }
    case Light: case Beacon: case Neon:
        m.glow=m.color*(kind==Beacon?9.f:kind==Neon?1.55f:.52f);
        m.roughness=.22f;
        break;
    case Glass: case DarkWindow: case Office: case VehicleGlass: case Tinted: {
        float f=kind==Glass?.062f:kind==Office?.174f:kind==VehicleGlass?.046f:.097f;
        m.reflectance=V(f*.86f,f*.98f,f);
        m.roughness=kind==Office?.087f:.11f;
        m.shine=1;
        break;
    }
    case MarinePaint: {
        float grit=noise(V(surf.u*81,surf.v*5,0));
        float scuff=fbm(surf.u*117.47f+.31f*grit,surf.v*2.11f);
        float foul=smooth(1.27f,.09f,p.z+.61f*(grit-.5f));
        m.color*=.839f+.31f*scuff+.133f*foul*grit;
        m.color=mix(m.color,V(.142f,.154f,.131f),foul*scuff*.49f);
        m.roughness=.36f-.153f*foul;
        m.reflectance=V(.044f);
        m.shine=1;
        break;
    }
    case VesselWindow:{
        float stripe=fbm(surf.u*.5f+surf.v*1.52f,surf.u*4.37f+9.7f);
        m.color*=.71f+.94f*stripe;
        m.color+=V(.019f,.028f,.031f)*smooth(.533f,.714f,stripe);
        m.reflectance=V(.118f,.173f,.207f);
        m.roughness=.081f;
        m.shine=1;
        break;
    }
    case PaintedSiding:{
        // The wall and mural share clapboard joints. Chalky pigments
        // weather fastest at the foot of the wall and on raised edges.
        float u=p.x*.642f-p.y*.831f;
        float z=p.z-quay-.008f;
        float join=fabsf(fract(z*(19.f/3.317f)+.5f)-.5f);
        float flute=noise(u*6.7f,z*313.f);
        float worn=noise(u*19.17f,z*1.48f);
        float grain=noise(u*69.f,z*93.f);
        float seam=smooth(.023f,.003f,join)*smooth(.031f,.002f,footprint);
        float soil=smooth(.412f,.043f,z+.24f*(worn-.51f));
        m.color*=1.027f+.066f*(worn-.5f)+.117f*(grain-.5f)-.31f*seam-.27f*soil;
        m.roughness=.457f+.13f*grain;
        m.reflectance=V(.036f);
        surf.n=roughNormal(surf.n,flute,grain,.054f);
        break;
    }
    case PerforatedAluminum:
        m.roughness=.382f;
        m.reflectance=V(.152f,.158f,.171f);
        m.shine=1;
        break;
    case CarPaint: case Enamel:
        m.roughness=kind==CarPaint?.17f:.255f;
        m.reflectance=V(.048f);
        m.shine=1;
        break;
    case PalmBark: case TreeTrunk: case Twigs:{
        float a=p.x*37.13f,b=p.y*41.1f;
        float bark=noise(V(a*.71f,b*.71f,p.z*4.27f));
        float lichen=fbm(1.8f*p.x+2.61f*p.y,p.z*.814f);
        float ring=noise(p*V(9.67f,10.33f,23.1f));
        float fuzz=noise(p*V(123.f,187.f,76.f));
        if(kind==PalmBark){
            bark=mix(bark,ring,.53f);
            bark-=.359f*smooth(.37f,.481f,fabsf(fract(p.z*5.172f+.31f*ring)-.5f));
        }
        m.color*=.34f+.79f*bark+.31f*lichen+.219f*fuzz;
        m.color=mix(m.color,V(.25f,.23f,.124f),.44f*smooth(.69f,.819f,lichen));
        m.reflectance=V(.019f);
        m.roughness=.813f;
        surf.n=roughNormal(surf.n,bark,fuzz,.266f);
        break;
    }
    case MownGrass: case GrassTip: {
        // Large-scale irrigation bands, fine texture and a slight change
        // in tilt on each pass of the mower. The finer details fade to
        // the integrated colour when they are smaller than a ray cone.
        float along=.952f*p.x+.306f*p.y;
        float across=.952f*p.y-.306f*p.x;
        float water=fbm(along*.082f,across*.115f);
        float green=noise(.466f*along+water,.538f*across);
        float tufts=fbm(4.88f*along+green,5.24f*across-water);
        float blade=noise(117.f*p.x,153.f*p.y);
        float close=smooth(.027f,.0019f,footprint);
        float straw=smooth(.521f,.748f,water*.48f+green*.33f+tufts*.19f);
        float wear=smooth(.47f,.83f,noise(along*.1624f,across*.234f)+.29f*(tufts-.5f));
        m.color*=mix(V(.85f,.94f,1.f),V(1.11f,1.015f,.973f),wear);
        float stripe=sinf(1.347f*across+.29f*water+.05f*tufts);
        m.color*=mix(V(.96f,1.025f,.932f),V(1.59f,1.115f,.92f),straw);
        m.color*=1.f+.577f*(water-.5f)+.276f*(green-.5f)+.337f*(tufts-.5f);
        m.color*=1.f+.087f*stripe+.438f*(blade-.5f)*close;
        if(kind==MownGrass){
            surf.n=unit(surf.n+V(.024f,.037f,0)*stripe);
            surf.n=roughNormal(surf.n,tufts,blade,.121f+.453f*close);
            m.reflectance=V(.012f,.013f,.011f);
            m.roughness=.823f;
        }else{
            m.through=.472f;
            m.reflectance=V(.026f,.028f,.021f);
            m.roughness=.412f;
        }
        break;
    }
    case BeachSand: case Mulch: {
        bool beach=kind==BeachSand;
        float broad=fbm(p.x*.97f,p.y*.78f);
        float ridge=noise(p.x*5.3f+broad,p.y*11.75f-3.2f*broad);
        float grain=noise(p.x*213.f,p.y*216.f);
        float chips=noise(p.x*44.f+2.f*ridge,p.y*83.f-.17f*broad);
        float damp=noise(p.x*.347f-.18f*ridge,p.y*.696f);
        float near=smooth(.059f,.002f,footprint);
        m.color*=1.0f+.31f*(broad-.5f)+.232f*(damp-.5f);
        if(beach){
            m.color*=1.0f+.161f*(ridge-.5f)+.22f*(chips-.5f)+near*.54f*(grain-.5f);
            m.color*=1-.197f*smooth(.75f,.94f,ridge*.29f+chips*.71f);
            m.reflectance=V(.019f);
        }else{
            m.color*=1.f+.54f*(ridge-.5f)+1.21f*(chips-.5f)+near*.521f*(grain-.5f);
            m.color*=mix(V(.771f,.743f,.723f),V(1.22f,1.04f,.938f),grain);
            m.reflectance=V(.013f);
        }
        m.roughness=.806f;
        surf.n=roughNormal(surf.n,ridge,grain,(beach?.157f:.432f)+near*.452f);
        break;
    }
    case Turf: case Frond: case Ornamental: case Foliage: case Bud:{
        float shade=noise(p*1.71f);
        float vein=noise(p*11.37f);
        m.color*=.83f+.31f*shade+.18f*(vein-.5f);
        m.through=kind==Frond?.521f:kind==Turf?.361f:.411f;
        if(kind==Turf && p.y<-280.f){
            float patch=fbm(.727f*p.x,.876f*p.y)-.51f;
            float dry=smooth(.097f,.294f,patch+.27f*(vein-.52f));
            float depth=noise(.291f*p.x+patch*.5f,.227f*p.y+.121f*vein);
            float shadeVariations=.862f+.346f*depth+.32f*(vein-.5f);
            float clump=noise(2.59f*p.x+vein*.34f,2.75f*p.y+.291f*patch);
            m.color*=mix(V(.926f,1.21f,.596f),V(1.51f,1.174f,.74f),dry)*shadeVariations;
            m.color*=.966f+.622f*(clump-.5f);
            m.color*=.938f+.38f*(shade-.5f)+.208f*patch;
            m.through=.423f;
        }
        m.reflectance=V(.019f,.024f,.018f);
        m.roughness=kind==Frond?.417f:.574f;
        surf.n=roughNormal(surf.n,shade,vein,.106f);
        break;
    }
    case Grass: case Leaf: case Palm: case Pine: case Hedge:
        m.through=kind==Pine?.17f:.39f;
        m.roughness=.59f;
        m.color*=.83f+.28f*surf.v;
        break;
    case Rock:{
        float chip=noise(p*6.61f),grain=noise(p*18.76f);
        float striation=noise(p*V(2.129f,3.431f,8.528f));
        m.color*=.739f+.319f*chip+.253f*(grain-.5f)+.217f*striation;
        surf.n=roughNormal(surf.n,grain,striation,.509f);
        m.reflectance=V(.040f);
        m.roughness=.732f;
        break;
    }
    case Distant: case Earth:{
        float detail=fbm(p.x*.035f+p.z*.012f,p.y*.067f+p.z*.069f);
        m.color*=.55f+.75f*detail+.21f*noise(p*.79f);
        m.reflectance=V(.018f);
        break;
    }
    case Skin: case Lip: {
        float flush=fbm(surf.u*9.2f,surf.v*12.77f)-.5f;
        float pore=(noise(188.3f*surf.u,152.6f*surf.v)-.5f)*smooth(.0048f,.0009f,footprint);
        float pigment=noise(23.6f*surf.u,37.2f*surf.v)-.5f;
        m.color*=V(1+.088f*flush,1-.069f*flush,1-.088f*flush)*(1+.108f*pore+.061f*pigment);
        m.roughness=kind==Skin?.509f+.087f*pore+.074f*flush:.412f;
        m.reflectance=V(.027f,.024f,.021f);
        m.through=.096f;
        break;
    }
    case Hair: {
        float u=surf.u*216.f+2.31f*sinf(surf.v*6.14f);
        float combed=fbm(u,surf.v*5.f);
        float streak=noise(u*.129f,surf.v*2.28f);
        m.color*=.47f+.67f*combed+.39f*streak;
        m.roughness=.342f+.191f*combed;
        m.reflectance=V(.036f,.031f,.029f);
        m.through=.068f;
        break;
    }
    case Sail: m.through=.57f; m.roughness=.82f; m.reflectance=V(.021f); break;
    case Fabric: case Jersey: case Denim: case Leather: case Shoe: {
        // Material coordinates move with the skinned cloth. Fade the twill
        // with the ray footprint so a walk past the lens doesn't sparkle.
        float u=surf.u,v=surf.v;
        float detail=smooth(.0056f,.0006f,footprint);
        float weave=noise(u*327.f+v*124.67f,v*263.f);
        float grain=fbm(u*76.3f,v*88.31f);
        float dye=noise(67.3f*u,249.f*v);
        float strength=kind==Denim?.239f:kind==Jersey?.113f:.156f;
        m.color*=1+strength*((grain-.5f)+detail*(1.18f*(weave-.5f)+.53f*(dye-.5f)));
        surf.n=roughNormal(surf.n,weave,grain,.085f*detail);
        m.through=.041f;
        m.roughness=kind==Leather?.41f:kind==Jersey?.654f:.786f;
        m.reflectance=V(kind==Jersey?.026f:.021f);
        break;
    }
    case Foam: m.color*=.84f; break;
    case Timber: {
        float stem=p.x*.891f-p.y*.459f;
        float w=fbm(stem*19,p.z*.51f);
        float f=noise(p*V(156,81,6)+V(w,w,w));
        float grooves=noise(p*V(42,59,1.22f));
        float wet=smooth(1.74f,.32f,p.z+.19f*f+.58f*w);
        m.color*=.32f+.44f*w+.59f*f+.47f*grooves;
        m.color*=1-.48f*smooth(.65f,.76f,grooves);
        m.color*=mix(one,V(.24f,.27f,.14f),wet);
        m.roughness=.76f-.46f*wet;
        break;
    }
    case EndGrain:{
        float w=fbm(p.x*7,p.y*7);
        m.color*=.56f+.61f*w+.25f*noise(p*114)+.093f*sinf(8*w+61*noise(p*4));
        break;
    }
    case Feathers:{
        m.color*=.94f+.107f*noise(p*291);
        m.through=.31f;
        m.roughness=.57f;
        break;
    }
    case Wood: case Plank: case Bark:
        m.color*=.66f+.45f*noise(p*V(41,9,7))+.21f*noise(p*5);
        break;
    case Concrete: case ConcreteCap: case Paving: case Asphalt:
        m.color*=.69f+.33f*noise(p*1.83f)+.29f*noise(p*43);
        break;
    default: break;
    }
    return m;
}

INLINE V fresnel(V base,float cosine){
    return mix(base,one,pow5(1-sat(cosine)));
}
INLINE V microfacet(float nv,float nl,float nh,float vh,float roughness,V f0) {
    float a2=sqr(sqr(roughness));
    float d=a2/sqr(fmaxf(1e-6f,1+(a2-1)*nh*nh));
    float vis=.5f/(nl*sqrtf(a2+(1-a2)*nv*nv)+nv*sqrtf(a2+(1-a2)*nl*nl)+1e-7f);
    return fresnel(f0,vh)*(d*vis*nl);
}
INLINE V approxEnvironment(V n) {
    V ground=scene.skyIrradiance*V(.19f,.158f,.161f);
    return mix(ground,scene.skyIrradiance,.5f*(1+n.z));
}
INLINE V reflectedRadiance(V origin,V d,float time,V sun,float maxDist) {
    Ray r{origin,d,time,0};
    float water=d.z<-.0001f && origin.z>0?origin.z/(-d.z):maxDist;
    Hit h=trace(r,fminf(maxDist,water));
    if(h.prim==invalid) {
        if(d.z<0) return mix(V(.016f,.039f,.057f),V(.173f,.136f,.188f),pow5(1+d.z));
        return sky(d);
    }
    Surface s=intersect(r,h);
    V kd=decode(s.m);
    float nl=sat(dot(s.n,sun));
    if(nl>0 && !open(offset(s.p,s.face),sun,time)) nl=0;
    V energy=approxEnvironment(s.n)*.72f+scene.solar*nl;
    if(finish(s.m)==Beacon) energy+=V(5.f);
    if(finish(s.m)==Light) energy+=V(.63f);
    if(finish(s.m)==Neon) energy+=V(1.46f);
    return atmospheric(kd*energy,origin,d,h.t);
}
INLINE V interiorLight(V p,V n);
INLINE V diffuseEnv(V direction) {
    if(direction.z<=0) return V(.014f,.032f,.053f);
    return darker(sky(direction),1.024f);
}
INLINE V bounceFrom(Surface q,V energy) {
    Finish type=finish(q.m);
    V kd=decode(q.m);
    if(type==EntranceGlass || type==StoreGlass || type==Glass || type==Office)
        return kd*(.11f*energy)+V(.007f,.01f,.013f);
    if(type==Light)energy+=V(.49f);
    if(type==Neon)energy+=V(1.2f);
    return kd*energy;
}
INLINE V skyBounce(Surface s,V direction,float time,V sun,const Sampler &sample) {
    V p=offset(s.p,s.face);
    Ray r{p,direction,time,0};
    Hit h=trace(r,230);
    if(h.prim==invalid)return diffuseEnv(direction);
    Surface q=intersect(r,h);
    float nl=sat(dot(q.n,sun));
    V source=offset(q.p,q.face);
    if(nl>0 && !open(source,sun,time,650)) nl=0;
    // Sample the sky visible at the *second* vertex as well. Under the
    // stands, brick and limestone receive very little of the open sky,
    // while a sunlit patch just outside still casts a bright warm bounce.
    V ambient=approxEnvironment(q.n)*(.39f+.25f*sat(q.n.z));
    if(h.t<92.f && q.p.z<quay+38.f) {
        V out=cosineSample(q.n,sample.value(11),sample.value(12));
        Ray next{source,out,time,0};
        Hit k=trace(next,158.f);
        V indirect;
        if(k.prim==invalid){
            indirect=diffuseEnv(out);
        } else {
            Surface e=intersect(next,k);
            float facing=sat(dot(e.n,sun));
            if(facing>0 && !open(offset(e.p,e.face),sun,time,390.f)) facing=0;
            V energy=approxEnvironment(e.n)*(.246f+.24f*sat(e.n.z))+scene.solar*facing;
            indirect=bounceFrom(e,energy);
        }
        float fade=smooth(92.f,56.f,h.t)*smooth(quay+38.f,quay+22.f,q.p.z);
        ambient=mix(ambient,indirect,fade);
    }
    V sum=ambient+scene.solar*nl;
    if(q.p.z<quay+5.2f)sum+=interiorLight(q.p,q.n);
    return darker(bounceFrom(q,sum),1.18f);
}
struct Contribution {
    V direct,bounce;
    float dist;
    U normal;
    V albedo;
};
// The clerestory, loading lamps and the small pools of light beside
// the old Post Office doors share the building's local coordinate frame.
INLINE V postalLight(V p,V n){
    V delta=p-scene.postOffice.p;
    if(length2(delta)>49.f*49.f || delta.z>10.6f || delta.z<-.08f)return {};
    float x=dot(delta,scene.postOffice.x),y=dot(delta,scene.postOffice.y);
    float z=delta.z;
    if(y>-.91f && y<.34f && fabsf(x)<26.f){
        float dx=fabsf(x)-2.092f;
        float spill=smooth(9.57f,8.16f,z)*smooth(1.6f,7.52f,z);
        float portal=1.f/(1.f+sqr(dx)+sqr(z-4.321f));
        return V(1,.59f,.297f)*(.062f*spill+.731f*portal)*sat(.59f-.41f*dot(n,scene.postOffice.y));
    }
    if(x<25.52f || x>32.f || y<0 || y>36.59f)return {};
    float along=y<13.4f?6.71f:y<23.14f?18.9f:27.172f;
    V d=scene.postOffice.dir({26.347f-x,along-y,5.369f-z});
    float wash=1.f/(1.f+.521f*sqr(z-7.18f));
    float pool=sat(dot(n,unit(d)))/(1.f+.421f*length2(d));
    return V(1,.626f,.331f)*(1.044f*pool+.044f*wash*smooth(27.04f,25.9f,x));
}

// Floodlights in the open stages of the clock tower and the pools of
// light beneath the arched wings. Local coordinates match the depot mesh.
INLINE V depotLight(V p,V n){
    V delta=p-scene.market.p;
    if(length2(delta)>110.f*110.f)return {};
    float x=dot(delta,scene.market.x),y=dot(delta,scene.market.y),z=delta.z;
    float radius=fmaxf(fabsf(x),fabsf(y-9.544f));
    if(z>19.7f && z<69.15f && radius<6.52f){
        float low=smooth(20.f,24.f,z)*smooth(46.8f,25.1f,z);
        float stage=z<54.33f?48.23f:z<61.33f?56.87f:z<65.84f?61.36f:65.92f;
        float surround=z<54.33f?4.626f:z<61.33f?2.363f:z<65.84f?1.723f:1.097f;
        float inside=smooth(surround,surround*.777f,radius);
        float falloff=z<54.33f?5.19f:z<65.84f?3.726f:2.45f;
        float spill=smooth(-.041f,.379f,z-stage)*smooth(falloff,1.074f,z-stage);
        float clock=smooth(35.f,39.f,z)*smooth(46.f,41.f,z);
        return V(1.f,.634f,.311f)*(.094f*low+.088f*clock+.035f+
            spill*(.128f+.776f*inside)*(.97f-.72f*n.z));
    }
    if(x>25.f && x<68.f && y>-.6f && y<4.f && z>0.f && z<2.97f){
        float aisle=smooth(-.6f,.641f,y)*smooth(3.75f,1.33f,y);
        float counter=smooth(0.f,.854f,z)*smooth(2.41f,1.54f,z);
        return V(1,.614f,.303f)*(.023f+.344f*counter)*aisle*(.68f+.32f*n.z);
    }
    if(x>99.63f && x<101.37f && z>3.9f && z<6.63f && y>16.6f && y<39.31f){
        float dy=fabsf(y-20.19f)<5.29f?y-20.19f:y-30.954f;
        float downlight=smooth(3.31f,2.09f,fabsf(dy))*smooth(5.37f,5.17f,z);
        float falloff=1.f+9.f*sqr(z-5.135f)+2.f*sqr(dy-1.148f*roundf(dy/1.148f));
        return V(1,.71f,.416f)*(.382f*downlight/falloff);
    }
    if(z<-.01f || z>14.51f || y<4.f || y>16.24f || fabsf(x)<24.03f || fabsf(x)>100.48f)
        return {};
    float bay=(fabsf(x)-24.03f)/5.09344f;
    float dx=(.5f-fract(bay))*5.09344f*copysignf(1.f,x);
    V offset=scene.market.dir({dx,11.694f-y,3.556f-z});
    float pool=sat(dot(n,unit(offset)))/(1.f+length2(offset));
    float portico=smooth(5.27f,9.46f,y)*smooth(16.24f,14.f,y)*smooth(5.93f,5.46f,z);
    float wash=smooth(4.1f,7.63f,y)*smooth(8.44f,7.72f,y);
    float edge=smooth(5.19f,6.38f,z)*smooth(13.71f,6.27f,z);
    return V(1.f,.627f,.334f)*(portico*(.053f+.817f*pool)
            +wash*(.039f+.102f*edge)*(.64f+.36f*cosf(dx*1.34f)));
}

// Light that the small recessed fixtures contribute beneath covered spaces.
// The ceiling strips and wall fixtures have matching positions in the meshes.
INLINE V interiorLight(V p,V n) {
    if(p.z<quay-.08f || p.z>quay+5.2f) return V{};
    // The recessed entrance has a shaded portico, sign wash lights
    // and two rows of pendants leading out to the market cross aisle.
    V local=p-scene.market.p;
    if(length2(local)<23.f*23.f){
        float across=dot(local,scene.market.x),depth=dot(local,scene.market.y);
        float a=fabsf(across);
        if(a<4.38f && depth>-.89f && depth<18.75f){
            float front=smooth(4.38f,3.29f,a)*smooth(-.89f,1.17f,depth);
            float warm=0;
            if(depth<5.68f){
                float dz=4.706f-local.z;
                for(int j=-2;j<=2;j++){
                    V beam=scene.market.dir({1.244f*j-across,5.022f-depth,dz});
                    float cone=sat(dot(n,unit(beam)))*smooth(1.84f,.593f,length2(beam));
                    warm+=.161f*cone*smooth(.008f,.248f,dz)/(.649f+length2(beam));
                }
                return front*(V(.026f,.024f,.02f)*(.93f+.35f*n.z)+V(1,.828f,.646f)*warm);
            }
            float y=depth-5.66f;
            for(int row=0;row<4;row++){
                for(int s=-1;s<=1;s+=2) {
                    V v=scene.market.dir({s*1.062f-across,1.27f+1.948f*row-y,2.935f-local.z});
                    warm+=sat(dot(n,unit(v)))*.197f/(1.127f+length2(v));
                }
            }
            float back=smooth(6.73f,10.67f,y)*smooth(18.75f,18.02f,depth);
            float reflected=.022f+.014f*sat(n.z);
            return front*(V(1,.774f,.548f)*(reflected+warm)
                        +V(.166f,.157f,.137f)*back*(.72f+.39f*n.z));
        }
    }
    V delta=p-scene.gate.p;
    float across=dot(delta,scene.gate.x);
    float depth=dot(delta,scene.gate.y);
    float x=across-(across<11.305f?3.14f:19.47f);
    if(fabsf(x)<3.5f && depth>-2.87f && depth<20.86f){
        float under=smooth(3.5f,2.32f,fabsf(x))*smooth(-2.84f,.68f,depth);
        float drop=4.64f-delta.z;
        float dx=1.067f*floorf(x/1.067f+.5f)-x;
        float power=0;
        // Sum the pools cast by adjacent rows, including the falloff on
        // both sides of each post. A nearest-lamp test gives abrupt seams.
        for(int row=0;row<4;row++){
            float along=row==0?.54f:row==1?3.23f:row==2?6.48f:10.051f;
            V light=scene.gate.dir(V(dx,along-depth,drop));
            power+=sat(dot(n,unit(light)))*sat(drop*4.f)/(2.31f+length2(light));
        }
        float aisle=0;
        if(depth>4.37f){
            for(int row=0;row<4;row++){
                float y=row==0?7.34f:row==1?11.526f:row==2?14.391f:17.844f;
                for(int side=-1;side<=1;side+=2){
                    V light=scene.gate.dir(V(1.473f*side-x,y-depth,4.118f-delta.z));
                    aisle+=sat(dot(n,unit(light)))/(1.84f+length2(light));
                }
            }
            aisle*=smooth(4.37f,7.16f,depth)*smooth(4.24f,3.85f,delta.z);
        }
        float spill=smooth(1.4f,6.7f,depth)*smooth(19.4f,13.4f,depth);
        float sky=smooth(9.51f,15.6f,depth)*smooth(.11f,1.66f,x);
        // At street exposure only the fixtures and lit stair treads stand
        // out in the covered aisle. The brick side walls stay in shade.
        return under*(V(1,.838f,.661f)*(.006f+.003f*n.z+.202f*power)
                      +V(1,.918f,.807f)*(.007f*spill+.148f*aisle)
                      +V(.033f,.039f,.046f)*sky*(.42f+.58f*sat(n.z)));
    }
    V q=p-scene.train.p;
    x=dot(q,scene.train.x);
    float y=dot(q,scene.train.y);
    if(fabsf(x)>1.313f || y>-.71f || y<-44.86f || q.z>3.042f || q.z<.855f)return V{};
    float spread=smooth(1.311f,1.12f,fabsf(x))*smooth(-.71f,-1.43f,y);
    float drop=3.04f-q.z;
    V strips=V(0);
    for(int sign=-1;sign<=1;sign+=2) {
        V toLight=scene.train.x*(.647f*sign-x)+up*drop;
        strips+=V(.159f*sat(dot(n,unit(toLight)))/(.82f+length(toLight)));
    }
    return V(1,.948f,.836f)*(V(.044f+.023f*n.z)+strips)*spread;
}
// Thin laminated glazing. Cabins have full interiors, so rays can hit an
// occupant, the inside trim, or emerge on the opposite side of the vehicle.
INLINE V cabin(V entry,Ray ray,V sun,float nv,Finish type) {
    V filter=(type==SafetyGlass?V(.268f,.383f,.461f):V(.383f,.459f,.47f))*(1-pow5(1-nv));
    ray.o=entry;
    Hit h=trace(ray,21.f);
    if(h.prim!=invalid) {
        Surface q=intersect(ray,h);
        Finish kind=finish(q.m);
        if(kind==SafetyGlass || kind==AutoGlass) {
            filter*=type==SafetyGlass?V(.323f,.423f,.516f):V(.46f,.613f,.63f);
            ray.o=offset(q.p,-q.face);
        } else {
            V ambient=V(.134f,.143f,.16f)*(.708f+.26f*q.n.z);
            if(type==SafetyGlass){
                float side=sat(dot(q.n,V(-.686f,.714f,.14f)));
                ambient=V(.032f,.039f,.045f)*(.78f+side)+interiorLight(q.p,q.n);
                ambient+=V(.064f,.063f,.06f);
                if(kind==Skin || kind==Lip)ambient*=V(1.14f,.965f,.85f);
                if(dot(q.n,sun)>0 && open(offset(q.p,q.face),sun,ray.time,140.f))
                    ambient+=scene.solar*sat(dot(q.n,sun));
            }
            if(kind==Light)ambient+=V(.44f);
            return filter*decode(q.m)*ambient;
        }
    }
    return filter*reflectedRadiance(ray.o,ray.d,ray.time,sun,880.f);
}
// Transmission through the tower windows. Lamps behind the glazing are
// deliberately dimmer than the exterior as the camera is exposed for daylight.
INLINE V hallThroughGlass(Ray r,float nv) {
    Hit h=trace(r,9.97f);
    if(h.prim==invalid)return V{};
    Surface p=intersect(r,h);
    V q=p.p-scene.gate.p;
    float x=dot(q,scene.gate.x)-11.305f;
    float y=dot(q,scene.gate.y)+1.459f;
    float z=q.z;
    V shell=decode(p.m);
    float light=3.562f+4.137f*floorf(fmaxf(0,z-.61f)/4.25f);
    V d=scene.gate.dir({-.177f-x,1.911f-y,light-z});
    float lamp=(.225f+.775f*sat(dot(p.n,unit(d))))/(1.14f+length2(d));
    float daylight=sat(dot(-scene.gate.y,p.n)) * smooth(5.73f,-.46f,y);
    V glow=V(.033f,.042f,.056f)*(.55f+.45f*sat(p.n.z)+daylight)
           +V(1,.671f,.383f)*(.023f+.603f*lamp+.017f*sat(p.n.z));
    if(finish(p.m)==Light)glow=V(.333f,.283f,.218f);
    return shell*glow*V(.379f,.455f,.467f)*(1-pow5(1-nv));
}
// Individual perforations in the crown are subpixel even at the closest
// pass. Average the open area analytically on both sides of the screen
// while retaining parallax and the shadows of the steelwork inside.
INLINE V screenInterior(Ray r) {
    Hit h=trace(r,60);
    if(h.prim==invalid)return sky(r.d);
    Surface back=intersect(r,h);
    V shade=decode(back.m)*approxEnvironment(back.n)*.54f;
    if(finish(back.m)!=PerforatedAluminum)return shade;
    float openArea=.414f*smooth(.03f,.84f,dot(back.n,-r.d));
    return mix(shade,sky(r.d),openArea);
}
INLINE Contribution shade(Ray r,Hit h,V sun,const Sampler &s) {
    Surface surface=intersect(r,h);
    Paint m=evaluate(surface,h.t*r.spread);
    V p=surface.p,n=surface.n,v=-r.d,lit=m.glow;
    V base=offset(p,surface.face);
    float nv=sat(dot(n,v)),nl=dot(n,sun);
    Finish type=finish(surface.m);
    if(type==SafetyGlass || type==AutoGlass)
        lit+=cabin(offset(p,-surface.face),r,sun,nv,type);
    if(type==EntranceGlass) {
        V frame=p-scene.market.p;
        float along=dot(frame,scene.market.y);
        if(fabsf(dot(frame,scene.market.x))<2.56f && along>4.371f && along<5.67f){
            // The door is a closed, thin volume. Step past the exit surface
            // before evaluating the interior, keeping the existing reflection.
            Ray through{offset(p,-surface.face),r.d,r.time,r.spread};
            Hit inside=trace(through,14.f);
            if(inside.prim!=invalid){
                Surface q=intersect(through,inside);
                if(finish(q.m)==EntranceGlass){
                    through.o=offset(q.p,-q.face);
                    inside=trace(through,14.f);
                }
                if(inside.prim!=invalid) {
                    q=intersect(through,inside);
                    V flux=interiorLight(q.p,q.n)+V(.025f,.027f,.029f);
                    if(finish(q.m)==Light)flux+=V(.571f,.423f,.28f);
                    lit+=decode(q.m)*flux*V(.539f,.655f,.661f)*(1-pow5(1-nv));
                }
            }
        }
        V delta=p-scene.gate.p;
        float x=dot(delta,scene.gate.x)-11.305f;
        if(fabsf(x)<1.51f && dot(delta,scene.gate.y)<-1.61f){
            Ray through{offset(p,-surface.face),r.d,r.time,r.spread};
            lit+=hallThroughGlass(through,nv);
        }
    }
    if(type==StopGlass) {
        float dirt=fbm(p.y*4.221f,p.z*.78f);
        V transmitted=reflectedRadiance(offset(p,-surface.face),r.d,r.time,sun,900);
        lit+=transmitted*V(.503f,.694f,.678f)*((1.081f-.25f*dirt)*(1-pow5(1-nv)));
    }
    if(type==LitWindow) {
        // Parallax in an occupied room. Keep the shade against the window,
        // the ceiling strip and partitions a few metres behind the glass.
        float room=random01(surface.m);
        float inv=1.f/fmaxf(.22f,nv);
        float x=surface.u+1.36f*inv*dot(r.d,cross(up,surface.face));
        float y=surface.v+1.32f*inv*r.d.z;
        float soffit=smooth(.794f,.84f,y);
        float lamp=soffit*smooth(.089f,.024f,fabsf(fract(y*1.76f)-.56f))
                         *smooth(.42f,.3f,fabsf(fract(x*.64f)-.5f));
        float blind=smooth(1.109f-.664f*room,1.138f-.664f*room,surface.v);
        float wall=smooth(.095f,.014f,fabsf(fract(x*.38f)-.5f));
        float radiance=.091f+.119f*room+.228f*soffit+.489f*lamp-.079f*wall;
        radiance=mix(radiance,.124f+.009f*cosf(surface.v*171),blind);
        float desk=smooth(.033f,.291f,y+.13f*fbm(x*4.f,1.83f*y));
        lit+=m.color*radiance*(.347f+.653f*desk)*(.42f+.58f*nv);
        m.color=V(.024f,.038f,.049f);
    }
    if(type==SashGlass || type==StoreGlass || type==CurtainWall) {
        float phase=random01(surface.m);
        float u=surface.u,w=surface.v;
        float inv=1/fmaxf(.25f,nv);
        float depth=phase*1.13f+.671f;
        float x=u+depth*inv*dot(r.d,cross(up,surface.face));
        float y=w+r.d.z*inv*depth;
        float edge=fminf(fminf(u,1-u),fminf(w,1-w));
        float offWall=smooth(.21f,.012f,fminf(y,1-y));
        float curtain=smooth(.314f,.302f,fabsf(u-.5f)+.111f*(phase-.5f));
        float light=.81f+.173f*cosf(x*11.1f+phase*tau)+.16f*offWall;
        if(type==SashGlass && phase>.451f){
            float blind=smooth(.01f,.028f,w-(phase-.433f)*1.46f);
            float shade=.53f+.11f*sin(141.f*w)+.09f*cosf(21.f*u);
            m.color=mix(m.color,V(.22f,.207f,.186f)*shade,blind);
            m.color+=V(.044f,.036f,.028f)*curtain;
        }else if(type==StoreGlass) {
            float ceiling=smooth(.57f,.611f,y);
            float fixture=smooth(.082f,.031f,fabsf(fract(x*1.6f)-.5f))*
                          smooth(.043f,.013f,fabsf(fract(y*1.98f)-.327f));
            float clutter=fbm(x*4.738f,3.21f*y);
            m.color*=.321f+clutter;
            lit+=V(1.f,.74f,.43f)*(fixture*ceiling*.91f+.047f*clutter);
        }
        m.color*=light*(.58f+.42f*smooth(0,.056f,edge));
    }
    bool sunlit=(nl>0 || m.through>0) && open(nl>=0?base:offset(p,-surface.face),sun,r.time);
    if(sunlit) {
        float direct=sat(nl)+m.through*(sat(-nl)+.1f*sat(1-fabsf(nl)));
        V halfDir=unit(v+sun);
        V spec=microfacet(nv,sat(nl),sat(dot(n,halfDir)),sat(dot(v,halfDir)),m.roughness,m.reflectance);
        lit+=scene.solar*(direct*m.color+darker(spec,30));
    }
    V hemi=cosineSample(n,s.value(5),s.value(6));
    // Partially adapt to the light from the whole hemisphere. Preserve
    // warm reflections and the colour of the last direct sunlight.
    V adaptation=V(.163f,.154f,.185f)/scene.skyIrradiance;
    V irradiance=skyBounce(surface,hemi,r.time,sun,s)*mix(one,adaptation,.82f);
    if(p.z<quay+14.3f && h.t<39.f){
        // Nearby surfaces occlude the last diffuse bounce as well as the
        // direct sky. Tighten the contact shadow at soles, frames and sills.
        V direction=cosineSample(n,s.value(9),s.value(10));
        Hit occluder=trace({base,direction,r.time,0},.76f);
        if(occluder.prim!=invalid)
            irradiance*=1.f-.474f*smooth(.62f,.019f,occluder.t)*smooth(39.f,23.f,h.t);
    }
    irradiance+=interiorLight(p,n)+depotLight(p,n)+postalLight(p,n);
    if(type==TowerPlate || type==TowerWeb || type==Gusset || type==Fastener ||
       type==Caisson || type==Foundation || type==BridgePaint) {
        // Short-range occlusion in the recesses between the shafts and flange plates.
        V dir=cosineSample(n,s.value(10),s.value(9));
        bool visible=open(base,dir,r.time,1.91f);
        irradiance*=visible?1.f:.44f;
        float reflectedSun=sat(dot(n,V(scene.sun.x,scene.sun.y,-scene.sun.z)));
        float shallow=smooth(29.f,1.5f,p.z);
        irradiance+=scene.solar*(.041f*reflectedSun*shallow*visible);
    }
    if(type==Skin || type==Lip) {
        // Warm wrap from light diffused in the skin, particularly at the
        // thin turning edge of a backlit arm or cheek.
        float transmitted=(sunlit?.117f:.023f)*sat(.4f-nl)*(1.f-.81f*nv);
        lit+=m.color*V(1,.304f,.142f)*scene.solar*transmitted;
        irradiance+=V(.016f,.009f,.006f)*(.83f+.3f*n.z);
    }
    if(type==Fabric || type==Denim || type==Jersey || type==Hair){
        // Backlit fibres, strongest along the silhouette. Evaluate the
        // sheen separately from the much broader diffuse lobe.
        float rim=sqr(1-nv);
        float nap=type==Hair?.083f:type==Denim?.023f:.037f;
        float back=pow5(sat(.5f-.5f*dot(v,sun)));
        V sheen=V(nap)+m.color*(type==Hair?.39f:.208f);
        lit+=irradiance*sheen*rim;
        if(sunlit)lit+=scene.solar*sheen*(rim*(.176f+.83f*back));
    }
    V indirect=m.color*irradiance;
    if(m.shine>0) {
        float rough=sqr(m.roughness);
        float a=fminf(.995f,s.value(7));
        V normal=unit(n+disc(n,1,s.value(8))*(rough*sqrtf(a/(1-a))));
        V reflected=reflect(r.d,normal);
        if(dot(reflected,surface.face)>0) {
            V f=fresnel(m.reflectance,dot(v,normal));
            V sample=reflectedRadiance(base,reflected,r.time,sun,9000);
            if(rough<.068f) lit+=sample*f;
            else indirect+=sample*f;
        }
    } else {
        indirect+=irradiance*(m.reflectance+V((1-m.roughness)*.16f*pow5(1-nv)));
    }
    if(type==PerforatedAluminum){
        float openArea=.414f*smooth(.03f,.84f,nv);
        Ray through{offset(p,-surface.face),r.d,r.time,r.spread};
        lit=mix(lit,screenInterior(through),openArea);
        indirect*=1-openArea;
    }
    if(scene.mode==1) return {m.color,V{},h.t,encodeNormal(n)};
    if(scene.mode==2) return {n*.5f+V(.5f),V{},h.t,encodeNormal(n)};
    V fog=atmospheric({},r.o,r.d,h.t);
    V trans=atmospheric(one,r.o,r.d,h.t)-fog;
    // Keep high frequency pigment out of the irradiance smoother. Metallic
    // reflection samples need their own weight near very dark paint.
    V albedo=m.color+m.reflectance+V(.012f);
    return {lit*trans+fog,indirect*trans,h.t,encodeNormal(n),albedo};
}
