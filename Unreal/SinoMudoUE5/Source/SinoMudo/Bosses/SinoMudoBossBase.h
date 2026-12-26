#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "SinoMudoBossBase.generated.h"

USTRUCT(BlueprintType)
struct FSinoMudoBossPhase
{
    GENERATED_BODY()
    UPROPERTY(EditAnywhere, BlueprintReadOnly) float HealthThreshold = 0.66f;
    UPROPERTY(EditAnywhere, BlueprintReadOnly) FName PhaseId = NAME_None;
    UPROPERTY(EditAnywhere, BlueprintReadOnly) float TelegraphDuration = 1.25f;
    UPROPERTY(EditAnywhere, BlueprintReadOnly) FName AttackId = NAME_None;
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FSinoMudoBossPhaseChanged, FName, PhaseId, int32, PhaseIndex);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FSinoMudoBossTelegraph, FName, AttackId);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FSinoMudoBossDefeated);

UCLASS(Blueprintable)
class SINOMUDO_API ASinoMudoBossBase : public AActor
{
    GENERATED_BODY()
public:
    ASinoMudoBossBase();
    UFUNCTION(BlueprintCallable, Category="Sino Mudo|Boss") float ApplyBossDamage(float BaseDamage, FName Element);
    UFUNCTION(BlueprintCallable, Category="Sino Mudo|Boss") void StartTelegraph(FName AttackId, float Duration);
    UFUNCTION(BlueprintPure, Category="Sino Mudo|Boss") bool IsDefeated() const { return bDefeated; }
    UFUNCTION(BlueprintPure, Category="Sino Mudo|Boss") int32 GetPhaseIndex() const { return PhaseIndex; }
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Sino Mudo|Boss") float MaxHealth = 1200.0f;
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Sino Mudo|Boss") TArray<FSinoMudoBossPhase> Phases;
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Sino Mudo|Boss") TArray<FName> WeakElements;
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Sino Mudo|Boss") TArray<FName> DropItemIds;
    UPROPERTY(BlueprintAssignable, Category="Sino Mudo|Boss") FSinoMudoBossPhaseChanged OnPhaseChanged;
    UPROPERTY(BlueprintAssignable, Category="Sino Mudo|Boss") FSinoMudoBossTelegraph OnTelegraph;
    UPROPERTY(BlueprintAssignable, Category="Sino Mudo|Boss") FSinoMudoBossDefeated OnDefeated;
protected:
    virtual void BeginPlay() override;
    virtual void Tick(float DeltaSeconds) override;
private:
    float CurrentHealth = 1200.0f;
    float TelegraphRemaining = 0.0f;
    FName PendingAttack = NAME_None;
    int32 PhaseIndex = 0;
    bool bDefeated = false;
};
