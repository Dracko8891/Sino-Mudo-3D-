#pragma once

#include "CoreMinimal.h"
#include "GameFramework/HUD.h"
#include "SinoMudoHUD.generated.h"

UCLASS()
class SINOMUDO_API ASinoMudoHUD : public AHUD
{
    GENERATED_BODY()

public:
    ASinoMudoHUD();

    UFUNCTION(BlueprintCallable, Category = "Sino Mudo|Feedback")
    void ShowCheckpointFeedback(bool bSucceeded, FName CheckpointId);

    UFUNCTION(BlueprintCallable, Category = "Sino Mudo|Feedback")
    void ShowRecoveryFeedback(bool bSucceeded);

    UFUNCTION(BlueprintCallable, Category = "Sino Mudo|Feedback")
    void ShowAbilityFeedback(bool bSucceeded, int32 RevealedMarkers);

    UFUNCTION(BlueprintCallable, Category = "Sino Mudo|Feedback")
    void ShowAbilityUnlockedFeedback(FName AbilityId);
    UFUNCTION(BlueprintCallable, Category = "Sino Mudo|Feedback")
    void ShowResonanceFeedback(FName MaterialId, float FrequencyHz);
    UFUNCTION(BlueprintCallable, Category = "Sino Mudo|Feedback")
    void ShowAcousticWave(float Strength);

    UFUNCTION(BlueprintCallable, Category = "Sino Mudo|Feedback")
    void SetInteractionPrompt(const FText& Prompt);

protected:
    virtual void Tick(float DeltaSeconds) override;
    virtual void DrawHUD() override;

private:
    FString StatusText;
    float StatusTimeRemaining = 0.0f;
    bool bStatusSucceeded = false;
    FString InteractionPrompt;
    float AcousticWaveTimeRemaining = 0.0f;
    float AcousticWaveStrength = 0.0f;
};
