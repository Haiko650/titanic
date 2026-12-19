#include "ShipBakeCommandlet.h"
#include "AssetRegistry/AssetRegistryModule.h"
#include "AssetCompilingManager.h"
#include "Engine/StaticMesh.h"
#include "Engine/StaticMeshSourceData.h"
#include "HAL/FileManager.h"
#include "UObject/Package.h"
#include "Modules/ModuleManager.h"
#include "Engine/Texture2D.h"
#include "Materials/Material.h"
#include "Materials/MaterialExpressionCameraVectorWS.h"
#include "Materials/MaterialExpressionComponentMask.h"
#include "Materials/MaterialExpressionCustom.h"
#include "Materials/MaterialExpressionPixelNormalWS.h"
#include "Materials/MaterialExpressionScalarParameter.h"
#include "Materials/MaterialExpressionTextureCoordinate.h"
#include "Materials/MaterialExpressionTextureObject.h"
#include "Materials/MaterialExpressionTime.h"
#include "MaterialEditingLibrary.h"
#include "MeshDescription.h"
#include "StaticMeshAttributes.h"
#include "Misc/FileHelper.h"
#include "Misc/PackageName.h"
#include "Misc/Paths.h"
#include "UObject/SavePackage.h"
#include "Serialization/MemoryReader.h"

IMPLEMENT_MODULE(FDefaultModuleImpl,ShipBaker)

UShipBakeCommandlet::UShipBakeCommandlet() {
    IsClient=false;
    IsServer=false;
    IsEditor=true;
    LogToConsole=true;
}

namespace ShipBake {
FString Source(const FString& Name){
    return FPaths::Combine(FPaths::ProjectDir(),TEXT("BuildData"),Name);
}
template<class T>
T* Asset(const FString& Name) {
    UPackage* Package=CreatePackage(*(FString(TEXT("/Game/Ship/"))+Name));
    Package->FullyLoad();
    return NewObject<T>(Package,FName(*Name),RF_Public|RF_Standalone);
}
bool Save(UObject* Object){
    if(!Object)return false;
    FAssetRegistryModule::AssetCreated(Object);
    Object->MarkPackageDirty();
    UPackage* Package=Object->GetOutermost();
    const FString File=FPackageName::LongPackageNameToFilename(Package->GetName(),FPackageName::GetAssetPackageExtension());
    FSavePackageArgs Args;
    Args.TopLevelFlags=RF_Public|RF_Standalone;
    Args.SaveFlags=SAVE_NoError;
    return UPackage::SavePackage(Package,Object,*File,Args);
}
UTexture2D* Texture(const FString& Name) {
    TArray<uint8> Bytes;
    if(!FFileHelper::LoadFileToArray(Bytes,*Source(Name+TEXT(".bgra")))||Bytes.Num()<8)return nullptr;
    FMemoryReader Reader(Bytes);
    int32 W=0,H=0;Reader<<W<<H;
    if(W<1||W>4096||H<1||H>4096||Bytes.Num()!=8+W*H*4)return nullptr;
    auto* Result=Asset<UTexture2D>(TEXT("T_")+Name);
    Result->Source.Init(W,H,1,1,TSF_BGRA8,Bytes.GetData()+8);
    Result->SRGB=false;
    Result->MipGenSettings=TMGS_SimpleAverage;
    Result->CompressionSettings=TC_Default;
    Result->AddressX=TA_Wrap;Result->AddressY=TA_Wrap;
    Result->PostEditChange();
    if(!Save(Result))return nullptr;
    Result->AddToRoot();
    return Result;
}
template<class T>
T* Node(UMaterial* M,int32 Y) {
    return CastChecked<T>(UMaterialEditingLibrary::CreateMaterialExpression(M,T::StaticClass(),-1150,Y));
}
UMaterial* Material(const FString& Name, bool Ocean, bool Mask, const TArray<UTexture2D*>& Images, bool Glass=false) {
    FString Code;
    const auto File=FPaths::Combine(FPaths::ProjectDir(),TEXT("Tools"),Ocean?TEXT("Ocean.ush"):TEXT("Surface.ush"));
    if(!FFileHelper::LoadFileToString(Code,*File))return nullptr;
    auto* M=Asset<UMaterial>(Name);
    M->TwoSided=true;
    M->BlendMode=Glass?BLEND_Translucent:(Mask?BLEND_Masked:BLEND_Opaque);
    M->OpacityMaskClipValue=.405f;
    M->SetShadingModel(MSM_Unlit);
    auto* Shader=Node<UMaterialExpressionCustom>(M,0);
    Shader->MaterialExpressionEditorX=-680;
    Shader->Code=Code;
    Shader->Description=Name;
    Shader->OutputType=CMOT_Float4;
    Shader->Inputs.Reset();
    auto Wire=[Shader](const FString& Pin,UMaterialExpression* Expr){
        FCustomInput Input;
        Input.InputName=FName(*Pin);
        Input.Input.Connect(0,Expr);
        Shader->Inputs.Add(Input);
    };
    for(int32 I=0;I<5;I++){
        if(Ocean&&I!=0&&I!=2)continue;
        auto* UV=Node<UMaterialExpressionTextureCoordinate>(M,150*I);
        UV->CoordinateIndex=I;
        Wire(FString::Printf(TEXT("Tex%d"),I),UV);
    }
    const TCHAR* Pins[]={TEXT("Atlas"),TEXT("Wood"),TEXT("Steel"),TEXT("NoiseTex")};
    for(int32 I=Ocean?3:0;I<4;I++){
        auto* Obj=Node<UMaterialExpressionTextureObject>(M,850+260*I);
        Obj->Texture=Images[I];Obj->SamplerType=SAMPLERTYPE_LinearColor;
        Wire(Pins[I],Obj);
    }
    auto* Dusk=Node<UMaterialExpressionScalarParameter>(M,-550);
    Dusk->ParameterName=FName(TEXT("Dusk"));Dusk->DefaultValue=0;
    Wire(TEXT("Dusk"),Dusk);
    auto* Economy=Node<UMaterialExpressionScalarParameter>(M,-720);
    Economy->ParameterName=FName(TEXT("Economy"));Economy->DefaultValue=0;
    Wire(TEXT("Economy"),Economy);
    Wire(TEXT("ToEye"),Node<UMaterialExpressionCameraVectorWS>(M,-400));
    Wire(TEXT("Clock"),Node<UMaterialExpressionTime>(M,-240));
    if(!Ocean)Wire(TEXT("FacingNormal"),Node<UMaterialExpressionPixelNormalWS>(M,-90));
    auto Output=[&](bool Alpha, EMaterialProperty Property){
        auto* Swizzle=Node<UMaterialExpressionComponentMask>(M,Alpha?410:0);
        Swizzle->MaterialExpressionEditorX=-300;
        Swizzle->R=!Alpha;Swizzle->G=!Alpha;Swizzle->B=!Alpha;Swizzle->A=Alpha;
        Swizzle->Input.Connect(0,Shader);
        return UMaterialEditingLibrary::ConnectMaterialProperty(Swizzle,TEXT(""),Property);
    };
    if(!Output(false,MP_EmissiveColor)||(Mask&&!Output(true,MP_OpacityMask))
       ||(Glass&&!Output(true,MP_Opacity)))return nullptr;
    M->PostEditChange();
    if(!Save(M))return nullptr;
    M->AddToRoot();
    return M;
}

bool Fill(UStaticMesh* Mesh,int32 Index,int32 Lod,UMaterial* Solid,UMaterial* Mask,UMaterial* Water,UMaterial* Glass) {
    const FString File=Source(FString::Printf(TEXT("S%d_%d.mesh"),Index,Lod));
    TArray<uint8> Data;
    if(!FFileHelper::LoadFileToArray(Data,*File)||Data.Num()<8||FMemory::Memcmp(Data.GetData(),"RMS2",4)!=0)return false;
    FMemoryReader Reader(Data);
    Reader.Seek(4);
    int32 Triangles=0;Reader<<Triangles;
    if(Triangles<=0||Triangles>500000||Data.Num()!=8+192*Triangles)return false;
    auto& Model=Mesh->AddSourceModel();
    Model.BuildSettings.bRecomputeNormals=false;
    Model.BuildSettings.bRecomputeTangents=false;
    Model.BuildSettings.bGenerateLightmapUVs=false;
    Model.BuildSettings.bUseFullPrecisionUVs=false;
    Model.BuildSettings.bUseMikkTSpace=false;
    Model.BuildSettings.bRemoveDegenerates=true;
    Model.BuildSettings.bBuildReversedIndexBuffer=false;
    Model.ReductionSettings.PercentTriangles=1.0f;
    Model.ReductionSettings.BaseLODModel=Lod;
    Model.ScreenSize.Default=Lod==0?1.f:.12f;
    auto* Desc=Mesh->CreateMeshDescription(Lod);
    if(!Desc)return false;
    FStaticMeshAttributes Attr(*Desc);
    Attr.Register();
    auto Points=Attr.GetVertexPositions();
    auto Normals=Attr.GetVertexInstanceNormals();
    auto Tangents=Attr.GetVertexInstanceTangents();
    auto Signs=Attr.GetVertexInstanceBinormalSigns();
    auto UVs=Attr.GetVertexInstanceUVs();UVs.SetNumChannels(5);
    auto Slots=Attr.GetPolygonGroupMaterialSlotNames();
    TMap<int32,FPolygonGroupID> Groups;
    TMap<FVector3f,FVertexID> Vertices;
    const FName Names[]={FName(TEXT("Timber")),FName(TEXT("Lattice")),FName(TEXT("Sea")),FName(TEXT("Glass"))};
    UMaterial* Materials[]={Solid,Mask,Water,Glass};
    for(int32 I=0;I<Triangles;I++){
        FVertexInstanceID Face[3];
        int32 Group=0;
        for(int32 Corner=0;Corner<3;Corner++){
            float A[16];
            Reader.Serialize(A,sizeof(A));
            const FVector3f P(A[0],A[1],A[2]), N(A[3],A[4],A[5]);
            auto* Found=Vertices.Find(P);
            const FVertexID Id=Found?*Found:Desc->CreateVertex();
            if(!Found){Vertices.Add(P,Id);Points[Id]=P;}
            const FVertexInstanceID VI=Desc->CreateVertexInstance(Id);
            Face[Corner]=VI;
            Normals[VI]=N;
            const auto Axis=FMath::Abs(N.Z)<.9f?FVector3f(0,0,1):FVector3f(1,0,0);
            Tangents[VI]=FVector3f::CrossProduct(Axis,N).GetSafeNormal();Signs[VI]=1;
            for(int32 J=0;J<5;J++)UVs.Set(VI,J,FVector2f(A[6+2*J],A[7+2*J]));
            Group=A[11]==70.f?3:(A[11]>=89.f?2:(A[15]>.5f?1:0));
        }
        if(!Groups.Contains(Group)){
            auto Id=Desc->CreatePolygonGroup();Groups.Add(Group,Id);Slots[Id]=Names[Group];
            if(Lod==0)Mesh->GetStaticMaterials().Add(FStaticMaterial(Materials[Group],Names[Group],Names[Group]));
        }
        Desc->CreateTriangle(Groups.FindChecked(Group),MakeArrayView(Face));
    }
    Mesh->CommitMeshDescription(Lod);
    return !Reader.IsError();
}

bool Piece(int32 Index,UMaterial* Base,UMaterial* Cutout,UMaterial* Water,UMaterial* Glass) {
    auto* Mesh=Asset<UStaticMesh>(FString::Printf(TEXT("S%d"),Index));
    Mesh->bAllowCPUAccess=false;
    Mesh->bAutoComputeLODScreenSize=false;
    Mesh->SetLightMapCoordinateIndex(0);
    if(!Fill(Mesh,Index,0,Base,Cutout,Water,Glass))return false;
    const FString Low=Source(FString::Printf(TEXT("S%d_1.mesh"),Index));
    if(FPaths::FileExists(Low)&&!Fill(Mesh,Index,1,Base,Cutout,Water,Glass))return false;
    TArray<FText> Errors;
    Mesh->Build(true,&Errors);
    FAssetCompilingManager::Get().FinishAllCompilation();
    for(const auto& Error:Errors)UE_LOG(LogTemp,Warning,TEXT("%s"),*Error.ToString());
    if(!Mesh->GetRenderData()||Mesh->GetNumLODs()!=(FPaths::FileExists(Low)?2:1))return false;
    return Save(Mesh);
}
}

int32 UShipBakeCommandlet::Main(const FString&) {
    using namespace ShipBake;
    if(!IFileManager::Get().MakeDirectory(*FPaths::Combine(FPaths::ProjectContentDir(),TEXT("Ship")),true))return 1;
    FString Count;
    if(!FFileHelper::LoadFileToString(Count,*Source(TEXT("Count.txt"))))return 2;
    const int32 Num=FCString::Atoi(*Count);
    if(Num<1||Num>2000)return 3;
    TArray<UTexture2D*> Images;
    for(const TCHAR* T:{TEXT("Atlas"),TEXT("Wood"),TEXT("Steel"),TEXT("Noise")}){
        auto* Image=Texture(T);if(!Image)return 4;Images.Add(Image);
    }
    auto* Solid=Material(TEXT("M_Ship"),false,false,Images);
    auto* Cutout=Material(TEXT("M_Openwork"),false,true,Images);
    auto* Ocean=Material(TEXT("M_Ocean"),true,false,Images);
    auto* Glass=Material(TEXT("M_Glass"),false,false,Images,true);
    if(!Solid||!Cutout||!Ocean||!Glass)return 5;
    for(int32 I=0;I<Num;I++){
        if(!Piece(I,Solid,Cutout,Ocean,Glass)){
            UE_LOG(LogTemp,Error,TEXT("Static mesh S%d failed"),I);return 6;
        }
        if(I%20==19){
            UE_LOG(LogTemp,Display,TEXT("Baked %d/%d ship meshes"),I+1,Num);
            CollectGarbage(RF_NoFlags);
        }
    }
    UE_LOG(LogTemp,Display,TEXT("Ready to cook %d meshes"),Num);
    return 0;
}
