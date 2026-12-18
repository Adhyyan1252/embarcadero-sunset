#include "pedestrian.hpp"
#include "pier40.hpp"
#include "basinpark.hpp"
#include "northern.hpp"

namespace {
using namespace wharf;
using namespace passersby;

struct Pedestrian {
    Style style;
    Frame anchor;
    Action action;
    float glance;
    float when,speed;
    bool followStreet=false;
    bool principal=false;
    QueueMove queue{};
    bool alongThird=false;
    bool alongBayTrail=false;
    bool alongArcade=false;
    bool enteringMarket=false;
    float timeOffset=wharf::firstSecond;

    float pace(float t) const {
        if(!queue.active())return speed;
        return max(0.f,(queue.travel(t+.016f)-queue.travel(t-.016f))/.032f);
    }

    Pose pose(float t) const {
        float distance=queue.active()?queue.travel(t):-1.f;
        return Pose(style,action,pace(t),glance,t,distance,queue);
    }

    bool onRoute(float t,V position) const {
        if(enteringMarket)return (t-when)*speed>-21.56f;
        // Visitors who turn at the slips leave the promenade at the marina.
        if(!followStreet && speed>0 && anchor.p.y<-240 && anchor.p.y>-268)
            return position.x>=7 && position.x<=35.49f && position.y< -207;
        if(alongArcade){
            float x=anchor.p.x+anchor.y.x*speed*(t-when);
            return x>9&&x<229;
        }
        if(alongBayTrail){
            float x=anchor.p.x+anchor.y.y*speed*(t-when);
            return x>=14 && x<=209;
        }
        if(alongThird){
            float s=anchor.p.y+(t-when)*speed*anchor.y.y;
            return s>.38f && s<creek::landing-1.18f;
        }
        if(followStreet || speed<=0)return true;
        return position.x>=7 && position.x<=35.49f;
    }

    Frame location(float t) const {
        if(queue.active())
            return anchor.local(spin(queue.offset(queue.travel(t),style),queue.yaw(t)));
        if(speed<=0) return anchor;
        float u=t-when;
        Frame route=anchor;
        float deviation=.092f*sinf(.61f*u+style.phase*tau)+.115f*sinf(.312f*u+.17f*style.id);
        float derivative=.05612f*cosf(.61f*u+style.phase*tau)+.03588f*cosf(.312f*u+.17f*style.id);
        if(alongArcade){
            float x=route.p.x+route.y.x*speed*u;
            return creek::portwalk().local(facing({x,route.p.y+deviation,.016f},
                                                   route.y+north*(derivative/speed)));
        }
        if(alongBayTrail){
            float direction=route.y.y;
            float x=route.p.x+direction*speed*u;
            V p=basin::trail(x,basin::walkwayCenter+route.p.y-2.131f+deviation);
            V tangent=basin::trail(x+.5f)-basin::trail(x-.5f);
            tangent.z=0;
            V heading=tangent*direction+north*(derivative/speed);
            return creek::southBank().local(facing(p,heading));
        }
        Frame base=route.local(spin({deviation,u*speed,0},-atanf(derivative/speed)));
        if(alongThird){
            float s=base.p.y;
            base.p.y=0;
            base.p.z=creek::rise(s);
            // The sidewalk on the cove side narrows at the bridge house.
            float d=base.p.x;
            if(d<0 && s>119){
                float inset=smooth(12.734f,13.616f,-anchor.p.x);
                base.p.x=mix(d,-8.416f-1.902f*inset+.198f*deviation,smooth(130.5f,145.3f,s));
            } else if(d>0){
                float x=anchor.y.y>0?9.202f:10.118f;
                base.p.x=mix(d,x+.3f*deviation,smooth(99.1f,112.6f,s));
            }
            return creek::third(s).local(base);
        }
        if(!followStreet)return base;
        float y=base.p.y;
        // Keep friends in step through the narrow lane on King. They move
        // closer to the curb to go around the palm wells at the plaza.
        if(anchor.p.x>6 && anchor.p.y<-540 && anchor.y.y<0) {
            base.p.x+=.57f*deviation-.612f*smooth(-693,-709,y);
        }
        // Leave the back wheels of the shared bikes clear, then return
        // to the curb side of the walk beyond the end of the docks.
        if(y< -76.f && speed>0 && anchor.p.y> -177 && anchor.p.x>0 && anchor.p.x<3 && anchor.y.y>0){
            base.p.x+=.42f*smooth(-76,-84,y)*smooth(-123,-115,y);
        }
        if(y<-113.f && anchor.p.x>4.5f && anchor.p.x<9.f){
            float offices=smooth(-113,-128,y)*smooth(-232,-214,y);
            base.p.x-=max(0.f,anchor.p.x-5.29f)*.68f*offices;
            float lawn=smooth(-274,-282,y)*smooth(-408,-393,y);
            base.p.x-=max(0.f,anchor.p.x-4.887f)*lawn;
        }
        if(t>112 && anchor.p.y>-112.f && anchor.y.y<0) {
            // A second pass here is three minutes later. Pass the dock
            // doors in single file and move around the café marker pole.
            float side=anchor.p.x>5.65f ? 4.21f : 3.069f;
            if(anchor.p.x<4.54f)side=2.091f;
            if(style.id==54598)side=3.58f;
            if(style.id==4161535830u)side=3.17f;
            if(style.id==1556801842u)side=3.128f;
            float lane=smooth(-221,-247,y)*smooth(-442,-395,y);
            base.p.x=mix(base.p.x,side+deviation*.439f,lane);
            if(style.id==8716||style.id==74302)
                base.p.x=mix(base.p.x,(style.id==8716?4.66f:5.61f)+deviation*.32f,smooth(150,185,t));
        }
        if(anchor.p.y>1573){
            // Follow the wider part of the apron across the tourist plaza,
            // then move away from the corner as Jefferson narrows.
            float plaza=smooth(3291,3452,y)*smooth(3631,3519,y);
            if(anchor.y.y>0){
                base.p.x+=4.34f*plaza+.48f*smooth(3701,3751,y);
                base.p.x-=4.774f*smooth(4039,4052,y);
                base.p.x+=1.64f*smooth(1851,1881,y)*smooth(1998,1941,y);
                base.p.x+=.665f*smooth(2483,2511,y)*smooth(2572,2543,y);
                base.p.x+=.753f*smooth(2963,2996,y)*smooth(3084,3047,y);
            }else {
                base.p.x+=.61f*plaza+(style.id==739187?0.f:3.681f)*smooth(3952,3987,y)-4.071f*smooth(4039,4052,y);
            }
        }
        base.p.y=0;
        return roadFrame(y).local(base);
    }
};

vector<Pedestrian> residents(){
    vector<Pedestrian> cast;
    Seed r(199936);
    auto still=[&](V origin,V forward,Action action,Outfit clothing=Local,float glance=0.f){
        cast.push_back({Style(r.next(),clothing),facing(origin,forward),action,glance,0,0});
    };
    auto pavement=[&](U id,float x,float y,float when,float speed,Outfit wear,Action act=Stroll,
                       float look=0,bool hero=false){
        float anchorTime=when;
        cast.push_back({Style(id,wear),spin({x,y,quay},speed>0?0:pi),act,look,anchorTime,abs(speed),true,hero});
    };

    // Southbound groups use the outside of the walk. The path narrows
    // beside the pier offices, then opens up again at the harbor.
    pavement(10458,5.24f,-53.61f,0,-1.226f,HomeJersey,Stroll,.59f,true);
    cast.back().style.shades=true;
    cast.back().style.hairdo=Pony;
    pavement(84296,6.194f,-53.28f,0,-1.226f,Coach,Talk,-.53f,true);
    cast.back().style.cap=true;
    cast.back().style.hat=obsidian;
    pavement(12431,5.26f,-17.29f,0,-1.284f,Local,Coffee,.11f,true);
    pavement(4819,6.093f,-17.08f,0,-1.284f,Orange,Stroll,-.37f,true);
    pavement(26543,5.64f,-70.41f,0,-1.27f,RoadJersey);
    pavement(37291,5.57f,-87.14f,0,-1.29f,Supporter,Talk,-.74f);
    pavement(57381,6.486f,-87.32f,0,-1.29f,Supporter);
    pavement(14562,5.324f,-108.7f,0,-1.38f,Local);
    pavement(24953,1.78f,-60.3f,0,1.38f,WalkClub,Stroll,-.43f,true);
    cast.back().style.cap=true;
    cast.back().style.shades=true;
    cast.back().style.hairdo=Pony;
    cast.back().style.hat=cotton(0x555a65);
    pavement(46391,1.762f,-154.41f,0,1.336f,Business,Coffee,-.29f,true);
    cast.back().style.shades=true;
    pavement(20099,-41.62f,-43.81f,36.4f,1.62f,WalkClub);
    pavement(4635,2.23f,-1.28f,3,1.32f,Local);
    pavement(25425,3.28f,18.39f,3,-1.283f,Supporter);
    // Approaching Brannan from the north, with a pair at the tide markers.
    pavement(61837,4.188f,47.9f,0,-1.344f,Local,Talk,.53f);
    pavement(19082,5.123f,48.25f,0,-1.344f,RoadJersey,Listen,-.481f);
    pavement(26807,1.948f,28.83f,0,1.57f,WalkClub);
    pavement(54598,3.52f,67.13f,0,-1.492f,Orange);
    pavement(18825,4.973f,78.13f,0,-1.378f,Business);
    pavement(7912,2.316f,91.12f,0,1.361f,Local,Coffee);
    pavement(74302,5.24f,128.77f,0,-1.479f,Supporter);
    pavement(8716,4.235f,128.68f,0,-1.479f,Coach,Talk,.37f);

    // Beyond Pier 38 the groups get closer together as they near the park.
    for(float d:{133.2f,151.6f,176.5f,190.96f}) {
        pavement(r.next(),5.341f+r.around(.097f),-d,0,-r.range(1.16f,1.33f),
                 r.choose<Outfit>({Supporter,Local,Orange,RoadJersey}),Stroll,.31f);
    }
    for(float d:{211.6f,241.2f,283.1f,296.1f,337.4f,366.1f,384.9f,408.7f}) {
        float speed=r.range(1.16f,1.31f);
        float x=r.range(5.85f,6.28f);
        int count=r.choose<int>({1,2,2,3});
        for(int k=0;k<count;k++){
            pavement(r.next(),x+.91f*k,-d+r.around(.326f),0,-speed,
                     r.choose<Outfit>({Coach,Supporter,Orange,HomeJersey,Local,RoadJersey}),
                     k?Talk:Stroll,k?.49f:-.36f);
            if(d==211.6f){
                // Two people turning off for the slips walk down the drive.
                auto &fan=cast.back();
                V p{21.93f+.521f*k,-251.884f+.844f*k,pier40::apron+.006f};
                fan.anchor=spin(p,-1.986f);
                fan.followStreet=false;
                fan.when=24.81f;
            }else if(d==241.2f) {
                auto &fan=cast.back();
                fan.anchor=spin({8.02f+.864f*k,-261.53f+.51f*k,pier40::apron},-.024f);
                fan.followStreet=false;
                fan.when=25.581f;
            }else if(d>=283.f && d<380.f && k>0) {
                cast.pop_back();
            }
        }
    }
    for(float d:{188.6f,217.8f,248.5f,294.34f,339.55f,388.37f,444.7f,485.57f,521.25f})
        pavement(r.next(),r.range(1.675f,1.88f),-d,0,r.range(1.178f,1.393f),Local);
    // Follow the last pair across Second. They continue along King while
    // the camera turns in toward the gates.
    pavement(39425,5.213f,-457.64f,0,-1.397f,Coach,Talk,.68f,true);
    auto &jacket=cast.back().style;
    jacket.shirt=jacket.sleeve=cotton(0xb74927);
    jacket.hat=cotton(0x22262a);
    jacket.cap=jacket.hood=true;
    jacket.shades=true;
    jacket.tempo=.972f;
    pavement(56144,6.259f,-457.999f,0,-1.397f,HomeJersey,Listen,-.64f,true);
    auto &jersey=cast.back().style;
    jersey.cap=true;
    jersey.hat=obsidian;
    jersey.hairdo=Crop;
    jersey.hair=mat(0x43362c,Hair);
    jersey.skin=mat(0xc38e6a,Skin);
    jersey.shirt=mat(0xe3d6bb,Jersey);
    jersey.sleeve=obsidian;
    jersey.longSleeve=true;
    jersey.trousers=mat(0x344155,Denim);
    jersey.tempo=1.048f;
    for(float d=551;d<710;d+=r.range(7.01f,12.79f)){
        float speed=r.range(1.12f,1.38f);
        int count=r.choose<int>({1,2,2,3});
        for(int k=0;k<count;k++)
            pavement(r.next(),6.684f+.897f*k,-d+r.around(.54f),54,-speed,
                     r.choose<Outfit>({Supporter,Coach,Local,HomeJersey,Orange,RoadJersey}),
                     k%2?Talk:Stroll,k?.61f:-.517f);
        if(r.chance(.69f)) {
            float lane=d<605?-44.182f:2.857f;
            pavement(r.next(),lane,-d-2.14f,54,r.range(1.13f,1.42f),
                     r.chance(.61f)?Local:WalkClub,Coffee);
        }
    }
    for(float y=-479.f;y>-679;y-=r.range(8.6f,16.4f)){
        pavement(r.next(),-40.3f,y,42,-1.38f,Supporter);
        pavement(r.next(),-41.3f,y+.41f,42,-1.38f,Local,Talk);
        pavement(r.next(),-42.79f,y-4.94f,44,1.27f,Business);
    }
    auto plaza=[&](float x,float y,float az,Action act,Outfit outfit) {
        Frame f=kingFront();
        still(f.point({x,y,.012f}),f.dir(bearing(az*deg)),act,outfit,r.around(.61f));
    };
    // Friends hold places for each other in the two outside queues.
    // Use independent strides and reaction times after the first scan.
    Seed gate(27317);
    for(int arch=0;arch<2;arch++) {
        for(int side:{-1,1}) {
            float x=gateCenter(arch)+(side-.5f)*ticketLane;
            int count=arch==0 ? (side<0?4:2) : (side<0?2:5);
            float y=-firstFan;
            float release=gateRelease(arch,side);
            for(int i=0;i<count;i++){
                float gap=gate.range(.928f,1.391f);
                if(i){
                    y-=gap;
                    release+=gate.range(.451f,.982f);
                }
                Action action=gate.choose<Action>({CheckPhone,Talk,HipRest,Listen,Coffee,FoldArms});
                if(!i)action=CheckPhone;
                if(i+2==count && count>=4)action=Talk;
                if(i+1==count && count>=4)action=FoldArms;
                Outfit wear=gate.choose<Outfit>({HomeJersey,Local,Orange,Local,RoadJersey,Coach});
                float lateral=gate.around(i?.102f:.029f);
                plaza(x+lateral,y,0,action,wear);
                auto &fan=cast.back();
                if(!i)fan.queue.readerOffset=ticketLane*.5f+lateral;
                fan.queue.release=release;
                fan.queue.distance=i==0?4.31f:gap;
                fan.queue.angle=i?gate.around(.512f):gate.around(.13f);
                if(i+2==count && count>=4)fan.queue.angle=-.813f;
                fan.glance=action==Talk?-.703f:gate.around(.373f);
                fan.style.pack=false;
            }
            plaza(x+.974f,1.316f,155+gate.around(24),side<0?Talk:HipRest,Coach);
            auto &staff=cast.back().style;
            staff.shirt=staff.sleeve=cotton(0x28322f);
            staff.cap=true;
            staff.hood=staff.pack=staff.shorts=false;
            staff.hat=obsidian;
            for(int i=0;i<3;i++){
                float interior=gate.range(4.94f,5.47f)+1.58f*i;
                // Leave room around the post inside the north portal.
                float concession=arch==0 && side<0 && i==1?-.219f:0.f;
                plaza(x+gate.around(.279f)+concession,interior,gate.around(64),
                      gate.choose<Action>({Listen,Talk,CheckPhone,FoldArms}),Supporter);
            }
        }
    }
    for(float x:{22.64f,29.34f,37.46f,42.7f,55.67f,63.82f,69.04f,
                 91.71f,114.91f,135.47f,161.83f,179.8f}) {
        float y=gate.range(-6.41f,-4.872f);
        float dir=gate.range(37,127);
        plaza(x,y,dir+gate.around(21),Talk,gate.chance(.53f)?HomeJersey:Supporter);
        V offset=bearing(dir*deg)*gate.range(.901f,1.34f);
        plaza(x+offset.x,y+offset.y,dir-180+gate.around(24),
              gate.choose<Action>({Listen,HipRest,Coffee,FoldArms}),gate.chance(.29f)?Orange:Local);
    }
    for(float y:{-549.87f,-551.07f,-552.24f,-555.25f,-557.07f,-558.86f,
                -563.38f,-571.71f,-575.18f,-580.72f,-592.91f,-596.13f}){
        float sign=r.sign();
        V p=roadPoint(median+sign*r.range(.691f,.989f),y,stationLevel);
        still(p,roadFrame(y).dir(unit(east*sign+north*r.around(.695f))),
              r.chance(.41f)?CheckPhone:Listen,r.chance(.48f)?Supporter:Local,.63f);
    }

    // On the village side of the road the shops sit behind a double
    // row of trees and the southbound sidewalk stays clear of the wells.
    for(int d:{-1,1}){
        for(float y=102;y>-316;y-=r.range(11,33.7f)){
            float x=d>0?-42.236f:-40.371f;
            int count=r.chance(.486f)?2:1;
            float speed=r.range(1.147f,1.491f)*d;
            for(int i=0;i<count;i++){
                pavement(r.next(),x-d*(i*.98f+r.around(.136f)),y+r.around(.39f),39,speed,
                         r.chance(.365f)?Supporter:Local, i?Talk:Stroll,i?.67f:-.47f);
            }
        }
    }
    for(float y:{-26.68f,-25.07f,-23.65f,-16.12f,-14.1f,-10.29f,-8.8f,-7.91f,3.99f,8.37f,16.49f}){
        int d=r.sign();
        still({median+d*r.range(.78f,.94f),y,stationLevel},east*d+north*r.around(.77f),
              r.chance(.39f)?CheckPhone:Listen,r.chance(.5f)?Local:Supporter,-d*.67f);
    }
    // Picnic tables, the raised seat wall, and the rail overlooking the ferry.
    for(int i:{0,1,3,4,6}){
        Frame table=picnicSite(i);
        for(int d:{-1,1}){
            if(i==3 && d==1)continue;
            float x=r.around(.34f);
            still(table.point({x,d*.789f,0}),table.y*(-d),Lunch,
                  r.chance(.471f)?Local:Supporter,r.around(.48f));
        }
    }
    Frame lunch=picnicSite(2);
    still(lunch.point({-.261f,.789f,0}),-lunch.y,Lunch,HomeJersey,-.62f);
    still(lunch.point({.461f,-.789f,0}),lunch.y,Lunch,Coach,.58f);
    still(lunch.point({-.51f,-.789f,0}),lunch.y,Lunch,Local,-.42f);
    still({lawnWest+.087f,-34.07f,quay},-east-north*.372f,Seated,Local,-.555f);
    still({lawnWest+.077f,-35.03f,quay},-east+north*.43f,Seated,Local,.548f);
    still({7.944f,-100.837f,quay},unit(east+north),CheckPhone,Local);
    for(float y:{-51.61f,-50.46f,-37.33f,-29.83f,-5.77f}){
        still(edgeAt(y,.88f),unit(east+north*r.around(.329f)),y<-49?Lean:Listen,
              r.chance(.34f)?Supporter:Local,r.around(.746f));
    }
    for(int j:{0,2,4,6,8,11}){
        Frame seat=baySeat(j);
        still(seat.p,seat.y,Seated,j==4?Orange:Local,.31f);
        if(j==6)still(seat.p+seat.x*.766f,seat.y,Seated,Coach,-.38f);
    }
    still({32.51f,-53.68f,quay},unit(east+north*.6f),Talk,RoadJersey,-.391f);
    still({33.74f,-53.39f,quay},unit(-east+north*.317f),Listen,Local,.523f);
    still({15.46f,-64.17f,quay},unit(east-north*.5f),Coffee,Local,-.294f);
    // Cut across the promenade in the gap between the shade canopy and the lawn.
    for(int k=0;k<2;k++){
        V pos{15.36f+.429f*k,-56.04f-k*1.14f,quay};
        cast.push_back({Style(7103+k*175, k?Local:Supporter),facing(pos,unit(east+north*.074f)),
                        k?Stroll:Talk,k?.792f:-.847f,12.01f,1.169f,false,true});
        auto &clothes=cast.back().style;
        if(k){
            clothes.tempo=1.063f;
            clothes.shades=true;
            clothes.hairdo=Crop;
            clothes.hair=mat(0x462f26,Hair);
            clothes.beard=true;
        }else{
            clothes.scale=.934f;
            clothes.woman=true;
            clothes.shoulder=.901f;
            clothes.arm=.886f;
            clothes.hip=.987f;
            clothes.leg=.945f;
            clothes.beard=false;
            clothes.pack=false;
            clothes.tempo=.962f;
            clothes.hairdo=Pony;
            clothes.shades=true;
        }
    }
    // Harbor staff and fans along the recessed Second Street elevation.
    for(float depth:{4.64f,8.04f,13.17f,19.66f,21.34f,27.1f,31.71f,34.67f,39.42f}){
        float x=r.range(-2.81f,-1.74f);
        float angle=r.range(124,213);
        V gap=bearing(angle*deg)*r.range(.91f,1.284f);
        plaza(x,depth,angle+r.around(21),r.chance(.67f)?Talk:CheckPhone,r.chance(.58f)?Local:Supporter);
        plaza(x+gap.x,depth+gap.y,angle-180+r.around(15),
              r.choose<Action>({FoldArms,HipRest,Coffee,Listen}),r.chance(.46f)?Orange:HomeJersey);
    }
    still({11.13f,75.69f,quay},unit(east+.57f*north),Talk,Local,.446f);
    still({11.99f,76.64f,quay},unit(east-.1f*north),Listen,WalkClub,-.62f);
    still({8.031f,123.97f,quay},unit(east-.33f*north),CheckPhone,Local);
    // A vendor and patrons by the plaza, plus small groups on the
    // harbor side of the service street and in the grass by the marina.
    plaza(-17.81f,1.26f,163,Coffee,Local);
    plaza(-18.54f,1.49f,146,Listen,Coach);
    plaza(-18.23f,-.39f,-14,Talk,Orange);
    plaza(-16.97f,5.86f,5,Talk,RoadJersey);
    plaza(-17.13f,7.12f,165,Listen,HomeJersey);
    plaza(-6.84f,-4.55f,48,Listen,Local);
    plaza(-5.81f,-3.94f,-118,Talk,Supporter);
    for(float station:{-359.21f,-372.25f,-388.4f,-407.3f}){
        Frame f=roadFrame(station);
        V a=f.point({r.range(13.8f,17.1f),0,harborLawnTop});
        still(a,f.x,Talk,Local,.253f);
        still(a+f.x*1.041f+f.y*.43f,-f.x,Listen,r.chance(.53f)?Supporter:HomeJersey);
    }
    // The lunch crowd stays on the north patio, with a clear walk past
    // the mural to the front door and the harbor path.
    Frame patio=pier40::barWall();
    Frame door=pier40::entryWall();
    for(int i:{0,2,3}) {
        V table=pier40::picnicTables[i];
        for(int d:{-1,1}){
            V p=patio.point(table+V(r.around(.44f),.643f*d,0));
            still(p,patio.y*(-d),Lunch,i==0?Local:d==1?HomeJersey:Coach,r.around(.53f));
        }
    }
    auto customer=[&](V point,float angle,Action action,Outfit clothes,float glance){
        still(patio.point(point),patio.dir(bearing(angle*deg)),action,clothes,glance);
    };
    customer({-2.467f,-1.52f,0},121,Talk,Orange,.267f);
    customer({-1.205f,-2.011f,0},-48,Coffee,HomeJersey,-.21f);
    customer({-1.023f,4.073f,pier40::deckTop},103,Listen,Coach,.183f);
    still(door.point({5.616f,-1.629f,0}),door.dir(north+east*.31f),HipRest,RoadJersey,-.06f);
    still(door.point({6.517f,-1.916f,0}),door.dir(north-east*.49f),Talk,Supporter,-.49f);
    still({32.132f,-247.701f,quay+.021f},-east*.537f+north,Coffee,Business,.29f);
    still({31.792f,-246.745f,quay+.021f},east*.31f-north,Listen,Local,-.239f);
    still({22.631f,-306.28f,harborLawnTop},north,HipRest,HomeJersey,.273f);
    still({22.517f,-305.304f,harborLawnTop},-north,Talk,Coach,-.21f);
    // The palm-lined walk widens on Third. Group some of the fans by
    // the store windows, keeping a clear aisle between them and the curb.
    auto thirdWalk=[&](U id,float x,float s,float when,float pace,Outfit outfit,
                       Action action=Stroll,float glance=0.f){
        Frame f=spin({x,s,0},pace<0?pi:0);
        cast.push_back({Style(id,outfit),f,action,glance,when,abs(pace)});
        cast.back().alongThird=true;
    };
    auto byShop=[&](float x,float station,float angle,Action action,Outfit wear){
        Frame f=creek::third(station);
        still(f.point({x,0,.006f}),f.dir(bearing(angle*deg)),action,wear,r.around(.37f));
    };
    for(auto [x,s]:vector<pair<float,float>>{{206.04f,12.68f},{218.36f,10.84f},
                     {215.29f,14.1f},{227.41f,17.291f},{235.87f,12.92f},{222.91f,21.632f}}){
        V p=creek::king().point({x,s,0});
        V axis=creek::king().dir(bearing(r.around(pi)));
        still(p,axis,Talk,r.chance(.44f)?HomeJersey:Local,.22f);
        still(p+axis*1.121f,-axis,r.chance(.48f)?Coffee:Listen,
              r.chance(.59f)?Coach:Orange,-.42f);
    }
    for(float s:{49.848f,60.91f,78.598f,87.166f}){
        byShop(-14.813f,s,-41,Listen,r.chance(.61f)?Coach:Local);
        byShop(-14.74f,s+1.043f,-138,Talk,r.chance(.52f)?Supporter:HomeJersey);
    }
    thirdWalk(910631,-13.91f,51.742f,82,1.308f,HomeJersey,Talk,.541f);
    thirdWalk(910632,-12.648f,51.057f,82,1.308f,Coach,Listen,-.429f);
    thirdWalk(910641,-9.94f,62.97f,83,-1.38f,Business,Coffee);
    thirdWalk(910646,-12.523f,73.61f,83,1.176f,Local,CheckPhone);
    thirdWalk(910653,-9.839f,88.3f,85,-1.417f,Supporter);
    thirdWalk(910658,-12.686f,96.76f,85,1.364f,RoadJersey,Talk,.614f);
    thirdWalk(910659,-14.574f,96.671f,85,1.364f,Orange,Listen,-.38f);
    thirdWalk(910672,-9.99f,117.71f,88,-1.33f,WalkClub);
    thirdWalk(910683,-13.719f,128.313f,89,-1.21f,Coach,Talk,-.597f);
    thirdWalk(910684,-14.753f,128.218f,89,-1.21f,HomeJersey,Listen,.54f);
    thirdWalk(910697,11.24f,212.93f,105,1.198f,Local,Coffee);
    thirdWalk(910698,9.73f,214.67f,105,1.198f,Supporter,Stroll,-.286f);
    byShop(-11.627f,233.83f,53,CheckPhone,Business);
    for(int i=0;i<14;i++){
        float station=23.682f+i*14.661f+r.around(3.63f);
        bool two=i%4==2 && i<6;
        float speed=i%2==0?-1.251f:1.346f;
        thirdWalk(912010+i,speed<0?10.78f:12.562f,station,89,speed,
                  r.choose<Outfit>({Local,HomeJersey,Business,Coach,Supporter}));
        if(two)thirdWalk(912050+i,11.747f,station-.24f,89,speed,Orange,Talk,.642f);
    }
    // Walkers use the concrete strip on the landward side of the
    // two-way cycle track. Each pair shares a pace through both bends.
    auto promenade=[&](U id,float station,float offset,float speed,Outfit clothes,Action action=Stroll){
        Frame anchor=spin({station,offset,0},speed<0?pi:0.f);
        cast.push_back({Style(id,clothes),anchor,action,0,100.f,abs(speed)});
        cast.back().alongBayTrail=true;
    };
    promenade(949201,23.64f,.854f,-1.33f,Coach);
    promenade(949202,43.86f,3.412f,1.197f,Local,Talk);
    promenade(949203,42.37f,3.406f,1.197f,HomeJersey,Listen);
    promenade(949204,53.08f,.913f,-1.57f,WalkClub);
    promenade(949205,72.95f,3.618f,1.326f,Orange,Coffee);
    promenade(949206,80.73f,.851f,-1.11f,HomeJersey,Talk);
    promenade(949207,84.04f,.84f,-1.11f,Coach);
    promenade(949208,103.31f,3.531f,1.34f,Local);
    promenade(949209,102.82f,3.599f,1.085f,WalkClub,Listen);
    promenade(949210,101.56f,3.515f,1.085f,Local,Talk);
    promenade(949211,148.22f,.768f,-1.383f,Supporter);
    promenade(949212,173.51f,2.781f,1.48f,HomeJersey);
    promenade(949213,190.21f,.717f,-1.201f,Orange);
    Frame park=creek::southBank();
    auto visitor=[&](V p,float angle,Action action,Outfit outfit){
        still(park.point(p),park.dir(bearing(angle*deg)),action,outfit);
    };
    for(V q:{V(27.412f,15.138f,0),V(48.119f,14.213f,0),V(80.163f,16.39f,0)}){
        V p=basin::site(q.x,q.y,basin::groveHeight);
        visitor(p,49,Talk,Supporter);
        visitor(p+V(1.028f,.747f,0),-118,Coffee,Local);
    }
    for(float x:{56.42f,69.f,80.576f}){
        V p=basin::site(x,basin::trailY(x)-10.91f,basin::sandHeight(x));
        visitor(p,167,Seated,Local);
    }
    visitor(basin::site(66.8f,-13.68f,-1.59f),27,Listen,Coach);
    visitor(basin::site(66.421f,-12.38f,-1.59f),211,Talk,HomeJersey);
    visitor(basin::site(91.724f,-11.492f,-1.599f),168,CheckPhone,WalkClub);
    visitor(basin::site(118.f,-8.62f,-1.593f),123,HipRest,Orange);
    visitor(basin::site(116.92f,-9.61f,-1.593f),-56,Talk,Local);
    visitor(basin::site(137.73f,-14.66f,.36f),181,FoldArms,Local);
    visitor(basin::green(165.81f,11.42f),168,FoldArms,Local);
    visitor(basin::green(166.21f,10.22f),32,Talk,Coach);
    visitor(basin::green(175.32f,22.15f),198,CheckPhone,WalkClub);
    visitor(basin::green(175.99f,21.53f),143,Listen,Local);
    visitor(basin::green(196.54f,3.63f),191,HipRest,Supporter);
    visitor(basin::green(196.69f,2.09f),12,Talk,Coach);
    visitor(basin::green(186.83f,14.46f),136,Coffee,HomeJersey);
    visitor(basin::green(185.63f,13.61f),-63,Talk,Local);
    visitor(basin::green(207.09f,6.02f),57,Listen,Local);
    visitor(basin::green(206.04f,6.711f),237,FoldArms,Coach);
    // Friends sitting on the grass face the cove. Give them their own
    // style seeds so their placement is independent of the queue.
    auto picnic=[&](float x,float y,U id,Outfit outfit,float angle,float glance){
        V p=basin::green(x,y)+up*.046f;
        V dx=basin::green(x-.1f,y)-basin::green(x+.1f,y);
        V dy=basin::green(x,y+.1f)-basin::green(x,y-.1f);
        V normal=unit(cross(dx,dy));
        V look=bearing(angle*deg);
        Frame seat=facing(p,look-normal*dot(normal,look),normal);
        cast.push_back({Style(id,outfit),park.local(seat),Picnic,glance,0,0});
    };
    picnic(170.61f,-2.21f,949580,HomeJersey,196,-.346f);
    picnic(171.64f,-2.31f,949581,Local,143,.46f);
    picnic(184.88f,-4.35f,949576,Orange,201,-.59f);
    picnic(185.98f,-3.861f,949577,Local,144,.68f);
    picnic(155.66f,13.11f,949578,WalkClub,213,-.84f);
    picnic(156.79f,12.84f,949579,Coach,155,.31f);
    // The seats and customers use the kiosk's local axes.
    auto cafe=park.local(basin::kiosk());
    for(int table:{0,2,3,4}){
        for(int side:{-1,1}){
            if((table==4 || table==0) && side==1)continue;
            V p=basin::coffeeTable(table)+east*(.844f*side);
            V face=cafe.dir(V(-side*1.f,.19f*sinf(43.81f*table),0));
            cast.push_back({Style(949510+table*3+side,side==1?Supporter:Local),
                            facing(cafe.point(p),face),table%2?Seated:Lunch,side*.23f,0,0});
        }
    }
    for(float x:{140.77f,146.11f,147.15f,154.04f}){
        float y=7.94f-(x-134)*.48913f-1.f;
        visitor(basin::site(x,y,.483f),175,Seated,x<145?Orange:Local);
    }
    for(float x:{38.5f,39.74f,51.27f,61.64f,62.83f,78.21f}){
        V edge=basin::trail(x,5.68f);
        edge.z=.22f;
        visitor(edge,175+12.f*sinf(x*3.19f),Seated,x<50?RoadJersey:Local);
    }
    // Late arrivals at the three open bays, with staff facing the plaza.
    auto mainGate=[&](float x,float y,float heading,Action act,Outfit wear) {
        Frame f=creek::plazaGate();
        still(f.point({x,y,0}),f.dir(bearing(deg*heading)),act,wear,r.around(.36f));
    };
    for(int lane=-1;lane<=1;lane++){
        float x=6.37f*lane;
        mainGate(x+1.28f,3.05f,-134,Listen,Coach);
        mainGate(x+.34f,2.26f,52,Talk,HomeJersey);
        mainGate(x-.42f,1.06f,11,CheckPhone,lane?Supporter:Orange);
        mainGate(x-.2f,-.39f,-5,Coffee,lane?Local:Supporter);
        mainGate(x-1.21f,-.24f,78,Talk,lane?RoadJersey:HomeJersey);
    }
    mainGate(-9.74f,-4.36f,84,Talk,Coach);
    mainGate(-8.59f,-4.49f,-71,Listen,Orange);
    mainGate(-1.22f,-6.55f,-29,CheckPhone,Local);
    mainGate(-2.17f,-6.28f,111,Coffee,HomeJersey);
    mainGate(5.432f,-3.41f,48,Listen,Local);
    mainGate(6.282f,-2.62f,-128,Talk,Supporter);
    auto portwalker=[&](U id,float x,float y,float speed,Outfit kit,Action action=Stroll){
        Frame pose=facing({x,y,0},east*(speed>0?1.f:-1.f));
        cast.push_back({Style(id,kit),pose,action,0,180.f,abs(speed)});
        cast.back().alongArcade=true;
    };
    portwalker(617201,16.38f,3.118f,-1.21f,Business,Coffee);
    portwalker(617202,44.94f,7.653f,1.27f,HomeJersey,Talk);
    portwalker(617203,43.99f,8.636f,1.27f,Supporter,Listen);
    portwalker(617204,69.315f,3.118f,-1.321f,WalkClub);
    portwalker(617205,100.74f,7.443f,-1.128f,Local,Stroll);
    portwalker(617206,129.88f,3.174f,1.397f,Coach,CheckPhone);
    portwalker(617207,165.12f,8.33f,1.178f,Orange,Talk);
    portwalker(617208,166.11f,9.449f,1.178f,Business,Listen);
    portwalker(617209,191.37f,3.548f,-1.302f,WalkClub);
    portwalker(617210,212.75f,3.438f,1.126f,Local,Coffee);
    Seed tickets(78941);
    Frame right=creek::portwalk();
    for(float x:{33.29f,61.71f,86.59f,90.16f,93.74f,97.26f,101.33f,103.08f,137.51f,179.78f,219.6f}){
        for(int j=0;j<2;j++){
            V p=right.point({x+j*.991f,9.753f+tickets.around(.19f),.016f});
            still(p,right.y+right.x*tickets.around(.39f),j==0?Talk:Listen,
                  tickets.choose<Outfit>({Coach,RoadJersey,Local,Supporter,Orange}));
        }
    }
    for(float x:{19.83f,51.37f,72.17f,112.345f,154.62f,192.73f,208.14f,237.46f}){
        V p=right.point({x,1.107f,.013f});
        still(p,-right.y+right.x*tickets.around(.23f),tickets.chance(.41f)?CheckPhone:Stroll,Local);
    }
    for(float y:{-559.29f,-529.47f,-493.81f,-463.91f,-405.39f,-369.27f,-336.48f}){
        V p=pier40::dockEdge(y)-east*1.06f;
        still(p,east,Talk,tickets.chance(.517f)?Local:Business);
        if(tickets.chance(.71f))still(p-north*1.1f,unit(east+north),Listen,WalkClub);
    }
    for(int i=0;i<10;i++){
        V p{29.55f+2.314f*(i%2)+tickets.around(.367f),-571.74f+2.653f*(i/2)+tickets.around(.34f),quay};
        still(p,-east,CheckPhone,tickets.chance(.48f)?HomeJersey:Supporter);
    }
    // The promenade is narrow near the trees. Through traffic stays
    // outside the market queues and splits at the crosswalk.
    Seed fair(49002);
    auto shopper=[&](Frame f,V p,float angle,Action act,Outfit outfit=Local){
        V face=f.dir(bearing(angle*deg));
        still(f.point(p),face,act,outfit,fair.around(.39f));
    };
    auto localWalk=[&](U id,float x,float s,float speed,Outfit clothes,Action action=Stroll,float when=340) {
        pavement(id,x,s,when,speed,clothes,action,fair.around(.46f),id%5==0);
    };
    for(int i=0;i<21;i++){
        bool returning=i%2;
        float s=1302.28f+12.736f*i+fair.around(3.36f);
        float x=returning?2.743f:6.768f;
        float velocity=fair.range(1.056f,1.479f)*(returning?-1:1);
        Outfit clothes=fair.choose<Outfit>({Local,WalkClub,Business,Local,Coach});
        localWalk(65400+i,x,s,velocity,clothes,i%4==2?Coffee:Stroll);
        if(!returning&&i%6==2)localWalk(65500+i,x+1.066f,s+.076f,velocity,Local,Talk);
    }
    for(int i=0;i<11;i++){
        float s=1384.66f+10.141f*i+fair.around(2.81f);
        float x=i%2?11.57f:12.627f;
        localWalk(65700+i,x,s,i%2?1.215f:-1.171f,i%3?Local:Business,Stroll,348);
    }
    for(int i=0;i<13;i++){
        Frame f=waterfront::stall(1351.29f+4.283f*i,21.57f);
        shopper(f,{},fair.range(56,253),i%3?Listen:CheckPhone);
        if(i%3==1)shopper(f,{1.019f,.192f,0},-126,Talk,WalkClub);
    }
    for(int i=0;i<(int)std::size(waterfront::farmBooths);i++){
        if(i==3||i==7)continue;
        Frame f=waterfront::stall(waterfront::farmBooths[i],18.61f);
        shopper(f,{fair.around(.493f),-.031f,0},169+fair.around(28),i%3?Talk:FoldArms);
        shopper(f,{fair.around(.411f)-.27f,-2.099f,0},fair.around(16),i%2?HipRest:CheckPhone,i%3?Local:Business);
        if(i%3)shopper(f,{-.988f,-2.917f,0},37,Listen,WalkClub);
    }
    for(float s:waterfront::cafeTables){
        auto frame=waterfront::stall(s,16.538f);
        shopper(frame,{0,-.756f,0},0,Seated);
        if(fair.chance(.84f))shopper(frame,{0,.756f,0},180,Lunch);
    }
    for(int i:{1,3,4,6}){
        auto frame=waterfront::plazaBench(waterfront::forecourtBenches[i]);
        shopper(frame,{-.471f,0,0},6,Seated,i==4?Business:Local);
        if(i!=4)shopper(frame,{.586f,0,0},-11,Seated,WalkClub);
    }
    for(float s:{1296.19f,1319.47f,1357.98f,1370.316f,1391.67f,1406.23f,1421.67f,1428.71f,1455.65f,1479.42f}){
        Frame f=waterfront::frontage(s,8.913f);
        shopper(f,{},58,Talk,s>1410?Business:Local);
        shopper(f,{.874f,.38f,0},-117,Listen);
        if(fair.chance(.51f))shopper(f,{-.396f,.861f,0},142,Coffee,WalkClub);
    }
    for(float s:{1422.192f,1453.896f,1459.174f}){
        Frame f=waterfront::frontage(s,13.459f);
        shopper(f,{},145,CheckPhone,Business);
        shopper(f,{.866f,.072f,0},-99,Talk,Local);
    }
    Frame doors=waterfront::marketFront();
    shopper(doors,{1.218f,1.443f,.055f},-29,Talk,Local);
    shopper(doors,{.58f,2.39f,.055f},133,Listen,Business);
    shopper(doors,{-6.64f,.663f,.051f},161,CheckPhone);
    shopper(doors,{-9.849f,1.485f,.051f},-109,Coffee,WalkClub);
    shopper(doors,{-11.094f,1.32f,.051f},86,Talk);
    shopper(doors,{-14.025f,-2.724f,0},132,CheckPhone,Local);
    shopper(doors,{16.762f,.932f,.055f},175,HipRest,WalkClub);
    shopper(doors,{18.23f,.18f,.055f},-55,Talk,Local);
    shopper(doors,{17.54f,.82f,.055f},133,Listen);

    // Lunch crowd on the pier apron, then visitors along the rail.
    auto counter=waterfront::reds();
    shopper(counter,{2.098f,-1.796f,0},-26,CheckPhone,WalkClub);
    shopper(counter,{3.012f,-1.065f,0},-115,Coffee,Coach);
    shopper(counter,{-1.241f,-2.128f,0},32,HipRest);
    shopper(counter,{-.514f,.316f,0},-154,Talk,Local);
    shopper(counter,{-4.157f,-2.418f,0},29,Listen,Orange);
    shopper(counter,{-3.596f,-1.428f,0},-159,Talk,Supporter);
    for(float site:{374.266f,386.17f,416.6f,425.571f}){
        Frame f=waterfront::frontage(site,site>400?10.004f:10.14f).local(spin({},pi));
        shopper(f,{-.478f,0,0},1,Seated,Local);
        if(site<400)shopper(f,{.541f,0,0},-4,Lunch,WalkClub);
    }
    Frame divePatio=waterfront::frontage(432.416f,12.279f);
    for(int i:{0,2,3,4}){
        float x=(i%3-1)*2.744f,y=i<3?.201f:3.396f;
        shopper(divePatio,{x-.369f,y-.672f,0},4,Lunch,Local);
        shopper(divePatio,{x+.298f,y+.672f,0},175,Seated,Coach);
        if(i==0||i==4)shopper(divePatio,{x+.617f,y-.672f,0},-15,Seated,Local);
    }
    for(float site:{305.18f,381.55f,482.44f,561.866f,646.88f}){
        Frame f=waterfront::frontage(site,site<350?10.344f:8.514f);
        shopper(f,{},65,Coffee);
        shopper(f,{.931f,.305f,0},-116,Talk,site>500?Business:Local);
    }

    auto seaGate=waterfront::pierGate();
    for(int j=0;j<12;j++){
        float y=j*6.96f+fair.around(2.146f)+3.703f;
        if(j==2)y-=1.597f;
        float x=(j%3==2?1.56f:-1.556f);
        shopper(seaGate,{x,y,0},x>0?82:-78,j%3?HipRest:CheckPhone,j%2?WalkClub:Local);
        if(j%4==2)shopper(seaGate,{x,y+1.03f,0},118,Talk,Local);
    }
    for(float x:{-2.14f,1.27f,2.121f}){
        shopper(seaGate,{x,-7.632f+.419f*x,0},x>0?-94:20,x>2?Listen:CheckPhone);
    }
    Frame rest=waterfront::frontage(1177.61f,12.899f);
    for(int j:{0,1,4,5}){
        float x=j*3.86f-11.59f;
        shopper(rest,{x,-.576f,0},178,j==4?Lunch:Seated,j==5?Business:Local);
        if(j==1)shopper(rest,{x+.85f,-.57f,0},196,Seated,WalkClub);
    }
    auto loading=waterfront::postOffice();
    shopper(loading,{28.639f,1.573f,0},-76,Talk,Business);
    shopper(loading,{27.671f,1.796f,0},106,Listen,Local);
    shopper(loading,{11.361f,-1.453f,0},96,CheckPhone,Coach);
    shopper(loading,{-2.661f,-1.517f,0},-159,Coffee,Business);
    shopper(loading,{-2.918f,-2.676f,0},12,Talk,Business);
    // Through traffic follows the street, clear of the loading platforms
    // and the bay-side turnout at Pier 14.
    Seed quayWalk(48961);
    for(int i=0;i<57;i++){
        float site=187.66f+i*19.01f+quayWalk.around(7.62f);
        bool inbound=i%3==1;
        float arrival=234.46f+site*.0717f;
        float pace=quayWalk.range(1.116f,1.586f)*(inbound?-1:1);
        float offset=inbound?2.139f:6.736f;
        if(site<303&&inbound)offset=6.766f;
        if(site<379&&site>300)offset=inbound?2.738f:8.751f;
        if(site>362&&site<388)offset=6.931f;
        if(site>828&&site<1012&&!inbound)offset=6.071f;
        if(site>1012)offset=inbound?2.439f:7.713f;
        if(site>1140)offset=inbound?2.353f:7.973f;
        if(site>1196)offset=inbound?2.371f:7.736f;
        if(site>383&&site<463&&inbound)offset=6.637f;
        // Keep the bay-side balustrade clear for the pause at Howard.
        if(site>902 && site<1163 && !inbound)offset=3.317f;
        bool pair=!inbound&&i%4==2&&site<902;
        auto outfit=quayWalk.choose<Outfit>({Local,WalkClub,Local,Business,Coach,Orange});
        localWalk(62600+i,offset,site,pace,outfit,pair?Talk:i%4==1?Coffee:Stroll,arrival);
        if(pair)localWalk(62700+i,offset+1.093f,site+.302f,pace,Local,Listen,arrival);
    }
    // Leave a clear strip on the island for alighting passengers.
    for(float y:{-28.88f,-25.82f,-15.763f,-13.27f,-11.58f,-8.28f,5.45f,12.12f,15.11f,17.41f}){
        int side=y<-8.51f?-1:1;
        Frame station=roadFrame(folsomPlatform+y);
        V p=station.point({median+.832f*side,0,stationLevel});
        V direction=station.dir({float(side),fair.around(.52f),0});
        still(p,direction,fair.chance(.35f)?CheckPhone:Coffee,fair.chance(.52f)?Business:Local);
    }
    shopper(doors,{-1.084f,9.737f,.046f},-82,CheckPhone,Local);
    shopper(doors,{1.086f,11.872f,.046f},69,Coffee,WalkClub);
    shopper(doors,{-.248f,15.422f,.046f},4,HipRest,Business);
    shopper(doors,{.969f,15.318f,.046f},1,Talk,Local);
    Frame enter=doors.local(Frame({-.384f,5.66f,.042f}));
    cast.push_back({Style(966192,Local),enter,Stroll,.113f,358.84f,1.40f});
    cast.back().enteringMarket=true;
    cast.back().style.pack=true;
    Frame odoul=creek::odoulFront();
    shopper(odoul,{-7.87f,-9.117f,.009f},-41,Listen,Orange);
    shopper(odoul,{-8.55f,-8.335f,.009f},133,Talk,Local);
    shopper(odoul,{-5.48f,-6.243f,.009f},11,CheckPhone,HomeJersey);
    shopper(odoul,{-5.26f,-7.391f,.009f},-21,Talk,Supporter);
    shopper(odoul,{.213f,-8.267f,.009f},41,Coffee,Coach);
    shopper(odoul,{.798f,-7.38f,.009f},213,Listen,WalkClub);
    shopper(odoul,{3.697f,-11.629f,.009f},-32,CheckPhone,RoadJersey);
    shopper(odoul,{8.71f,-10.65f,.009f},65,Talk,HomeJersey);
    shopper(odoul,{9.843f,-10.228f,.009f},-93,Listen,Coach);
    shopper(odoul,{8.773f,-9.553f,.009f},128,HipRest,Business);
    shopper(odoul,{13.691f,-14.495f,.009f},149,Coffee,Local);
    shopper(odoul,{14.254f,-15.362f,.009f},-51,Talk,Orange);
    shopper(right,{19.74f,13.706f,-.01f},29,Listen,Local);
    shopper(right,{20.366f,14.562f,-.01f},-137,Talk,Coach);
    // Moving groups along the north waterfront. Stagger the passes so that the
    // two directions share the promenade even in front of the cruise queues.
    Seed visitors(416101);
    int index=0;
    for(float site=1587;site<4158;site+=visitors.range(7.9f,18.4f)){
        bool south=index%2;
        float pace=(south?-1.f:1.f)*visitors.range(1.158f,1.438f);
        float when=site<3345?372+(site-1570)*.0844f:522+(site-3345)*.1224f;
        // This pair clears the terminal number before the camera pans across the lawn.
        if(index==82)when-=6.84f;
        // The pair bound for the pier clears the line of sight to the clock.
        if(index==2)when-=6.1f;
        float x=(south?2.279f:7.326f)+visitors.around(.157f);
        auto clothing=visitors.choose<Outfit>({Local,WalkClub,Coach,Local,Local,Business});
        bool pair=!south&&visitors.chance(.683f);
        localWalk(739000+index,x,site,pace,clothing,pair?Talk:index%7==0?Coffee:Stroll,when);
        cast.back().style.pack=visitors.chance(.261f);
        if(pair)localWalk(740000+index,x+1.113f,site+visitors.around(.47f),pace,
                          visitors.chance(.38f)?WalkClub:Local,Listen,when);
        ++index;
    }
    auto visitorsAt=[&](Frame f,int size){
        float yaw=visitors.around(125);
        Frame group=f.local(spin({},yaw*deg));
        shopper(group,{},79+visitors.around(19),size==1?CheckPhone:Talk,Local);
        if(size>1)shopper(group,{1.119f,.161f,0},-96,visitors.chance(.34f)?Coffee:Listen,WalkClub);
        if(size>2)shopper(group,{.107f,1.083f,0},149,visitors.chance(.5f)?FoldArms:HipRest,Local);
        if(size>3)shopper(group,{1.288f,1.216f,0},-135,Talk,Coach);
    };
    using port::frontage;
    for(float y:{1577.5f,1601.f,1617.f,1636.f,1642.f,1668.f,1692.f,1727.f,1741.f,1748.f,1765.f,
           1798.f,1821.f,1836.f,1845.f,1861.f,1898.f,1933.f,1966.f,1978.f,2016.f,2043.f,
           2122.f,2140.f,2155.f,2163.f,2176.f,2179.8f,2182.f,2197.f,2216.f,2232.f,2245.f,
           2261.f,2278.f,2296.f,2322.f,2378.f,2421.f,2472.f,2504.f,2540.f,2568.f,2676.f,
           2681.f,2721.f,2758.f,2824.f,2857.f,2936.f,2958.f,2975.f,3035.f,3048.f,3099.f,
           3124.f,3136.f,3169.f,3183.f,3203.f,3214.f,3231.f}){
        float x=y<1692?15.f:y<1864?11.121f:y<1940?14.1f:y<2212?10.365f:
                y<2471?11.541f:y<2509?10.f:y<2883?10.524f:12.231f;
        if(y==2179.8f){
            shopper(frontage(y,11.57f),{},-24,Listen);
            continue;
        }
        if(y==2676)x=14.35f;
        if(y==2721)x=11.147f;
        if(y==2378||y==1978)x=9.878f;
        visitorsAt(frontage(y,x),visitors.index(3)+1);
    }
    for(int d:{-1,1}){
        for(int k=0;k<3;k++){
            Frame pier=frontage(port::pier7+d*(7.11f+4.21f*k),16.81f).local(spin({},pi));
            if(k!=1||d==1)shopper(pier,{-.34f,0,0},11,Seated);
            if(k==1)shopper(pier,{.571f,0,0},-29,Lunch,WalkClub);
        }
        for(int i=0;i<6;i++){
            Frame f=frontage(port::pier7,18.55f);
            shopper(f,{d*1.54f,3.786f+i*9.41f,.051f},88*d,i%2?Lean:CheckPhone);
        }
    }
    Frame pierCafe=frontage(port::cafe,16.73f);
    for(int j:{-3,-2,-1,1,2,3}){
        if(j==1)continue;
        shopper(pierCafe,{2.88f*j-.736f,-2.237f,0},84,Seated,Local);
        if(j!=-3)shopper(pierCafe,{2.88f*j+.736f,-2.237f,0},-81,Lunch,WalkClub);
    }
    shopper(pierCafe,{-.656f,-1.252f,0},-13,HipRest);
    shopper(pierCafe,{.478f,-1.916f,0},-39,CheckPhone,Coach);
    shopper(pierCafe,{.151f,-6.716f,0},-24,Listen);
    for(int j:{1,2,5}){
        Frame bench=frontage(2704.2f+8.118f*j,13.637f);
        shopper(bench,{.26f,0,0},179,j%2?Lunch:Seated,Local);
    }
    for(int j=0;j<7;j++){
        float y=2619.4f+j*10.74f;
        Frame lawn=frontage(y,visitors.range(16.43f,20.53f));
        shopper(lawn,{0,0,.137f},68,Picnic,WalkClub);
        if(j%2==0)shopper(lawn,{1.414f,.225f,.137f},-74,Picnic,Local);
    }
    Frame ticket=frontage(port::landing,24.908f);
    for(int d:{-1,1}){
        for(int line=0;line<3;line++){
            for(int i=0;i<6+line;i++){
                V q{d*(5.356f+i*1.232f)+visitors.around(.193f),-6.36f-line*1.479f+visitors.around(.214f),0};
                Action pose=visitors.choose<Action>({Listen,Talk,HipRest,CheckPhone,FoldArms,Coffee});
                shopper(ticket,q,d*(line==1?-84:82)+visitors.around(33),pose,i%3?Local:WalkClub);
            }
        }
        for(int j=0;j<4;j++)shopper(ticket,{d*(7.37f+j*3.776f),-1.15f,0},visitors.around(21),Listen);
        visitorsAt(ticket.local(Frame({d*3.71f,-3.476f,0})),3);
        visitorsAt(ticket.local(Frame({d*16.32f,-10.372f,0})),4);
        visitorsAt(ticket.local(Frame({d*2.152f,-12.69f,0})),3);
    }
    for(float s:{3241.f,3255.f,3261.f,3281.f,3294.f,3301.f,3329.f,3355.f,3370.f,3385.f,
                 3391.f,3401.f,3413.f,3425.f,3438.f,3445.f,3453.f,3458.f,3464.f,3469.f,
                 3472.f,3476.f,3539.f,3546.f,3553.f,3556.f,3563.f,3571.f}){
        int count=visitors.index(3)+2;
        float x=visitors.range(14.4f,18.2f);
        if(s==3355)x=19.178f;
        if(s==3476)x=13.78f;
        visitorsAt(frontage(s,x),count);
    }
    Frame court=frontage(port::midway,30.62f);
    for(int d:{-1,1}){
        for(float y:{-14.39f,-10.064f,-5.42f,-1.655f,2.84f,7.546f,10.206f,18.242f,
                    21.63f,25.3f,30.42f,38.47f,42.17f,48.6f,54.37f,60.67f,67.29f}){
            float x=d*visitors.range(2.36f,5.36f);
            visitorsAt(court.local(Frame({x,y,y>7?.041f:0})),visitors.index(3)+2);
        }
        for(float x:{11.97f,14.59f,16.57f,21.93f,24.78f,28.16f}){
            visitorsAt(court.local(Frame({d*x,-15.419f,0})),2+visitors.index(2));
        }
        for(float x:{11.68f,14.81f,18.14f,21.83f,24.97f,28.28f}){
            visitorsAt(court.local(Frame({d*x,-10.81f,0})),2+visitors.index(2));
        }
        shopper(court,{d*19.38f,-13.41f,0},178,Talk,Business);
        for(int j=1;j<6;j++){
            shopper(court,{d*7.18f,5.008f+j*9.153f,.059f},d*-84.f,j%2?Lunch:Seated);
        }
    }
    for(int j=0;j<7;j++)shopper(court,{j*1.122f-2.865f,25.228f,4.823f},-171,Lean);
    Frame berth=frontage(3722.6f,22.46f);
    for(int d:{-1,1}) {
        for(int j=0;j<3;j++){
            float x=d*(6.521f+7.38f*j);
            shopper(berth,{x+1.182f,-10.904f,0},178,Seated);
            if(j!=1)shopper(berth,{x+2.399f,-10.904f,0},192,Lunch,Local);
            visitorsAt(berth.local(Frame({x,-2.22f,.541f})),visitors.index(3)+2);
        }
        for(float x:{3.77f,10.44f,18.74f,26.53f,30.63f}){
            visitorsAt(berth.local(Frame({d*x,-8.011f,0})),2+visitors.index(2));
        }
        for(int j=0;j<6;j++){
            shopper(berth,{d*(1.724f+visitors.around(.224f)),-1.168f-1.33f*j,j<=1?.541f:j==2?.272f:0},
                    visitors.around(16),j%2?Listen:CheckPhone);
        }
    }
    // Jefferson Street visitors pause outside the walking lanes. Seat
    // positions share the table and bench axes with the market geometry.
    for(float y:{3763.f,3773.f,3799.f,3812.f,3829.f,3883.f,3896.f,3909.f}){
        Frame seat=frontage(y+3.54f,10.182f);
        shopper(seat,{-.392f,-.087f,0},174,Seated);
        if(y!=3773&&y!=3883)shopper(seat,{.496f,-.087f,0},188,Lunch,WalkClub);
    }
    for(float y:{3771.f,3797.f,3803.f,3816.f,3822.f,3835.f,3839.f,3845.f,3849.f,3858.f,3863.f,
                 3871.f,3876.f,3886.f,3892.f,3899.f,3908.f,3915.f,3924.f,3929.f,3933.f,3939.f,
                 3946.f,3957.f,3962.f,3968.f,3972.f,3979.f,3989.f,3993.f,3999.f,4005.f,4010.f,
                 4014.f,4020.f,4026.f,4030.f,4055.f,4066.f,4071.f,4083.f,4106.f}){
        visitorsAt(port::inland(y,-14.236f),2+visitors.index(3));
    }
    Frame wheel=port::observationWheel();
    for(int j=0;j<3;j++){
        for(int i=0;i<8;i++){
            V p{1.064f+1.332f*i+visitors.around(.124f),-10.218f-1.51f*j+visitors.around(.125f),0};
            shopper(wheel,p,j==0?visitors.around(23):j==1?-86:87,
                visitors.choose<Action>({CheckPhone,Coffee,Listen,Talk,FoldArms}),i%2?WalkClub:Local);
        }
    }
    for(V p:vector<V>{{-11.57f,-11.4f,0},{-7.8f,-10.9f,0},{-4.81f,-12.823f,0},{-1.218f,-13.81f,0},
                       {14.82f,-2.281f,0},{12.47f,-13.219f,0},{14.463f,-8.53f,0}}){
        visitorsAt(wheel.local(Frame(p)),2+visitors.index(3));
    }
    for(float y:{3776.f,3788.f,3804.f,3815.f,3826.f,3831.f,3874.f,3884.f,3891.f,3913.f})
        visitorsAt(frontage(y,visitors.range(12.6f,15.483f)),visitors.index(3)+2);
    for(int j=-1;j<=1;j++){
        Frame dining=frontage(3902.23f,19.23f);
        for(int d:{-1,1})shopper(dining,{j*3.214f+d*.736f,-3.728f,0},d*-81,Seated,Coach);
    }
    for(float y:{3920.f,3926.f,3930.f,3938.f,3948.f,3952.f,3956.f,3961.f,3969.f,3974.f,3985.f,
                 3991.f,3996.f}){
        Frame bakery=frontage(y,11.447f);
        shopper(bakery,{},visitors.around(83),visitors.choose<Action>({Talk,Listen,Coffee,HipRest}));
        if(y!=3938&&y!=3974)shopper(bakery,{1.12f,.127f,0},-68,CheckPhone,WalkClub);
    }
    for(float y:{4007.f,4011.f,4016.f,4024.f,4029.f,4034.f}){
        Frame site=frontage(y,12.841f);
        visitorsAt(site,2+visitors.index(2));
        visitorsAt(frontage(y,18.985f),visitors.index(2)+2);
        visitorsAt(frontage(y,25.793f),visitors.index(3)+2);
    }
    Frame tables=roadFrame(4020).local(Frame({0,0,quay}));
    for(int j=-2;j<=2;j++){
        for(float x:{28.9f,32.12f}){
            shopper(tables,{x-.736f,j*3.038f,0},85,j%2?Lunch:Seated);
            if(j!=1)shopper(tables,{x+.736f,j*3.038f,0},-87,j%2?Seated:Lunch,Local);
        }
    }
    for(int i=0;i<5;i++){
        Frame counter=roadFrame(4055.62f).local(Frame({11.216f+10.513f*i,0,quay}));
        for(int j=-3;j<=3;j++){
            shopper(counter,{j*1.121f,-2.147f+visitors.around(.184f),0},visitors.around(31),
                    visitors.choose<Action>({Listen,HipRest,CheckPhone,Coffee,Talk}));
        }
        visitorsAt(counter.local(Frame({1.73f,-4.31f,0})),3);
        visitorsAt(counter.local(Frame({-2.41f,-4.719f,0})),2);
    }
    // Small groups in the sun by O'Doul Gate, outside the shadow of
    // the canopy. Leave the gap between the palms and the statue clear.
    shopper(odoul,{-6.12f,-16.21f,.009f},134,Talk,HomeJersey);
    shopper(odoul,{-5.48f,-17.33f,.009f},-39,Listen,Orange);
    shopper(odoul,{-4.49f,-16.38f,.009f},-122,Coffee,Coach);
    shopper(odoul,{-.52f,-13.81f,.009f},29,HipRest,Supporter);
    shopper(odoul,{.24f,-12.93f,.009f},-136,Talk,RoadJersey);
    shopper(odoul,{6.53f,-22.11f,.009f},112,Listen,Supporter);
    shopper(odoul,{7.88f,-22.72f,.009f},-83,Talk,HomeJersey);
    shopper(odoul,{7.37f,-21.57f,.009f},-168,FoldArms,Local);
    shopper(odoul,{17.31f,-18.58f,.009f},-113,CheckPhone,Orange);
    shopper(odoul,{18.42f,-19.38f,.009f},-58,Talk,Coach);
    shopper(odoul,{17.72f,-20.24f,.009f},3,Listen,Supporter);
    // Keep walking and gestures at real cadence. Each pedestrian keeps
    // the position they held at their closest encounter on the long walk.
    vector<float> closest(cast.size(),sqr(150.f));
    for(int sample=0;sample<=wharf::seconds*10;sample++){
        float elapsed=sample*.1f;
        float time=wharf::sceneTime(elapsed);
        V eye=cameraPath(elapsed);
        for(size_t i=0;i<cast.size();i++){
            Pedestrian &person=cast[i];
            if(person.speed<=0 && !person.queue.active())continue;
            V position=person.location(time).p;
            float d=length2(position-eye);
            if(d>=closest[i]||!person.onRoute(time,position))continue;
            closest[i]=d;
            person.timeOffset=time-elapsed;
        }
    }
    return cast;
}
}

void people(Mesh &m,Params &p,float elapsed){
    static const auto residentsList=residents();
    for(auto &person:residentsList) {
        float t=elapsed+person.timeOffset;
        float center=p.elapsed+person.timeOffset;
        Frame placement=person.location(center);
        V delta=placement.p+up-p.open.pos;
        float distance=length(delta);
        float ahead=dot(p.open.forward,delta);
        if(distance>247 || (distance>20 && ahead<distance*.21f))continue;
        if(distance>106 && ahead<distance*.684f) continue;
        if(!person.onRoute(center,placement.p))continue;
        int lod=distance>88?0:distance>31?1:distance>15?2:3;
        // Hold detail on the nearest silhouettes for their entire pass.
        if(person.principal && distance<52)lod=max(2,lod);
        if(person.principal && distance<28)lod=3;
        auto frame=m.place(person.location(t));
        auto &style=person.style;
        Pose pose=person.pose(t);
        Figure{m,style,pose,lod}.render();
    }
}
