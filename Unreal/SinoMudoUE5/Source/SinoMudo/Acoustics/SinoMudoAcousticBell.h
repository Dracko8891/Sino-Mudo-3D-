#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "World/SinoMudoInteractable.h"
#include "SinoMudoAcousticBell.generated.h"
class UAudioComponent;
class USinoMudoAcousticComponent;
class USceneComponent;
class UStaticMeshComponent;
UCLASS(Blueprintable)
class SINOMUDO_API ASinoMudoAcousticBell : public AActor, public ISinoMudoInteractable
{
    GENERATED_BODY()
public:
    ASinoMudoAcousticBell();
    virtual FText GetInteractionPrompt_Implementation() const override;
    virtual bool CanInteract_Implementation(AActor* Interactor) const override;
    virtual void Interact_Implementation(AActor* Interactor) override;
    UFUNCTION(BlueprintCallable, Category="Sino Mudo|Acoustics")
    void StrikeBell();
protected:
    UPROPERTY(VisibleAnywhere, Category="Components") TObjectPtr<USceneComponent> SceneRoot;
    UPROPERTY(VisibleAnywhere, Category="Components") TObjectPtr<UStaticMeshComponent> BellMesh;
    UPROPERTY(VisibleAnywhere, Category="Components") TObjectPtr<UAudioComponent> BellAudio;
    UPROPERTY(VisibleAnywhere, Category="Components") TObjectPtr<USinoMudoAcousticComponent> AcousticEmitter;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Sino Mudo|Acoustics", meta=(ClampMin="80.0", ClampMax="1800.0"))
    float ToneFrequencyHz = 440.0f;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Sino Mudo|Acoustics", meta=(ClampMin="0.1", ClampMax="4.0"))
    float ToneDurationSeconds = 1.1f;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Sino Mudo|Acoustics", meta=(ClampMin="100.0"))
    float PulseRadius = 1800.0f;
private:
    void PlayProceduralBellTone();
};
