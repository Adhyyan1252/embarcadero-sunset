#pragma once

INLINE float4 band(int index,V p) {
    OceanMap map=scene.water[index];
    p-=scene.bayOrigin;
    return tex2D<float4>(map.field,p.x/map.size,p.y/map.size);
}
INLINE float seaDistance(Ray r) {
    if(r.d.z>=-.00002f) return 1e6f;
    float flat=r.o.z/(-r.d.z);
    float t=flat;
    // Near the eye the apparent position of the waves changes with elevation.
    float vis=smooth(.029f,.24f,-r.d.z);
    for(int j=0;j<4;j++) {
        V p=r.o+r.d*t;
        auto a=band(0,p),b=band(1,p);
        float h=vis*(a.x+b.x+band(2,p).x);
        float slope=r.d.x*(a.y+b.y)+r.d.y*(a.z+b.z);
        float denom=fmaxf(-r.d.z*.82f,-r.d.z+slope*vis);
        t+=.85f*(p.z-h)/denom;
    }
    return t;
}
INLINE float wake(V p,V &slope,float &height,float t,float near) {
    float foam=0;
    for(int i=0;i<scene.shipCount;i++) {
        Vessel boat=scene.boats[i];
        V rel=p-boat.pos;
        float u=-dot(rel,boat.axis),v=dot(rel,cross(boat.axis,up));
        float len=boat.length,w=boat.width;
        float distance=u+.45f*len;
        if(distance<0 || distance>len*16 || fabsf(v)>distance*.59f+w*2) continue;
        float aft=u-.44f*len;
        float fade=smooth(len*16,0,distance);
        float y=fabsf(v)-w*.37f;
        if(w<1.f){
            // A kayak displaces water at the bow and leaves a thin,
            // unbroken V of ripples with no propeller wash.
            float crest=y-distance*.233f+.025f*sinf(t*2+distance);
            float envelope=expf(-sqr(crest/(.211f+.013f*distance))-.115f*distance);
            float ripple=envelope*boat.speed*smooth(.02f,.77f,distance);
            V normal=cross(boat.axis,up)*copysignf(1.f,v)+boat.axis*.233f;
            slope+=normal*(.076f*ripple*cosf(crest*19));
            foam+=.182f*ripple*expf(-sqr(crest/.066f));
            continue;
        }
        V space=p-scene.bayOrigin;
        float j=noise(space.x*.82f+t*.11f,space.y*.82f);
        float breakage=fbm(3*space.x-t*.23f,3*space.y+t*.07f);
        float turbulence=fbm(space.x*.24f+t*.19f,space.y*.32f+t*.37f);
        float delta=y-distance*.32f+(1.82f+j+.015f*distance)*(turbulence-.5f);
        float amount=sat(boat.speed*.12f);
        float angle=delta*(2.35f+.8f/(1+.14f*distance))+.3f*j;
        float packet=expf(-sqr((delta-.1f)/(1.2f+distance*.055f)))*amount;
        float amp=fade*packet*smooth(.0f,.5f*w,distance);
        float wave=cosf(angle)*amp;
        float spread=w*.222f+.056f*distance;
        float broken=y+spread*(.64f*(turbulence-.5f)+.43f*(j-.51f));
        float propWash=expf(-sqr(broken/spread))*smooth(-1.8f,2.1f,aft)*expf(-.014f*aft);
        V normal=cross(boat.axis,up)*copysignf(1.f,v)+boat.axis*.327f;
        float eddy=propWash*(.94f*breakage+.32f*j+.85f*turbulence);
        slope+=normal*(wave*.31f+eddy*.12f);
        slope+=boat.axis*((j-.42f)*eddy*.33f);
        height+=sinf(angle)*amp*.19f;
        float spray=smooth(.49f,.94f,.71f*sinf(angle)*packet+.43f*j+.43f*breakage);
        float tail=propWash*sat(-.18f+j*1.54f+breakage*2.21f-1.87f*turbulence);
        float holes=smooth(.27f,.68f,breakage+.31f*j-.23f*turbulence);
        foam+=fade*(spray*smooth(-.17f,.38f,distance)*amount+
                    (eddy*.94f+tail)*(.577f+.63f*holes)+amp*.095f);
    }
    return sat(foam);
}
INLINE Contribution seawater(Ray r,float t,V sun,const Sampler &s) {
    V p=r.o+r.d*t;
    float width=t*r.spread;
    float time=140.f+scene.elapsed+(r.time-.5f)*scene.shutter;
    auto a=band(0,p);
    V q=p+V(a.y,a.z,0)*.48f;
    auto b=band(1,q);
    auto c=band(2,q+.075f*V(b.y,b.z,0));
    auto d=band(3,p+V(c.y,c.z,0)*.017f);
    V site=p-scene.bayOrigin;
    float swell=fbm(site.x*.036f-time*.051f,site.y*.019f+time*.023f);
    float wind=.29f+.87f*noise(site.x*.093f+time*.112f,site.y*.054f-time*.083f)+.19f*noise(site.x*1.3f,site.y*.41f)+.47f*swell;
    float w1=smooth(.79f,.077f,width),w2=smooth(.25f,.023f,width),w3=smooth(.064f,.005f,width);
    V slope=V(a.y,a.z,0)+w1*V(b.y,b.z,0)*(.71f+.47f*swell)+wind*(w2*V(c.y,c.z,0)+w3*V(d.y,d.z,0));
    // McCovey Cove is in the lee of the bridge and buildings. Reduce the
    // long swells here so reflections of the shoreline survive the ripples.
    float shelter=smooth(-665.f,-749.f,p.y)*smooth(142.f,-41.f,p.x);
    slope*=1.f-.635f*shelter;
    float h=0;
    float wash=wake(p,slope,h,time,width);
    float ridge=a.w+b.w+c.w*.45f;
    float whitecaps=smooth(.092f,.267f,ridge)*.442f;
    float foam=sat(wash+whitecaps*(1.f-.977f*shelter));
    V v=-r.d;
    // At grazing angles the forward slopes are screened by neighbouring
    // crests. Narrow the visible slope range along the viewing direction.
    float grazing=smooth(.128f,.009f,v.z);
    V across=V(v.x,v.y,0);
    slope-=across*(.62f*grazing*dot(slope,across));
    V n=unit(up-slope);
    float nv=dot(n,v);
    // Mask the backs of small waves behind the leading facets at grazing angles.
    float minCosine=.027f-.021f*grazing;
    if(nv<minCosine){
        n=unit(n+v*(minCosine-nv)*1.72f);
        nv=dot(n,v);
    }
    V reflected=reflect(r.d,n);
    reflected.z=fabsf(reflected.z);
    float m2=.000108f+.0051f*(1-w3*w3)+.0081f*(1-w2*w2)+.011f*(1-w1*w1);
    m2*=(1.f-.872f*shelter)*(1.f-.91f*grazing);
    V blur=disc(reflected,s.value(7),s.value(8))*sqrtf(m2);
    reflected=unit(reflected+blur*V(.39f,.39f,1.46f));
    reflected.z=fabsf(reflected.z);
    float fres=.02037f+.97963f*pow5(1-sat(nv));
    float mask=1/(1+.5f*(sqrtf(1+.37f*m2/fmaxf(nv*nv,1e-6f))-1));
    fres*=mask;
    V reflection=reflectedRadiance(p+up*.015f,reflected,r.time,sun,14000);
    bool lit=open(p+up*.012f,sun,r.time,2100);
    float nl=sat(dot(n,sun));
    float turbidity=noise(site.x*.063f,site.y*.081f);
    V water=mix(V(.013f,.057f,.067f),V(.035f,.107f,.093f),turbidity);
    water*=mix(V(1.f),V(.683f,.722f,.749f),shelter)*(.71f+.53f*swell);
    V volume=water*(.129f+(lit?1.11f*nl:.0f)+.34f*sat(h+a.x*2+b.x*3));
    V glint;
    if(lit && nl>0) {
        V halfVector=unit(sun+v);
        float nh=sat(dot(n,halfVector));
        float nh2=fmaxf(.001f,nh*nh);
        float D=expf((nh2-1)/(nh2*m2))/(nh2*nh2*m2);
        float f=.02037f+.97963f*pow5(1-dot(halfVector,v));
        float spec=f*D*.25f*mask/fmaxf(nv,.001f);
        glint=scene.solar*fminf(28.f,spec);
        // Capillary ripples and the curved sunlit edges of breaking crests.
        // Keep the highlights attached to the moving wave field.
        float curl=wind*ridge+1.48f*d.w+.039f*(wind-.98f);
        float streak=smooth(.139f,.238f,curl)*smooth(.24f,.061f,width);
        float glitter=streak*(.38f+2.71f*sat(dot(r.d,sun)))*nl;
        glint+=scene.solar*glitter*(1.f-.916f*shelter);
        // A bank of small, steep facets sits on the windward face of a crest.
        // The tilted wave packet reflects the bright horizon in short broken
        // arcs. Tie these highlights to the moving waves rather than pixels.
        float steep=dot(slope,slope);
        float edge=smooth(.025f,.073f,wind*(a.w+.88f*b.w+.43f*c.w));
        float facets=smooth(.003f,.045f,steep)*smooth(.147f,.036f,width);
        float flash=smooth(.016f,.048f,c.w+.51f*d.w+.29f*ridge);
        float ribbon=smooth(.083f,.021f,fabsf(nv-.093f));
        float toward=smooth(-.81f,.59f,dot(r.d,sun));
        float gust=.34f+.66f*smooth(.82f,1.30f,wind);
        float strength=(.57f+.63f*toward)*gust*(1.f-.76f*shelter);
        glint+=V(3.14f,1.42f,1.271f)*edge*facets*flash*ribbon*strength;
    }
    V color=mix(volume,reflection,fres)+glint;
    color=mix(color,V(.74f,.804f,.821f)*(scene.skyIrradiance+scene.solar*(lit?nl:0)),foam);
    if(scene.mode==2) color=n*.5f+V(.5f);
    return {atmospheric(color,r.o,r.d,t),V{},t,0};
}
