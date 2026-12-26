#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "SinoMudoSaveSubsystem.generated.h"

class ACharacter;

UCLASS()
class SINOMUDO_API USinoMudoSaveSubsystem : public UGameInstanceSubsystem
{
    GENERATED_BODY()

public:
    UFUNCTION(BlueprintCallable, Category = "Sino Mudo|Save")
    bool SaveCheckpoint(ACharacter* Player, FName CheckpointId, const FTransform& CheckpointTransform);

    UFUNCTION(BlueprintCallable, Category = "Sino Mudo|Save")
    bool LoadCheckpoint(ACharacter* Player);

    UFUNCTION(BlueprintPure, Category = "Sino Mudo|Save")
    bool HasCheckpoint() const;

    UFUNCTION(BlueprintCallable, Category = "Sino Mudo|Save")
    bool DeleteCheckpoint();

private:
    static const FString SaveSlotName;
    static const FString BackupSlotName;
    static constexpr int32 LocalUserIndex = 0;
};
