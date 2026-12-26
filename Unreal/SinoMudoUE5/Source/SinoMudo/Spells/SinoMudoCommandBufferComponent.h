#pragma once
#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "TimerManager.h"
#include "SinoMudoCommandBufferComponent.generated.h"

UENUM(BlueprintType)
enum class ESinoMudoCommandInput : uint8
{
    Back, Forward, Up, Down, UpBack, UpForward, DownBack, DownForward,
    Attack, JumpPress, JumpRelease, HoldUp
};

UCLASS(ClassGroup=(SinoMudo), meta=(BlueprintSpawnableComponent))
class SINOMUDO_API USinoMudoCommandBufferComponent : public UActorComponent
{
    GENERATED_BODY()
public:
    USinoMudoCommandBufferComponent();
    UFUNCTION(BlueprintCallable, Category="Sino Mudo|Spells") bool PushInput(ESinoMudoCommandInput Input);
    UFUNCTION(BlueprintCallable, Category="Sino Mudo|Spells") bool PushHorizontalInput(bool bRight);
    UFUNCTION(BlueprintCallable, Category="Sino Mudo|Spells") bool PushVerticalInput(bool bUp);
    UFUNCTION(BlueprintCallable, Category="Sino Mudo|Spells") bool PushDiagonalInput(bool bUp,bool bRight);
    UFUNCTION(BlueprintCallable, Category="Sino Mudo|Spells") bool PushAttackInput();
    UFUNCTION(BlueprintCallable, Category="Sino Mudo|Spells") void PushJumpPressed();
    UFUNCTION(BlueprintCallable, Category="Sino Mudo|Spells") void PushJumpReleased();
    UFUNCTION(BlueprintCallable, Category="Sino Mudo|Spells") bool PushHoldUp();
    UFUNCTION(BlueprintCallable, Category="Sino Mudo|Spells") bool PushDownForward();
    UFUNCTION(BlueprintCallable, Category="Sino Mudo|Spells") void BeginUpHold();
    UFUNCTION(BlueprintCallable, Category="Sino Mudo|Spells") bool EndUpHold();
    UFUNCTION(BlueprintCallable, Category="Sino Mudo|Spells") bool TryExecuteBufferedSpell();
    UFUNCTION(BlueprintPure, Category="Sino Mudo|Spells") FName GetLastSpellId() const { return LastSpellId; }
    UFUNCTION(BlueprintCallable, Category="Sino Mudo|Spells") void ClearBuffer();
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Sino Mudo|Spells", meta=(ClampMin="0.1",ClampMax="1.0")) float InputGapWindow=0.45f;
private:
    bool Matches(const TArray<ESinoMudoCommandInput>& Sequence) const;
    bool ExecuteSpell(FName SpellId);
    bool ApplyMagicDamage(float Damage,float Radius,bool bAllTargets,float HealFraction=0.0f);
    TArray<ESinoMudoCommandInput> Inputs;
    FName LastSpellId=NAME_None;
    float LastInputTime=0.0f;
    float UpHoldStartedAt=0.0f;
    bool bUpHoldActive=false;
    FTimerHandle MetamorphosisTimer;
};
