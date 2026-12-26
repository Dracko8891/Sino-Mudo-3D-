#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "World/SinoMudoInteractable.h"
#include "SinoMudoGate.generated.h"

class USceneComponent;
class UStaticMeshComponent;
class USinoMudoProgressionComponent;

UCLASS(Blueprintable)
class SINOMUDO_API ASinoMudoGate : public AActor, public ISinoMudoInteractable
{
    GENERATED_BODY()

public:
    ASinoMudoGate();

    virtual FText GetInteractionPrompt_Implementation() const override;
    virtual bool CanInteract_Implementation(AActor* Interactor) const override;
    virtual void Interact_Implementation(AActor* Interactor) override;

    UFUNCTION(BlueprintCallable, Category = "Sino Mudo|Gate")
    void SetUnlocked(bool bUnlocked);

    UFUNCTION(BlueprintCallable, Category = "Sino Mudo|Gate")
    void SetGateOpen(bool bOpen);

    UFUNCTION(BlueprintCallable, Category = "Sino Mudo|Gate")
    void RestoreProgressionState(const USinoMudoProgressionComponent* Progression);

    UFUNCTION(BlueprintPure, Category = "Sino Mudo|Gate")
    bool IsUnlocked() const { return bIsUnlocked; }

    UFUNCTION(BlueprintPure, Category = "Sino Mudo|Gate")
    bool IsOpen() const { return bIsOpen; }

protected:
    UPROPERTY(VisibleAnywhere, Category = "Components")
    TObjectPtr<USceneComponent> SceneRoot;

    UPROPERTY(VisibleAnywhere, Category = "Components")
    TObjectPtr<USceneComponent> HingeRoot;

    UPROPERTY(VisibleAnywhere, Category = "Components")
    TObjectPtr<UStaticMeshComponent> GateMesh;

    UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category = "Sino Mudo|Gate")
    FName GateId = NAME_None;

    UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category = "Sino Mudo|Gate")
    FName ShortcutId = NAME_None;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Sino Mudo|Gate")
    FName RequiredAbilityId = NAME_None;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sino Mudo|Gate")
    bool bIsUnlocked = false;

    UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category = "Sino Mudo|Gate")
    bool bIsOpen = false;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sino Mudo|Gate", meta = (ClampMin = "15.0", ClampMax = "150.0"))
    float OpenYawDegrees = 95.0f;
};
