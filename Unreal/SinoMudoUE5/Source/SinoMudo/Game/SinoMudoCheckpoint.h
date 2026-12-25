#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "World/SinoMudoInteractable.h"
#include "SinoMudoCheckpoint.generated.h"

class USceneComponent;
class UStaticMeshComponent;

UCLASS(Blueprintable)
class SINOMUDO_API ASinoMudoCheckpoint : public AActor, public ISinoMudoInteractable
{
    GENERATED_BODY()

public:
    ASinoMudoCheckpoint();

    virtual FText GetInteractionPrompt_Implementation() const override;
    virtual bool CanInteract_Implementation(AActor* Interactor) const override;
    virtual void Interact_Implementation(AActor* Interactor) override;

    UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category = "Sino Mudo|Checkpoint")
    FName CheckpointId = NAME_None;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sino Mudo|Checkpoint")
    FText DisplayName;

    UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category = "Sino Mudo|Checkpoint")
    bool bLastSaveSucceeded = false;

protected:
    UPROPERTY(VisibleAnywhere, Category = "Components")
    TObjectPtr<USceneComponent> SceneRoot;

    UPROPERTY(VisibleAnywhere, Category = "Components")
    TObjectPtr<UStaticMeshComponent> VisualMesh;
};
