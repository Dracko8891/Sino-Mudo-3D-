#pragma once

#include "CoreMinimal.h"
#include "GameFramework/SaveGame.h"
#include "Forms/SinoMudoFormComponent.h"
#include "Familiars/SinoMudoFamiliarComponent.h"
#include "Inventory/SinoMudoInventoryComponent.h"
#include "SinoMudoSaveGame.generated.h"

UCLASS()
class SINOMUDO_API USinoMudoSaveGame : public USaveGame
{
    GENERATED_BODY()

public:
    UPROPERTY(EditAnywhere, BlueprintReadWrite, SaveGame, Category = "Sino Mudo|Save")
    int32 SaveSchemaVersion = 4;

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
    UPROPERTY(EditAnywhere, BlueprintReadWrite, SaveGame, Category="Sino Mudo|Save") TArray<ESinoMudoForm> UnlockedForms;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, SaveGame, Category="Sino Mudo|Save") TArray<FSinoMudoFamiliarProgress> FamiliarProgress;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, SaveGame, Category="Sino Mudo|Save") int32 ActiveFamiliarId=0;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, SaveGame, Category="Sino Mudo|Save") TArray<FSinoMudoEquippedItem> EquippedItems;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, SaveGame, Category="Sino Mudo|Save") TArray<ESinoMudoRelic> UnlockedRelics;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, SaveGame, Category="Sino Mudo|Save") TMap<FName,int32> Consumables;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, SaveGame, Category="Sino Mudo|Save") int32 Hearts=10;
};
