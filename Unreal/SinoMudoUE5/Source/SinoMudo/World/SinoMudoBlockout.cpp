#include "World/SinoMudoBlockout.h"

#include "Components/SceneComponent.h"
#include "Components/StaticMeshComponent.h"
#include "UObject/ConstructorHelpers.h"
#include "Engine/StaticMesh.h"

ASinoMudoBlockout::ASinoMudoBlockout()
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
}

void ASinoMudoBlockout::ClearGeneratedGeometry()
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

void ASinoMudoBlockout::AddCube(
    const FVector& Location,
    const FVector& Scale,
    const FName& ComponentName)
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
    Component->SetRelativeLocation(Location);
    Component->SetRelativeScale3D(Scale);
    Component->SetMobility(EComponentMobility::Static);
    Component->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
    Component->SetCollisionProfileName(TEXT("BlockAll"));
    Component->RegisterComponent();
    GeneratedComponents.Add(Component);
}

void ASinoMudoBlockout::AddFloor(
    float XMin,
    float XMax,
    float YMin,
    float YMax,
    float ElevationMeters,
    const FName& Name)
{
    const float WidthMeters = XMax - XMin;
    const float DepthMeters = YMax - YMin;
    const FVector Center(
        ((XMin + XMax) * 50.0f),
        ((YMin + YMax) * 50.0f),
        (ElevationMeters * 100.0f) - 15.0f);

    // The engine's basic cube is 100 cm on each axis.
    AddCube(Center, FVector(WidthMeters, DepthMeters, 0.30f), Name);
}

void ASinoMudoBlockout::OnConstruction(const FTransform& Transform)
{
    Super::OnConstruction(Transform);
    ClearGeneratedGeometry();

    // Ground-floor room plates. Coordinates are converted from the JSON graph's metres.
    AddFloor(-5, 5, 6, 12, 0, TEXT("Floor_Entrance"));
    AddFloor(-5, 5, -6, 6, 0, TEXT("Floor_GreatHall"));
    AddFloor(-5, 5, -10, -6, 0, TEXT("Floor_Chapel"));
    AddFloor(-15, -5, -12, 12, 0, TEXT("Floor_Library"));
    AddFloor(5, 15, -12, 12, 0, TEXT("Floor_Arsenal"));

    // Upper galleries. The east gallery is split to preserve the documented stairwell void.
    AddFloor(-15, -5, -12, 12, 5, TEXT("Floor_UpperWestGallery"));
    AddFloor(5, 9.75f, -12, 12, 5, TEXT("Floor_UpperEastWestStrip"));
    AddFloor(13.05f, 15, -12, 12, 5, TEXT("Floor_UpperEastEastStrip"));
    AddFloor(9.75f, 13.05f, -12, -1.95f, 5, TEXT("Floor_UpperEastSouthStrip"));
    AddFloor(9.75f, 13.05f, 9, 12, 5, TEXT("Floor_UpperEastNorthStrip"));
    AddFloor(9.75f, 13.05f, -1.95f, -0.90f, 5, TEXT("Floor_UpperEastStairLanding"));
    AddFloor(-5, 5, -10, -6, 5, TEXT("Floor_NorthCrosswalk"));
    AddFloor(-5, 5, 6, 10, 5, TEXT("Floor_SouthCrosswalk"));

    // Outer shell. Door-sized gaps remain at the entrance and chapel ends.
    AddCube(FVector(-1500, 0, 475), FVector(0.30f, 24.0f, 9.5f), TEXT("Wall_West"));
    AddCube(FVector(1500, 0, 475), FVector(0.30f, 24.0f, 9.5f), TEXT("Wall_East"));
    AddCube(FVector(-835, 1200, 475), FVector(13.3f, 0.30f, 9.5f), TEXT("Wall_EntranceLeft"));
    AddCube(FVector(835, 1200, 475), FVector(13.3f, 0.30f, 9.5f), TEXT("Wall_EntranceRight"));
    AddCube(FVector(-835, -1200, 475), FVector(13.3f, 0.30f, 9.5f), TEXT("Wall_ChapelLeft"));
    AddCube(FVector(835, -1200, 475), FVector(13.3f, 0.30f, 9.5f), TEXT("Wall_ChapelRight"));

    // Main stair: 29 rises over 5 m. The final tread now meets the graph portal
    // and the explicit upper landing while leaving the remainder of the void open.
    constexpr int32 StepCount = 29;
    constexpr float RiseCm = 500.0f / StepCount;
    for (int32 Index = 0; Index < StepCount; ++Index)
    {
        const float Y = 750.0f - ((Index + 0.5f) * 30.0f);
        const float Z = (Index + 0.5f) * RiseCm;
        AddCube(
            FVector(1140.0f, Y, Z),
            FVector(2.70f, 0.30f, RiseCm / 100.0f),
            *FString::Printf(TEXT("MainStair_Step_%02d"), Index + 1));
    }
}
