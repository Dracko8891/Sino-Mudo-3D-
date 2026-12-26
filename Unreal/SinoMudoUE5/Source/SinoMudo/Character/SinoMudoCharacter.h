#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "Combat/SinoMudoCombatComponent.h"
#include "Acoustics/SinoMudoAcousticComponent.h"
#include "Forms/SinoMudoFormComponent.h"
#include "Familiars/SinoMudoFamiliarComponent.h"
#include "Inventory/SinoMudoInventoryComponent.h"
#include "Stats/SinoMudoStatsComponent.h"
#include "Spells/SinoMudoCommandBufferComponent.h"
#include "SinoMudoCharacter.generated.h"

class UCameraComponent;
class UStaticMesh;
class UStaticMeshComponent;
class USkeletalMesh;
class UAnimInstance;
class USkeletalMeshComponent;
class USpringArmComponent;
class USinoMudoProgressionComponent;
class ASinoMudoResonanceMarker;

UCLASS()
class SINOMUDO_API ASinoMudoCharacter : public ACharacter
{
    GENERATED_BODY()

public:
    ASinoMudoCharacter();

    UFUNCTION(BlueprintPure, Category = "Sino Mudo|Progression")
    USinoMudoProgressionComponent* GetProgressionComponent() const { return ProgressionComponent; }

    UFUNCTION(BlueprintCallable, Category = "Sino Mudo|Save")
    bool RestoreLastCheckpoint();
    virtual void Jump() override;

protected:
    virtual void BeginPlay() override;
    virtual void Tick(float DeltaSeconds) override;
    virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;

private:
    void RestartAtCheckpoint();
    void PlayInteractionPose();
    void MoveForward(float Value);
    void MoveRight(float Value);
    void Interact();
    void EchoPulse();
    void SelectEchoToneLow();
    void SelectEchoToneMid();
    void SelectEchoToneHigh();
    void SetEchoTone(float FrequencyHz);
    void SelectWolfForm(); void SelectMistForm(); void SelectBatForm(); void SelectHumanForm(); void WolfCharge(); void BatSonar();
    void LightAttack();
    void HeavyAttack();
    void Dodge();
    void PerformAttack(float Damage, float Reach, float Radius);
    void SynchronizeProgressionWorldState();
    void UpdateInteractionPrompt();
    void ConfigureVisualPart(
        UStaticMeshComponent* Component,
        UStaticMesh* Mesh,
        const FVector& RelativeLocation,
        const FVector& RelativeScale);
    void ApplyArticulatedCharacter();
    void ToggleInventoryMenu();
    void TogglePauseMenu();
    void ActivateShieldCombo();
    void RecordSpellLeft(); void RecordSpellRight(); void RecordSpellUp(); void RecordSpellDown(); void RecordSpellHoldUp(); void JumpReleased();

    UPROPERTY(VisibleAnywhere, Category = "Progression")
    TObjectPtr<USinoMudoProgressionComponent> ProgressionComponent;

    UPROPERTY(VisibleAnywhere, Category = "Combat")
    TObjectPtr<USinoMudoCombatComponent> CombatComponent;

    UPROPERTY(VisibleAnywhere, Category = "Acoustics")
    TObjectPtr<USinoMudoAcousticComponent> AcousticComponent;
    UPROPERTY(VisibleAnywhere, Category="Sino Mudo|Forms") TObjectPtr<USinoMudoFormComponent> FormComponent;
    UPROPERTY(VisibleAnywhere, Category="Sino Mudo|Familiars") TObjectPtr<USinoMudoFamiliarComponent> FamiliarComponent;
    UPROPERTY(VisibleAnywhere, Category="Sino Mudo|Inventory") TObjectPtr<USinoMudoInventoryComponent> InventoryComponent;

    UPROPERTY(VisibleAnywhere, Category = "Camera")
    TObjectPtr<USpringArmComponent> CameraBoom;

    UPROPERTY(VisibleAnywhere, Category = "Camera")
    TObjectPtr<UCameraComponent> FollowCamera;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Sino Mudo|Visual", meta=(AllowPrivateAccess="true")) TObjectPtr<USkeletalMesh> ImportedCharacterMesh;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Sino Mudo|Visual", meta=(AllowPrivateAccess="true")) TSubclassOf<UAnimInstance> ImportedAnimationClass;
    UPROPERTY(VisibleAnywhere, Category="Sino Mudo|Visual", meta=(AllowPrivateAccess="true")) TObjectPtr<USkeletalMeshComponent> ArticulatedVisual;

    UPROPERTY(VisibleAnywhere, Category = "Visual")
    TObjectPtr<UStaticMeshComponent> BodyVisual;

    UPROPERTY(VisibleAnywhere, Category = "Visual")
    TObjectPtr<UStaticMeshComponent> HeadVisual;

    UPROPERTY(VisibleAnywhere, Category = "Visual")
    TObjectPtr<UStaticMeshComponent> LeftArmVisual;

    UPROPERTY(VisibleAnywhere, Category = "Visual")
    TObjectPtr<UStaticMeshComponent> RightArmVisual;

    UPROPERTY(VisibleAnywhere, Category = "Visual")
    TObjectPtr<UStaticMeshComponent> LeftLegVisual;

    UPROPERTY(VisibleAnywhere, Category = "Visual")
    TObjectPtr<UStaticMeshComponent> RightLegVisual;

    UPROPERTY(EditDefaultsOnly, Category = "Sino Mudo|Save")
    bool bAutoRestoreCheckpointOnBeginPlay = true;

    UPROPERTY(EditDefaultsOnly, Category = "Sino Mudo|Animation")
    float WalkCycleFrequency = 7.5f;

    float AnimationClock = 0.0f;
    float FootstepAccumulator = 0.0f;
    float InteractionPoseRemaining = 0.0f;
    float InteractionPromptAccumulator = 0.0f;
    float DodgeCooldownRemaining = 0.0f;
    float LightComboResetRemaining = 0.0f;
    uint32 AttackSequence = 0;
    uint8 LightComboStep = 0;
    int32 JumpsUsed=0;
    float EchoFrequencyHz = 440.0f;
};
