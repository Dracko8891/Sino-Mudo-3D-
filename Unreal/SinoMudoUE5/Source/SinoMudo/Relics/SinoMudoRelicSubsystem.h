#pragma once
#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "SinoMudoRelicSubsystem.generated.h"

UCLASS()
class SINOMUDO_API USinoMudoRelicSubsystem : public UGameInstanceSubsystem
{
    GENERATED_BODY()
public:
    UFUNCTION(BlueprintCallable, Category="Sino Mudo|Relics") bool UnlockRelic(FName RelicId);
    UFUNCTION(BlueprintPure, Category="Sino Mudo|Relics") bool HasRelic(FName RelicId) const;
    UFUNCTION(BlueprintCallable, Category="Sino Mudo|Map") bool DiscoverRoom(FName RoomId, bool bInvertedCastle);
    UFUNCTION(BlueprintPure, Category="Sino Mudo|Map") float GetMapCompletionPercent() const;
    UFUNCTION(BlueprintPure, Category="Sino Mudo|Map") bool CanEnterInvertedCastle() const;
    UFUNCTION(BlueprintPure, Category="Sino Mudo|Map") int32 GetDiscoveredRoomCount(bool bInvertedCastle) const;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Sino Mudo|Relics") TSet<FName> UnlockedRelicIds;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Sino Mudo|Map") TSet<FName> NormalRooms;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Sino Mudo|Map") TSet<FName> InvertedRooms;
};
