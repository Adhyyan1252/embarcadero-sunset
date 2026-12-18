#pragma once
#include "wharf.hpp"

namespace frontage {
inline const Mat ivory=mat(0xe4dbca,Limewash),limestone=mat(0xbab0a0,Limewash);
inline const Mat sage=mat(0x79928d,Limewash),coolGrey=mat(0x9c9fa1,Limewash);
inline const Mat stucco=mat(0xd4bc98,Limewash),shadow=mat(0x39362f,Limewash);
inline const Mat sandstone=mat(0xc69266,Limewash),ochre=mat(0xe4b174,Limewash);
inline const Mat clay=mat(0xb36847,Limewash),coral=mat(0xcc8264,Limewash);
inline const Mat brown=mat(0x573926,Wood),ws=mat(0xb49a7b,WeatheredBench);
inline const Mat iron=mat(0x393e38,Balcony),bronze=mat(0x594736,Balcony);
inline const Mat metal=mat(0xb7afa0,Galvanized),glass=mat(0x3b4141,SashGlass);
inline const Mat canvas=mat(0x294840,Fabric),wine=mat(0x8d342c,Fabric);
inline const Mat cream=mat(0xe6d4af,Fabric),white=mat(0xf4eee3,Letter);
inline const Mat sash=mat(0xcfccc1,Enamel),paint=mat(0x687473,Enamel);
inline const Mat terracotta=mat(0x80503d,ClayRoof),ash=mat(0x817969,Concrete);

void glazing(Mesh &m,V center,float width,float height,int columns,Mat trim,Seed &s,bool store=false);
void guard(Mesh &m,V origin,float width,float depth,Mat color,bool ornate);
void canvasHood(Mesh &m,V top,float width,Mat color,const string &words,bool stripes=false);
void pot(Mesh &m,V base,float radius,Seed &s);
void oldTown(Mesh &m,Seed &s);
void marinas(Mesh &m,Seed &s);
void downtown(World &world);
void cityFront(World &world);
}
