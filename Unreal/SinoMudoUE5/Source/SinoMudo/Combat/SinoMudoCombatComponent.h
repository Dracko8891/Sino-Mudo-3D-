#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "SinoMudoCombatComponent.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FSinoMudoHealthChanged, float, CurrentHealth, float, MaxHealth);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FSinoMudoCombatDefeated, AActor*, DefeatedActor);

UCLASS(ClassGroup = (SinoMudo), meta = (BlueprintSpawnableComponent))
class SINOMUDO_API USinoMudoCombatComponent : public UActorComponent
{
    GENERATED_BODY()

public:
    USinoMudoCombatComponent();

    virtual void BeginPlay() override;

    UFUNCTION(BlueprintCallable, Category = "Sino Mudo|Combat")
    bool ApplyHit(float Damage, FName AttackInstanceId, AActor* DamageSource);

    UFUNCTION(BlueprintCallable, Category = "Sino Mudo|Combat")
    void GrantInvulnerability(float DurationSeconds);
    UFUNCTION(BlueprintCallable, Category="Sino Mudo|Combat") bool RestoreHealth(float Amount);
    UFUNCTION(BlueprintCallable, Category="Sino Mudo|Combat") bool Revive(float Amount);
    UFUNCTION(BlueprintCallable, Category="Sino Mudo|Combat") void ClearDebuffs();
    UFUNCTION(BlueprintCallable, Category="Sino Mudo|Combat") void AddDebuff(FName DebuffId);
    UFUNCTION(BlueprintCallable, Category="Sino Mudo|Combat") void SetHealthForSave(float Health);
    UFUNCTION(BlueprintCallable, Category="Sino Mudo|Combat") void RemoveDebuff(FName DebuffId);

    UFUNCTION(BlueprintPure, Category = "Sino Mudo|Combat")
    bool IsInvulnerable() const { return bInvulnerable; }

    UFUNCTION(BlueprintPure, Category = "Sino Mudo|Combat")
    bool IsDefeated() const { return bDefeated; }

    UFUNCTION(BlueprintPure, Category = "Sino Mudo|Combat")
    float GetCurrentHealth() const { return CurrentHealth; }

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Sino Mudo|Combat", meta = (ClampMin = "1.0"))
    float MaxHealth = 100.0f;

    UPROPERTY(BlueprintAssignable, Category = "Sino Mudo|Combat")
    FSinoMudoHealthChanged OnHealthChanged;

    UPROPERTY(BlueprintAssignable, Category = "Sino Mudo|Combat")
    FSinoMudoCombatDefeated OnDefeated;

private:
    UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category = "Sino Mudo|Combat", meta = (AllowPrivateAccess = "true"))
    float CurrentHealth = 100.0f;

    bool bInvulnerable = false;
    bool bDefeated = false;
    UPROPERTY(SaveGame, VisibleAnywhere, BlueprintReadOnly, Category="Sino Mudo|Combat", meta=(AllowPrivateAccess="true")) TArray<FName> ActiveDebuffs;
    FTimerHandle InvulnerabilityTimer;
    TArray<FName> RecentAttackInstances;

    void EndInvulnerability();
};
