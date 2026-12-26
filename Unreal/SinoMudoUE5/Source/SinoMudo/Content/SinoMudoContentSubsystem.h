#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "UObject/SoftObjectPath.h"
#include "Content/SinoMudoContentTypes.h"
#include "SinoMudoContentSubsystem.generated.h"

class UDataTable;

/** Loads optional narrative and material-puzzle tables once per game instance. */
UCLASS(Config=Game)
class SINOMUDO_API USinoMudoContentSubsystem : public UGameInstanceSubsystem
{
    GENERATED_BODY()

public:
    virtual void Initialize(FSubsystemCollectionBase& Collection) override;
    virtual void Deinitialize() override;

    UFUNCTION(BlueprintPure, Category="Sino Mudo|Content")
    bool GetNarrativeEntry(FName RowName, FString& OutSpeaker, FText& OutDialogue,
        FName& OutTrigger, int32& OutSequence) const;

    UFUNCTION(BlueprintPure, Category="Sino Mudo|Content")
    bool GetMaterialPuzzleEntry(FName RowName, FName& OutMaterialId,
        float& OutResonantFrequencyHz, float& OutFrequencyToleranceHz,
        int32& OutRequiredStrikes, float& OutTransmission,
        FText& OutHint, FText& OutSolution) const;

private:
    UPROPERTY(Config, EditDefaultsOnly, Category="Sino Mudo|Content")
    FSoftObjectPath NarrativeDataTablePath;

    UPROPERTY(Config, EditDefaultsOnly, Category="Sino Mudo|Content")
    FSoftObjectPath MaterialPuzzleDataTablePath;

    UPROPERTY(Transient)
    TObjectPtr<UDataTable> NarrativeDataTable;

    UPROPERTY(Transient)
    TObjectPtr<UDataTable> MaterialPuzzleDataTable;
};
