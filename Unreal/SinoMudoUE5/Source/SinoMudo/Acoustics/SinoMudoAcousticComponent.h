#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "SinoMudoAcousticComponent.generated.h"

UENUM(BlueprintType)
enum class ESinoMudoAcousticMaterial : uint8
{
    Neutral,
    BasaltAbsorptive,
    SlateConductive,
    AgedCopper
};

UENUM(BlueprintType)
enum class ESinoMudoAcousticEvent : uint8
{
    Footstep,
    EchoPulse,
    Mechanism,
    Bell,
    Impact
};

USTRUCT(BlueprintType)
struct FSinoMudoAcousticStimulus
{
    GENERATED_BODY()

    UPROPERTY(BlueprintReadOnly) TObjectPtr<AActor> SourceActor = nullptr;
    UPROPERTY(BlueprintReadOnly) FVector Origin = FVector::ZeroVector;
    UPROPERTY(BlueprintReadOnly) float FrequencyHz = 0.0f;
    UPROPERTY(BlueprintReadOnly) float Strength = 0.0f;
    UPROPERTY(BlueprintReadOnly) float Radius = 0.0f;
    UPROPERTY(BlueprintReadOnly) ESinoMudoAcousticEvent EventType = ESinoMudoAcousticEvent::Footstep;
    UPROPERTY(BlueprintReadOnly) float ReceivedStrength = 0.0f;
    UPROPERTY(BlueprintReadOnly) float FrequencyErrorHz = 0.0f;
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FSinoMudoAcousticStimulusEvent, const FSinoMudoAcousticStimulus&, Stimulus);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FSinoMudoResonanceDetectedEvent, const FSinoMudoAcousticStimulus&, Stimulus);

class USoundBase;

UCLASS(ClassGroup=(SinoMudo), meta=(BlueprintSpawnableComponent))
class SINOMUDO_API USinoMudoAcousticComponent : public UActorComponent
{
    GENERATED_BODY()

public:
    USinoMudoAcousticComponent();
    virtual void BeginPlay() override;
    virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

    UFUNCTION(BlueprintCallable, Category="Sino Mudo|Acoustics")
    bool EmitAcousticEvent(ESinoMudoAcousticEvent EventType, float FrequencyHz, float Strength, float Radius);

    UFUNCTION(BlueprintCallable, Category="Sino Mudo|Acoustics")
    void SetListeningEnabled(bool bEnabled);

    UFUNCTION(BlueprintPure, Category="Sino Mudo|Acoustics")
    float GetMaterialTransmission() const;

    UFUNCTION(BlueprintPure, Category="Sino Mudo|Acoustics")
    bool IsListeningEnabled() const { return bListenForAcoustics; }

    UPROPERTY(BlueprintAssignable, Category="Sino Mudo|Acoustics")
    FSinoMudoAcousticStimulusEvent AcousticStimulusReceived;

    UPROPERTY(BlueprintAssignable, Category="Sino Mudo|Acoustics")
    FSinoMudoResonanceDetectedEvent ResonanceDetected;

    UFUNCTION(BlueprintImplementableEvent, Category="Sino Mudo|Acoustics")
    void OnAcousticStimulus(const FSinoMudoAcousticStimulus& Stimulus);

    UFUNCTION(BlueprintImplementableEvent, Category="Sino Mudo|Acoustics")
    void OnResonanceDetected(const FSinoMudoAcousticStimulus& Stimulus);

    bool EvaluateStimulus(FSinoMudoAcousticStimulus& Stimulus) const;
    void ReceiveStimulus(const FSinoMudoAcousticStimulus& Stimulus);

protected:
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Sino Mudo|Acoustics")
    ESinoMudoAcousticMaterial MaterialProfile = ESinoMudoAcousticMaterial::Neutral;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Sino Mudo|Acoustics", meta=(ClampMin="1.0", ClampMax="20000.0"))
    float ResonantFrequencyHz = 440.0f;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Sino Mudo|Acoustics", meta=(ClampMin="1.0", ClampMax="1000.0"))
    float FrequencyToleranceHz = 35.0f;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Sino Mudo|Acoustics", meta=(ClampMin="0.0", ClampMax="1.0"))
    float Sensitivity = 0.35f;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Sino Mudo|Acoustics")
    bool bListenForAcoustics = true;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Sino Mudo|Acoustics|Audio")
    TObjectPtr<USoundBase> ResonanceSound;

private:
    bool bRegistered = false;
};
