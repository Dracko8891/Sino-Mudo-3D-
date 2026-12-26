#include "World/SinoMudoEastArsenalBlockout.h"

#include "Components/SceneComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "UObject/ConstructorHelpers.h"

ASinoMudoEastArsenalBlockout::ASinoMudoEastArsenalBlockout()
{
    PrimaryActorTick.bCanEverTick = false;
    SceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("SceneRoot"));
    SetRootComponent(SceneRoot);

    static ConstructorHelpers::FObjectFinder<UStaticMesh> CubeAsset(
        TEXT("/Engine/BasicShapes/Cube.Cube"));
    if (CubeAsset.Succeeded()) CubeMesh = CubeAsset.Object;
    static ConstructorHelpers::FObjectFinder<UStaticMesh> WallAsset(TEXT("/Game/SinoMudo/Meshes/SM_GothicWallSegment.SM_GothicWallSegment"));
    static ConstructorHelpers::FObjectFinder<UStaticMesh> ArchAsset(TEXT("/Game/SinoMudo/Meshes/SM_GothicArchPortal.SM_GothicArchPortal"));
    static ConstructorHelpers::FObjectFinder<UStaticMesh> StairAsset(TEXT("/Game/SinoMudo/Meshes/SM_GothicGrandStair.SM_GothicGrandStair"));
    static ConstructorHelpers::FObjectFinder<UStaticMesh> PillarAsset(TEXT("/Game/SinoMudo/Meshes/SM_GothicPillar.SM_GothicPillar"));
    static ConstructorHelpers::FObjectFinder<UStaticMesh> FloorAsset(TEXT("/Game/SinoMudo/Meshes/SM_GothicFloor.SM_GothicFloor"));
    if (WallAsset.Succeeded()) WallMesh = WallAsset.Object;
    if (ArchAsset.Succeeded()) ArchPortalMesh = ArchAsset.Object;
    if (StairAsset.Succeeded()) StairMesh = StairAsset.Object;
    if (PillarAsset.Succeeded()) PillarMesh = PillarAsset.Object;
    if (FloorAsset.Succeeded()) FloorMesh = FloorAsset.Object;
}

void ASinoMudoEastArsenalBlockout::ClearGeneratedGeometry()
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

void ASinoMudoEastArsenalBlockout::AddCube(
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
    Component->RegisterComponent();
    GeneratedComponents.Add(Component);
}

void ASinoMudoEastArsenalBlockout::AddMesh(UStaticMesh* Mesh, const FVector& LocationCm, const FVector& Scale, const FName& ComponentName, const FRotator& Rotation)
{
    if (!Mesh) return;
    UStaticMeshComponent* Component = NewObject<UStaticMeshComponent>(this, ComponentName);
    if (!Component) return;
    Component->SetupAttachment(SceneRoot); Component->SetStaticMesh(Mesh);
    Component->SetRelativeLocation(LocationCm); Component->SetRelativeRotation(Rotation); Component->SetRelativeScale3D(Scale);
    Component->SetMobility(EComponentMobility::Static); Component->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
    Component->SetCollisionProfileName(TEXT("BlockAll"));
    if (ArchitecturalMaterial) Component->SetMaterial(0, ArchitecturalMaterial);
    Component->RegisterComponent(); GeneratedComponents.Add(Component);
}

void ASinoMudoEastArsenalBlockout::AddFloor(
    float CenterX, float CenterY, float Width, float Depth, float Elevation, const FName& Name)
{
    if (FloorMesh) AddMesh(FloorMesh, FVector(CenterX*100.0f,CenterY*100.0f,Elevation*100.0f-15.0f), FVector(Width,Depth,0.30f), Name);
    else AddCube(FVector(CenterX*100.0f,CenterY*100.0f,Elevation*100.0f-15.0f), FVector(Width,Depth,0.30f), Name);
}

void ASinoMudoEastArsenalBlockout::AddWall(
    float CenterX, float CenterY, float Width, float Depth, float Elevation, const FName& Name)
{
    if (WallMesh) AddMesh(WallMesh,FVector(CenterX*100.0f,CenterY*100.0f,Elevation*100.0f+185.0f),FVector(Width/8.0f,Depth/0.55f,4.5f/4.38f),Name);
    else AddCube(FVector(CenterX*100.0f,CenterY*100.0f,Elevation*100.0f+225.0f),FVector(Width,Depth,4.5f),Name);
}

void ASinoMudoEastArsenalBlockout::AddStairFlight(
    float X, float StartY, float StartZ, float EndZ, int32 Steps, const FName& Prefix)
{
    if (Steps <= 0) return;
    if (StairMesh)
    {
        const float RunM=Steps*0.45f;
        const bool bDescending=EndZ<StartZ;
        const FVector Location(X*100.0f,(StartY+(bDescending?RunM:0.0f))*100.0f,(bDescending?EndZ:StartZ)*100.0f);
        AddMesh(StairMesh,Location,FVector(2.4f/4.2f,RunM/5.6f,FMath::Abs(EndZ-StartZ)/2.8f),Prefix,bDescending?FRotator(180.0f,0.0f,0.0f):FRotator::ZeroRotator);
        return;
    }

    const float RiseCm = (EndZ - StartZ) * 100.0f / Steps;
    for (int32 Index = 0; Index < Steps; ++Index)
    {
        const float Y = (StartY + (Index + 0.5f) * 0.45f) * 100.0f;
        const float Z = StartZ * 100.0f + (Index + 0.5f) * RiseCm;
        AddCube(FVector(X * 100.0f, Y, Z),
            FVector(2.4f, 0.45f, FMath::Max(0.12f, FMath::Abs(RiseCm) / 100.0f)),
            *FString::Printf(TEXT("%s_%02d"), *Prefix.ToString(), Index + 1));
    }
}

void ASinoMudoEastArsenalBlockout::OnConstruction(const FTransform& Transform)
{
    Super::OnConstruction(Transform);
    ClearGeneratedGeometry();

    // Four rooms, connected in visit order. Coordinates are metres relative to this actor.
    AddFloor(0.0f, 0.0f, 12.0f, 10.0f, 0.0f, TEXT("East_Threshold_Floor"));
    AddFloor(0.0f, 14.0f, 14.0f, 10.0f, 0.0f, TEXT("East_Catalogue_Floor"));
    AddFloor(0.0f, 30.0f, 14.0f, 12.0f, 5.0f, TEXT("East_ResonanceGallery_Floor"));
    AddFloor(0.0f, 46.0f, 12.0f, 12.0f, -3.0f, TEXT("East_SilentVault_Floor"));

    AddFloor(0.0f, 7.0f, 3.0f, 4.0f, 0.0f, TEXT("East_ThresholdWalkway"));
    AddFloor(0.0f, 22.0f, 3.0f, 4.0f, 0.0f, TEXT("East_GalleryApproach"));
    AddFloor(0.0f, 38.0f, 3.0f, 4.0f, 1.0f, TEXT("East_VaultApproach"));
    AddStairFlight(0.0f, 23.0f, 0.0f, 5.0f, 12, TEXT("East_Stair_Up"));
    AddStairFlight(0.0f, 39.0f, 5.0f, -3.0f, 18, TEXT("East_Stair_Down"));

    AddWall(-6.0f, 0.0f, 0.30f, 10.0f, 0.0f, TEXT("East_Threshold_WestWall"));
    AddWall(6.0f, 0.0f, 0.30f, 10.0f, 0.0f, TEXT("East_Threshold_EastWall"));
    AddWall(-7.0f, 14.0f, 0.30f, 10.0f, 0.0f, TEXT("East_Catalogue_WestWall"));
    AddWall(7.0f, 14.0f, 0.30f, 10.0f, 0.0f, TEXT("East_Catalogue_EastWall"));
    AddWall(-7.0f, 30.0f, 0.30f, 12.0f, 5.0f, TEXT("East_Gallery_WestWall"));
    AddWall(7.0f, 30.0f, 0.30f, 12.0f, 5.0f, TEXT("East_Gallery_EastWall"));
    AddWall(-6.0f, 46.0f, 0.30f, 12.0f, -3.0f, TEXT("East_Vault_WestWall"));
    AddWall(6.0f, 46.0f, 0.30f, 12.0f, -3.0f, TEXT("East_Vault_EastWall"));

    AddWall(-3.0f, 5.0f, 6.0f, 0.30f, 0.0f, TEXT("East_Threshold_NorthLeft"));
    AddWall(3.0f, 5.0f, 6.0f, 0.30f, 0.0f, TEXT("East_Threshold_NorthRight"));
    AddWall(-3.5f, 9.0f, 7.0f, 0.30f, 0.0f, TEXT("East_Catalogue_SouthLeft"));
    AddWall(3.5f, 9.0f, 7.0f, 0.30f, 0.0f, TEXT("East_Catalogue_SouthRight"));
    AddWall(-3.5f, 19.0f, 7.0f, 0.30f, 0.0f, TEXT("East_Catalogue_NorthLeft"));
    AddWall(3.5f, 19.0f, 7.0f, 0.30f, 0.0f, TEXT("East_Catalogue_NorthRight"));
    AddWall(-4.0f, 24.0f, 6.0f, 0.30f, 5.0f, TEXT("East_Gallery_SouthLeft"));
    AddWall(4.0f, 24.0f, 6.0f, 0.30f, 5.0f, TEXT("East_Gallery_SouthRight"));
    AddWall(-4.0f, 36.0f, 6.0f, 0.30f, 5.0f, TEXT("East_Gallery_NorthLeft"));
    AddWall(4.0f, 36.0f, 6.0f, 0.30f, 5.0f, TEXT("East_Gallery_NorthRight"));
    AddWall(-3.0f, 40.0f, 6.0f, 0.30f, -3.0f, TEXT("East_Vault_SouthLeft"));
    AddWall(3.0f, 40.0f, 6.0f, 0.30f, -3.0f, TEXT("East_Vault_SouthRight"));

    // North portal to the Final Vault: a 5 m clear opening replaces the former solid wall.
    AddWall(-4.25f, 52.0f, 3.5f, 0.30f, -3.0f, TEXT("East_Vault_NorthLeft"));
    AddWall(4.25f, 52.0f, 3.5f, 0.30f, -3.0f, TEXT("East_Vault_NorthRight"));
    if (ArchPortalMesh) AddMesh(ArchPortalMesh,FVector(0.0f,5200.0f,-300.0f),FVector(1.0f,1.0f,0.88f),TEXT("East_Vault_GothicPortal"));
    else AddCube(FVector(0.0f,5200.0f,105.0f),FVector(5.0f,0.30f,1.2f),TEXT("East_Vault_NorthLintel"));
    if (PillarMesh)
    {
        AddMesh(PillarMesh,FVector(-520.0f,3000.0f,500.0f),FVector(0.85f),TEXT("East_Gallery_PillarL"));
        AddMesh(PillarMesh,FVector(520.0f,3000.0f,500.0f),FVector(0.85f),TEXT("East_Gallery_PillarR"));
    }
}
