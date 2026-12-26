#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "SinoMudoCharacter.generated.h"

class UCameraComponent;
class UStaticMesh;
class UStaticMeshComponent;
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
    void SynchronizeProgressionWorldState();
    void UpdateInteractionPrompt();
    void ConfigureVisualPart(
        UStaticMeshComponent* Component,
        UStaticMesh* Mesh,
        const FVector& RelativeLocation,
        const FVector& RelativeScale);

    UPROPERTY(VisibleAnywhere, Category = "Progression")
    TObjectPtr<USinoMudoProgressionComponent> ProgressionComponent;

    UPROPERTY(VisibleAnywhere, Category = "Camera")
    TObjectPtr<USpringArmComponent> CameraBoom;

    UPROPERTY(VisibleAnywhere, Category = "Camera")
    TObjectPtr<UCameraComponent> FollowCamera;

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
    float InteractionPoseRemaining = 0.0f;
    float InteractionPromptAccumulator = 0.0f;
};
