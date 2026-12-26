#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Acoustics/SinoMudoAcousticComponent.h"
#include "SinoMudoFinalBellEncounter.generated.h"

class UStaticMeshComponent;

/** Three-tone, event-driven acoustic finale. No per-frame actor Tick is required. */
UCLASS(Blueprintable)
class SINOMUDO_API ASinoMudoFinalBellEncounter : public AActor
{
    GENERATED_BODY()

public:
    ASinoMudoFinalBellEncounter();

    UFUNCTION(BlueprintPure, Category="Sino Mudo|Finale")
    bool IsEncounterComplete() const { return bEncounterComplete; }

    UFUNCTION(BlueprintPure, Category="Sino Mudo|Finale")
    int32 GetResonanceStep() const { return ResonanceStep; }

protected:
    virtual void BeginPlay() override;

private:
    UFUNCTION()
    void HandleAcousticStimulus(const FSinoMudoAcousticStimulus& Stimulus);

    void UpdateObjective();
    void CompleteEncounter();

    UPROPERTY(VisibleAnywhere, Category="Components")
    TObjectPtr<UStaticMeshComponent> BellCore;

    UPROPERTY(VisibleAnywhere, Category="Components")
    TObjectPtr<USinoMudoAcousticComponent> AcousticListener;

    UPROPERTY(EditDefaultsOnly, Category="Sino Mudo|Finale", meta=(ClampMin="1.0"))
    float FrequencyToleranceHz = 18.0f;

    UPROPERTY(EditDefaultsOnly, Category="Sino Mudo|Finale", meta=(ClampMin="0.0", ClampMax="1.0"))
    float MinimumReceivedStrength = 0.35f;

    UPROPERTY(VisibleInstanceOnly, Category="Sino Mudo|Finale")
    int32 ResonanceStep = 0;

    UPROPERTY(VisibleInstanceOnly, Category="Sino Mudo|Finale")
    bool bEncounterComplete = false;

    static constexpr float RequiredFrequenciesHz[3] = {220.0f, 440.0f, 660.0f};
};
