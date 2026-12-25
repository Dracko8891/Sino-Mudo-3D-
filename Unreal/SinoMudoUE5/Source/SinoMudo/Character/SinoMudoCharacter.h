#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "SinoMudoCharacter.generated.h"

class UCameraComponent;
class UStaticMesh;
class UStaticMeshComponent;
class USpringArmComponent;

UCLASS()
class SINOMUDO_API ASinoMudoCharacter : public ACharacter
{
    GENERATED_BODY()

public:
    ASinoMudoCharacter();

protected:
    virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;

private:
    void MoveForward(float Value);
    void MoveRight(float Value);
    void Interact();
    void ConfigureVisualPart(
        UStaticMeshComponent* Component,
        UStaticMesh* Mesh,
        const FVector& RelativeLocation,
        const FVector& RelativeScale);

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
};
