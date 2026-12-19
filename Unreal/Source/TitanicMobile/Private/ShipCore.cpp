#include "ShipCore.h"
#include <algorithm>
#include <cmath>
#include <iterator>
#include <cstring>

namespace Atlantic {
#include "ShipPlan.inl"
const int PlaceCount=static_cast<int>(std::size(Places));
const int PartCount=static_cast<int>(std::size(Parts));
const int RoomCount=static_cast<int>(std::size(Rooms));
double Sheer(double x) {
    double f=(66-x)/66, a=(x-199)/70;
    return x<66 ? 3.21*f*f : x>199 ? 1.38*a*a : 0.;
}
double Beam(double x) {
    Pair prev=Stations[0];
    for (const auto& next:Stations) {
        if(next.a>prev.a && x<=next.a)
            return prev.b+(next.b-prev.b)*(x-prev.a)/(next.a-prev.a);
        prev=next;
    }
    return .05;
}
double WalkingBeam(int d,double x) {
    if(d==0&&x<CabX)
        return FaceZ+(CabInner-FaceZ)*std::clamp((x-FaceX)/(CabX-FaceX),0.,1.);
    if(d==0&&x<=CabEnd)return CabOuter;
    return d<=1?std::min(13.92,Beam(x)+.16):Beam(x);
}
Position At(int i) {
    const auto& p=Places[std::clamp(i,0,PlaceCount-1)];
    return {p.deck,p.x,p.z,Heights[p.deck],0};
}
static bool Blocked(int d,double x,double z) {
    if(std::abs(z)>WalkingBeam(d,x)-.305)return true;
    if(d==2) {
        if(!((x>1&&x<Fore)||(x>=FwdBreak&&x<=AftBreak)||(x>Poop&&x<Length-.7)))return true;
    } else if(x<=Limits[d].a||x>=Limits[d].b)return true;
    if(d==3&&(x<Fore+.19||x>259.68))return true;
    if(d==6&&x>44.52&&x<54.3&&std::abs(z)<3.31)return true;
    const auto r=DeckRange[d];
    for(int i=r.start;i<r.end;i++){
        const auto& c=Obstacles[i];
        if(x>c.x0-.206&&x<c.x1+.206&&z>c.z0-.206&&z<c.z1+.206)return true;
    }
    return false;
}
bool Floor(double x,double z,const Position& p,Position& result) {
    if(p.deck<0||p.deck>8||!std::isfinite(x)||!std::isfinite(z))return false;
    double u=std::abs(z);
    int id=0;
    for(const auto& r:Flights){
        ++id;
        if(x<r.x+.191||x>r.end||u>r.width-.111) continue;
        if(p.flight!=id&&p.x<r.end-1e-5)continue;
        const double t=(x-r.x-r.landing)/3.2;
        if(t>-.016&&std::abs(u-r.split)<.105)continue;
        if(r.centre&&t>-.085&&u<(t>.894?.417:.287))continue;
        const double f=.535+std::max(0.,t)*(u<r.split?-.535:.465);
        const double h=Heights[r.d+1]+(Heights[r.d]-Heights[r.d+1])*f;
        if(std::abs(h-p.height)<.146){
            result={f>=.535?r.d:r.d+1,x,z,h,id};return true;
        }
    }
    id=0;
    for(const auto& r:Ramps){
        --id;
        const double t=(x-r.lo)/(r.hi-r.lo);
        if(t<0||t>1||std::abs(z-r.z)>r.width-.081)continue;
        if(p.flight!=id&&t>.025&&t<.975)continue;
        const double h=Heights[r.d+r.skip]+(Heights[r.d]-Heights[r.d+r.skip])*t;
        if(std::abs(h-p.height)<.154){
            result={t>.5?r.d:r.d+r.skip,x,z,h,id};return true;
        }
    }
    int d=p.deck;
    if(std::abs(p.height-Heights[d])>.146||Blocked(d,x,z))return false;
    for(const auto& c:Holes)if(c.deck==d&&x>c.x0&&x<c.x1&&z>c.z0&&z<c.z1)return false;
    for(const auto& r:Flights)if(r.d+1==d&&x>=r.x&&x<r.end&&u<r.width)return false;
    for(const auto& r:Ramps)if(r.d+r.skip==d&&x>std::min(r.lo,r.hi)&&x<std::max(r.lo,r.hi)&&std::abs(z-r.z)<r.width)return false;
    result={d,x,z,Heights[d],0};return true;
}
Position Walk(Position p,double dx,double dz) {
    // Limit the substep even after a slow frame. Slide along a bulkhead.
    if(!std::isfinite(dx)||!std::isfinite(dz)||std::abs(dx)>300||std::abs(dz)>300)return p;
    const int steps=std::max(1,static_cast<int>(std::ceil(std::hypot(dx,dz)/.049)));
    for(int i=0;i<steps;i++){
        const double x=p.x+dx/steps,z=p.z+dz/steps;
        Position candidate;
        if(Floor(x,z,p,candidate)||Floor(x,p.z,p,candidate)||Floor(p.x,z,p,candidate))p=candidate;
    }
    return p;
}
const char* Location(const Position& p) {
    if(p.flight)return p.flight>0?"Portaikko":"Portaat";
    for(int i=RoomCount-1;i>=0;i--){
        auto& c=Rooms[i];
        if(p.deck==c.deck&&p.x>=c.x0&&p.x<=c.x1&&p.z>=c.z0&&p.z<=c.z1)return c.name;
    }
    if(p.deck==0)return "Venekansi";
    if(p.deck==1)return p.x<116.43?"Lasitettu kävelykansi":"Kävelykansi";
    if(p.deck==2&&p.x<Fore)return "Keulakansi";
    if(p.deck==2&&p.x>Poop)return "Peräkansi";
    if(p.deck==3&&p.x<FwdBreak)return "Keulan kaivokansi";
    if(p.deck==3&&p.x>AftBreak)return "Perän kaivokansi";
    return p.deck==8?"Koneistot":"Käytävä";
}
bool InWirelessOffice(const Position& p){
    return p.deck==0 && std::strcmp(Location(p),"Radiohuone")==0;
}
int CallFrames(){return KeyPulses[std::size(KeyPulses)-1].end*(SampleRate/10);}
double CallSample(int frame){
    const int unit=SampleRate/10;
    for(const auto& note:KeyPulses){
        if(frame<note.start*unit)return 0.;
        if(frame>=note.end*unit)continue;
        const double edge=std::min(frame-note.start*unit,note.end*unit-frame);
        return .15*std::min(1.,edge/(.006*SampleRate))*std::sin(6.283185307179586*650.*frame/SampleRate);
    }
    return 0.;
}
// Map labels occupy three rows. Keep clusters legible without changing
// where a destination actually places the visitor.
Pair MapMarker(int index,double width,const Pair* used,int count){
    const auto& spot=Places[index];
    const auto range=Limits[spot.deck];
    const double x=96+(width-192)*(spot.x-range.a)/(range.b-range.a);
    const double y=148.-spot.z*1.83;
    double best=1.e12;
    Pair result{x,y};
    for(int col=-4;col<=4;col++)for(int row=-1;row<=1;row++){
        const Pair candidate{x+col*22.,148.+row*22.};
        if(candidate.a<88.||candidate.a>width-88.)continue;
        bool blank=true;
        for(int i=0;i<count;i++){
            if(std::abs(candidate.a-used[i].a)<20.&&std::abs(candidate.b-used[i].b)<20.){blank=false;break;}
        }
        const double cost=std::abs(candidate.a-x)*1.3+std::abs(candidate.b-y);
        if(blank&&cost<best){result=candidate;best=cost;}
    }
    return result;
}
void Quality::Sample(double dt) {
    // Require two sustained slow windows. Pauses or a single asset load do
    // not switch quality; require a longer stable interval to restore it.
    if(dt<=0||dt>.4)return;
    seconds+=dt;++frames;
    if(seconds<2.)return;
    const double ms=1000.*seconds/frames;
    bad=ms>39.?bad+1:0;
    good=ms<35.?good+1:0;
    if(bad>=2)lean=true;
    if(good>=6)lean=false;
    seconds=0;frames=0;
}
static double Gap(double x,double lo,double hi){return std::max({lo-x,0.,x-hi});}
double Priority(const Chunk& c,const Position& p,bool outside) {
    if(c.zone==4||c.zone==5)return -100;
    const double dx=Gap(p.x,c.x0,c.x1),dz=Gap(p.z,c.z0,c.z1);
    return outside?(c.zone==2?-50.:0.)+c.deck*.5:
        dx+.6*dz+2*std::abs(p.deck-c.deck)+c.trim*3.;
}
Level Select(const Chunk& c,const Position& p,bool outside,bool lean,double zoom,bool retain,bool bridgeView){
    const auto far=c.low>0?Level::Light:Level::Full;
    if(c.zone==4)return Level::Full;
    // The sea is visible through the lower portholes as far down as F deck.
    if(c.zone==5)return outside||p.deck<=6?Level::Full:Level::None;
    if(outside){
        if(c.zone==1)return Level::None;
        // This camera orbits the bridge at 34.8 m. Keep its window frames,
        // wing cabs and lights sharp without promoting the distant stern
        // and funnels to full geometry on every pinch.
        if(bridgeView){
            const double dx=Gap(59.74,c.x0,c.x1);
            if(c.h1>=16. && dx<=(lean?2.:6.))return Level::Full;
            if(zoom>=DetailZoom(lean,true)&&dx<=14.&&c.h1>=15.)return Level::Full;
            return far;
        }
        return zoom<DetailZoom(lean,false)?far:Level::Full;
    }
    if(c.zone==2)return Level::None;
    const double pad=retain?3.:0.;
    const double x=Gap(p.x,c.x0,c.x1), z=Gap(p.z,c.z0,c.z1);
    const double h=Gap(p.height+1.623+Sheer(p.x),c.h0,c.h1);
    if(c.zone==1||c.zone==3) {
        if(h>4.4+pad||x>(lean?37.:52.)+pad)return Level::None;
        // The large shared stairwell is open between decks. Never discard the
        // flight currently underfoot, including the return on the next deck.
        if(c.trim) {
            if(c.deck!=p.deck&&(std::abs(c.deck-p.deck)>1||x>8.+pad||z>9.+pad))return Level::None;
            if(x>(lean?17.:29.)+pad||z>(lean?12.:19.)+pad)return Level::None;
        }else if(std::abs(c.deck-p.deck)>1&&h>2.6)return Level::None;
    }else if(h>9.2+pad)return Level::None;
    return (x*x+z*z>(lean?55.:196.)||h>2.9)?far:Level::Full;
}
}
