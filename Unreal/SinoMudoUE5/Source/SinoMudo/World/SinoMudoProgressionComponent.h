#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "SinoMudoProgressionComponent.generated.h"

UCLASS(ClassGroup = (SinoMudo), meta = (BlueprintSpawnableComponent))
class SINOMUDO_API USinoMudoProgressionComponent : public UActorComponent
{
    GENERATED_BODY()

public:
    USinoMudoProgressionComponent();

    UFUNCTION(BlueprintPure, Category = "Sino Mudo|Progression")
    bool HasAbility(FName AbilityId) const;

    UFUNCTION(BlueprintCallable, Category = "Sino Mudo|Progression")
    bool GrantAbility(FName AbilityId);

    UFUNCTION(BlueprintPure, Category = "Sino Mudo|Progression")
    bool IsMechanismActivated(FName MechanismId) const;

    UFUNCTION(BlueprintCallable, Category = "Sino Mudo|Progression")
    bool MarkMechanismActivated(FName MechanismId);

    UFUNCTION(BlueprintPure, Category = "Sino Mudo|Progression")
    bool IsShortcutOpened(FName ShortcutId) const;

    UFUNCTION(BlueprintCallable, Category = "Sino Mudo|Progression")
    bool MarkShortcutOpened(FName ShortcutId);

    UFUNCTION(BlueprintPure, Category = "Sino Mudo|Progression")
    bool IsAreaDiscovered(FName AreaId) const;

    UFUNCTION(BlueprintCallable, Category = "Sino Mudo|Progression")
    bool MarkAreaDiscovered(FName AreaId);

    UFUNCTION(BlueprintPure, Category = "Sino Mudo|Progression")
    bool IsSensoryEnemyDefeated(FName EnemyId) const;

    UFUNCTION(BlueprintCallable, Category = "Sino Mudo|Progression")
    bool MarkSensoryEnemyDefeated(FName EnemyId);

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, SaveGame, Category = "Sino Mudo|Progression")
    TArray<FName> UnlockedAbilities;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, SaveGame, Category = "Sino Mudo|Progression")
    TArray<FName> ActivatedMechanisms;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, SaveGame, Category = "Sino Mudo|Progression")
    TArray<FName> OpenedShortcuts;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, SaveGame, Category = "Sino Mudo|Progression")
    TArray<FName> DiscoveredAreas;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, SaveGame, Category = "Sino Mudo|Progression")
    TArray<FName> DefeatedSensoryEnemies;

private:
    static bool AddUniqueId(TArray<FName>& Collection, FName Id);
    static bool ContainsId(const TArray<FName>& Collection, FName Id);
};
