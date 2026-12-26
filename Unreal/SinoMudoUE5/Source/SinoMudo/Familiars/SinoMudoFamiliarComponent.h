#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Familiars/SinoMudoFamiliarBase.h"
#include "SinoMudoFamiliarComponent.generated.h"

USTRUCT(BlueprintType)
struct FSinoMudoFamiliarProgress
{
    GENERATED_BODY()

    UPROPERTY(SaveGame, EditAnywhere, BlueprintReadWrite)
    ESinoMudoFamiliar Kind = ESinoMudoFamiliar::GuideFairy;

    UPROPERTY(SaveGame, EditAnywhere, BlueprintReadWrite)
    int32 Level = 1;

    UPROPERTY(SaveGame, EditAnywhere, BlueprintReadWrite)
    int32 Experience = 0;

    UPROPERTY(SaveGame, EditAnywhere, BlueprintReadWrite)
    bool bUnlocked = false;
};

UCLASS(ClassGroup=(SinoMudo), meta=(BlueprintSpawnableComponent))
class SINOMUDO_API USinoMudoFamiliarComponent : public UActorComponent
{
    GENERATED_BODY()

public:
    USinoMudoFamiliarComponent();
    virtual void BeginPlay() override;
    virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

    UFUNCTION(BlueprintCallable, Category="Sino Mudo|Familiar")
    bool UnlockFamiliar(ESinoMudoFamiliar Kind);

    UFUNCTION(BlueprintCallable, Category="Sino Mudo|Familiar")
    bool SetActiveFamiliar(ESinoMudoFamiliar Kind);

    UFUNCTION(BlueprintCallable, Category="Sino Mudo|Familiar")
    void GrantCombatExperience(int32 Amount);

    UFUNCTION(BlueprintCallable, Category="Sino Mudo|Familiar")
    bool PlayRestMelody();

    UFUNCTION(BlueprintCallable, Category="Sino Mudo|Familiar")
    bool ActivateFamiliarSkill(FName SkillId);

    UFUNCTION(BlueprintCallable, Category="Sino Mudo|Familiar")
    bool ApplyFamiliarHit(AActor* Target, float Damage);

    UFUNCTION(BlueprintPure, Category="Sino Mudo|Familiar")
    FText GetActiveFamiliarName() const;

    UFUNCTION(BlueprintPure, Category="Sino Mudo|Familiar")
    int32 GetActiveFamiliarLevel() const;

    UFUNCTION(BlueprintPure, Category="Sino Mudo|Familiar")
    bool CanUseSkill(FName SkillId) const;

    UPROPERTY(SaveGame, VisibleAnywhere, BlueprintReadOnly, Category="Sino Mudo|Familiar")
    TArray<FSinoMudoFamiliarProgress> Progress;

    UPROPERTY(SaveGame, VisibleAnywhere, BlueprintReadOnly, Category="Sino Mudo|Familiar")
    int32 ActiveFamiliarId = 0;

private:
    void SpawnActiveFamiliar();
    FSinoMudoFamiliarProgress* FindProgress(ESinoMudoFamiliar Kind);

    UPROPERTY(Transient)
    TObjectPtr<ASinoMudoFamiliarBase> ActiveActor;

    UPROPERTY(Transient)
    TArray<TObjectPtr<ASinoMudoFamiliarBase>> EchoSwarm;

    float SupportAccumulator = 0.0f;
    float AttackAccumulator = 0.0f;
    float RestMelodyCooldown = 0.0f;
};
