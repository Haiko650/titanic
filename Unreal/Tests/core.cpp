#include "ShipCore.h"
#include <cassert>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <vector>
#include <fstream>
#include <algorithm>
#include <iostream>

using namespace Atlantic;
int main(int argc,char** argv){
    assert(argc==2);
    std::ifstream input(argv[1]);
    int start,deck,on,count=0;
    double x,z,dx,dz,tx,tz,th;
    Position p;
    while(input>>start>>x>>z>>dx>>dz>>deck>>tx>>tz>>th>>on){
        if(start>=0)p={start,x,z,Heights[start],0};
        p=Walk(p,dx,dz);count++;
        if(p.deck!=deck||std::hypot(tx-p.x,tz-p.z)>1e-5||std::abs(p.height-th)>1e-5||bool(p.flight)!=bool(on)){
            std::cerr<<"route mismatch at "<<count<<" x = "<<p.x<<" z = "<<p.z<<" deck = "<<p.deck<<"\n";return 1;
        }
    }
    assert(input.eof()&&count>=3698&&PlaceCount==43&&RoomCount>=270&&PartCount>500);
    std::cout<<count<<" matching movements, "<<PlaceCount<<" stops, "<<RoomCount<<" rooms\n";
    for(double side:{-1.,1.}){
        const Position wing=Walk({0,60.628,0,Heights[0],0},0,12.58*side);
        assert(std::abs(wing.z-12.58*side)<.001);
        assert(std::abs(Walk(wing,0,3*side).z)<13.42);
        assert(Walk(wing,-3,0).x>59.68&&Walk(wing,3,0).x<61.15);
        const Position door=Walk(Walk(wing,0,-6.76*side),2.792,0);
        const Position house=Walk(door,0,-4.27*side);
        assert(std::abs(house.z-1.55*side)<.001&&std::abs(house.x-63.42)<.001);
    }
    assert(InWirelessOffice(At(2))&&!InWirelessOffice(At(1)));
    const auto entrance=Walk(Walk({0,60.628,5.82,Heights[0],0},22.592,0),0,-5.82);
    const auto office=Walk(entrance,-1.74,0);
    assert(InWirelessOffice(office)&&std::abs(office.x-81.48)<.001);
    for(const int id:{41,42}){
        const auto dest=At(id);
        const auto through=Walk(Walk(office,0,dest.z),dest.x-office.x,0);
        assert(!InWirelessOffice(through)&&std::strcmp(Location(through),Places[id].name)==0);
        assert(std::hypot(through.x-dest.x,through.z-dest.z)<.001);
        assert(InWirelessOffice(Walk(Walk(through,office.x-through.x,0),0,-dest.z)));
    }
    assert(CallFrames()==84000);
    int transitions=0,voiced=0;bool old=false;
    for(int u=0;u<35;u++){
        double peak=0.;
        for(int j=0;j<2400;j++)peak=std::max(peak,std::abs(CallSample(2400*u+j)));
        const bool active=peak>.1;
        if(active&&!old)++transitions;
        if(active)++voiced;
        old=active;assert(peak<=.151);
    }
    assert(transitions==9&&voiced==23&&CallSample(84000)==0.);
    for(const double width:{854.,960.,1190.})for(int d=0;d<9;d++){
        std::vector<Pair> used;
        for(int i=0;i<PlaceCount;i++)if(Places[i].deck==d){
            auto p=MapMarker(i,width,used.data(),static_cast<int>(used.size()));
            assert(p.a>=88.&&p.a<=width-88.&&p.b>=126.&&p.b<=170.);
            for(const auto& other:used)
                assert(std::abs(p.a-other.a)>=20.||std::abs(p.b-other.b)>=20.);
            used.push_back(p);
        }
    }
    std::cout<<"Wireless suite, 9 MGY pulses and non-overlapping deck markers verified\n";
    Quality governor;
    for(int i=0;i<113;i++)governor.Sample(.05);
    assert(governor.lean);
    for(int i=0;i<405;i++)governor.Sample(1./30.);
    assert(!governor.lean);
    for(int deck=0;deck<=6;deck++){
        int id=0;
        while(id<PlaceCount&&Places[id].deck!=deck)++id;
        assert(id<PlaceCount);
        bool hasGlass=false,hasSea=false;
        for(int j=0;j<PartCount;j++){
            const Chunk& c=Parts[j];
            if(Select(c,At(id),false,true,1.)==Level::None)continue;
            if(c.zone==6&&c.deck==deck)hasGlass=true;
            if(c.zone==5)hasSea=true;
        }
        assert(hasGlass&&hasSea);
    }
    for(bool lean : {false,true}){
        int overview=0,all=0;
        for(double zoom:{1.,2.,6.,22.}){
            int total=0,details=0;
            for(int j=0;j<PartCount;j++){
                const auto& c=Parts[j];
                const auto level=Select(c,At(1),true,lean,zoom,false,true);
                const auto other=Select(c,At(1),true,lean,zoom);
                if(level==Level::None){assert(c.zone==1);continue;}
                assert(c.zone!=1);
                if(zoom==1.)overview+=other==Level::Light?c.low:c.high;
                if(zoom==22.)all+=other==Level::Light?c.low:c.high;
                if(c.low>0&&c.x0<=60&&c.x1>=59&&c.h1>=17){
                    assert(level==Level::Full);details++;
                }
                if(c.low>0&&c.x0>100)assert(level==Level::Light);
                total+=level==Level::Light?c.low:c.high;
            }
            assert(details>0&&total>overview&&total<overview+18000);
            if(zoom==22.)assert(total<all);
            if(zoom==1.||zoom==22.)std::printf("  bridge outside lean=%d zoom=%.0f: %d triangles (general camera: %d)\n",int(lean),zoom,total,zoom==1.?overview:all);
        }
        int sum=0,peak=0,calls=0;
        for(int i=-1;i<PlaceCount;i++){
            int t=0,b=0;
            const auto eye=At(i);
            Position spawn;assert(Floor(eye.x,eye.z,eye,spawn)&&!spawn.flight);
            for(int j=0;j<PartCount;j++){
                const auto& c=Parts[j];
                const auto lod=Select(c,eye,i<0,lean,1.);
                if(lod==Level::None)continue;
                assert(!(c.zone==1&&i<0));
                if(lod==Level::Light)assert(c.low>0&&c.low<c.high);
                t+=(lod==Level::Light?c.low:c.high);
                b+=c.opaque+c.masked;
            }
            assert(t>=1000);
            sum+=t;peak=std::max(peak,t);calls=std::max(calls,b);
            if(i<0||i==0||i==6)std::printf("  stop %d: %d triangles, %d sections\n",i,t,b);
        }
        std::printf("lean=%d: before frustum culling mean %d peak %d max sections %d\n",int(lean),sum/(PlaceCount+1),peak,calls);
        assert(peak<480000&&calls<330);
    }
}
