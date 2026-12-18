#include "mesh.hpp"
#include <cctype>

namespace {
// Hand-lettered sans-serif capitals in a ten unit cap height. Points run bottom to top.
struct Glyph { float w; vector<vector<V>> strokes; };
Glyph letter(char c) {
    switch(c){
    case 'A':return {8,{{{0,0,0},{3.84f,10,0},{4.17f,10,0},{8,0,0}},{{1.38f,3.29f,0},{6.62f,3.29f,0}}}};
    case 'B':return {7,{{{0,0,0},{0,10,0},{4.56f,10,0},{5.82f,9.64f,0},{6.55f,8.83f,0},{6.69f,7.51f,0},{6.37f,6.34f,0},{5.54f,5.51f,0},{4.3f,5.18f,0},{.09f,5.18f,0}},{{4.4f,5.18f,0},{5.94f,4.83f,0},{6.86f,3.9f,0},{7,2.51f,0},{6.61f,1.22f,0},{5.77f,.42f,0},{4.3f,0,0},{0,0,0}}}};
    case 'C':case 'G':{
        Glyph g{7.93f,{{{7.92f,7.69f,0},{7.01f,9.21f,0},{5.56f,10,0},{3.57f,10,0},{2.03f,9.51f,0},{.91f,8.38f,0},{.25f,6.98f,0},{0,5.1f,0},{.21f,3.12f,0},{.88f,1.58f,0},{2.11f,.48f,0},{3.67f,-.04f,0},{5.62f,.02f,0},{7.1f,.93f,0},{7.92f,2.43f,0}}}};
        if(c=='G') g.strokes.push_back({{4.26f,4.35f,0},{7.92f,4.35f,0},{7.92f,0,0}});
        return g;
    }
    case 'D':return {7.6f,{{{0,0,0},{0,10,0},{3.6f,10,0},{5.27f,9.58f,0},{6.58f,8.63f,0},{7.36f,7.14f,0},{7.6f,5,0},{7.36f,2.86f,0},{6.58f,1.37f,0},{5.27f,.42f,0},{3.6f,0,0},{0,0,0}}}};
    case 'E':case 'F':{
        Glyph g{6.53f,{{{0,0,0},{0,10,0},{6.53f,10,0}},{{0,5.33f,0},{5.81f,5.33f,0}}}};
        if(c=='E')g.strokes.push_back({{0,0,0},{6.62f,0,0}});
        return g;
    }
    case 'H':return {7.2f,{{{0,0,0},{0,10,0}},{{7.2f,0,0},{7.2f,10,0}},{{0,5.15f,0},{7.2f,5.15f,0}}}};
    case 'I':return {.08f,{{{0,0,0},{0,10,0}}}};
    case 'J':return {5.9f,{{{0,2.8f,0},{.39f,1.27f,0},{1.25f,.36f,0},{2.69f,0,0},{4.17f,.21f,0},{5.22f,.95f,0},{5.9f,2.59f,0},{5.9f,10,0}}}};
    case 'K':return {7.39f,{{{.04f,10,0},{.04f,0,0}},{{.11f,3.16f,0},{7.15f,10,0}},{{2.67f,5.85f,0},{7.39f,0,0}}}};
    case 'L':return {6.03f,{{{0,10,0},{0,0,0},{6.03f,0,0}}}};
    case 'M':return {9.1f,{{{0,0,0},{0,10,0},{.21f,10,0},{4.49f,0,0},{4.61f,0,0},{8.9f,10,0},{9.1f,10,0},{9.1f,0,0}}}};
    case 'N':return {7.31f,{{{0,0,0},{0,10,0},{.15f,10,0},{7.2f,0,0},{7.31f,0,0},{7.31f,10,0}}}};
    case 'O':case 'Q':case '0':{
        float w=c=='0'?6.34f:8.34f;
        vector<V> line;
        for(int i=0;i<=22;i++){
            float a=i*tau/22;
            line.emplace_back(.5f*w*(1+signedPower(cosf(a),.87f)),5+5.12f*signedPower(sinf(a),.87f),0);
        }
        Glyph g{w,{line}};
        if(c=='Q')g.strokes.push_back({{4.96f,2.43f,0},{8.54f,-.48f,0}});
        return g;
    }
    case 'P':case 'R':{
        Glyph g{6.84f,{{{0,0,0},{0,10,0},{4.27f,10,0},{5.74f,9.63f,0},{6.56f,8.72f,0},{6.84f,7.29f,0},{6.51f,6.01f,0},{5.64f,5.01f,0},{4.24f,4.64f,0},{.08f,4.64f,0}}}};
        if(c=='R')g.strokes.push_back({{3.61f,4.68f,0},{7.09f,0,0}});
        return g;
    }
    case 'S':return {6.94f,{{{6.63f,7.81f,0},{6.17f,9.01f,0},{5.11f,9.75f,0},{3.49f,10.03f,0},{1.84f,9.77f,0},{.65f,8.97f,0},{.23f,7.68f,0},{.48f,6.45f,0},{1.57f,5.67f,0},{5.41f,4.44f,0},{6.55f,3.69f,0},{6.94f,2.38f,0},{6.45f,1.16f,0},{5.4f,.33f,0},{3.65f,-.04f,0},{1.92f,.21f,0},{.55f,1.14f,0},{0,2.5f,0}}}};
    case 'T':return {7.2f,{{{0,10,0},{7.2f,10,0}},{{3.6f,10,0},{3.6f,0,0}}}};
    case 'U':return {7.3f,{{{0,10,0},{0,3.6f,0},{.31f,1.97f,0},{1.21f,.71f,0},{2.42f,.11f,0},{3.61f,0,0},{4.92f,.13f,0},{6.25f,.84f,0},{7.12f,2.16f,0},{7.3f,3.62f,0},{7.3f,10,0}}}};
    case 'V':return {8,{{{0,10,0},{3.91f,0,0},{4.09f,0,0},{8,10,0}}}};
    case 'W':return {11.66f,{{{0,10,0},{2.85f,0,0},{5.79f,10,0},{8.8f,0,0},{11.66f,10,0}}}};
    case 'X':return {7.31f,{{{0,10,0},{7.31f,0,0}},{{.01f,0,0},{7.27f,10,0}}}};
    case 'Y':return {7.4f,{{{0,10,0},{3.7f,5.02f,0},{7.4f,10,0}},{{3.7f,5.02f,0},{3.7f,0,0}}}};
    case 'Z':return {7.05f,{{{0,10,0},{7.05f,10,0},{0,0,0},{7.05f,0,0}}}};
    case '1':return {4.1f,{{{0,7.73f,0},{3.16f,10,0},{3.16f,0,0}}}};
    case '2':return {6.74f,{{{.11f,7.2f,0},{.71f,8.8f,0},{1.84f,9.68f,0},{3.33f,10.04f,0},{5.12f,9.7f,0},{6.24f,8.77f,0},{6.58f,7.47f,0},{6.24f,6.02f,0},{5.29f,4.98f,0},{1.44f,2.29f,0},{.37f,1.11f,0},{0,0,0},{6.74f,0,0}}}};
    case '3':return {6.66f,{{{.22f,7.57f,0},{.92f,9.12f,0},{2.35f,9.94f,0},{4.21f,10,0},{5.61f,9.51f,0},{6.36f,8.43f,0},{6.37f,7.02f,0},{5.69f,5.94f,0},{4.12f,5.24f,0},{2.84f,5.24f,0}},{{4.12f,5.24f,0},{5.83f,4.57f,0},{6.66f,3.43f,0},{6.61f,1.98f,0},{5.79f,.67f,0},{4.31f,0,0},{2.42f,.01f,0},{.93f,.78f,0},{0,2.43f,0}}}};
    case '4':return {7,{{{5.5f,0,0},{5.5f,10,0},{0,3.04f,0},{7,3.04f,0}}}};
    case '5':return {6.52f,{{{6.1f,10,0},{1.04f,10,0},{.35f,5.01f,0},{1.83f,6.14f,0},{3.62f,6.32f,0},{5.54f,5.66f,0},{6.46f,4.39f,0},{6.52f,2.49f,0},{5.58f,.91f,0},{4.16f,.11f,0},{2.33f,.01f,0},{.87f,.74f,0},{0,2.25f,0}}}};
    case '6':case '9':{
        Glyph g{6.5f,{{{6.14f,8.53f,0},{5.15f,9.64f,0},{3.5f,10,0},{1.84f,9.53f,0},{.69f,8.07f,0},{.04f,5.19f,0},{.18f,2.73f,0},{.91f,1.12f,0},{2.35f,.13f,0},{4.13f,.05f,0},{5.72f,.94f,0},{6.49f,2.39f,0},{6.36f,4.18f,0},{5.34f,5.46f,0},{3.52f,6.04f,0},{1.48f,5.54f,0},{.1f,3.9f,0}}}};
        if(c=='9') for(V &p:g.strokes[0]) p=V(6.5f,10,0)-p;
        return g;
    }
    case '7':return {6.48f,{{{0,10,0},{6.48f,10,0},{2.01f,0,0}}}};
    case '8':{
        Glyph g{6.43f,{}};
        for(float a:{1.f,-1.f}){
            vector<V> line;
            for(int j=0;j<=16;j++){
                float t=tau*j/16;
                line.emplace_back(3.22f+(3.08f-.18f*a)*cosf(t),5.12f+2.51f*a+(2.52f-.13f*a)*sinf(t),0);
            }
            g.strokes.push_back(line);
        }
        return g;
    }
    case '-':return {4.24f,{{{0,4.6f,0},{4.24f,4.6f,0}}}};
    case '.':return {.08f,{{{0,0,0},{0,.33f,0}}}};
    case '/':return {4.91f,{{{0,0,0},{4.91f,10,0}}}};
    case 39:return {.72f,{{{0,8.476f,0},{.719f,10.12f,0}}}};
    case '$': {
        auto dollar=letter('S');
        dollar.strokes.push_back({{3.45f,-1.57f,0},{3.45f,11.57f,0}});
        return dollar;
    }
    case '&':return {7.6f,{{{7.65f,0,0},{2.12f,6.74f,0},{1.38f,8.36f,0},{1.9f,9.59f,0},{3.34f,10,0},{4.79f,9.55f,0},{5.22f,8.34f,0},{4.53f,7,0},{.65f,4,0},{0,2.43f,0},{.58f,.81f,0},{2.37f,0,0},{4.62f,.48f,0},{6.52f,2.43f,0},{7.23f,4.88f,0}}}};
    default:return {2.73f,{}};
    }
}
}
void lettering(Mesh &m,V center,V right,V top,const string &str,float height,Mat ink,
               float weight,float ratio,float spacing,float extrusion) {
    float size=height/10,half=.5f*weight;
    auto frame=m.place(Frame(center,right*(size*ratio),top*size,cross(right,top)));
    vector<Glyph> glyphs;
    float width=-spacing;
    for(char c:str) {
        glyphs.push_back(letter(std::toupper(c)));
        width+=glyphs.back().w+spacing;
    }
    V origin{-.5f*width,-5,0};
    for(auto &glyph:glyphs){
        for(auto &line:glyph.strokes){
            vector<V> left,right;
            bool loop=length2(line.front()-line.back())<1e-4f;
            // Preserve sharp joins and ease the curves on the large raised
            // signs, where polygon facets would span several pixels.
            if(height>.18f && line.size()>4){
                vector<V> curve;
                int end=line.size()-1;
                for(int k=0;k<end;k++){
                    V a=line[k], b=line[k+1];
                    V before=k?line[k-1]:loop?line[end-1]:2*a-b;
                    V after=k+1<end?line[k+2]:loop?line[1]:2*b-a;
                    if(dot(unit(a-before),unit(b-a))<.45f)before=2*a-b;
                    if(dot(unit(after-b),unit(b-a))<.45f)after=2*b-a;
                    int segments=length(b-a)<2.91f ? 5 : 1;
                    for(int j=0;j<segments;j++)
                        curve.push_back(spline(before,a,b,after,float(j)/segments));
                }
                curve.push_back(line.back());
                line.swap(curve);
            }
            for(int i=0;i<int(line.size());i++){
                int end=line.size()-1;
                V p=origin+line[i];
                V a=unit(line[i]-line[i?i-1:loop?end-1:0]);
                V b=unit(line[i<end?i+1:loop?1:end]-line[i]);
                if(!loop && i==0) p-=b*half;
                if(!loop && i==end) p+=a*half;
                V n=cross(up,unit(a+b));
                float factor=max(.58f,dot(n,cross(up,i>0?a:b)));
                left.push_back(p+n*(half/factor));
                right.push_back(p-n*(half/factor));
                if(!i) continue;
                m.face(left[i-1],right[i-1],right[i],left[i],ink);
                if(extrusion>0) {
                    V h=-up*extrusion;
                    m.face(left[i-1],left[i],left[i]+h,left[i-1]+h,ink);
                    m.face(right[i-1],right[i],right[i]+h,right[i-1]+h,ink);
                    if(i==1)m.face(left[0],right[0],right[0]+h,left[0]+h,ink);
                    if(i==end)m.face(left[i],right[i],right[i]+h,left[i]+h,ink);
                }
            }
        }
        origin.x+=glyph.w+spacing;
    }
}
