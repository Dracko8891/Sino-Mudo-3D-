#pragma once

#include "CoreMinimal.h"
#include "GameFramework/SaveGame.h"
#include "SinoMudoSaveGame.generated.h"

UCLASS()
class SINOMUDO_API USinoMudoSaveGame : public USaveGame
{
    GENERATED_BODY()

public:
    UPROPERTY(EditAnywhere, BlueprintReadWrite, SaveGame, Category = "Sino Mudo|Save")
    int32 SaveSchemaVersion = 3;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, SaveGame, Category = "Sino Mudo|Save")
    int64 SaveGeneration = 0;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, SaveGame, Category = "Sino Mudo|Save")
    FDateTime SavedAtUtc;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, SaveGame, Category = "Sino Mudo|Save")
    FName CheckpointId = NAME_None;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, SaveGame, Category = "Sino Mudo|Save")
    FTransform PlayerTransform = FTransform::Identity;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, SaveGame, Category = "Sino Mudo|Save")
    FTransform CheckpointTransform = FTransform::Identity;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, SaveGame, Category = "Sino Mudo|Save")
    TArray<FName> UnlockedAbilities;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, SaveGame, Category = "Sino Mudo|Save")
    TArray<FName> ActivatedMechanisms;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, SaveGame, Category = "Sino Mudo|Save")
    TArray<FName> OpenedShortcuts;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, SaveGame, Category = "Sino Mudo|Save")
    TArray<FName> DiscoveredAreas;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, SaveGame, Category = "Sino Mudo|Save")
    TArray<FName> DefeatedSensoryEnemies;
};
