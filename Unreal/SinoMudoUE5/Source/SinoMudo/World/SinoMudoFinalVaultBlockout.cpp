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
    if (CubeAsset.Succeeded())
    {
        CubeMesh = CubeAsset.Object;
    }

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

void ASinoMudoFinalVaultBlockout::OnConstruction(const FTransform& Transform)
{
    Super::OnConstruction(Transform);
    ClearGeneratedGeometry();

    // The actor origin aligns with the East Arsenal north portal. Room extends +Y.
    // Floor top is at local Z=0, matching the lower East Arsenal vault elevation.
    AddCube(FVector(0.0f, 1100.0f, -15.0f),
        FVector(18.0f, 22.0f, 0.30f), TEXT("FinalVault_Floor"));

    // Side walls and far wall. All are static, collision-enabled construction geometry.
    AddCube(FVector(-900.0f, 1100.0f, 225.0f),
        FVector(0.30f, 22.0f, 4.5f), TEXT("FinalVault_WestWall"));
    AddCube(FVector(900.0f, 1100.0f, 225.0f),
        FVector(0.30f, 22.0f, 4.5f), TEXT("FinalVault_EastWall"));
    AddCube(FVector(0.0f, 2200.0f, 225.0f),
        FVector(18.0f, 0.30f, 4.5f), TEXT("FinalVault_NorthWall"));

    // South portal is intentionally open; a lintel keeps the opening readable.
    AddCube(FVector(0.0f, 0.0f, 390.0f),
        FVector(5.0f, 0.30f, 1.2f), TEXT("FinalVault_SouthLintel"));
    AddCube(FVector(-575.0f, 0.0f, 225.0f),
        FVector(6.5f, 0.30f, 4.5f), TEXT("FinalVault_SouthWest"));
    AddCube(FVector(575.0f, 0.0f, 225.0f),
        FVector(6.5f, 0.30f, 4.5f), TEXT("FinalVault_SouthEast"));
}
