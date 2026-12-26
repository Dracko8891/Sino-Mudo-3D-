#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "SinoMudoInventoryComponent.generated.h"

UENUM(BlueprintType)
enum class ESinoMudoEquipmentSlot : uint8
{
    RightHand, LeftHand, Head, Armor, Cape, AccessoryOne, AccessoryTwo
};

UENUM(BlueprintType)
enum class ESinoMudoSubWeapon : uint8
{
    Dagger, Axe, FireFlask, SonicBoomerang, StasisChronometer, RicochetStone, OrbitalTome, SacredAshes, DirectedBolt, SupremeCross
};

UENUM(BlueprintType)
enum class ESinoMudoRelic : uint8
{
    DoubleJump, VerticalSuperJump, SealKey, DamageOrb, IdentificationScroll
};

USTRUCT(BlueprintType)
struct FSinoMudoEquippedItem
{
    GENERATED_BODY()

    UPROPERTY(SaveGame, EditAnywhere, BlueprintReadWrite)
    ESinoMudoEquipmentSlot Slot = ESinoMudoEquipmentSlot::RightHand;

    UPROPERTY(SaveGame, EditAnywhere, BlueprintReadWrite)
    FName ItemId = NAME_None;
};

UCLASS(ClassGroup=(SinoMudo), meta=(BlueprintSpawnableComponent))
class SINOMUDO_API USinoMudoInventoryComponent : public UActorComponent
{
    GENERATED_BODY()

public:
    USinoMudoInventoryComponent();

    UFUNCTION(BlueprintCallable, Category="Sino Mudo|Inventory")
    bool EquipItem(ESinoMudoEquipmentSlot Slot, FName ItemId);

    UFUNCTION(BlueprintCallable, Category="Sino Mudo|Inventory")
    bool UnequipSlot(ESinoMudoEquipmentSlot Slot);

    UFUNCTION(BlueprintCallable, Category="Sino Mudo|Inventory")
    bool UnlockRelic(ESinoMudoRelic Relic);

    UFUNCTION(BlueprintPure, Category="Sino Mudo|Inventory")
    bool HasRelic(ESinoMudoRelic Relic) const;

    UFUNCTION(BlueprintCallable, Category="Sino Mudo|Inventory")
    bool UseSubWeapon(ESinoMudoSubWeapon Weapon);

    UFUNCTION(BlueprintCallable, Category="Sino Mudo|Inventory")
    bool ActivateShieldRodCombo();

    UFUNCTION(BlueprintCallable, Category="Sino Mudo|Inventory")
    bool ActivateRelic(ESinoMudoRelic Relic);

    UFUNCTION(BlueprintCallable, Category="Sino Mudo|Inventory")
    bool UseConsumable(FName ItemId);

    UFUNCTION(BlueprintCallable, Category="Sino Mudo|Inventory")
    void AddConsumable(FName ItemId, int32 Count);

    UFUNCTION(BlueprintPure, Category="Sino Mudo|Inventory")
    FText GetEquipmentSummary() const;

    UFUNCTION(BlueprintPure, Category="Sino Mudo|Inventory")
    FString GetItemMeshAssetPath(FName ItemId) const;

    UFUNCTION(BlueprintPure, Category="Sino Mudo|Inventory")
    FString GetItemIconAssetPath(FName ItemId) const;

    UFUNCTION(BlueprintPure, Category="Sino Mudo|Inventory")
    float GetWeaponDamageMultiplier() const;

    UFUNCTION(BlueprintPure, Category="Sino Mudo|Inventory")
    int32 GetWeaponHitCount() const;

    UFUNCTION(BlueprintPure, Category="Sino Mudo|Inventory")
    float GetMagicGuardMultiplier() const;

    UPROPERTY(SaveGame, VisibleAnywhere, BlueprintReadOnly, Category="Sino Mudo|Inventory")
    TArray<FSinoMudoEquippedItem> EquippedItems;

    UPROPERTY(SaveGame, VisibleAnywhere, BlueprintReadOnly, Category="Sino Mudo|Inventory")
    TArray<ESinoMudoRelic> Relics;

    UPROPERTY(SaveGame, VisibleAnywhere, BlueprintReadOnly, Category="Sino Mudo|Inventory")
    TMap<FName, int32> Consumables;

    UPROPERTY(SaveGame, VisibleAnywhere, BlueprintReadOnly, Category="Sino Mudo|Inventory")
    int32 Hearts = 10;
};
