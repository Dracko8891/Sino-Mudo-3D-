#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "TimerManager.h"
#include "World/SinoMudoInteractable.h"
#include "SinoMudoResonanceMarker.generated.h"

class USceneComponent;
class UStaticMeshComponent;
class USinoMudoProgressionComponent;

UCLASS(Blueprintable)
class SINOMUDO_API ASinoMudoResonanceMarker : public AActor, public ISinoMudoInteractable
{
    GENERATED_BODY()

public:
    ASinoMudoResonanceMarker();

    virtual FText GetInteractionPrompt_Implementation() const override;
    virtual bool CanInteract_Implementation(AActor* Interactor) const override;
    virtual void Interact_Implementation(AActor* Interactor) override;

    UFUNCTION(BlueprintCallable, Category = "Sino Mudo|Resonance")
    void RevealForDuration(float DurationSeconds);

    UFUNCTION(BlueprintPure, Category = "Sino Mudo|Resonance")
    bool IsDiscovered() const;

    UFUNCTION(BlueprintCallable, Category = "Sino Mudo|Resonance")
    void RestoreProgressionState(const USinoMudoProgressionComponent* Progression);

protected:
    UPROPERTY(VisibleAnywhere, Category = "Components")
    TObjectPtr<USceneComponent> SceneRoot;

    UPROPERTY(VisibleAnywhere, Category = "Components")
    TObjectPtr<UStaticMeshComponent> MarkerMesh;

    UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category = "Sino Mudo|Resonance")
    FName MarkerId = NAME_None;

    UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category = "Sino Mudo|Resonance")
    FName AreaId = NAME_None;

    UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category = "Sino Mudo|Resonance")
    bool bIsRevealed = false;

    UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category = "Sino Mudo|Resonance")
    bool bIsDiscovered = false;

private:
    void HideMarker();

    FTimerHandle RevealTimerHandle;
};
