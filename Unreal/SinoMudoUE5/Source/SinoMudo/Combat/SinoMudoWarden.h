#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Acoustics/SinoMudoAcousticComponent.h"
#include "SinoMudoWarden.generated.h"

class UCapsuleComponent;
class UStaticMeshComponent;
class USinoMudoCombatComponent;

UENUM(BlueprintType)
enum class ESinoMudoWardenState : uint8
{
    Observing,
    Approaching,
    InvestigatingSound,
    Telegraphing,
    Recovering,
    Defeated
};

UCLASS(Blueprintable)
class SINOMUDO_API ASinoMudoWarden : public AActor
{
    GENERATED_BODY()

public:
    ASinoMudoWarden();

    virtual void Tick(float DeltaSeconds) override;

    UFUNCTION(BlueprintPure, Category = "Sino Mudo|Encounter")
    ESinoMudoWardenState GetWardenState() const { return State; }

    UFUNCTION(BlueprintPure, Category = "Sino Mudo|Encounter")
    USinoMudoCombatComponent* GetCombatComponent() const { return CombatComponent; }

protected:
    virtual void BeginPlay() override;

private:
    UPROPERTY(VisibleAnywhere, Category = "Components")
    TObjectPtr<UCapsuleComponent> CollisionCapsule;

    UPROPERTY(VisibleAnywhere, Category = "Components")
    TObjectPtr<UStaticMeshComponent> Visual;

    UPROPERTY(VisibleAnywhere, Category = "Combat")
    TObjectPtr<USinoMudoCombatComponent> CombatComponent;

    UPROPERTY(VisibleAnywhere, Category = "Acoustics")
    TObjectPtr<USinoMudoAcousticComponent> AcousticComponent;

    UPROPERTY(EditDefaultsOnly, Category = "Sino Mudo|Encounter", meta = (ClampMin = "100.0"))
    float EngageRange = 1100.0f;

    UPROPERTY(EditDefaultsOnly, Category = "Sino Mudo|Encounter", meta = (ClampMin = "50.0"))
    float AttackRange = 210.0f;

    UPROPERTY(EditDefaultsOnly, Category = "Sino Mudo|Encounter", meta = (ClampMin = "1.0"))
    float ApproachSpeed = 175.0f;

    UPROPERTY(EditDefaultsOnly, Category = "Sino Mudo|Encounter", meta = (ClampMin = "0.1"))
    float TelegraphDuration = 0.85f;

    UPROPERTY(EditDefaultsOnly, Category = "Sino Mudo|Encounter", meta = (ClampMin = "0.1"))
    float RecoveryDuration = 1.25f;

    UPROPERTY(EditDefaultsOnly, Category = "Sino Mudo|Encounter", meta = (ClampMin = "0.0"))
    float AttackDamage = 12.0f;

    ESinoMudoWardenState State = ESinoMudoWardenState::Observing;
    float StateTimeRemaining = 0.0f;
    uint32 AttackSequence = 0;
    FVector LastHeardLocation = FVector::ZeroVector;
    float InvestigationTimeRemaining = 0.0f;

    UFUNCTION()
    void HandleAcousticStimulus(const FSinoMudoAcousticStimulus& Stimulus);

    void SetState(ESinoMudoWardenState NewState, float Duration = 0.0f);
    void ExecuteCommittedAttack(AActor* Target);
    UFUNCTION()
    void HandleDefeated(AActor* DefeatedActor);
};
