#include "wharf.hpp"

namespace {
// The two lines at O'Doul Gate use the same condensed slab capitals.
// Dimensions here are in units of one O. The straight and curved
// portions of a stroke share the same channel section.
struct Bend {
    float x, z, radius=0;
};

float advance(char c) {
    switch(c){
    case 'M':return 1.23f;
    case 'I':return .51f;
    case 'A':case 'K':case 'R':return 1.096f;
    case 'E':case 'F':case 'L':return .918f;
    case 'H':case 'N':return 1.124f;
    default:return 1;
    }
}

struct Channel {
    Mesh &mesh;
    float width, height, slope;
    bool lit, small;
    Mat enamel;

    // Follow the tangent of the girder under the serifs, with a level cap line.
    V seat(V p) const {
        p.z+=slope*(p.x-.5f*width)*(1-p.z/height);
        return p;
    }

    void stroke(std::initializer_list<Bend> controls) const {
        const float radius=small?.099f:lit?.118f:.103f;
        auto point=[&](Bend b){
            return V(mix(radius,width-radius,b.x),0,mix(radius,height-radius,b.z));
        };
        vector<V> line;
        for(auto b=controls.begin();b!=controls.end();++b){
            V p=point(*b);
            if(!b->radius){
                line.push_back(p);
                continue;
            }
            V before=point(b[-1])-p,after=point(b[1])-p;
            float r=min({b->radius,.49f*length(before),.49f*length(after)});
            for(int i=0;i<=6;i++)
                line.push_back(bezier(p+unit(before)*r,p,p+unit(after)*r,i/6.f));
        }

        const bool closed=length2(line.front()-line.back())<1e-6f;
        const float depth=small?.25f:.204f;
        const Mat paint=lit?mat(0xbc3421,Enamel):tint(enamel,.37f);
        const Mat rim=lit?mat(0xe24219,Enamel):enamel;
        const Mat face=small?mat(0xa82a18,Light):mat(0xca521e,Light);
        const Mat lamp=small?mat(0xf45135,Light):mat(0xff903d,Light);

        // Folded returns around the face. A deep warm inlay fills
        // the space between the two tubes on the large sign.
        V last,normal;
        for(size_t i=0;i<line.size();i++){
            V p=line[i];
            V a=i?unit(p-line[i-1]):unit(line[1]-p);
            V b=i+1<line.size()?unit(line[i+1]-p):a;
            V n=cross(north,unit(a+b));
            n=n/max(.55f,dot(n,cross(north,a)));
            if(!closed && i==0)p-=a*radius;
            if(!closed && i+1==line.size())p+=b*radius;
            if(i){
                auto strip=[&](float x,float y,float u,float v,Mat color){
                    mesh.face(seat(last+normal*x+north*y),seat(p+n*x+north*y),
                              seat(p+n*u+north*v),seat(last+normal*u+north*v),color);
                };
                strip(-radius,depth,radius,depth,paint);
                for(int side:{-1,1}){
                    float edge=side*radius;
                    strip(edge,depth,edge,.006f,paint);
                    strip(edge,.006f,.87f*edge,0,rim);
                }
                strip(-radius*.87f,0,radius*.87f,0,lit?face:enamel);
                if(lit){
                    if(small)strip(-.05f,-.012f,.05f,-.012f,lamp);
                    else {
                        // End each pair inside the return. Leave the
                        // enamel showing at the T joints and serifs.
                        V start=last,end=p;
                        V inset=unit(end-start)*min(radius,.38f*length(end-start));
                        if(!closed && i==1)start+=inset;
                        if(!closed && i+1==line.size())end-=inset;
                        for(int side:{-1,1}){
                            float edge=side*radius;
                            V low=normal*(.128f*edge),high=normal*(.475f*edge);
                            V nextLow=n*(.128f*edge),nextHigh=n*(.475f*edge);
                            V front=-north*.009f;
                            mesh.face(seat(start+low+front),seat(end+nextLow+front),
                                      seat(end+nextHigh+front),seat(start+high+front),lamp);
                        }
                    }
                }
            }
            if(!closed && (i==0 || i+1==line.size())){
                V left=p-n*radius,right=p+n*radius;
                mesh.face(seat(left),seat(right),seat(right+north*depth),seat(left+north*depth),paint);
            }
            last=p;
            normal=n;
        }
    }

    void letter(char c) const {
        auto stem=[&](float x){
            stroke({{x,0},{x,1}});
            for(float z:{0.f,1.f})stroke({{x-.145f,z},{x+.145f,z}});
        };
        switch(c){
        case 'O':
            stroke({{.5f,1},{1,1,.245f},{1,0,.245f},{0,0,.245f},{0,1,.245f},{.5f,1}});
            break;
        case 'P':case 'R':
            stroke({{.143f,0},{.143f,1}});
            stroke({{0,1},{.88f,1,.245f},{.88f,.536f,.245f},{.143f,.536f}});
            stroke({{0,0},{.31f,0}});
            if(c=='R')stroke({{.52f,.536f},{.892f,.536f,.249f},{.892f,0},{1,0}});
            break;
        case 'A':
            stroke({{0,0},{.074f,0},{.418f,1},{.582f,1},{.926f,0},{1,0}});
            stroke({{.214f,.385f},{.786f,.385f}});
            break;
        case 'C':case 'G':
            stroke({{1,.8f},{1,1},{0,1,.241f},{0,0,.241f},{1,0,.151f},{1,c=='G'?.459f:.182f}});
            if(c=='G')stroke({{1,.459f},{.62f,.459f}});
            break;
        case 'L':
            stroke({{0,1},{.36f,1}});
            stroke({{.17f,1},{.17f,0},{1,0},{1,.19f}});
            stroke({{0,0},{.18f,0}});
            break;
        case 'E':case 'F':
            stroke({{0,1},{1,1},{1,.821f}});
            stroke({{.166f,1},{.166f,0}});
            stroke({{.166f,.534f},{.812f,.534f}});
            if(c=='E')stroke({{0,0},{1,0},{1,.19f}});
            else stroke({{0,0},{.364f,0}});
            break;
        case 'K':
            stem(.145f);
            stroke({{.15f,.493f},{.884f,1},{1,1}});
            stroke({{.15f,.493f},{.905f,.493f,.24f},{.905f,0},{1,0}});
            break;
        case 'H':
            stem(.145f);
            stem(.855f);
            stroke({{.145f,.506f},{.855f,.506f}});
            break;
        case 'M':
            stem(.145f);
            stem(.855f);
            stroke({{.145f,1},{.5f,.387f},{.855f,1}});
            break;
        case 'N':
            stem(.145f);
            stem(.855f);
            stroke({{.145f,1},{.855f,0}});
            break;
        case 'I':
            stroke({{.5f,0},{.5f,1}});
            for(float z:{0.f,1.f})stroke({{0,z},{1,z}});
            break;
        case 'T':
            stroke({{0,.834f},{0,1},{1,1},{1,.834f}});
            stroke({{.5f,1},{.5f,0}});
            stroke({{.312f,0},{.688f,0}});
            break;
        case 'S':
            stroke({{1,.832f},{1,1,.126f},{0,1,.202f},{0,.516f,.216f},
                    {1,.516f,.216f},{1,0,.212f},{0,0,.112f},{0,.183f}});
            break;
        }
    }
};

void marquee(Mesh &m,const string &line,float height,float width,float arch,
             bool lit,bool small,Mat enamel){
    const float gap=small?.31f:lit?.169f:.258f,space=small?1.27f:.72f;
    float length=-gap;
    for(char c:line)length+=c==' '?space-gap:advance(c)+gap;
    float scale=width/length;
    float left=-width*.5f;
    for(char c:line){
        if(c==' '){
            left+=(space-gap)*scale;
            continue;
        }
        // The letter tops line up. The base of each letter follows
        // the tangent of the girder, including the feet at either end.
        float w=advance(c)*scale;
        float center=left+.5f*w;
        float base=arch*(1-sqr(2*center/width));
        float slope=-8*arch*center/(width*width);
        auto local=m.place(scaled({left,0,base-.5f*height},V(scale)));
        Channel{m,advance(c),(height-base)/scale,slope,lit,small,enamel}.letter(c);
        left+=w+gap*scale;
    }
}
}

void oracleLetters(Mesh &m,float height,float width,float arch,bool lit,Mat enamel){
    marquee(m,"ORACLE PARK",height,width,arch,lit,false,enamel);
}

void homeLetters(Mesh &m,V center,float height,float width){
    auto site=m.place(Frame(center));
    marquee(m,"HOME OF THE SAN FRANCISCO GIANTS",height,width,0,true,true,0);
}
