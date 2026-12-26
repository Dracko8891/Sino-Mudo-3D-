#pragma once

#include "CoreMinimal.h"
#include "Engine/DataTable.h"
#include "SinoMudoBossPhaseRow.generated.h"

USTRUCT(BlueprintType)
struct SINOMUDO_API FSinoMudoBossPhaseRow : public FTableRowBase
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Sino Mudo|Boss")
    FName BossId = NAME_None;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Sino Mudo|Boss")
    FName ChapterId = NAME_None;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Sino Mudo|Boss")
    FText BossName;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Sino Mudo|Boss", meta = (ClampMin = "1"))
    int32 PhaseIndex = 1;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Sino Mudo|Boss")
    FName PhaseId = NAME_None;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Sino Mudo|Boss", meta = (ClampMin = "0.01", ClampMax = "0.99"))
    float HealthThreshold = 0.66f;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Sino Mudo|Boss", meta = (ClampMin = "0.1", ClampMax = "8.0"))
    float TelegraphSeconds = 1.25f;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Sino Mudo|Boss")
    FName AttackId = NAME_None;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Sino Mudo|Boss")
    FText AttackDescription;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Sino Mudo|Boss", meta = (ClampMin = "1.0"))
    float BossMaxHealth = 1000.0f;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Sino Mudo|Boss")
    FName WeakElement = NAME_None;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Sino Mudo|Boss")
    FName DropItemId = NAME_None;
};
