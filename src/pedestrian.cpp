#include "pedestrian.hpp"

namespace passersby {
Style::Style(U ident,Outfit fashion):id(ident),outfit(fashion) {
    Seed r(733374u*id+77131u);
    woman=r.chance(.476f);
    scale=r.range(woman?.891f:.953f,woman?1.001f:1.094f);
    width=r.range(.924f,1.128f);
    build=r.range(.895f,1.191f);
    waist=width*(woman?.853f:.974f)*(.56f+.47f*build);
    shoulder=width*(woman?.865f:.956f);
    hip=width*(woman?1.058f:.984f);
    arm=r.range(.914f,1.078f)*width*(woman?.88f:1.008f);
    leg=hip*r.range(.928f,1.101f);
    head=r.range(.96f,1.037f)*(woman?.975f:1.014f);
    bias=r.around(.054f);
    phase=r();
    tempo=r.range(.91f,1.112f);
    hairdo=woman?r.choose<Hairdo>({Pony,Pony,Loose,Bun,Curls,Loose}):
                  r.choose<Hairdo>({Crop,Crop,Crop,Shaven,Curls,Crop});
    beard=!woman && r.chance(.31f);
    skin=mat(r.choose<U>({0xe1b498,0xd49a77,0xb87550,0xc68565,0xe1ac8a,0x804d34,0x663e2b,
                           0xd8a87f,0x986247,0xe6bda8,0xc68c68,0xe0ab87,0xbb8967,0xa87651}),Skin);
    U pigment=r.choose<U>({0x211a18,0x211c19,0x151619,0x120f0f,0x2d211c,0x403028,0x6e4c32,
                           0x674531,0x4a3326,0x1a1312,0x271c1b,0x191716});
    if(r.chance(.179f)) pigment=r.choose<U>({0xb28c5a,0xd6ba88,0xa47750,0x825238,0x8a8179,0xb9b1a9});
    hair=mat(pigment,Hair);
    if(outfit==Supporter) outfit=r.choose<Outfit>({HomeJersey,RoadJersey,Orange,Coach,HomeJersey,Coach});
    printed=outfit==HomeJersey || outfit==RoadJersey || outfit==Orange;
    bool fan=printed || outfit==Coach;
    cap=r.chance(fan?.78f:.189f);
    shades=r.chance(fan?.468f:.32f);
    shorts=r.chance(fan?.32f:.205f) && outfit!=Business;
    pack=r.chance(fan?.102f:.281f);
    hood=(outfit==Coach || outfit==Local) && r.chance(.337f);
    longSleeve=hood || outfit==Coach || outfit==Business || r.chance(printed?.207f:.402f);
    hat=fan?(r.chance(.865f)?obsidian:orange):cotton(r.choose<U>({0x303443,0xa69373,0x262422,0xe0ded2,0x4a5962,0x76281a}));
    shirt=cotton(r.choose<U>({0x19191b,0xe7e5de,0xb2b3b8,0x404d5f,0x764439,0x796356,0x444236,0xf1eee5,
                              0x9a9a93,0x1c2636,0x7f929a,0x333f40,0x2c4451,0x598086,0xbaa07d,0x12141a,
                              0x7a879c,0x5a656a,0x9a6248,0xe3d7cc,0x344665,0x2a303a,0xC26a45,0x46625e}));
    if(woman && r.chance(.37f))
        shirt=cotton(r.choose<U>({0xd5a291,0xe4dfd1,0xc4a483,0xd5ccbb,0x9daab6,0x7c7368,0x89717e}));
    if(outfit==Business) shirt=cotton(r.choose<U>({0xb7cad6,0xd9dedc,0xaec1cf,0x818896}));
    if(outfit==Coach) shirt=r.chance(.64f)?obsidian:r.chance(.5f)?orange:cotton(0x474848);
    if(outfit==HomeJersey) shirt=mat(0xefe7d4,Jersey);
    if(outfit==RoadJersey) shirt=mat(0xa8acaa,Jersey);
    if(outfit==Orange) shirt=mat(r.chance(.44f)?0x141519:0xec521e,Jersey);
    edging=fan?orange:tint(shirt,.885f);
    mark=printed && (shirt&0xffffff)==0x141519?orange:obsidian;
    sleeve=printed && longSleeve?obsidian:shirt;
    trousers=mat(r.choose<U>({0x27394a,0x212936,0x3f5062,0x425771,0x181c23,0x29292b,0x1c1e26,
                               0x7087a1,0x1b2432,0x17191f,0x5f6063,0x476178,0x8392a0,0x9f8c70}),Denim);
    if(shorts) trousers=cotton(r.choose<U>({0x2f3a46,0xaca08c,0x616455,0x1c2532,0xa08f76,0x313035,0x54595e}));
    if(outfit==WalkClub || (woman && r.chance(.47f))) trousers=mat(r.chance(.73f)?0x1b1b21:0x313442,Fabric);
    shoes=mat(r.choose<U>({0x20242a,0x18191b,0xeae6de,0xd4d3cc,0x303643,0x827568,0xaaa7a4,0xe6e4db,0x46434a,0x302520,0x5c6469}),Shoe);
    sole=mat(r.chance(.826f)?0xdddcd4:0x29292c,Rubber);
    bag=cotton(r.choose<U>({0x373940,0x1c1e23,0x403831,0x47545a,0x2e3337,0x282f35,0x786354}));
}

namespace {
// Heel strike, planted mid-stance, toe pivot, and swing recovery. The
// planted sole travels at exactly the negative of the root velocity.
// Keep the shoes in place while an idle person transfers weight. The
// resting stride and which foot leads are independent of the walking cycle.
Frame restFoot(int side,const Style &s) {
    float spread=s.width*mix(.082f,.164f,random01(s.id+1837));
    float stagger=.145f*(2*random01(s.id+281)-1);
    float toe=mix(.053f,.32f,random01(s.id+732+side));
    return spin({side*spread,side*stagger,0},-side*toe+s.bias);
}

Frame stepFoot(int side,float cycle,float stride,const Style &style,float motion) {
    float y=stride*(.239f-cycle);
    float f=sat((cycle-.579f)/.421f);
    y+=stride*smooth(0,1,f);
    float lift=sqr(sinf(pi*f))*(.055f+.028f*sinf(tau*f));
    float toe=smooth(.387f,.659f,cycle)*(1-smooth(.708f,.946f,cycle));
    float heel=1-smooth(.0f,.093f,cycle)+smooth(.834f,.961f,cycle);
    float x=side*(.068f*style.width+.024f*sqr(sinf(pi*f)));
    float tilt=.177f*heel-.738f*toe;
    lift*=motion;
    tilt*=motion;
    Frame planted=restFoot(side,style);
    V origin=mix(planted.p,V(x,y,0),motion)+up*lift;
    auto angle=spin({},mix(atan2f(planted.x.y,planted.x.x),-side*(.081f+style.bias),motion));
    float onToe=smooth(.156f,.399f,cycle)*(1-smooth(.66f,.928f,cycle));
    float shoeSize=style.woman?.925f:1.f;
    V pivot{0,shoeSize*mix(-.063f,.167f,onToe),0};
    auto roll=pitch({},tilt);
    roll.p=origin+angle.dir(pivot-roll.dir(pivot));
    // Keep the rounded heel and toe in contact as weight rolls forward.
    float underside=0;
    for(V profile:{V(0,-.078f,.004f),V(0,-.045f,0),V(0,.146f,0),
                   V(0,.181f,.012f),V(0,.2f,.019f)}) {
        profile.y*=shoeSize;
        underside=min(underside,roll.dir(profile).z);
    }
    roll.p.z=lift-underside;
    return Frame(roll.p).local(angle).local(pitch({},tilt));
}

// Take one short step at a time. The two feet have fixed world-space
// contact points as the body accelerates, turns, moves and decelerates.
Frame queueFoot(int side,const Style &s,QueueMove q,float t,int count,int first) {
    Frame rest=restFoot(side,s);
    float phase=q.phase(t,count);
    int parity=side==first?0:1;
    int swing=parity+2*int(floorf(max(0.f,phase-parity)*.5f));
    float u=sat((phase-swing-.061f)/.887f);
    auto contact=[&](int index) {
        if(index<0) return spin({},q.angle).local(rest);
        bool closing=index>=count-1;
        float along=q.distance*min(1.f,(index+1.f)/count);
        V across=closing?V(rest.p.x,.49f*rest.p.y,0):V(side*.073f*s.width,0,0);
        float yaw=closing?atan2f(rest.x.y,rest.x.x):-side*(.093f+s.bias);
        return spin(q.offset(along,s)/s.scale+across,yaw);
    };
    Frame from=contact(swing-2),to=contact(swing);
    float blend=smooth(0,1,u);
    V pos=mix(from.p,to.p,blend)-q.offset(q.travel(t),s)/s.scale;
    float lift=sqr(sinf(pi*u));
    float strength=sat(length(to.p-from.p)/.95f);
    pos.z+=lift*(.039f+.039f*strength+.022f*sinf(tau*u));
    pos.x+=side*.021f*lift;
    float tilt=(-.43f*blob(u-.234f,.191f)+.141f*blob(u-.839f,.134f))
               *smooth(0,.18f,u)*smooth(1,.923f,u)*strength;
    pos.z+=sinf(fabsf(tilt))*(tilt<0?.178f:.069f);
    float yaw=atan2f(mix(from.x.y,to.x.y,blend),mix(from.x.x,to.x.x,blend));
    return spin({},-q.yaw(t)).local(spin(pos,yaw)).local(pitch({},tilt));
}
}

Pose::Pose(const Style &s,Action action,float speed,float turn,float t,float distance,QueueMove queue):time(t) {
    bool moving=speed>.001f;
    bool picnic=action==Picnic;
    sitting=action==Seated || action==Lunch || picnic;
    phone=action==CheckPhone;
    cup=action==Coffee;
    float rate=(.938f+.228f*(speed-1.34f))*s.tempo;
    float cycle=t*rate+s.phase+.004f*sinf(2.61f*t+23.62f*s.phase)+.009f*sinf(.81f*t+56*s.phase);
    float stride=speed/(rate*s.scale);
    float motion=distance>=0?smooth(.0f,.63f,speed):float(moving);
    if(distance>=0){
        cycle=distance/1.357f+s.phase;
        stride=1.357f/s.scale;
    }
    int count=0,first=1;
    if(queue.active()){
        count=max(2,int(roundf(queue.distance/(.604f*s.scale))));
        first=queue.angle<-.17f?1:queue.angle>.17f?-1:s.id%2?1:-1;
        cycle=.5f*(queue.phase(t,count)-.948f)+(first<0?.5f:0);
        if(phone)phoneHand=-1;
        if(queue.readerOffset>0 && phone) {
            float age=t-queue.release-wharf::scanDelay;
            scanning=smooth(-.515f,-.062f,age)*smooth(.363f,.046f,age);
        }
    }
    step=moving || distance>=0?tau*cycle:0;
    float clock=t*s.tempo+27.13f*s.phase;
    breath=sinf(1.82f*clock+.27f*sinf(clock));
    float talking=action==Talk || action==Lunch;
    speaking=talking*smooth(-.46f,.21f,sinf(1.83f*clock)+.32f*cosf(clock*3.61f));
    float gesture=sinf(2.73f*clock)+.36f*cosf(5.12f*clock);
    float swing=motion*cosf(step-.038f);
    float supporting=s.id%2?1.f:-1.f;
    float transfer=smooth(-.7f,.66f,sinf(.529f*clock)+.379f*cosf(.95f*clock+4*s.phase));
    float weight=supporting*(.88f-1.53f*transfer)*(1-motion)*float(!sitting);
    float idleShift=.010f*sinf(clock*.73f)+.063f*weight+.15f*s.bias;
    float shift=mix(idleShift,.024f*sinf(step+.21f)+.002f*sinf(clock*2.31f),motion);
    float bounce=mix(.0026f*breath+.009f*weight*weight,-.0155f*cosf(2*step-.28f)+.0021f*breath,motion);
    float twist=(.079f+.017f*breath)*swing+.033f*cosf(clock*.85f);
    twist+=weight*.043f+(1-motion)*(.096f*cosf(41*s.phase)-.211f*turn*speaking);
    float sway=mix(.032f*breath+.127f*weight,.065f*sinf(step+.17f),motion);
    // Sound from left field reaches the wharf a little over a second after
    // contact. One supporter turns to the park, then pumps her fist once.
    float cheer=s.id==10458?smooth(56.76f,57.29f,t)*(1-smooth(57.98f,58.68f,t)):0;
    float pump=cheer*(1-.49f*blob(t-57.65f,.147f));
    grip=s.id==10458?smooth(56.69f,57.13f,t)*(1-smooth(58.19f,58.72f,t)):0;
    twist+=.115f*cheer;
    sway+=.064f*cheer;
    // A standing leg extends almost fully. Staggering the feet lowers
    // the hip by the sagittal reach of the leg, leaving the other knee soft.
    float stagger=restFoot(1,s).p.y;
    float standing=.968f-.528f*stagger*stagger-.007f*abs(weight);
    float z=sitting?.47f/s.scale+.096f:mix(standing,.932f+.007f*pump,motion);
    float pitchForward=(sitting?.177f+s.bias:mix(.011f+.614f*s.bias,.062f,motion))+.019f*sinf(clock*.78f);
    if(picnic){
        z=.131f;
        pitchForward=(s.id%2?-.126f:.138f)+.025f*breath;
    }
    if(action==Lean) pitchForward+=.168f;
    if(phone) pitchForward+=.08f+.17f*scanning;
    bend=pitchForward;
    hips={shift,motion*.006f*sinf(step*2),z+bounce};
    if(sitting)hips.x*=.47f;
    V hipCenter=hips+up*.053f;
    upper=spin(hipCenter,-twist);
    upper=upper.local(pitch({},-pitchForward));
    upper=upper.local(::turn({},north,-.39f*sway+.083f*weight));
    upper.p-=upper.z*.053f;
    float attention=smooth(-.22f,.55f,sinf(clock*1.273f+1.71f)+.52f*sinf(.671f*clock));
    glance=turn*(.12f+.88f*attention)+.131f*sinf(clock*.81f)+.057f*cosf(1.937f*clock);
    float nod=-.029f+.026f*breath-.019f*cosf(2*step)*motion+talking*.047f*gesture;
    if(action==Listen || action==FoldArms)
        nod+=.079f*blob(sinf(clock*.797f),.31f)*sinf(clock*6.79f);
    if(action==CheckPhone) {
        glance*=.32f;
        if(queue.readerOffset>0)glance+=.33f*scanning;
    }
    float viewing=queue.readerOffset>0?smooth(1.31f,.51f,t-queue.release-wharf::scanDelay):1.f;
    nod+=phone?-.436f*viewing:action==Lean?-.148f:action==Lunch?-.13f:0;
    if(s.id==10458) {
        float focus=smooth(56.27f,56.75f,t)*(1-smooth(58.19f,58.75f,t));
        float share=smooth(58.21f,58.81f,t)*(1-smooth(59.21f,60.17f,t));
        glance=mix(glance,.043f+.052f*breath,focus)+.32f*share;
        nod+=.102f*focus+.047f*pump+.075f*share;
    }
    if(s.id==84296) {
        glance-=.24f*blob(t-57.72f,.68f);
        nod+=.073f*blob(t-56.96f,.42f);
    }
    head=upper.local(spin({-.263f*shift,.034f,.635f+.002f*breath},glance));
    head=head.local(pitch({},nod+.74f*pitchForward)).local(::turn({},north,.025f*gesture-.54f*s.bias));

    for(int d:{-1,1}){
        auto &limb=d>0?right:left;
        limb.hip=hips+V(.086f*d*s.hip,.028f*d*swing,.071f*sway*d-.005f*weight*d);
        float phase=fract(cycle+(d>0?0.f:.5f));
        if(picnic){
            float reach=d==supporting?.539f:.777f;
            limb.foot=spin({d*.187f*s.width,reach,.008f},-d*.23f);
        }else if(sitting)limb.foot=spin({d*.152f*s.width,.49f+1.88f*s.bias*d,0},-d*.19f+s.bias);
        else if(queue.active())limb.foot=queueFoot(d,s,queue,t,count,first);
        else if(moving)limb.foot=stepFoot(d,phase,stride,s,motion);
        else limb.foot=restFoot(d,s);
        limb.ankle=limb.foot.point({0,0,.092f});
        // Soften the last few degrees of extension. Rigid clamping of the
        // two-bone solution produces a discontinuity on long heel strikes.
        float reach=length(limb.ankle-limb.hip)-.883f;
        float stretch=.25f*(reach+sqrtf(sqr(reach)+.00041f));
        limb.knee=joint(limb.hip,limb.ankle,.448f+stretch,.435f+stretch,V(.113f*d,1,.09f));
        if(picnic)limb.knee=joint(limb.hip,limb.ankle,.448f,.435f,V(.63f*d,0,1));
        else if(sitting)limb.knee=V(d*.13f*s.hip,.432f,.504f+.013f*breath);
        float drop=d*(.0047f*swing+.016f*weight)+.009f*abs(s.bias)*16;
        limb.shoulder=upper.point({d*.192f*s.shoulder,.009f+.011f*motion*d*swing,.452f+.003f*breath-drop});
        float amplitude=(s.pack?.254f:.288f)+.19f*(speed-1.21f)+s.bias+.025f*breath;
        float lag=.196f+.057f*sinf(clock*1.57f)+.634f*s.bias;
        float pendulum=mix(.027f*gesture,-amplitude*d*cosf(step-lag),motion);
        float shoulder=(s.woman?.113f:.097f)+s.bias*.76f+.031f*abs(swing)+.041f*weight*d;
        float flexion=.423f+.07f*sinf(clock+.29f*d)+.226f*pendulum+.042f*sinf(2*step+s.phase);
        flexion+=.191f*(.5f-random01(s.id+771+d));
        float extension=pendulum-.154f;
        if(action==Talk && d==(s.id%3?1:-1)) {
            float emphasize=.17f+.83f*smooth(-.41f,.571f,sinf(clock*1.47f)+.24f*gesture);
            extension+=(.211f+.123f*gesture)*emphasize;
            flexion+=(.941f+.231f*sinf(clock*1.514f))*emphasize;
            shoulder+=.327f*emphasize*(.88f+.39f*gesture);
        }
        if(cup && d==1) {extension=.061f+.069f*pendulum;flexion=1.39f+.137f*breath;}
        if(phone && d==phoneHand) {
            extension=mix(extension*.63f,.156f+.07f*pendulum,viewing);
            flexion=mix(flexion,1.821f+.059f*breath,viewing);
            shoulder+=.178f*scanning;
        }
        if(sitting) {
            extension=action==Lunch?.407f:.24f;
            flexion=action==Lunch?1.469f+.12f*d*gesture:1.18f+s.bias*d*1.88f;
            shoulder=.059f;
        }
        if(action==Lean){extension=.57f;flexion=1.031f;}
        if(d==1 && s.id==10458){
            limb.shoulder.z+=.021f*pump;
            shoulder=mix(shoulder,1.124f,cheer);
            extension=mix(extension,1.009f,cheer)+1.167f*pump;
            flexion=mix(flexion,1.698f,cheer)-.748f*pump;
        }
        V arm=unit({shoulder*d,sinf(extension),-cosf(extension)});
        float angle=extension+flexion;
        float inward=sitting?.311f:.054f+.18f*sat(pendulum*2.3f);
        if(phone && d==phoneHand)inward=mix(inward,.61f,viewing);
        if(d==1)inward=mix(inward,.137f,cheer);
        V fore=unit({-inward*d,sinf(angle),-cosf(angle)});
        limb.elbow=limb.shoulder+upper.dir(arm)*.305f;
        limb.wrist=limb.elbow+upper.dir(fore)*.258f;
        if(picnic){
            // One arm draped over a bent knee or resting back on the mat.
            bool support=s.id%2 && d!=supporting;
            V goal=support?V(.279f*d,-.316f,.056f):limb.knee+V(-d*.066f,.031f,.063f);
            V reach=goal-limb.shoulder;
            limb.wrist=limb.shoulder+unit(reach)*min(.555f,length(reach));
            limb.elbow=joint(limb.shoulder,limb.wrist,.305f,.258f,V(.71f*d,-.37f,-1));
        }
        if(!sitting){
            // A relaxed hand rests on a hip or across the opposite arm.
            // Ease back into the arm swing as the queue starts to move.
            float rest=1-motion;
            V target{};
            if(action==FoldArms){
                target={-.049f*d,.191f,.276f+.05f*d};
            }else if(action==HipRest && d==int(supporting)){
                target={d*(.185f*s.waist+.009f),.075f,.121f};
            }else if(phone && d!=phoneHand && s.id%3==0){
                target={-.02f,.298f,.239f+.014f*breath};
            }else rest=0;
            if(rest>0){
                V goal=upper.point(target);
                V pole=upper.dir(V(.82f*d,-.52f,-.86f));
                V jointAtRest=joint(limb.shoulder,goal,.305f,.258f,pole);
                limb.elbow=mix(limb.elbow,jointAtRest,rest);
                limb.wrist=mix(limb.wrist,goal,rest);
            }
        }
        if(scanning>0 && d==phoneHand){
            // Track the reader in gate space while the shoulder passes it.
            // Limit the reach, then guide the elbow down and out.
            V target{.037f-queue.readerOffset,wharf::firstFan-.173f,1.073f};
            V goal=spin({},-queue.yaw(t)).dir(target-queue.offset(distance,s))/s.scale;
            V reach=goal-phoneOffset()-limb.shoulder;
            V scanWrist=limb.shoulder+unit(reach)*min(.557f,length(reach));
            V pole=upper.dir(V(-.739f,-.48f,-.703f));
            V elbowDir=unit(limb.elbow-limb.shoulder);
            V jointPole=mix(elbowDir,pole,scanning);
            limb.wrist=mix(limb.wrist,scanWrist,scanning);
            limb.elbow=joint(limb.shoulder,limb.wrist,.305f,.258f,jointPole);
        }
        V wrist=unit(limb.wrist-limb.elbow);
        float hang=cup||phone||sitting||action==FoldArms?.006f:.279f+.045f*sinf(step+.29f);
        Frame hand=stand(limb.wrist,unit(wrist-up*hang),upper.x);
        float turnHand=d*(.231f+.167f*swing*d+.113f*breath);
        if(d==1)turnHand+=.49f*cheer;
        limb.hand=hand.local(spin({},turnHand));
    }
}

void Figure::render(){
    auto size=m.place(scaled({},V(s.scale)));
    body();
    for(int d:{-1,1}){
        leg(d);
        trainer(d);
        arm(d);
        fingers(d);
    }
    {
        auto torso=m.place(p.upper);
        clothes();
        if(s.pack && !p.sitting) backpack();
    }
    {
        auto head=m.place(p.head.local(scaled({},V(s.head))));
        portrait();
        hair();
        if(s.shades) glasses();
        if(s.cap) baseballCap();
    }
}
}
