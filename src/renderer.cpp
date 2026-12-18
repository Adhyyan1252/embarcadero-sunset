#include "wharf.hpp"
#include "gpu.hpp"
#include <optix.h>
#include <optix_function_table_definition.h>
#include <optix_stubs.h>
#include <optix_stack_size.h>
#include <chrono>
#include <fstream>
#include <filesystem>
#include <future>
#include <sstream>
#include <omp.h>
#include <string_view>

namespace {
double now(){
    using namespace std::chrono;
    return duration<double>(steady_clock::now().time_since_epoch()).count();
}
char logBuffer[16384];
size_t logSize;
void check(OptixResult result,const char *cmd){
    if(result!=OPTIX_SUCCESS){
        fprintf(stderr,"%s: %s\n%s\n",cmd,optixGetErrorString(result),logBuffer);
        throw std::runtime_error("OptiX error");
    }
}
#define OX(expr) check((expr),#expr)
#define LOG logBuffer, (logSize=sizeof(logBuffer), &logSize)
struct alignas(OPTIX_SBT_RECORD_ALIGNMENT) Record { char header[OPTIX_SBT_RECORD_HEADER_SIZE]; };
struct Group {
    Buffer vertices,triangles,endPoints,accel;
    OptixTraversableHandle handle=0;
};
struct Renderer {
    OptixDeviceContext context=nullptr;
    OptixPipeline pipe=nullptr;
    OptixShaderBindingTable table{};
    OptixModule module=nullptr;
    array<OptixProgramGroup,3> groups{};
    CUcontext cuda;
    Buffer records,scratch,instances,models,tlas,pixels,params;
    vector<Group> staticMeshes;
    vector<PalmSpray> palms;
    U farShore=invalid;
    Group actors;
    vector<OptixInstance> transforms;
    vector<Instance> description;
    CUstream stream=nullptr;

    Renderer() {
        CU(cuInit(0));
        CUdevice device;
        CU(cuDeviceGet(&device,0));
        CU(cuDevicePrimaryCtxRetain(&cuda,device));
        CU(cuCtxSetCurrent(cuda));
        char name[128];
        CU(cuDeviceGetName(name,sizeof(name),device));
        printf("Rendering on %s using OptiX %d\n",name,OPTIX_VERSION);
        OX(optixInit());
        OptixDeviceContextOptions options{};
        options.logCallbackLevel=2;
        options.logCallbackFunction=[](unsigned level,const char *tag,const char *msg,void*){
            fprintf(stderr,"OptiX %u %s: %s\n",level,tag,msg);
        };
        OX(optixDeviceContextCreate(cuda,&options,&context));
        loadShaders();
    }
    ~Renderer(){
        optixPipelineDestroy(pipe);
        for(auto g:groups) optixProgramGroupDestroy(g);
        optixModuleDestroy(module);
        optixDeviceContextDestroy(context);
    }

    void loadShaders(){
        std::ifstream file("ray.ptx");
        if(!file) throw std::runtime_error("Missing shader");
        std::stringstream ss;
        ss<<file.rdbuf();
        string source=ss.str();
        OptixPipelineCompileOptions p{};
        p.usesMotionBlur=1;
        p.traversableGraphFlags=OPTIX_TRAVERSABLE_GRAPH_FLAG_ALLOW_SINGLE_LEVEL_INSTANCING;
        p.numPayloadValues=5;
        p.numAttributeValues=2;
        p.pipelineLaunchParamsVariableName="scene";
        p.usesPrimitiveTypeFlags=OPTIX_PRIMITIVE_TYPE_FLAGS_TRIANGLE;
        OptixModuleCompileOptions m{};
        m.optLevel=OPTIX_COMPILE_OPTIMIZATION_LEVEL_3;
        m.debugLevel=OPTIX_COMPILE_DEBUG_LEVEL_NONE;
        OX(optixModuleCreate(context,&m,&p,source.c_str(),source.size(),LOG,&module));
        OptixProgramGroupDesc desc[3]{};
        desc[0].kind=OPTIX_PROGRAM_GROUP_KIND_RAYGEN;
        desc[0].raygen.module=module;
        desc[0].raygen.entryFunctionName="__raygen__shoot";
        desc[1].kind=OPTIX_PROGRAM_GROUP_KIND_MISS;
        desc[1].miss.module=module;
        desc[1].miss.entryFunctionName="__miss__air";
        desc[2].kind=OPTIX_PROGRAM_GROUP_KIND_HITGROUP;
        desc[2].hitgroup.moduleCH=module;
        desc[2].hitgroup.entryFunctionNameCH="__closesthit__mesh";
        OptixProgramGroupOptions pg{};
        OX(optixProgramGroupCreate(context,desc,3,&pg,LOG,groups.data()));
        OptixPipelineLinkOptions link{};
        link.maxTraceDepth=1;
        OX(optixPipelineCreate(context,&p,&link,groups.data(),groups.size(),LOG,&pipe));
        Record record[3]{};
        OptixStackSizes stack{};
        for(int i=0;i<3;i++){
            OX(optixUtilAccumulateStackSizes(groups[i],&stack,pipe));
            OX(optixSbtRecordPackHeader(groups[i],record+i));
        }
        unsigned trav,state,continuation;
        OX(optixUtilComputeStackSizes(&stack,1,0,0,&trav,&state,&continuation));
        OX(optixPipelineSetStackSize(pipe,trav,state,continuation,2));
        records.send(record,sizeof(record));
        table.raygenRecord=records.data;
        table.missRecordBase=records.data+sizeof(Record);
        table.hitgroupRecordBase=records.data+2*sizeof(Record);
        table.hitgroupRecordStrideInBytes=table.missRecordStrideInBytes=sizeof(Record);
        table.hitgroupRecordCount=table.missRecordCount=1;
    }

    Handle build(const OptixBuildInput &in,Buffer &buffer,bool motion,bool fast){
        OptixAccelBuildOptions options{};
        options.buildFlags=fast?OPTIX_BUILD_FLAG_PREFER_FAST_BUILD:OPTIX_BUILD_FLAG_PREFER_FAST_TRACE;
        if(motion) {
            options.motionOptions.numKeys=2;
            options.motionOptions.timeBegin=0;
            options.motionOptions.timeEnd=1;
        }
        options.operation=OPTIX_BUILD_OPERATION_BUILD;
        OptixAccelBufferSizes sizes;
        OX(optixAccelComputeMemoryUsage(context,&options,&in,1,&sizes));
        buffer.reserve(sizes.outputSizeInBytes);
        scratch.reserve(sizes.tempSizeInBytes);
        OptixTraversableHandle handle;
        OX(optixAccelBuild(context,stream,&options,&in,1,scratch.data,sizes.tempSizeInBytes,
                           buffer.data,sizes.outputSizeInBytes,&handle,nullptr,0));
        return handle;
    }
    void upload(Group &g,const Mesh &mesh,const Mesh *end=nullptr){
        if(mesh.f.empty()){ g.handle=0; return; }
        g.vertices.send(mesh.v);
        g.triangles.send(mesh.f);
        if(end) {
            if(end->v.size()!=mesh.v.size() || end->f.size()!=mesh.f.size()){
                fprintf(stderr,"Motion mismatch %zu/%zu vertices, %zu/%zu triangles\n",
                        mesh.v.size(),end->v.size(),mesh.f.size(),end->f.size());
                throw std::runtime_error("Motion geometry must preserve vertex numbering");
            }
            g.endPoints.send(end->v);
        }
        CUdeviceptr positions[]={g.vertices.data,g.endPoints.data};
        U flag=OPTIX_GEOMETRY_FLAG_DISABLE_ANYHIT;
        OptixBuildInput in{};
        in.type=OPTIX_BUILD_INPUT_TYPE_TRIANGLES;
        auto &tri=in.triangleArray;
        tri.vertexBuffers=positions;
        tri.numVertices=mesh.v.size();
        tri.vertexFormat=OPTIX_VERTEX_FORMAT_FLOAT3;
        tri.vertexStrideInBytes=sizeof(Vertex);
        tri.numIndexTriplets=mesh.f.size();
        tri.indexBuffer=g.triangles.data;
        tri.indexFormat=OPTIX_INDICES_FORMAT_UNSIGNED_INT3;
        tri.indexStrideInBytes=sizeof(Face);
        tri.flags=&flag;
        tri.numSbtRecords=1;
        g.handle=build(in,g.accel,end,end);
    }
    void place(const Group &group,Frame f){
        if(!group.handle) return;
        OptixInstance item{};
        const float values[]={f.x.x,f.y.x,f.z.x,f.p.x,
                              f.x.y,f.y.y,f.z.y,f.p.y,
                              f.x.z,f.y.z,f.z.z,f.p.z};
        std::copy(values,values+12,item.transform);
        item.instanceId=description.size();
        item.visibilityMask=255;
        item.traversableHandle=group.handle;
        transforms.push_back(item);
        description.push_back({group.vertices.as<Vertex>(),group.endPoints.as<Vertex>(),
                               group.triangles.as<Face>(),f});
    }
    void scenery(World &world){
        farShore=world.farShore;
        palms=std::move(world.palms);
        staticMeshes.resize(world.parts.size());
        size_t polys=0;
        for(auto &[i,f]:world.items) polys+=world.parts[i].f.size();
        for(auto &spray:palms)polys+=world.parts[spray.mesh].f.size();
        size_t unique=0;
        for(size_t i=0;i<staticMeshes.size();i++){
            auto &mesh=world.parts[i];
            upload(staticMeshes[i],mesh);
            unique+=mesh.f.size();
            mesh=Mesh{};
        }
        for(auto &[i,f]:world.items) place(staticMeshes[i],f);
        CU(cuCtxSynchronize());
        scratch.reset();
        size_t available,total;
        CU(cuMemGetInfo(&available,&total));
        printf("%zu instances, %zu triangles (%zu unique). %.1f GB free\n",description.size(),polys,unique,available/1e9);
    }
    void setFrame(Params &p,const Mesh &a,const Mesh &b){
        auto nStatic=description.size();
        for(const auto &spray:palms)place(staticMeshes[spray.mesh],spray.pose(wharf::firstSecond+p.elapsed));
        if(farShore!=invalid) place(staticMeshes[farShore],Frame(p.bayOrigin));
        upload(actors,a,&b);
        place(actors,Frame{});
        instances.send(transforms);
        models.send(description);
        OptixBuildInput input{};
        input.type=OPTIX_BUILD_INPUT_TYPE_INSTANCES;
        input.instanceArray.instances=instances.data;
        input.instanceArray.numInstances=transforms.size();
        p.root=build(input,tlas,false,true);
        p.models=models.as<Instance>();
        transforms.resize(nStatic);
        description.resize(nStatic);
        pixels.reserve(p.width*p.height*sizeof(Pixel));
        p.pixels=pixels.as<Pixel>();
        CU(cuCtxSynchronize());
    }
    vector<Pixel> shoot(Params &p){
        for(int i=0;i<(p.adapt?2:1);i++){
            p.pass=i;
            params.send(&p,sizeof(p));
            OX(optixLaunch(pipe,stream,params.data,sizeof(p),&table,p.width,p.height,1));
        }
        vector<Pixel> data(p.width*p.height);
        CU(cuMemcpyDtoH(data.data(),pixels.data,data.size()*sizeof(Pixel)));
        return data;
    }
};

// The host buffers can be reused as soon as setFrame has uploaded the
// geometry and completed the acceleration structures for both shutter keys.
struct Motion {
    Mesh a,b;
    std::future<Params> ready;

    void prepare(Params p, int frame, float fps) {
        ready=std::async(std::launch::async,[this,p,frame,period=1.f/fps]() mutable {
            p.frame=frame;
            p.elapsed=frame*period;
            p.t=wharf::sceneTime(p.elapsed);
            // At speed, keep a 165-degree shutter on the 208-degree preset.
            // A shorter exposure makes nearby trees and posts strobe.
            float distance=length(cameraPath(p.elapsed+.035f)-cameraPath(p.elapsed-.035f));
            p.shutter*=1-.205f*smooth(.3f,4.62f,distance);
            float half=p.shutter*.5f;
            p.bayOrigin=bayOffset(p.t);
            p.open=camera(p.elapsed-half);
            p.close=camera(p.elapsed+half);
            p.open.pos+=p.bayOrigin;
            p.close.pos+=p.bayOrigin;
            a.clear();
            b.clear();
            auto closeShutter=std::async(std::launch::async,[this,end=p,half]() mutable {
                animate(b,end,end.elapsed+half);
            });
            animate(a,p,p.elapsed-half);
            closeShutter.get();
            return p;
        });
    }
};
}

int main(int argc,char **argv){
    if(argc<6){
        fprintf(stderr,"usage: walk <directory> <first-frame> <last-frame> <width> <samples> [step]\n");
        return 1;
    }
    setvbuf(stdout,nullptr,_IOLBF,0);
    auto begin=now();
    string folder=argv[1];
    std::filesystem::create_directories(folder);
    int first=atoi(argv[2]),last=atoi(argv[3]),step=(argc>6?atoi(argv[6]):1);
    Params p{};
    p.width=atoi(argv[4]); p.height=p.width*9/16;
    p.spp=atoi(argv[5]);
    p.adapt=setting("ADAPT",0);
    p.mode=setting("MODE",0);
    float fps=setting("FPS",60);
    p.shutter=setting("ANGLE",190)/(360*fps);
    auto sets=std::async(std::launch::async,[]{
        World w;
        staticSet(w);
        return w;
    });
    Renderer r;
    sunLight(p);
    skyTexture(p);
    World world=sets.get();
    r.scenery(world);
    printf("Setup %.2fs\n",now()-begin);
    vector<std::pair<int,string>> frames;
    vector<int> indices;
    if(auto list=getenv("FRAMES")){
        std::istringstream in(list);
        string id;
        while(std::getline(in,id,','))indices.push_back(std::stoi(id));
    }else{
        for(int frame=first;frame<=last;frame+=step)indices.push_back(frame);
    }
    for(int frame:indices){
        char name[80];
        snprintf(name,sizeof(name),"/%05d.%s",frame,getenv("RAW")?"rgb":"png");
        string path=folder+name;
        if(getenv("SKIP") && std::filesystem::exists(path)) continue;
        frames.emplace_back(frame,path);
    }
    std::future<void> writer;
    Motion motion;
    if(!frames.empty()) motion.prepare(p,frames.front().first,fps);
    for(size_t i=0;i<frames.size();i++){
        double start=now();
        Params current=motion.ready.get();
        ocean(current);
        r.setFrame(current,motion.a,motion.b);
        size_t moving=motion.a.f.size();
        double built=now();
        if(i+1<frames.size()) motion.prepare(p,frames[i+1].first,fps);
        auto image=r.shoot(current);
        double rendered=now();
        if(writer.valid()) writer.get();
        writer=std::async(std::launch::async,[current,path=frames[i].second,data=std::move(image)]{
            saveFrame(data,current,path);
        });
        printf("%05d %8zu moving | build %.3fs | render %.3fs | elapsed %.3fs\n",current.frame,moving,
               built-start,rendered-built,now()-start);
    }
    if(writer.valid()) writer.get();
    printf("Finished in %.2fs\n",now()-begin);
}
