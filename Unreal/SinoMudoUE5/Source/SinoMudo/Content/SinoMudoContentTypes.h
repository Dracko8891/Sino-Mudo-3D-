#pragma once
#include "CoreMinimal.h"
#include "Engine/DataTable.h"
#include "SinoMudoContentTypes.generated.h"
USTRUCT(BlueprintType)
struct SINOMUDO_API FSinoMudoNarrativeRow : public FTableRowBase
{
    GENERATED_BODY()
    UPROPERTY(EditAnywhere, BlueprintReadOnly) FString Speaker;
    UPROPERTY(EditAnywhere, BlueprintReadOnly) FText Dialogue;
    UPROPERTY(EditAnywhere, BlueprintReadOnly) FName Trigger;
    UPROPERTY(EditAnywhere, BlueprintReadOnly) int32 Sequence = 0;
};
USTRUCT(BlueprintType)
struct SINOMUDO_API FSinoMudoMaterialPuzzleRow : public FTableRowBase
{
    GENERATED_BODY()
    UPROPERTY(EditAnywhere, BlueprintReadOnly) FName MaterialId;
    UPROPERTY(EditAnywhere, BlueprintReadOnly) float ResonantFrequencyHz = 440.0f;
    UPROPERTY(EditAnywhere, BlueprintReadOnly) float FrequencyToleranceHz = 35.0f;
    UPROPERTY(EditAnywhere, BlueprintReadOnly) int32 RequiredStrikes = 1;
    UPROPERTY(EditAnywhere, BlueprintReadOnly) float Transmission = 0.5f;
    UPROPERTY(EditAnywhere, BlueprintReadOnly) FText Hint;
    UPROPERTY(EditAnywhere, BlueprintReadOnly) FText Solution;
};
