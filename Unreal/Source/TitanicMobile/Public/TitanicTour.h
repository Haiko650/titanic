#pragma once
#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "GameFramework/Pawn.h"
#include "GameFramework/HUD.h"
#include "ShipCore.h"
#include "TitanicTour.generated.h"

class UMaterialInstanceDynamic;
class UStaticMesh;
class UStaticMeshComponent;
class UAudioComponent;
class USoundWaveProcedural;
struct FStreamableHandle;

UCLASS()
class TITANICMOBILE_API ATitanicMode final : public AGameModeBase
{
    GENERATED_BODY()
public:
    ATitanicMode();
    virtual void InitGame(const FString& MapName,const FString& Options,FString& ErrorMessage) override;
};

UCLASS()
class TITANICMOBILE_API ATitanicPawn final : public APawn
{
    GENERATED_BODY()
public:
    ATitanicPawn();
    virtual void BeginPlay() override;
    virtual void EndPlay(const EEndPlayReason::Type Reason) override;
    virtual void Tick(float Seconds) override;
    virtual void CalcCamera(float Seconds,FMinimalViewInfo& Out) override;
private:
    friend class ATitanicHUD;
    struct Contact {
        bool down=false;
        int role=0;
        FVector2D first=FVector2D::ZeroVector,prev=FVector2D::ZeroVector;
        double time=0;
    };
    Contact Fingers[10];
    Atlantic::Position Visitor;
    Atlantic::Quality Quality;
    double Azimuth=35,Altitude=6,Zoom=1;
    double Yaw=2,Pitch=7,Aspect=1.86;
    double LastTap=-5.,AutoTime=0.,UpdateIn=0.,Elapsed=0.,FpsWindow=0.,MeasuredFPS=0.;
    int32 FrameCount=0,SelectedDeck=0,Visited=-1,WantCount=0,ReadyCount=0,Triangles=0;
    bool Outside=true,BridgeView=false,MapOpen=false,Dusk=false,Info=false,Muted=true,Preparing=true,Missing=false;
    FVector2D Focus=FVector2D::ZeroVector, Stick=FVector2D::ZeroVector,StickHome=FVector2D::ZeroVector;
    TMap<int32,TSharedPtr<FStreamableHandle>> Pending;
    TArray<Atlantic::Level> Wanted;
    TArray<int32> Queue;
    double AudioPhase=0,FilteredWave=0;
    int32 CallFrame=-1;
    bool AtRadio()const{return !Outside&&Atlantic::InWirelessOffice(Visitor);}
    void StopCall();
    FRandomStream Noise{1912};
    UPROPERTY(Transient) TObjectPtr<AActor> Ship;
    UPROPERTY(Transient) TArray<TObjectPtr<UStaticMeshComponent>> Pieces;
    UPROPERTY(Transient) TArray<TObjectPtr<UMaterialInstanceDynamic>> Surfaces;
    UPROPERTY(Transient) TObjectPtr<USoundWaveProcedural> SeaSound;
    UPROPERTY(Transient) TObjectPtr<UAudioComponent> Speaker;

    void MoveTo(int32 Index);
    void Orbit();
    void ResetGestures();
    void FrameInput(APlayerController* PC,double Dt);
    void Tap(int32 Action);
    void Magnify(double Ratio,const FVector2D& From,const FVector2D& To,const FVector2D& CanvasSize);
    void RefreshSet();
    void LoadPieces();
    void Install(int32 Id,UStaticMesh* Mesh);
    void SoundTick();
};

UCLASS()
class TITANICMOBILE_API ATitanicHUD final : public AHUD
{
    GENERATED_BODY()
public:
    virtual void DrawHUD() override;
};
