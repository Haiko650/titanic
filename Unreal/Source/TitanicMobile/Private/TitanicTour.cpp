#include "TitanicTour.h"
#include "Camera/CameraTypes.h"
#include "Components/AudioComponent.h"
#include "Components/SceneComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/AssetManager.h"
#include "Engine/Canvas.h"
#include "Engine/Engine.h"
#include "Engine/Font.h"
#include "Engine/LocalPlayer.h"
#include "Materials/Material.h"
#include "Math/RotationMatrix.h"
#include "Engine/StaticMesh.h"
#include "Engine/StreamableManager.h"
#include "Engine/World.h"
#include "GameFramework/PlayerController.h"
#include "GameFramework/PlayerStart.h"
#include "EngineUtils.h"
#include "InputCoreTypes.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetSystemLibrary.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "Sound/SoundWaveProcedural.h"

namespace TourUI {
constexpr int ButtonWalk=1,ButtonExterior=2,ButtonMap=3,ButtonLight=4,ButtonAudio=5,ButtonStats=6,ButtonClose=7,ButtonBridge=8,ButtonRadio=9,ButtonTab=10,ButtonPlace=100;
const TCHAR* const Decks[]={TEXT("V"),TEXT("A"),TEXT("B"),TEXT("C"),TEXT("D"),TEXT("E"),TEXT("F"),TEXT("G"),TEXT("K")};
struct Box {
    double x,y,w,h;
    int action;
    bool Contains(FVector2D p)const{return p.X>=x&&p.Y>=y&&p.X<x+w&&p.Y<y+h;}
};
struct Layout {
    double unit,W,H;
    TArray<Box,TInlineAllocator<24>> boxes;
    Layout(int32 sx,int32 sy,bool open,int32 deck,bool radio){
        unit=FMath::Max(.01,FMath::Min(sy/540.,sx/854.));W=sx/unit;H=sy/unit;
        if(!open){
            const double mid=W*.5;
            if(radio)boxes.Add(Box{W-211,H-129,188,47,ButtonRadio});
            boxes.Add(Box{mid-221,H-66,134,49,ButtonExterior});
            boxes.Add(Box{mid-80,H-66,143,49,ButtonWalk});
            boxes.Add(Box{mid+70,H-66,151,49,ButtonMap});
            boxes.Add(Box{W-306,17,93,42,ButtonStats});
            boxes.Add(Box{W-206,17,89,42,ButtonAudio});
            boxes.Add(Box{W-110,17,92,42,ButtonLight});
        }else{
            boxes.Add(Box{W-128,15,99,42,ButtonClose});
            for(int32 i=0;i<9;i++)boxes.Add(Box{36+i*(W-72)/9.,66,(W-72)/9.-5,38,ButtonTab+i});
            int32 loc=0;
            for(int32 i=0;i<Atlantic::PlaceCount;i++)if(Atlantic::Places[i].deck==deck){
                boxes.Add(Box{36.+(loc%2)*(W-72)*.5,187.+(loc/2)*56,(W-72)*.5-9,51,ButtonPlace+i});
                loc++;
            }
            if(deck==0)boxes.Add(Box{36.,187.+((loc+1)/2)*56,(W-72)*.5-9,51,ButtonBridge});
        }
    }
    int32 Hit(FVector2D p)const{for(const auto& b:boxes)if(b.Contains(p))return b.action;return 0;}
};
}

ATitanicMode::ATitanicMode(){
    DefaultPawnClass=ATitanicPawn::StaticClass();
    HUDClass=ATitanicHUD::StaticClass();
}
void ATitanicMode::InitGame(const FString& MapName,const FString& Options,FString& ErrorMessage){
    Super::InitGame(MapName,Options,ErrorMessage);
    // The engine Entry map has no project-specific actors.
    TActorIterator<APlayerStart> Starts(GetWorld());
    if(!Starts)GetWorld()->SpawnActor<APlayerStart>();
}
ATitanicPawn::ATitanicPawn(){
    PrimaryActorTick.bCanEverTick=true;
    SetRootComponent(CreateDefaultSubobject<USceneComponent>(TEXT("Observer")));
    SetActorEnableCollision(false);
}
void ATitanicPawn::BeginPlay(){
    Super::BeginPlay();
    Ship=GetWorld()->SpawnActor<AActor>();
    auto* Origin=NewObject<USceneComponent>(Ship,TEXT("Keel"));
    Origin->SetMobility(EComponentMobility::Static);
    Ship->SetRootComponent(Origin);Origin->RegisterComponent();
    Pieces.SetNumZeroed(Atlantic::PartCount);
    Wanted.Init(Atlantic::Level::None,Atlantic::PartCount);
    Visitor=Atlantic::At(0);
    if(auto* PC=GetWorld()->GetFirstPlayerController()){
        // Poll PlayerInput directly. Object-level touch hit tests aren't used.
        PC->bEnableTouchEvents=false;
        PC->bEnableTouchOverEvents=false;
#if PLATFORM_ANDROID
        PC->ConsoleCommand(TEXT("r.SetFramePace 30"),true);
#else
        PC->bShowMouseCursor=true;
        PC->SetInputMode(FInputModeGameAndUI().SetHideCursorDuringCapture(false));
#endif
    }
    Orbit();
}
void ATitanicPawn::EndPlay(const EEndPlayReason::Type Reason){
    for(auto& E:Pending)if(E.Value)E.Value->CancelHandle();
    Pending.Reset();
    if(IsValid(Speaker))Speaker->Stop();
    if(IsValid(Ship))Ship->Destroy();
    Super::EndPlay(Reason);
}

void ATitanicPawn::Install(int32 Id,UStaticMesh* Mesh){
    auto* C=NewObject<UStaticMeshComponent>(Ship);
    C->SetMobility(EComponentMobility::Static);
    C->SetupAttachment(Ship->GetRootComponent());
    C->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    C->SetGenerateOverlapEvents(false);C->SetCanEverAffectNavigation(false);
    C->SetCastShadow(false);C->SetStaticMesh(Mesh);
    for(int32 slot=0;slot<C->GetNumMaterials();slot++){
        auto* Base=C->GetMaterial(slot);
        if(!Base)continue;
        UMaterialInstanceDynamic* M=nullptr;
        for(auto& S:Surfaces)if(S->GetMaterial()==Base->GetMaterial()){M=S;break;}
        if(!M){
            M=UMaterialInstanceDynamic::Create(Base,this);
            M->SetScalarParameterValue(TEXT("Dusk"),Dusk?1.f:0.f);
            M->SetScalarParameterValue(TEXT("Economy"),Quality.lean?1.f:0.f);
            Surfaces.Add(M);
        }
        C->SetMaterial(slot,M);
    }
    C->SetForcedLodModel(Wanted[Id]==Atlantic::Level::Light?2:1);
    C->RegisterComponent();Pieces[Id]=C;
}
void ATitanicPawn::RefreshSet(){
    Queue.Reset();WantCount=0;Triangles=0;
    for(int32 i=0;i<Atlantic::PartCount;i++){
        const auto& c=Atlantic::Parts[i];
        const auto Level=Atlantic::Select(c,Visitor,Outside,Quality.lean,Zoom,false,BridgeView);
        if(Level==Atlantic::Level::None){
            if(auto* Request=Pending.Find(i)){
                (*Request)->CancelHandle();Pending.Remove(i);
            }
            if(Pieces[i]){
                if(Atlantic::Select(c,Visitor,Outside,Quality.lean,Zoom,true,BridgeView)==Atlantic::Level::None){
                    Pieces[i]->DestroyComponent();Pieces[i]=nullptr;
                }else if(Wanted[i]!=Level)Pieces[i]->SetVisibility(false);
            }
        }else{
            ++WantCount;
            Triangles+=Level==Atlantic::Level::Light?c.low:c.high;
            if(!Pieces[i]){
                if(!Pending.Contains(i))Queue.Add(i);
            }else if(Level!=Wanted[i]){
                Pieces[i]->SetForcedLodModel(Level==Atlantic::Level::Light?2:1);
                Pieces[i]->SetVisibility(true);
            }
        }
        Wanted[i]=Level;
    }
    Queue.Sort([this](int32 A,int32 B){
        return Atlantic::Priority(Atlantic::Parts[A],Visitor,Outside)>Atlantic::Priority(Atlantic::Parts[B],Visitor,Outside);
    });
    UpdateIn=.22;
}
void ATitanicPawn::LoadPieces(){
    const double deadline=FPlatformTime::Seconds()+.0028;
    int32 built=0;
    for(auto it=Pending.CreateIterator();it;++it){
        if(!it.Value()->HasLoadCompleted())continue;
        auto* Mesh=Cast<UStaticMesh>(it.Value()->GetLoadedAsset());
        if(Mesh)Install(it.Key(),Mesh);
        else {Missing=true;UE_LOG(LogTemp,Error,TEXT("Missing cooked S%d"),it.Key());}
        it.RemoveCurrent();
        if(++built==5||FPlatformTime::Seconds()>deadline)break;
    }
    auto& Loader=UAssetManager::GetStreamableManager();
    while(!Missing&&Pending.Num()<9&&!Queue.IsEmpty()&&FPlatformTime::Seconds()<deadline){
        int32 i=Queue.Pop(EAllowShrinking::No);
        const FSoftObjectPath Path(FString::Printf(TEXT("/Game/Ship/S%d.S%d"),i,i));
        auto Handle=Loader.RequestAsyncLoad(Path,FStreamableDelegate());
        if(!Handle){Missing=true;break;}
        Pending.Add(i,Handle);
    }
    ReadyCount=WantCount-Queue.Num()-Pending.Num();
    if(Queue.IsEmpty()&&Pending.IsEmpty())Preparing=false;
}
void ATitanicPawn::ResetGestures(){
    Stick=FVector2D::ZeroVector;AutoTime=0;LastTap=-5;
    for(auto& F:Fingers)if(F.down)F.role=0;
}
void ATitanicPawn::MoveTo(int32 Id){
    if(Id<0||Id>=Atlantic::PlaceCount)return;
    ResetGestures();Outside=false;BridgeView=false;MapOpen=false;Visited=Id;
    Visitor=Atlantic::At(Id);SelectedDeck=Visitor.deck;
    Yaw=Atlantic::Places[Id].yaw;Pitch=Atlantic::Places[Id].pitch;
    Preparing=true;UpdateIn=0;
}
void ATitanicPawn::Orbit(){
    ResetGestures();MapOpen=false;Outside=true;BridgeView=false;
    Azimuth=35.;Altitude=5.;Zoom=1.;Focus=FVector2D::ZeroVector;
    Preparing=true;UpdateIn=0;
}
void ATitanicPawn::Tap(int32 action){
    using namespace TourUI;
    if(action>=ButtonPlace){MoveTo(action-ButtonPlace);return;}
    if(action>=ButtonTab&&action<ButtonTab+9){SelectedDeck=action-ButtonTab;return;}
    switch(action){
    case ButtonWalk:
        if(Visited<0)MoveTo(0);
        else if(Outside){Outside=false;BridgeView=false;Preparing=true;UpdateIn=0;ResetGestures();}
        break;
    case ButtonExterior: Orbit();break;
    case ButtonBridge: Orbit();BridgeView=true;Azimuth=57.984;Altitude=7.735;break;
    case ButtonMap: ResetGestures();MapOpen=true;SelectedDeck=Outside?0:Visitor.deck;break;
    case ButtonClose: MapOpen=false;ResetGestures();break;
    case ButtonStats: Info=!Info;break;
    case ButtonAudio: Muted=!Muted;if(Muted)StopCall();if(IsValid(Speaker))Speaker->SetPaused(Muted);break;
    case ButtonRadio:
        if(!AtRadio())break;
        if(CallFrame>=0){StopCall();break;}
        Muted=false;CallFrame=0;
        if(IsValid(Speaker))Speaker->SetPaused(false);
        break;
    case ButtonLight:
        Dusk=!Dusk;
        for(auto& M:Surfaces)M->SetScalarParameterValue(TEXT("Dusk"),Dusk?1.f:0.f);
        break;
    default:break;
    }
}

void ATitanicPawn::Magnify(double Ratio,const FVector2D& From,const FVector2D& To,const FVector2D& Size){
    const double prior=Zoom;
    Zoom=FMath::Clamp(prior*Ratio,1.,22.);
    Focus.X+=(2.*From.X/Size.X-1.)/prior-(2.*To.X/Size.X-1.)/Zoom;
    Focus.Y+=(1.-2.*From.Y/Size.Y)/prior-(1.-2.*To.Y/Size.Y)/Zoom;
    const double room=1.-1./Zoom;
    Focus.X=FMath::Clamp(Focus.X,-room,room);
    Focus.Y=FMath::Clamp(Focus.Y,-FMath::Min(room,.59),FMath::Min(room,.59));
    const double threshold=Atlantic::DetailZoom(Quality.lean,BridgeView);
    if((prior<threshold)!=(Zoom<threshold))UpdateIn=0;
}
void ATitanicPawn::FrameInput(APlayerController* PC,double Dt){
    int32 sx=0,sy=0;PC->GetViewportSize(sx,sy);
    if(sx<=0||sy<=0)return;
    Aspect=double(sx)/sy;
    const TourUI::Layout ui(sx,sy,MapOpen,SelectedDeck,AtRadio());
    const FVector2D size(ui.W,ui.H);
    auto pressed=[PC](FKey key){return PC->WasInputKeyJustPressed(key);};
    if(pressed(EKeys::Escape)||pressed(EKeys::Android_Back)){
        if(MapOpen)Tap(TourUI::ButtonClose);
        else if(!Outside||BridgeView)Orbit();
        else UKismetSystemLibrary::QuitGame(this,PC,EQuitPreference::Quit,false);
        return;
    }
    if(pressed(EKeys::M))Tap(MapOpen?TourUI::ButtonClose:TourUI::ButtonMap);
    if(pressed(EKeys::L))Tap(TourUI::ButtonLight);
    if(!MapOpen&&Outside){
        if(pressed(EKeys::MouseScrollUp))Magnify(1.25,size*.5,size*.5,size);
        if(pressed(EKeys::MouseScrollDown))Magnify(.8,size*.5,size*.5,size);
    }
    for(int32 i=0;i<10;i++){
        float x=0,y=0;bool down=false;
        PC->GetInputTouchState(static_cast<ETouchIndex::Type>(i),x,y,down);
#if !PLATFORM_ANDROID
        if(!down&&i==0&&PC->IsInputKeyDown(EKeys::LeftMouseButton))
            down=PC->GetMousePosition(x,y);
#endif
        auto& f=Fingers[i];FVector2D pos(x/ui.unit,y/ui.unit);
        if(down&&!f.down){
            f.down=true;f.first=f.prev=pos;f.time=Elapsed;f.role=0;
            const int32 action=ui.Hit(pos);
            if(action&&(!Preparing||MapOpen))Tap(action);
            else if(!MapOpen&&!Preparing){
                if(!Outside&&pos.X<ui.W*.39&&pos.Y>ui.H*.4){
                    f.role=1;StickHome=pos;AutoTime=0;
                }else{
                    f.role=2;
                    for(auto& other:Fingers)if(&other!=&f&&other.down&&other.role==2){
                        other.time=f.time=-5.;LastTap=-5.;
                    }
                }
            }
        }else if(down){
            const FVector2D delta=pos-f.prev;
            if(f.role==1)Stick=(pos-StickHome)/FMath::Max(57.,(pos-StickHome).Size());
            if(f.role==2){
                Contact* second=nullptr;
                for(auto& o:Fingers)if(&o!=&f&&o.down&&o.role==2){second=&o;break;}
                if(Outside&&second){
                    const auto mid=second->prev;
                    Magnify(FMath::Max(4.,(pos-mid).Size())/FMath::Max(4.,(f.prev-mid).Size()),(f.prev+mid)*.5,(pos+mid)*.5,size);
                }else if(Outside){
                    Azimuth-=delta.X*.29;
                    if(BridgeView)Azimuth=FMath::Clamp(Azimuth,4.,176.);
                    Altitude=FMath::Clamp(Altitude+delta.Y*.21,1.5,75.);
                }else{
                    Yaw+=delta.X*.235;Pitch=FMath::Clamp(Pitch-delta.Y*.23,-82.,82.);
                }
            }
            f.prev=pos;
        }else if(f.down){
            if(f.role==1)Stick=FVector2D::ZeroVector;
            if(f.role==2&&Elapsed-f.time<.27&&(f.prev-f.first).Size()<9.){
                if(Elapsed-LastTap<.34){
                    if(Outside)Magnify(Zoom>1.1?1./Zoom:2.55,f.prev,f.prev,size);
                    else AutoTime=AutoTime>0?0:1.55;
                    LastTap=-5.;
                }else LastTap=Elapsed;
            }
            f.down=false;f.role=0;
        }
    }
    if(Outside||MapOpen||Preparing||Missing)return;
    auto held=[PC](FKey k){return PC->IsInputKeyDown(k)?1.:0.;};
    Yaw+=(held(EKeys::Right)-held(EKeys::Left))*Dt*95.;
    FVector2D input(Stick.X+held(EKeys::D)-held(EKeys::A),
      -Stick.Y+held(EKeys::W)-held(EKeys::S)+held(EKeys::Up)-held(EKeys::Down)+(AutoTime>0?1.:0.));
    input/=FMath::Max(1.,input.Size());AutoTime=FMath::Max(0.,AutoTime-Dt);
    if(!input.IsNearlyZero()){
        const double a=FMath::DegreesToRadians(Yaw);
        const double step=Dt*(Visitor.flight?1.32:1.93);
        Visitor=Atlantic::Walk(Visitor,step*(cos(a)*input.Y-sin(a)*input.X),step*(sin(a)*input.Y+cos(a)*input.X));
    }
}
void ATitanicPawn::CalcCamera(float,FMinimalViewInfo& Out){
    Out.bConstrainAspectRatio=false;
    Out.AspectRatioAxisConstraint=EAspectRatioAxisConstraint::AspectRatio_MaintainXFOV;
    Out.ProjectionMode=ECameraProjectionMode::Perspective;
    Out.AspectRatio=static_cast<float>(Aspect);
    Out.OffCenterProjectionOffset=FVector2D::ZeroVector;
    if(!Outside){
        Out.Location=FVector(Visitor.x,Visitor.z,Visitor.height+Atlantic::Sheer(Visitor.x)+1.623)*100.;
        Out.Rotation=FRotator(Pitch,Yaw,0);
        Out.FOV=FMath::RadiansToDegrees(2.*atan(Aspect*tan(.5*FMath::Clamp(1.695-.34*Aspect,1.077,1.57))));
        return;
    }
    // Fit the projected hull extremities and funnels. Keep the centre under
    // the same two fingers during zoom even when the aspect ratio changes.
    Out.Rotation=FRotator(-Altitude,Azimuth-90.,0);
    const FVector f=Out.Rotation.Vector();
    if(BridgeView){
        Out.Location=(FVector(59.74,0,18.65)-34.8*f)*100.;
        Out.FOV=FMath::RadiansToDegrees(2.*atan(FMath::Max(.269*Aspect,.493)/Zoom));
        Out.OffCenterProjectionOffset=Focus*Zoom;
        return;
    }
    const FVector right=FRotationMatrix(Out.Rotation).GetUnitAxis(EAxis::Y);
    const FVector up=FRotationMatrix(Out.Rotation).GetUnitAxis(EAxis::Z);
    double mid=Atlantic::Length*.5;
    for(int i=0;i<10;i++)mid=Atlantic::Length*.5-mid*(Atlantic::Length-mid)*f.X/253.;
    const FVector eye=FVector(mid,0,15.9)-253.*f;
    double tanX=.12;
    for(double x:{0.,12.,55.,76.,120.,191.,221.,255.,Atlantic::Length}){
        for(double z:{-Atlantic::Beam(x),Atlantic::Beam(x)})for(double h:{0.,x>=55.&&x<=221.?46.:17.}){
            const FVector p=FVector(x,z,h)-eye;
            const double depth=FVector::DotProduct(p,f);
            tanX=FMath::Max(tanX,FMath::Abs(FVector::DotProduct(p,right))/(.88*depth));
            tanX=FMath::Max(tanX,FMath::Abs(FVector::DotProduct(p,up))*Aspect/(.65*depth));
        }
    }
    Out.Location=eye*100.;
    Out.FOV=FMath::RadiansToDegrees(2.*atan(tanX/Zoom));
    Out.OffCenterProjectionOffset=Focus*Zoom;
}
void ATitanicPawn::StopCall(){
    if(CallFrame<0)return;
    CallFrame=-1;
    if(SeaSound)SeaSound->ResetAudio();
}
void ATitanicPawn::SoundTick(){
    if(CallFrame>=0&&(MapOpen||!AtRadio()))StopCall();
    if(Muted)return;
    if(!SeaSound){
        SeaSound=NewObject<USoundWaveProcedural>(this);
        SeaSound->SetSampleRate(Atlantic::SampleRate);SeaSound->NumChannels=1;
        SeaSound->Duration=INDEFINITELY_LOOPING_DURATION;
        SeaSound->bLooping=false;
    }
    if(SeaSound->GetAvailableAudioByteCount()<12000){
        int16 Samples[4800];
        const double level=Outside?0.:Visitor.deck;
        for(auto& sample:Samples){
            FilteredWave=.965*FilteredWave+.035*Noise.FRandRange(-1.f,1.f);
            const double water=.54*FilteredWave/(1.+.8*level);
            const double engines=(.018+.005*level)*(sin(AudioPhase)+.37*sin(2*AudioPhase));
            double key=0.;
            if(CallFrame>=0){
                key=Atlantic::CallSample(CallFrame++);
                if(CallFrame>=Atlantic::CallFrames())CallFrame=-1;
            }
            sample=static_cast<int16>(FMath::Clamp(water+engines+key,-1.,1.)*28000.);
            AudioPhase=fmod(AudioPhase+2.*UE_DOUBLE_PI*48./24000.,2.*UE_DOUBLE_PI);
        }
        SeaSound->QueueAudio(reinterpret_cast<const uint8*>(Samples),sizeof(Samples));
    }
    if(!Speaker)Speaker=UGameplayStatics::SpawnSound2D(this,SeaSound,1.f,1.f,0.f,nullptr,false,false);
}
void ATitanicPawn::Tick(float Seconds){
    Super::Tick(Seconds);Elapsed+=Seconds;
    auto* PC=Cast<APlayerController>(GetController());
    if(!PC)return;
    if(!Preparing&&!MapOpen){
        const bool oldQuality=Quality.lean;
        Quality.Sample(Seconds);
        if(oldQuality!=Quality.lean){
            for(auto& M:Surfaces)M->SetScalarParameterValue(TEXT("Economy"),Quality.lean?1.f:0.f);
            UpdateIn=0;
        }
    }
    FpsWindow+=Seconds;++FrameCount;
    if(FpsWindow>=1.){MeasuredFPS=FrameCount/FpsWindow;FpsWindow=0.;FrameCount=0;}
    const bool HadMap=MapOpen;
    FrameInput(PC,FMath::Min(.08,double(Seconds)));
    if(HadMap!=MapOpen)Ship->SetActorHiddenInGame(MapOpen);
    SoundTick();
    if(Missing||MapOpen)return;
    UpdateIn-=Seconds;
    if(UpdateIn<=0)RefreshSet();
    if(!Pending.IsEmpty()||!Queue.IsEmpty()||Preparing)LoadPieces();
    // Update the listener and texture streaming view as well as CalcCamera.
    if(!Outside)SetActorLocation(FVector(Visitor.x,Visitor.z,Visitor.height+Atlantic::Sheer(Visitor.x)+1.623)*100.);
}
void ATitanicHUD::DrawHUD(){
    Super::DrawHUD();
    if(!Canvas||!PlayerOwner||!GEngine)return;
    const auto* P=Cast<ATitanicPawn>(PlayerOwner->GetPawn());
    if(!P)return;
    using namespace TourUI;
    const Layout ui(Canvas->SizeX,Canvas->SizeY,P->MapOpen,P->SelectedDeck,P->AtRadio());
    const float s=static_cast<float>(ui.unit);
    const double W=ui.W,H=ui.H;
    const FLinearColor blue(.008f,.025f,.045f,.91f), brass(.92f,.71f,.38f), pearl(.97f,.945f,.865f);
    const FLinearColor slate(.031f,.076f,.112f,.98f),muted(.53f,.69f,.74f);
    auto panel=[this,s](double x,double y,double w,double h,FLinearColor c){
        DrawRect(c,x*s,y*s,w*s,h*s);
    };
    auto label=[this,s](const FString& t,double x,double y,double h,FLinearColor color,double width=999.,bool centred=false){
        UFont* font=GEngine->GetLargeFont();
        float tw=0,th=0;
        GetTextSize(t,tw,th,font,1.f);
        if(tw<=0||th<=0)return;
        const double scale=s*FMath::Min(h/th,width/tw);
        DrawText(t,color,x*s-(centred?.5*tw*scale:0.),y*s-.5*th*scale,font,scale,false);
    };
    if(P->Missing){
        panel(0,0,W,H,blue);
        label(TEXT("Laivan tiedostot puuttuvat"),W*.5,H*.47,29,brass,W-80,true);
        label(TEXT("Suorita ShipBake ennen pakkaamista."),W*.5,H*.55,22,pearl,W-80,true);
        return;
    }
    if(P->Preparing&&!P->MapOpen){
        panel(0,0,W,H,FLinearColor(.006f,.02f,.037f,1));
        label(TEXT("R M S    T I T A N I C"),W*.5,H*.4,33,pearl,500,true);
        label(P->Outside?FString(TEXT("ULKOKUVA")):FString(UTF8_TO_TCHAR(Atlantic::Location(P->Visitor))),W*.5,H*.51,20,brass,480,true);
        panel(W*.5-154,H*.59,308,3,slate);
        panel(W*.5-154,H*.59,308.*P->ReadyCount/FMath::Max(1,P->WantCount),3,brass);
        return;
    }
    if(P->MapOpen){
        panel(0,0,W,H,FLinearColor(.006f,.018f,.035f,1.f));
        label(TEXT("KANSIKARTTA"),36,36,26,brass);
        label(TEXT("Keula"),36,150,15,muted);
        label(TEXT("Perä"),W-76,150,15,muted);
        const auto range=Atlantic::Limits[P->SelectedDeck];
        auto project=[&](double X,double Z){return FVector2D(96+(W-192)*(X-range.a)/(range.b-range.a),148.-Z*1.83);};
        for(int i=0;i<120;i++){
            const double x=range.a+(range.b-range.a)*i/120.;
            const double end=range.a+(range.b-range.a)*(i+1)/120.;
            for(double side:{-1.,1.}){
                const auto a=project(x,side*Atlantic::WalkingBeam(P->SelectedDeck,x)),b=project(end,side*Atlantic::WalkingBeam(P->SelectedDeck,end));
                DrawLine(a.X*s,a.Y*s,b.X*s,b.Y*s,muted,1.3f*s);
            }
        }
        TArray<Atlantic::Pair,TInlineAllocator<16>> marks;
        int32 n=0;
        for(int i=0;i<Atlantic::PlaceCount;i++){
            const auto& q=Atlantic::Places[i];if(q.deck!=P->SelectedDeck)continue;
            const auto anchor=project(q.x,q.z);
            const auto mark=Atlantic::MapMarker(i,W,marks.GetData(),marks.Num());
            marks.Add(mark);
            const FVector2D at(mark.a,mark.b);
            DrawLine(anchor.X*s,anchor.Y*s,at.X*s,at.Y*s,brass,s);
            panel(at.X-9,at.Y-9,18,18,i==P->Visited?pearl:brass);
            label(FString::FromInt(++n),at.X,at.Y,14,blue,17,true);
        }
    }else{
        panel(20,17,332,58,blue);panel(20,17,3,58,brass);
        const FString top=P->Outside?FString(TEXT("WHITE STAR LINE   |   1912")):
            FString::Printf(TEXT("RMS TITANIC   |   %s"),Decks[P->Visitor.deck]);
        label(top,36,33,14,brass);
        label(P->Outside?FString(P->BridgeView?TEXT("Komentosilta ulkoa"):TEXT("RMS Titanic")):FString(UTF8_TO_TCHAR(Atlantic::Location(P->Visitor))),36,55,22,pearl,307);
        if(P->Info){
            panel(W-306,67,288,54,blue);
            label(FString::Printf(TEXT("%.1f FPS    %s"),P->MeasuredFPS,P->Quality.lean?TEXT("Kevyt"):TEXT("Normaali")),W-294,82,17,pearl);
            label(FString::Printf(TEXT("%d osaa    %d kolmiota"),P->WantCount,P->Triangles),W-294,103,15,muted);
        }
        if(!P->Outside){
            FVector2D home(112,H-143);
            for(const auto& f:P->Fingers)if(f.down&&f.role==1)home=P->StickHome;
            for(int i=0;i<40;i++){
                double a=i*UE_DOUBLE_PI/40.,b=(i+1)*UE_DOUBLE_PI/40.;
                DrawLine((home.X+53*cos(a))*s,(home.Y+53*sin(a))*s,(home.X+53*cos(b))*s,(home.Y+53*sin(b))*s,pearl,1.6f*s);
            }
            const auto at=home+P->Stick*48.;
            for(int j=-16;j<=16;j++){
                double half=sqrt(256.-j*j);
                DrawLine((at.X-half)*s,(at.Y+j)*s,(at.X+half)*s,(at.Y+j)*s,brass,1.6f*s);
            }
        }
        if(P->Elapsed<12.&&P->Outside){
            panel(W*.5-255,H-116,510,32,blue);
            label(TEXT("Pyöritä yhdellä sormella   ·   Lähennä ja siirrä kahdella"),W*.5,H-100,18,pearl,488,true);
        }
    }
    int number=0;
    for(const auto& b:ui.boxes){
        const int a=b.action;
        bool selected=(a==ButtonExterior&&P->Outside)||(a==ButtonWalk&&!P->Outside)||(a==ButtonAudio&&!P->Muted)||(a==ButtonStats&&P->Info);
        if(a>=ButtonPlace){
            const auto& spot=Atlantic::Places[a-ButtonPlace];
            panel(b.x,b.y,b.w,b.h,slate);
            label(FString::FromInt(++number),b.x+23,b.y+25,20,brass,34,true);
            label(UTF8_TO_TCHAR(spot.name),b.x+47,b.y+15,19,pearl,b.w-57);
            label(UTF8_TO_TCHAR(spot.note),b.x+47,b.y+36,15,muted,b.w-57);
            continue;
        }
        FString title;
        if(a>=ButtonTab){
            title=Decks[a-ButtonTab];selected=P->SelectedDeck==a-ButtonTab;
        }else switch(a){
          case ButtonRadio:title=P->CallFrame<0?TEXT("Kuuntele MGY"):TEXT("Pysäytä MGY");break;
          case ButtonBridge:title=TEXT("Komentosilta ulkoa");break;
          case ButtonExterior:title=TEXT("Ulkokuva");break;
          case ButtonWalk:title=TEXT("Kävele");break;
          case ButtonMap:title=TEXT("Kansikartta");break;
          case ButtonLight:title=P->Dusk?TEXT("Päivä"):TEXT("Ilta");break;
          case ButtonStats:title=TEXT("FPS");break;
          case ButtonAudio:title=P->Muted?TEXT("Ääni"):TEXT("Mykistä");break;
          default:title=TEXT("Sulje");break;
        }
        panel(b.x,b.y,b.w,b.h,selected?brass:blue);
        label(title,b.x+b.w*.5,b.y+b.h*.5,20,selected?blue:pearl,b.w-18,true);
    }
}
