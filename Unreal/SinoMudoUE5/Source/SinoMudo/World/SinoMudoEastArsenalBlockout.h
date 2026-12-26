#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "SinoMudoEastArsenalBlockout.generated.h"

class UStaticMesh;
class UStaticMeshComponent;
class UMaterialInterface;
class USceneComponent;

/** Construction-time, collision-enabled greybox for the East Arsenal wing. */
UCLASS()
class SINOMUDO_API ASinoMudoEastArsenalBlockout : public AActor
{
    GENERATED_BODY()

public:
    ASinoMudoEastArsenalBlockout();

protected:
    virtual void OnConstruction(const FTransform& Transform) override;

private:
    void ClearGeneratedGeometry();
    void AddCube(const FVector& LocationCm, const FVector& Scale, const FName& ComponentName);
    void AddMesh(UStaticMesh* Mesh, const FVector& LocationCm, const FVector& Scale, const FName& ComponentName, const FRotator& Rotation = FRotator::ZeroRotator);
    void AddFloor(float CenterX, float CenterY, float Width, float Depth, float Elevation, const FName& Name);
    void AddWall(float CenterX, float CenterY, float Width, float Depth, float Elevation, const FName& Name);
    void AddStairFlight(float X, float StartY, float StartZ, float EndZ, int32 Steps, const FName& Prefix);

    UPROPERTY()
    TObjectPtr<USceneComponent> SceneRoot;

    UPROPERTY()
    TObjectPtr<UStaticMesh> CubeMesh;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Sino Mudo|Architecture", meta=(AllowPrivateAccess="true")) TObjectPtr<UStaticMesh> WallMesh;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Sino Mudo|Architecture", meta=(AllowPrivateAccess="true")) TObjectPtr<UStaticMesh> ArchPortalMesh;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Sino Mudo|Architecture", meta=(AllowPrivateAccess="true")) TObjectPtr<UStaticMesh> StairMesh;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Sino Mudo|Architecture", meta=(AllowPrivateAccess="true")) TObjectPtr<UStaticMesh> PillarMesh;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Sino Mudo|Architecture", meta=(AllowPrivateAccess="true")) TObjectPtr<UStaticMesh> FloorMesh;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Sino Mudo|Architecture", meta=(AllowPrivateAccess="true")) TObjectPtr<UMaterialInterface> ArchitecturalMaterial;

    UPROPERTY(Transient)
    TArray<TObjectPtr<UStaticMeshComponent>> GeneratedComponents;
};
