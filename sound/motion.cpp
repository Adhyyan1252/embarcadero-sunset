// Playback positions for the stereo mix, using the same deterministic
// paths and stride phases as the renderer. No geometry is built here.
#include "scene.cpp"
#include "population.cpp"
#include "traffic.cpp"
#include "bikeroutes.hpp"

int main(){
    FILE *listener=fopen("sound/listener.csv","w");
    FILE *road=fopen("sound/road.csv","w");
    FILE *fans=fopen("sound/fans.csv","w");
    FILE *rails=fopen("sound/rails.csv","w");
    FILE *bikes=fopen("sound/bikes.csv","w");
    FILE *gates=fopen("sound/gates.csv","w");
    fprintf(gates,"scan,turn,x,y,z\n");
    for(int portal=0;portal<2;portal++){
        for(int side:{-1,1}){
            float x=wharf::gateCenter(portal)+(side-1)*wharf::ticketLane;
            V reader=wharf::kingFront().point({x,.1f,1.02f});
            float scan=wharf::gateRelease(portal,side);
            float turn=scan+wharf::queueRamp*.5f+(wharf::firstFan+.438f)/wharf::queueSpeed;
            fprintf(gates,"%.5f,%.5f,%.5f,%.5f,%.5f\n",scan+wharf::scanDelay,turn,reader.x,reader.y,reader.z);
        }
    }
    fclose(gates);
    auto cast=residents();
    auto fleet=schedule();
    auto crossings=creek::crossings();
    FILE *creekPoints=fopen("sound/creek.csv","w");
    fprintf(creekPoints,"station,x,y,z\n");
    for(float s:{140.f,155.f,creek::hinge,181.f,194.f,creek::spanEnd}){
        V p=creek::at(-11.39f,s,-quay+.19f);
        fprintf(creekPoints,"%.4f,%.4f,%.4f,%.4f\n",s,p.x,p.y,p.z);
    }
    fclose(creekPoints);
    fprintf(listener,"t,x,y,z,rx,ry,fx,fy,cycle,shot,scene\n");
    fprintf(rails,"t,x,y,along,speed,doors,x1,y1,x2,y2,run,door_x,door_y\n");
    fprintf(bikes,"id,t,x,y,travel\n");
    fprintf(road,"id,t,x,y,lane,model,electric,speed,station\n");
    fprintf(fans,"id,t,x,y,z,cycle,speed,act,principal,gender,dist,pan,depth,angle\n");
    for(int i=-120;i<=(wharf::seconds+2)*60;i++){
        float elapsed=i/60.f;
        float t=wharf::sceneTime(elapsed);
        Camera view=camera(elapsed);
        V pos=view.pos;
        V right=unit(view.right);
        V ahead=view.forward;
        fprintf(listener,"%.7f,%.5f,%.5f,%.5f,%.6f,%.6f,%.6f,%.6f,%.7f,%d,%.7f\n",
                elapsed,pos.x,pos.y,pos.z,right.x,right.y,ahead.x,ahead.y,walkCycle(elapsed),0,t);
        float localTime=wharf::stopTime(t);
        float platform=wharf::atFolsom(t)?wharf::folsomPlatform:0.f;
        float along=wharf::brannanTrain(localTime);
        // Differentiate within this run, so switching consists off camera
        // never introduces the displacement between the two lines as speed.
        float speed=abs(wharf::brannanTrain(localTime+.05f)-wharf::brannanTrain(localTime-.05f))*10;
        float station=platform+along;
        V head=wharf::roadPoint(wharf::southTrack,station);
        V car1=wharf::roadPoint(wharf::southTrack,station+11.43f);
        V car2=wharf::roadPoint(wharf::southTrack,station+34.29f);
        V door=wharf::roadPoint(wharf::southTrack+1.325f,station+2.365f);
        fprintf(rails,"%.7f,%.6f,%.6f,%.6f,%.5f,%.6f,%.6f,%.6f,%.6f,%.6f,%d,%.6f,%.6f\n",
                elapsed,head.x,head.y,along,speed,wharf::doorOpening(localTime),car1.x,car1.y,
                car2.x,car2.y,int(wharf::atFolsom(t)),door.x,door.y);
        auto writeBike=[&](U id,V location,float distance) {
            if(length(location-pos)>72)return;
            fprintf(bikes,"%u,%.7f,%.5f,%.5f,%.5f\n",id,elapsed,location.x,location.y,distance);
        };
        for(const auto &trip:wharf::rides)
            writeBike(trip.id,trip.position(t).p,trip.travel(t));
        for(const auto &trip:waterfront::riders)
            if(trip.active(t))writeBike(trip.id,trip.pose(t).p,trip.travel(t));
        if(i%3==0)for(const auto &car:fleet) {
            if(!car.onStreet(t))continue;
            V loc=wharf::roadPoint(car.offset(t),car.station(t));
            if(length(loc-pos)>115)continue;
            motors::Car body(car.id);
            fprintf(road,"%u,%.5f,%.5f,%.5f,%d,%d,%d,%.4f,-999\n",car.id,elapsed,loc.x,loc.y,car.lane,
                    int(body.style),body.electric,(car.travel(t+.025f)-car.travel(t-.025f))*20);
        }
        if(i%3==0)for(const auto &car:crossings) {
            if(!car.onStreet(t))continue;
            V loc=car.frame(t).p;
            if(length(loc-pos)>115)continue;
            motors::Car body(car.id);
            fprintf(road,"%u,%.5f,%.5f,%.5f,%d,%d,%d,%.4f,%.4f\n",car.id,elapsed,loc.x,loc.y,
                    car.direction,int(body.style),body.electric,car.speed,car.station(t));
        }
        for(const auto &actor:cast){
            auto &style=actor.style;
            float performance=elapsed+actor.timeOffset;
            V person=actor.location(performance).p;
            if(length(person-pos)>100)continue;
            if(!actor.onRoute(performance,person))continue;
            V diff=person+up*1.3f-pos;
            float depth=dot(diff,ahead),transverse=dot(diff,right);
            Pose pose=actor.pose(performance);
            fprintf(fans,"%u,%.6f,%.4f,%.4f,%.4f,%.6f,%.4f,%d,%d,%d,%.4f,%.4f,%.4f,%.4f\n",
                    style.id,elapsed,person.x,person.y,person.z,pose.step/tau,actor.pace(performance),
                    int(actor.action),int(actor.principal),int(style.woman),length(diff),
                    transverse/length(diff),depth,transverse/(max(.001f,depth)*length(view.right)));
        }
    }
    fclose(fans);
    fclose(road);
    fclose(listener);
    fclose(rails);
    fclose(bikes);
}
