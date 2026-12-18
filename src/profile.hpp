#pragma once
#include "common.hpp"
#include <initializer_list>

namespace profile {
struct Key { float t, value; };
// Shape-preserving cubic interpolation through measured stations.
inline float curve(float t,std::initializer_list<Key> keys){
    const Key *a=keys.begin(), *last=keys.end()-1;
    if(t<=a->t) return a->value;
    if(t>=last->t) return last->value;
    while(a[1].t<t) a++;
    auto slope=[&](const Key *k){return (k[1].value-k->value)/(k[1].t-k->t);};
    auto tangent=[&](const Key *k){
        if(k==keys.begin()) return slope(k);
        if(k==last) return slope(k-1);
        float l=slope(k-1),r=slope(k);
        if(l*r<=0) return .0f;
        return 2*l*r/(l+r);
    };
    float span=a[1].t-a->t,u=(t-a->t)/span;
    return mix(a->value,a[1].value,smooth(0,1,u))+
        span*u*(u-1)*((u-1)*tangent(a)+u*tangent(a+1));
}
}
