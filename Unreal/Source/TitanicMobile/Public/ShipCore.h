#pragma once
// Engine-independent movement and residency policy. All coordinates in metres.
namespace Atlantic {
struct Pair { double a,b; };
// Timing in tenths of a second, exported from the same score as the web tour.
struct KeyPulse { int start,end,letter; };
constexpr int SampleRate=24000;
int CallFrames();
double CallSample(int frame);
Pair MapMarker(int index,double width,const Pair* used,int count);
struct Stop { int deck; double x,z,yaw,pitch; const char *name,*note; };
struct Rect { double x0,x1,z0,z1; };
struct Room { int deck; double x0,x1,z0,z1; const char* name; };
struct Hole { int deck; double x0,x1,z0,z1; };
struct Range { int start,end; };
struct Stair { int d; double x,end,width,landing,split; int centre; };
struct Ramp { int d,skip; double lo,hi,z,width; };
struct Chunk {
    int deck,zone,trim;
    double x0,h0,z0,x1,h1,z1;
    int high,low,masked,opaque;
};
struct Position {
    int deck=0;
    double x=0,z=0,height=0;
    // 0 is a deck, positive values are split stairs, negatives straight ramps.
    int flight=0;
};
extern const double Length,Heights[9];
extern const Stop Places[];
extern const Chunk Parts[];
extern const Pair Limits[];
extern const Room Rooms[];
extern const int PlaceCount,PartCount,RoomCount;
double Sheer(double x);
double Beam(double x);
double WalkingBeam(int d,double x);
Position At(int i);
bool Floor(double x,double z,const Position& from,Position& to);
Position Walk(Position p,double dx,double dz);
const char* Location(const Position& p);
bool InWirelessOffice(const Position& p);
struct Quality {
    double seconds=0;
    int frames=0,bad=0,good=0;
    bool lean=false;
    void Sample(double dt);
};
enum class Level { None, Full, Light };
constexpr double DetailZoom(bool lean,bool bridgeView){
    return bridgeView?(lean?2.4:1.55):(lean?6.:3.4);
}
Level Select(const Chunk& c,const Position& eye,bool outside,bool lean,double zoom,bool retain=false,bool bridgeView=false);
double Priority(const Chunk& c,const Position& eye,bool outside);
}
