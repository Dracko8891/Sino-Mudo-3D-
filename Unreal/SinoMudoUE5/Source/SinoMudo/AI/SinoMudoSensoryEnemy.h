#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "Acoustics/SinoMudoAcousticComponent.h"
#include "SinoMudoSensoryEnemy.generated.h"

class USinoMudoCombatComponent;
class UAudioComponent;
class USoundBase;

UENUM(BlueprintType)
enum class ESinoMudoSensoryState : uint8
{
    Patrol,
    Investigate,
    Alert,
    Pursue,
    Return
};

UCLASS()
class SINOMUDO_API ASinoMudoSensoryEnemy : public ACharacter
{
    GENERATED_BODY()

public:
    ASinoMudoSensoryEnemy();
    virtual void BeginPlay() override;
    virtual void Tick(float DeltaSeconds) override;
    void RefreshSavedProgressionState();

    UFUNCTION(BlueprintPure, Category="Sino Mudo|AI")
    ESinoMudoSensoryState GetSensoryState() const { return State; }

protected:
    UPROPERTY(VisibleAnywhere, Category="Sino Mudo|AI")
    TObjectPtr<USinoMudoAcousticComponent> HearingComponent;

    UPROPERTY(VisibleAnywhere, Category="Sino Mudo|Combat")
    TObjectPtr<USinoMudoCombatComponent> CombatComponent;

    UPROPERTY(EditDefaultsOnly, Category="Sino Mudo|Audio")
    TObjectPtr<USoundBase> ThreatLoopSound;

    UPROPERTY(Transient)
    TObjectPtr<UAudioComponent> ThreatAudioComponent;

    UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category="Sino Mudo|AI")
    FName EnemyId = NAME_None;

    UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category="Sino Mudo|AI")
    TArray<FVector> PatrolPoints;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Sino Mudo|AI", meta=(ClampMin="300.0", ClampMax="5000.0"))
    float PursuitRadius = 1800.0f;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Sino Mudo|AI", meta=(ClampMin="0.1", ClampMax="5.0"))
    float NearUpdateInterval = 0.25f;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Sino Mudo|AI", meta=(ClampMin="0.5", ClampMax="10.0"))
    float FarUpdateInterval = 1.5f;

private:
    UFUNCTION()
    void HandleAcousticStimulus(const FSinoMudoAcousticStimulus& Stimulus);

    UFUNCTION()
    void HandleDefeated(AActor* DefeatedActor);

    void MoveToNextPatrolPoint();
    void UpdateSensoryMovement();
    void RestoreDefeatedState();

    UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category="Sino Mudo|AI", meta=(AllowPrivateAccess="true"))
    ESinoMudoSensoryState State = ESinoMudoSensoryState::Patrol;

    FVector LastHeardLocation = FVector::ZeroVector;
    float StimulusAge = 0.0f;
    int32 PatrolIndex = INDEX_NONE;
    bool bPersistentlyDefeated = false;
};
