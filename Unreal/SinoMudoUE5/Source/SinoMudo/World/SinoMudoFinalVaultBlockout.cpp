#include "World/SinoMudoFinalVaultBlockout.h"

#include "Components/ChildActorComponent.h"
#include "Components/SceneComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "UObject/ConstructorHelpers.h"
#include "Engine/ExponentialHeightFog.h"
#include "Components/DirectionalLightComponent.h"
#include "Components/PointLightComponent.h"
#include "World/SinoMudoFinalBellEncounter.h"

ASinoMudoFinalVaultBlockout::ASinoMudoFinalVaultBlockout()
{
    PrimaryActorTick.bCanEverTick = false;

    SceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("SceneRoot"));
    SetRootComponent(SceneRoot);

    static ConstructorHelpers::FObjectFinder<UStaticMesh> CubeAsset(
        TEXT("/Engine/BasicShapes/Cube.Cube"));
    if (CubeAsset.Succeeded()) CubeMesh = CubeAsset.Object;
    static ConstructorHelpers::FObjectFinder<UStaticMesh> WallAsset(TEXT("/Game/SinoMudo/Meshes/SM_GothicWallSegment.SM_GothicWallSegment"));
    static ConstructorHelpers::FObjectFinder<UStaticMesh> ArchAsset(TEXT("/Game/SinoMudo/Meshes/SM_GothicArchPortal.SM_GothicArchPortal"));
    static ConstructorHelpers::FObjectFinder<UStaticMesh> PillarAsset(TEXT("/Game/SinoMudo/Meshes/SM_GothicPillar.SM_GothicPillar"));
    static ConstructorHelpers::FObjectFinder<UStaticMesh> FloorAsset(TEXT("/Game/SinoMudo/Meshes/SM_GothicFloor.SM_GothicFloor"));
    if (WallAsset.Succeeded()) WallMesh=WallAsset.Object;
    if (ArchAsset.Succeeded()) ArchPortalMesh=ArchAsset.Object;
    if (PillarAsset.Succeeded()) PillarMesh=PillarAsset.Object;
    if (FloorAsset.Succeeded()) FloorMesh=FloorAsset.Object;

    GothicFog=CreateDefaultSubobject<UExponentialHeightFogComponent>(TEXT("GothicFog"));
    GothicFog->SetupAttachment(SceneRoot);
    GothicFog->FogDensity=0.012f; GothicFog->FogHeightFalloff=0.18f;
    GothicFog->FogInscatteringColor=FLinearColor(0.20f,0.27f,0.40f);
    GothicFog->bEnableVolumetricFog=false;
    Moonlight=CreateDefaultSubobject<UDirectionalLightComponent>(TEXT("GothicMoonlight"));
    Moonlight->SetupAttachment(SceneRoot); Moonlight->SetRelativeRotation(FRotator(-32.0f,25.0f,0.0f));
    Moonlight->SetIntensity(0.35f); Moonlight->SetLightColor(FLinearColor(0.40f,0.50f,0.72f)); Moonlight->SetCastShadows(false);
    TorchLightA=CreateDefaultSubobject<UPointLightComponent>(TEXT("TorchLightA"));
    TorchLightA->SetupAttachment(SceneRoot); TorchLightA->SetRelativeLocation(FVector(-720.0f,850.0f,250.0f));
    TorchLightA->SetIntensity(420.0f); TorchLightA->SetAttenuationRadius(780.0f); TorchLightA->SetLightColor(FLinearColor(1.0f,0.48f,0.19f)); TorchLightA->SetCastShadows(false);
    TorchLightB=CreateDefaultSubobject<UPointLightComponent>(TEXT("TorchLightB"));
    TorchLightB->SetupAttachment(SceneRoot); TorchLightB->SetRelativeLocation(FVector(720.0f,1500.0f,250.0f));
    TorchLightB->SetIntensity(420.0f); TorchLightB->SetAttenuationRadius(780.0f); TorchLightB->SetLightColor(FLinearColor(1.0f,0.48f,0.19f)); TorchLightB->SetCastShadows(false);

    FinalEncounter = CreateDefaultSubobject<UChildActorComponent>(TEXT("FinalBellEncounter"));
    FinalEncounter->SetupAttachment(SceneRoot);
    FinalEncounter->SetChildActorClass(ASinoMudoFinalBellEncounter::StaticClass());
    FinalEncounter->SetRelativeLocation(FVector(0.0f, 1100.0f, 0.0f));
}

void ASinoMudoFinalVaultBlockout::ClearGeneratedGeometry()
{
    for (UStaticMeshComponent* Component : GeneratedComponents)
    {
        if (IsValid(Component))
        {
            Component->DestroyComponent();
        }
    }
    GeneratedComponents.Reset();
}

void ASinoMudoFinalVaultBlockout::AddCube(
    const FVector& LocationCm, const FVector& Scale, const FName& ComponentName)
{
    if (!CubeMesh)
    {
        return;
    }

    UStaticMeshComponent* Component = NewObject<UStaticMeshComponent>(this, ComponentName);
    if (!Component)
    {
        return;
    }

    Component->SetupAttachment(SceneRoot);
    Component->SetStaticMesh(CubeMesh);
    Component->SetRelativeLocation(LocationCm);
    Component->SetRelativeScale3D(Scale);
    Component->SetMobility(EComponentMobility::Static);
    Component->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
    Component->SetCollisionProfileName(TEXT("BlockAll"));
    Component->SetGenerateOverlapEvents(false);
    Component->RegisterComponent();
    GeneratedComponents.Add(Component);
}

void ASinoMudoFinalVaultBlockout::AddMesh(UStaticMesh* Mesh, const FVector& LocationCm, const FVector& Scale, const FName& ComponentName, const FRotator& Rotation)
{
    if (!Mesh) return;
    UStaticMeshComponent* Component=NewObject<UStaticMeshComponent>(this,ComponentName);
    if (!Component) return;
    Component->SetupAttachment(SceneRoot); Component->SetStaticMesh(Mesh);
    Component->SetRelativeLocation(LocationCm); Component->SetRelativeRotation(Rotation); Component->SetRelativeScale3D(Scale);
    Component->SetMobility(EComponentMobility::Static); Component->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
    Component->SetCollisionProfileName(TEXT("BlockAll"));
    if (ArchitecturalMaterial) Component->SetMaterial(0,ArchitecturalMaterial);
    Component->SetGenerateOverlapEvents(false); Component->RegisterComponent(); GeneratedComponents.Add(Component);
}

void ASinoMudoFinalVaultBlockout::OnConstruction(const FTransform& Transform)
{
    Super::OnConstruction(Transform);
    ClearGeneratedGeometry();

    // The actor origin aligns with the East Arsenal north portal. Room extends +Y.
    // Floor top is at local Z=0, matching the lower East Arsenal vault elevation.
    if (FloorMesh) AddMesh(FloorMesh,FVector(0.0f,1100.0f,-15.0f),FVector(18.0f,22.0f,0.30f),TEXT("FinalVault_Floor"));
    else AddCube(FVector(0.0f,1100.0f,-15.0f),FVector(18.0f,22.0f,0.30f),TEXT("FinalVault_Floor"));

    // Side walls and far wall. All are static, collision-enabled construction geometry.
    if (WallMesh)
    {
        AddMesh(WallMesh,FVector(-900.0f,1100.0f,0.0f),FVector(0.30f/8.0f,22.0f/0.55f,4.5f/4.38f),TEXT("FinalVault_WestWall"));
        AddMesh(WallMesh,FVector(900.0f,1100.0f,0.0f),FVector(0.30f/8.0f,22.0f/0.55f,4.5f/4.38f),TEXT("FinalVault_EastWall"));
        AddMesh(WallMesh,FVector(0.0f,2200.0f,0.0f),FVector(18.0f/8.0f,0.30f/0.55f,4.5f/4.38f),TEXT("FinalVault_NorthWall"));
    }
    else
    {
        AddCube(FVector(-900.0f,1100.0f,225.0f),FVector(0.30f,22.0f,4.5f),TEXT("FinalVault_WestWall"));
        AddCube(FVector(900.0f,1100.0f,225.0f),FVector(0.30f,22.0f,4.5f),TEXT("FinalVault_EastWall"));
        AddCube(FVector(0.0f,2200.0f,225.0f),FVector(18.0f,0.30f,4.5f),TEXT("FinalVault_NorthWall"));
    }
    if (PillarMesh)
    {
        AddMesh(PillarMesh,FVector(-720.0f,400.0f,0.0f),FVector(1.0f),TEXT("FinalVault_PillarL"));
        AddMesh(PillarMesh,FVector(720.0f,400.0f,0.0f),FVector(1.0f),TEXT("FinalVault_PillarR"));
        AddMesh(PillarMesh,FVector(-720.0f,1800.0f,0.0f),FVector(1.0f),TEXT("FinalVault_PillarBackL"));
        AddMesh(PillarMesh,FVector(720.0f,1800.0f,0.0f),FVector(1.0f),TEXT("FinalVault_PillarBackR"));
    }

    // South portal is intentionally open; a lintel keeps the opening readable.
    if (ArchPortalMesh) AddMesh(ArchPortalMesh,FVector(0.0f,0.0f,0.0f),FVector(1.0f,1.0f,0.88f),TEXT("FinalVault_SouthGothicPortal"));
    else AddCube(FVector(0.0f,0.0f,390.0f),FVector(5.0f,0.30f,1.2f),TEXT("FinalVault_SouthLintel"));
    if (WallMesh)
    {
        AddMesh(WallMesh,FVector(-575.0f,0.0f,0.0f),FVector(6.5f/8.0f,0.30f/0.55f,4.5f/4.38f),TEXT("FinalVault_SouthWest"));
        AddMesh(WallMesh,FVector(575.0f,0.0f,0.0f),FVector(6.5f/8.0f,0.30f/0.55f,4.5f/4.38f),TEXT("FinalVault_SouthEast"));
    }
    else
    {
        AddCube(FVector(-575.0f, 0.0f, 225.0f),FVector(6.5f,0.30f,4.5f),TEXT("FinalVault_SouthWest"));
        AddCube(FVector(575.0f, 0.0f, 225.0f),FVector(6.5f,0.30f,4.5f),TEXT("FinalVault_SouthEast"));
    }
}
