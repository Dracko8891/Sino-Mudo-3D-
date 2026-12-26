#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "World/SinoMudoInteractable.h"
#include "Acoustics/SinoMudoAcousticComponent.h"
#include "SinoMudoResonanceMechanism.generated.h"

class USceneComponent;
class UStaticMeshComponent;
class USinoMudoProgressionComponent;

UCLASS(Blueprintable)
class SINOMUDO_API ASinoMudoResonanceMechanism : public AActor, public ISinoMudoInteractable
{
    GENERATED_BODY()

public:
    ASinoMudoResonanceMechanism();

    virtual void BeginPlay() override;
    virtual FText GetInteractionPrompt_Implementation() const override;
    virtual bool CanInteract_Implementation(AActor* Interactor) const override;
    virtual void Interact_Implementation(AActor* Interactor) override;

    UFUNCTION(BlueprintPure, Category = "Sino Mudo|Resonance")
    bool IsActivated() const { return bActivated; }

    UFUNCTION(BlueprintCallable, Category = "Sino Mudo|Resonance")
    void RestoreProgressionState(const USinoMudoProgressionComponent* Progression);

protected:
    UPROPERTY(VisibleAnywhere, Category = "Components")
    TObjectPtr<USceneComponent> SceneRoot;

    UPROPERTY(VisibleAnywhere, Category = "Components")
    TObjectPtr<UStaticMeshComponent> ResonatorMesh;

    UPROPERTY(VisibleAnywhere, Category = "Components")
    TObjectPtr<USinoMudoAcousticComponent> AcousticComponent;

    UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category = "Sino Mudo|Resonance")
    FName MechanismId = NAME_None;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Sino Mudo|Resonance")
    FName GrantedAbilityId = NAME_None;

    UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category = "Sino Mudo|Resonance")
    bool bActivated = false;

    UFUNCTION()
    void HandleAcousticResonance(const FSinoMudoAcousticStimulus& Stimulus);

    UFUNCTION(BlueprintImplementableEvent, Category = "Sino Mudo|Resonance")
    void OnResonanceActivated(AActor* Activator);
};
