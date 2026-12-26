#pragma once
#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "SinoMudoStatsComponent.generated.h"

UCLASS(ClassGroup=(SinoMudo), meta=(BlueprintSpawnableComponent))
class SINOMUDO_API USinoMudoStatsComponent : public UActorComponent
{
    GENERATED_BODY()
public:
    USinoMudoStatsComponent();
    virtual void BeginPlay() override;
    virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

    UFUNCTION(BlueprintCallable, Category="Sino Mudo|Stats") void AddExperience(int32 Amount);
    UFUNCTION(BlueprintCallable, Category="Sino Mudo|Stats") bool ApplyDamage(float RawDamage);
    UFUNCTION(BlueprintCallable, Category="Sino Mudo|Stats") bool RestoreHealth(float Amount);
    UFUNCTION(BlueprintCallable, Category="Sino Mudo|Stats") bool RestoreMana(float Amount);
    UFUNCTION(BlueprintCallable, Category="Sino Mudo|Stats") bool ConsumeMana(float Amount);
    UFUNCTION(BlueprintCallable, Category="Sino Mudo|Stats") void AddHearts(int32 Amount);
    UFUNCTION(BlueprintCallable, Category="Sino Mudo|Stats") bool ConsumeHearts(int32 Amount);
    UFUNCTION(BlueprintCallable, Category="Sino Mudo|Stats") void ApplyStatus(FName StatusId);
    UFUNCTION(BlueprintCallable, Category="Sino Mudo|Stats") void ClearStatus(FName StatusId);
    UFUNCTION(BlueprintCallable, Category="Sino Mudo|Stats") void GrantPerfectPrologueBonus();
    UFUNCTION(BlueprintCallable, Category="Sino Mudo|Stats") void RestoreSnapshot(int32 InLevel,int32 InXP,float InMaxHP,float InHP,float InMaxMP,float InMP,int32 InSTR,int32 InCON,int32 InINT,int32 InLCK,bool bInBonusGranted);

    UFUNCTION(BlueprintPure, Category="Sino Mudo|Stats") float GetPhysicalDamage(float BaseDamage) const;
    UFUNCTION(BlueprintPure, Category="Sino Mudo|Stats") float GetMagicDamage(float BaseDamage) const;
    UFUNCTION(BlueprintPure, Category="Sino Mudo|Stats") float GetRareDropMultiplier() const;
    UFUNCTION(BlueprintPure, Category="Sino Mudo|Stats") float GetDamageReduction() const;

    UPROPERTY(SaveGame, VisibleAnywhere, BlueprintReadOnly, Category="Sino Mudo|Stats") int32 Level=1;
    UPROPERTY(SaveGame, VisibleAnywhere, BlueprintReadOnly, Category="Sino Mudo|Stats") int32 Experience=0;
    UPROPERTY(SaveGame, VisibleAnywhere, BlueprintReadOnly, Category="Sino Mudo|Stats") float MaxHP=100.0f;
    UPROPERTY(SaveGame, VisibleAnywhere, BlueprintReadOnly, Category="Sino Mudo|Stats") float CurrentHP=100.0f;
    UPROPERTY(SaveGame, VisibleAnywhere, BlueprintReadOnly, Category="Sino Mudo|Stats") float MaxMP=100.0f;
    UPROPERTY(SaveGame, VisibleAnywhere, BlueprintReadOnly, Category="Sino Mudo|Stats") float CurrentMP=100.0f;
    UPROPERTY(SaveGame, VisibleAnywhere, BlueprintReadOnly, Category="Sino Mudo|Stats") int32 Hearts=10;
    UPROPERTY(SaveGame, VisibleAnywhere, BlueprintReadOnly, Category="Sino Mudo|Stats") int32 STR=10;
    UPROPERTY(SaveGame, VisibleAnywhere, BlueprintReadOnly, Category="Sino Mudo|Stats") int32 CON=10;
    UPROPERTY(SaveGame, VisibleAnywhere, BlueprintReadOnly, Category="Sino Mudo|Stats") int32 INT=10;
    UPROPERTY(SaveGame, VisibleAnywhere, BlueprintReadOnly, Category="Sino Mudo|Stats") int32 LCK=10;
    UPROPERTY(SaveGame, VisibleAnywhere, BlueprintReadOnly, Category="Sino Mudo|Stats") bool bPoisoned=false;
    UPROPERTY(SaveGame, VisibleAnywhere, BlueprintReadOnly, Category="Sino Mudo|Stats") bool bCursed=false;
    UPROPERTY(SaveGame, VisibleAnywhere, BlueprintReadOnly, Category="Sino Mudo|Stats") bool bPetrified=false;
    UPROPERTY(SaveGame, VisibleAnywhere, BlueprintReadOnly, Category="Sino Mudo|Stats") bool bPerfectPrologueBonusGranted=false;
private:
    void SynchronizeRuntimeComponents();
    float SyncAccumulator=0.0f;
    EMovementMode PreviousMovementMode=MOVE_Walking;
    bool bMovementFrozenByPetrify=false;
};
