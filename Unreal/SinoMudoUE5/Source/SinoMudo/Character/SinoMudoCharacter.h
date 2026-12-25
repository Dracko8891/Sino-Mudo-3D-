#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "SinoMudoCharacter.generated.h"

class UCameraComponent;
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

    UPROPERTY(VisibleAnywhere, Category = "Camera")
    TObjectPtr<USpringArmComponent> CameraBoom;

    UPROPERTY(VisibleAnywhere, Category = "Camera")
    TObjectPtr<UCameraComponent> FollowCamera;
};
