#pragma once

#include "CoreMinimal.h"
#include "Subsystems/WorldSubsystem.h"
#include "Acoustics/SinoMudoAcousticComponent.h"
#include "SinoMudoAcousticSubsystem.generated.h"

UCLASS()
class SINOMUDO_API USinoMudoAcousticSubsystem : public UWorldSubsystem
{
    GENERATED_BODY()

public:
    void RegisterListener(USinoMudoAcousticComponent* Listener);
    void UnregisterListener(USinoMudoAcousticComponent* Listener);

    UFUNCTION(BlueprintCallable, Category="Sino Mudo|Acoustics")
    bool Emit(AActor* Source, ESinoMudoAcousticEvent EventType, float FrequencyHz, float Strength, float Radius);

private:
    float CalculatePathTransmission(const FVector& Origin, const AActor* Target) const;
    TArray<TWeakObjectPtr<USinoMudoAcousticComponent>> Listeners;
};
