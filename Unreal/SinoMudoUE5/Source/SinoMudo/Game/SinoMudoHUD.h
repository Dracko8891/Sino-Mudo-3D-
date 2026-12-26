#pragma once

#include "CoreMinimal.h"
#include "GameFramework/HUD.h"
class UTexture2D;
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

    UFUNCTION(BlueprintCallable, Category = "Sino Mudo|Objective")
    void SetObjectiveText(const FText& Objective);
    UFUNCTION(BlueprintCallable, Category="Sino Mudo|RPG") void SetRPGStatus(float CurrentMP,float MaxMP,const FText& Form,const FText& Familiar,const FText& Equipment);

    UFUNCTION(BlueprintCallable, Category = "Sino Mudo|Narrative")
    void ShowSubtitle(const FString& Speaker, const FText& Dialogue, float Duration = 5.0f);

    UFUNCTION(BlueprintCallable, Category = "Sino Mudo|Narrative")
    bool ShowNarrativeRow(FName RowName, float Duration = 5.0f);

    UFUNCTION(BlueprintCallable, Category = "Sino Mudo|Finale")
    void ShowDemoComplete();

    UFUNCTION(BlueprintCallable, Category="Sino Mudo|Menus")
    void ToggleRPGMenu(bool bInventory);
    UFUNCTION(BlueprintCallable, Category="Sino Mudo|Menus")
    void CloseRPGMenu();
    UFUNCTION(BlueprintPure, Category="Sino Mudo|Menus")
    bool IsRPGMenuOpen() const { return bRPGMenuOpen; }
    UFUNCTION(BlueprintCallable, Category="Sino Mudo|RPG")
    void SetCombatStatus(float CurrentHP, float MaxHP, int32 Hearts);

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
    FString ObjectiveText;
    FString SubtitleSpeaker;
    FString SubtitleText;
    float SubtitleTimeRemaining = 0.0f;
    bool bDemoComplete = false;
    float RPGCurrentMP=0.0f; float RPGMaxMP=100.0f; FString ActiveFormText; FString ActiveFamiliarText; FString EquipmentText;
    float RPGCurrentHP=100.0f; float RPGMaxHP=100.0f; int32 RPGHearts=10;
    bool bRPGMenuOpen=false; bool bInventoryMenu=false; int32 GraphicsQuality=1;
    FString CachedRightHandItemId;
    FString CachedLeftHandItemId;
    UPROPERTY(Transient) TObjectPtr<UTexture2D> CachedRightHandIcon;
    UPROPERTY(Transient) TObjectPtr<UTexture2D> CachedLeftHandIcon;
};
