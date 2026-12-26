#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "SinoMudoFinalVaultBlockout.generated.h"

class UChildActorComponent;
class UStaticMesh;
class UStaticMeshComponent;
class USceneComponent;
class UMaterialInterface;
class UExponentialHeightFogComponent;
class UDirectionalLightComponent;
class UPointLightComponent;

/**
 * Lightweight final-chamber greybox.
 * Place its origin at the center of East_Vault_NorthWall, at floor height.
 * The room extends along local +Y and includes the acoustic finale encounter.
 */
UCLASS()
class SINOMUDO_API ASinoMudoFinalVaultBlockout : public AActor
{
    GENERATED_BODY()

public:
    ASinoMudoFinalVaultBlockout();

protected:
    virtual void OnConstruction(const FTransform& Transform) override;

private:
    void ClearGeneratedGeometry();
    void AddCube(const FVector& LocationCm, const FVector& Scale, const FName& ComponentName);
    void AddMesh(UStaticMesh* Mesh, const FVector& LocationCm, const FVector& Scale, const FName& ComponentName, const FRotator& Rotation = FRotator::ZeroRotator);

    UPROPERTY()
    TObjectPtr<USceneComponent> SceneRoot;

    UPROPERTY()
    TObjectPtr<UStaticMesh> CubeMesh;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Sino Mudo|Architecture", meta=(AllowPrivateAccess="true")) TObjectPtr<UStaticMesh> WallMesh;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Sino Mudo|Architecture", meta=(AllowPrivateAccess="true")) TObjectPtr<UStaticMesh> ArchPortalMesh;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Sino Mudo|Architecture", meta=(AllowPrivateAccess="true")) TObjectPtr<UStaticMesh> PillarMesh;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Sino Mudo|Architecture", meta=(AllowPrivateAccess="true")) TObjectPtr<UStaticMesh> FloorMesh;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Sino Mudo|Architecture", meta=(AllowPrivateAccess="true")) TObjectPtr<UMaterialInterface> ArchitecturalMaterial;
    UPROPERTY(VisibleAnywhere, Category="Sino Mudo|Atmosphere") TObjectPtr<UExponentialHeightFogComponent> GothicFog;
    UPROPERTY(VisibleAnywhere, Category="Sino Mudo|Atmosphere") TObjectPtr<UDirectionalLightComponent> Moonlight;
    UPROPERTY(VisibleAnywhere, Category="Sino Mudo|Atmosphere") TObjectPtr<UPointLightComponent> TorchLightA;
    UPROPERTY(VisibleAnywhere, Category="Sino Mudo|Atmosphere") TObjectPtr<UPointLightComponent> TorchLightB;

    UPROPERTY(VisibleAnywhere, Category="Sino Mudo|Final Vault")
    TObjectPtr<UChildActorComponent> FinalEncounter;

    UPROPERTY(Transient)
    TArray<TObjectPtr<UStaticMeshComponent>> GeneratedComponents;
};
