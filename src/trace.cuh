#pragma once
struct Ray {
    V o,d;
    float time, spread;
};
struct Hit {
    U prim,id;
    float t,u,v;
};
struct Surface {
    V p,n,face;
    Mat m;
    float u,v;
};

INLINE float3 f3(V p){ return make_float3(p.x,p.y,p.z); }
INLINE V vec(float4 p){ return V(p.x,p.y,p.z); }
extern "C" __global__ void __closesthit__mesh() {
    float2 uv=optixGetTriangleBarycentrics();
    optixSetPayload_0(optixGetPrimitiveIndex());
    optixSetPayload_1(optixGetInstanceId());
    optixSetPayload_2(__float_as_uint(optixGetRayTmax()));
    optixSetPayload_3(__float_as_uint(uv.x));
    optixSetPayload_4(__float_as_uint(uv.y));
}
extern "C" __global__ void __miss__air() {
    optixSetPayload_0(invalid);
}
INLINE Hit trace(Ray r,float limit) {
    U prim=invalid,id=0,t=__float_as_uint(limit),u=0,v=0;
    optixTrace(scene.root,f3(r.o),f3(r.d),.000015f,limit,r.time,255,OPTIX_RAY_FLAG_DISABLE_ANYHIT,
               0,1,0,prim,id,t,u,v);
    return {prim,id,__uint_as_float(t),__uint_as_float(u),__uint_as_float(v)};
}
INLINE bool open(V pos,V dir,float time,float limit=4500){
    U state=0;
    optixTrace(scene.root,f3(pos),f3(dir),.000025f,limit,time,255,
               OPTIX_RAY_FLAG_TERMINATE_ON_FIRST_HIT|OPTIX_RAY_FLAG_DISABLE_ANYHIT|OPTIX_RAY_FLAG_DISABLE_CLOSESTHIT,
               0,1,0,state);
    return state==invalid;
}
INLINE V offset(V p,V n){
    float error=largest(V(fabsf(p.x),fabsf(p.y),fabsf(p.z)))*.00000056f+.000085f;
    return p+n*error;
}
INLINE V convertNormal(Frame t,V n){
    return unit(t.x*(n.x/dot(t.x,t.x))+t.y*(n.y/dot(t.y,t.y))+t.z*(n.z/dot(t.z,t.z)));
}
INLINE Surface intersect(Ray r,Hit h) {
    const Instance &model=scene.models[h.id];
    auto f=model.faces[h.prim];
    auto a=model.verts[f.a],b=model.verts[f.b],c=model.verts[f.c];
    V e0=b.pos-a.pos,e1=c.pos-a.pos;
    if(model.moving) {
        auto a1=model.moving[f.a].pos;
        e0=mix(e0,model.moving[f.b].pos-a1,r.time);
        e1=mix(e1,model.moving[f.c].pos-a1,r.time);
    }
    V g=unit(cross(model.world.dir(e0),model.world.dir(e1)));
    if(dot(g,r.d)>0) g=-g;
    float w=1-h.u-h.v;
    V n=g;
    if(a.normal && b.normal && c.normal) {
        V sn=normalOf(a.normal)*w+normalOf(b.normal)*h.u+normalOf(c.normal)*h.v;
        n=convertNormal(model.world,sn);
        if(dot(n,g)<0) n=-n;
        n=unit(n-r.d*fmaxf(0.f,dot(n,r.d)+.0001f));
    }
    return {r.o+r.d*h.t,n,g,f.m,a.u*w+b.u*h.u+c.u*h.v,a.v*w+b.v*h.u+c.v*h.v};
}

INLINE V disc(V axis,float x,float y) {
    V a=perpendicular(axis),b=cross(axis,a);
    return sqrtf(x)*(cosf(y*tau)*a+sinf(y*tau)*b);
}
INLINE V cosineSample(V n,float x,float y){
    return sqrtf(1-x)*n+disc(n,x,y);
}
struct Sampler {
    U seed,index;
    INLINE float value(U dim) const {
        // Sobol direction numbers (Joe & Kuo, D(6)), stored low bit first.
        // Adjacent pairs cover pixel, sun, diffuse, reflection, contact,
        // second diffuse and lens samples. Time has its own dimension.
        constexpr U directions[15][10]={
            {  1,   2,   4,   8,  16,  32,  64, 128, 256, 512},
            {  1,   3,   5,  15,  17,  51,  85, 255, 257, 771},
            {  1,   3,   6,   9,  23,  58, 113, 163, 278, 825},
            {  1,   2,   4,  12,  26,  53, 105, 212, 299, 656},
            {  1,   3,   4,  11,  27,  35,  98, 161, 421, 878},
            {  1,   3,   4,  10,  31,  46,  69, 201, 283, 676},
            {  1,   2,   4,  13,  31,  59,  94, 185, 346, 1012},
            {  1,   2,   5,   8,  16,  54, 121, 196, 490, 949},
            {  1,   3,   6,   9,  28,  35,  66, 197, 399, 597},
            {  1,   2,   6,  12,  19,  36, 106, 223, 263, 526},
            {  1,   2,   5,  10,  17,  36,  72, 180, 366, 633},
            {  1,   2,   7,  13,  25,  41,  81, 218, 460, 923},
            {  1,   2,   4,  15,  21,  42,  89, 185, 376, 826},
            {  1,   3,   5,  11,  26,  41, 124, 199, 381, 964},
            {  1,   2,   5,  10,  20,  43,  86, 142, 284, 538},
        };
        U bits=0;
        #pragma unroll
        for(int i=0;i<10;i++) if(index & (1u<<i)) bits^=directions[dim][i];

        // Nested digit permutations preserve stratification in every
        // power-of-two prefix. Give each block of 1024 its own scramble.
        U scramble=hash32(seed+dim*0x827ab53fu+(index>>10)*0xdd8bef2du);
        bits+=scramble;
        bits*=0x68bc21ebu;
        bits^=bits*0x53a22864u;
        bits^=bits*0x9e3779b8u;
        return unorm(__brev(bits));
    }
};
INLINE float noise(float x,float y){
    int i=__float2int_rd(x),j=__float2int_rd(y);
    U h=U(i)*0x1f1f1f1fu+U(j)*0x9e3779b9u;
    float u=smooth(0,1,x-i),v=smooth(0,1,y-j);
    return mix(mix(random01(h),random01(h+0x1f1f1f1fu),u),
               mix(random01(h+0x9e3779b9u),random01(h+0xbd5698d8u),u),v);
}
INLINE float noise(V p) {
    int z=__float2int_rd(p.z);
    float x=p.x+43*z,y=p.y-173*z;
    return mix(noise(x,y),noise(x+43,y-173),smooth(0,1,p.z-z));
}
INLINE float fbm(float x,float y){
    return noise(x,y)*.54f+noise(1.73f*x+y,1.73f*y-x)*.26f+
           noise(2.17f*x-3.3f*y,3.3f*x+2.17f*y)*.136f+noise(7.9f*x,7.9f*y)*.064f;
}
INLINE V sky(V d) {
    // Keep the solar aureole fixed over the skyline as clouds drift.
    float drift=(scene.elapsed-29.f)*smooth(.026f,.196f,d.z);
    d=unit(d-V(.00076f,.00023f,0)*drift*sat(d.z));
    float u=atan2f(d.x,d.y)/tau;
    return vec(tex2D<float4>(scene.sky,u,fmaxf(0,d.z)));
}
INLINE V atmospheric(V c,V p,V dir,float distance) {
    float elev=fmaxf(0,dir.z*distance+p.z);
    float depth=distance*scene.haze/(1+elev*.00089f);
    // Clear air over the channel gives way to the haze over the East Bay.
    float channel=smooth(5100.f,620.f,distance)*smooth(195.f,51.f,elev);
    V extinction=V(.131f,.145f,.168f)*(.001f*depth*(1-.49f*channel));
    float mu=sat(dot(dir,scene.sun));
    V light=V(.184f,.126f,.185f)+V(.217f,.056f,.037f)*pow5(mu)
        +V(.623f,.236f,.081f)*pow5(pow5(mu));
    return mix(light,c,vexp(-extinction));
}
