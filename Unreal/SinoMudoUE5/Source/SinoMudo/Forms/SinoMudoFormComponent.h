#pragma once
#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "SinoMudoFormComponent.generated.h"

UENUM(BlueprintType)
enum class ESinoMudoForm : uint8 { Human, Wolf, Mist, Bat };

UCLASS(ClassGroup=(SinoMudo), meta=(BlueprintSpawnableComponent))
class SINOMUDO_API USinoMudoFormComponent : public UActorComponent
{
    GENERATED_BODY()
public:
    USinoMudoFormComponent();
    virtual void BeginPlay() override;
    virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;
    UFUNCTION(BlueprintCallable, Category="Sino Mudo|Forms") bool UnlockForm(ESinoMudoForm Form);
    UFUNCTION(BlueprintCallable, Category="Sino Mudo|Forms") bool SetForm(ESinoMudoForm Form);
    UFUNCTION(BlueprintCallable, Category="Sino Mudo|Forms") bool ReturnToHuman();
    UFUNCTION(BlueprintCallable, Category="Sino Mudo|Forms") bool PerformWolfCharge();
    UFUNCTION(BlueprintCallable, Category="Sino Mudo|Forms") bool EmitBatSonar();
    UFUNCTION(BlueprintCallable, Category="Sino Mudo|Forms") bool PerformMistGasCloud();
    UFUNCTION(BlueprintCallable, Category="Sino Mudo|Forms") bool PerformBatFire();
    UFUNCTION(BlueprintCallable, Category="Sino Mudo|Forms") bool PerformEchoWave();
    UFUNCTION(BlueprintCallable, Category="Sino Mudo|Forms") void SetForceEchoUnlocked(bool bUnlocked);
    UFUNCTION(BlueprintCallable, Category="Sino Mudo|Forms") bool PerformWingSmash();
    UFUNCTION(BlueprintCallable, Category="Sino Mudo|Forms") void SetWolfPowerRank(int32 Rank);
    UFUNCTION(BlueprintCallable, Category="Sino Mudo|Forms") void SetMistPowerRank(int32 Rank);
    UFUNCTION(BlueprintCallable, Category="Sino Mudo|Forms") bool TryAbsorbDamage(float& Damage);
    UFUNCTION(BlueprintCallable, Category="Sino Mudo|Forms") void RestoreMP(float Amount);
    UFUNCTION(BlueprintCallable, Category="Sino Mudo|Forms") bool SpendMP(float Amount);
    UFUNCTION(BlueprintCallable, Category="Sino Mudo|Forms") void SetCurrentMP(float Amount);
    UFUNCTION(BlueprintPure, Category="Sino Mudo|Forms") ESinoMudoForm GetActiveForm() const { return ActiveForm; }
    UFUNCTION(BlueprintPure, Category="Sino Mudo|Forms") float GetCurrentMP() const { return CurrentMP; }
    UFUNCTION(BlueprintPure, Category="Sino Mudo|Forms") float GetMaxMP() const { return MaxMP; }
    UPROPERTY(SaveGame, VisibleAnywhere, BlueprintReadOnly, Category="Sino Mudo|Forms") TArray<ESinoMudoForm> UnlockedForms;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Sino Mudo|Forms") float MaxMP = 100.0f;
private:
    void ApplyFormMovement();
    void RegenerateMP(float DeltaTime);
    UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category="Sino Mudo|Forms", meta=(AllowPrivateAccess="true")) ESinoMudoForm ActiveForm = ESinoMudoForm::Human;
    UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category="Sino Mudo|Forms", meta=(AllowPrivateAccess="true")) float CurrentMP = 100.0f;
    float BaseWalkSpeed = 420.0f;
    float BaseGravityScale = 1.0f;
    float BaseCapsuleHalfHeight = 96.0f;
    float ChargeCooldown = 0.0f;
    float SonarCooldown = 0.0f;
    float MistDurationRemaining = 0.0f;
    float GasCooldown = 0.0f;
    float FireCooldown = 0.0f;
    float WingCooldown = 0.0f;
    float EchoWaveCooldown = 0.0f;
    bool bForceEchoUnlocked = false;
    int32 WolfPowerRank = 0;
    int32 MistPowerRank = 0;
};
