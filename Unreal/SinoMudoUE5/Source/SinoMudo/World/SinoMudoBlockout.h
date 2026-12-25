#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "SinoMudoBlockout.generated.h"

class UStaticMesh;
class UStaticMeshComponent;
class USceneComponent;

UCLASS()
class SINOMUDO_API ASinoMudoBlockout : public AActor
{
    GENERATED_BODY()

public:
    ASinoMudoBlockout();

protected:
    virtual void OnConstruction(const FTransform& Transform) override;

private:
    void ClearGeneratedGeometry();
    void AddCube(const FVector& Location, const FVector& Scale, const FName& ComponentName);
    void AddFloor(float XMin, float XMax, float YMin, float YMax, float ElevationMeters, const FName& Name);

    UPROPERTY()
    TObjectPtr<USceneComponent> SceneRoot;

    UPROPERTY()
    TObjectPtr<UStaticMesh> CubeMesh;

    UPROPERTY(Transient)
    TArray<TObjectPtr<UStaticMeshComponent>> GeneratedComponents;
};
