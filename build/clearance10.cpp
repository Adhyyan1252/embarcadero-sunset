// Check the walkway swept by the lens and by foreground pedestrians.
// Intersect vertical and sloping surfaces with a chest-height slice of the walk.
#include "population.cpp"
#include <map>
#include <tuple>
struct Report {
    float dist=3;
    float t=0;
    U mat=0,part=0;
    V p{},hit{};
    float depth=0;
    void print(U id) const {
        Frame ref=t<79?creek::king():creek::third(t>88?148.2f:0);
        V q=hit-ref.p;
        printf("%u %.3f %.3f at %.3f %.3f fixture %.3f %.3f (%.3f,%.3f) %d %08x depth %.3f\n",
          id,t,dist,p.x,p.y,hit.x,hit.y,dot(q,ref.x),dot(q,ref.y)+(t>88?148.2f:0),part,mat,depth);
    }
};
struct Probe {
    V p;
    float t,depth;
    Report *report;
};
constexpr int side=2850;
constexpr float step=2.f;
vector<Probe> buckets[side][side];
int index(float x){return std::clamp(int((x+2800.f)/step),0,side-1);}
void add(V p,float t,float depth,Report &r,float pad) {
    for(int i=index(p.x-pad);i<=index(p.x+pad);i++)
        for(int j=index(p.y-pad);j<=index(p.y+pad);j++)
            buckets[i][j].push_back({p,t,depth,&r});
}
void segment(V a,V b,Mat m,U part){
    if(min(a.x,b.x)>120 || min(a.y,b.y)>2750 || max(a.x,b.x)<-2790 || max(a.y,b.y)<-836) return;
    V d=b-a;
    float norm=1/max(1.e-12f,length2(d));
    for(int i=index(min(a.x,b.x));i<=index(max(a.x,b.x));i++){
        for(int j=index(min(a.y,b.y));j<=index(max(a.y,b.y));j++){
            for(auto &pt:buckets[i][j]){
                float ground=pt.p.z-(pt.depth==0?1.646f:0);
                if(a.z-ground<.27f||a.z-ground>1.84f)continue;
                V q=a+d*sat(dot(pt.p-a,d)*norm);
                float s=(pt.p.x-q.x)*(pt.p.x-q.x)+(pt.p.y-q.y)*(pt.p.y-q.y);
                if(s<pt.report->dist*pt.report->dist)
                   *pt.report={sqrtf(s),pt.t,m,part,pt.p,q,pt.depth};
            }
        }
    }
}
void inspect(const Mesh &mesh,const Frame &f,U id) {
    if(f.p.y>3000 || f.p.x>220)return;
    for(const auto &tri:mesh.f){
        if((tri.m>>24)==GrassTip||(tri.m>>24)==MownGrass)continue;
        V a=f.point(mesh.v[tri.a].pos),b=f.point(mesh.v[tri.b].pos),c=f.point(mesh.v[tri.c].pos);
        float lo=min({a.z,b.z,c.z}),hi=max({a.z,b.z,c.z});
        if(hi<quay+.39f || lo>quay+5.69f || lo==hi)continue;
        if(min({a.y,b.y,c.y})>2750||max({a.y,b.y,c.y})<-843)continue;
        for(float z:{quay+.47f,quay+1.18f,quay+1.655f,quay+2.08f,quay+3.3f,quay+4.5f,quay+5.32f}){
            if(z<lo || z>=hi)continue;
            V ends[2]; int k=0;
            auto hit=[&](V x,V y){
                if((x.z>z)!=(y.z>z))ends[k++]=mix(x,y,(z-x.z)/(y.z-x.z));
            };
            hit(a,b);hit(b,c);hit(c,a);
            if(k==2)segment(ends[0],ends[1],tri.m,id);
        }
    }
}
int main(){
    World world;staticSet(world);
    Report shots[wharf::seconds*2];
    std::map<U,Report> actors;
    auto cast=residents();
    for(int i=0;i<wharf::seconds*60;i++){
        float t=i/60.f;
        auto cam=camera(t);
        add(cam.pos,t,0,shots[i/30],1.35f);
        if(i%2)continue;
        for(auto &actor:cast) {
            float performance=t+actor.timeOffset;
            V p=actor.location(performance).p;
            V delta=p+up-cam.pos;
            float depth=dot(cam.forward,delta);
            if(length(delta)>64 || depth<-.28f || abs(dot(unit(cam.right),delta))>depth*length(cam.right)*1.08f+.47f)continue;
            if(!actor.onRoute(performance,p))continue;
            add(p,t,depth,actors[actor.style.id],.56f);
        }
    }
    for(auto &[id,f]:world.items)inspect(world.parts[id],f,id);
    for(auto &shot:shots)if(shot.dist<1.149f)shot.print(0);
    for(auto &[id,person]:actors)if(person.dist<.42f)person.print(id);
}
