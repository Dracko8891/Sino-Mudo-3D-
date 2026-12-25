#include "Game/SinoMudoSaveSubsystem.h"

#include "Game/SinoMudoSaveGame.h"
#include "World/SinoMudoProgressionComponent.h"
#include "GameFramework/Character.h"
#include "Kismet/GameplayStatics.h"

const FString USinoMudoSaveSubsystem::SaveSlotName = TEXT("SinoMudo_Checkpoint_01");

bool USinoMudoSaveSubsystem::SaveCheckpoint(ACharacter* Player, FName CheckpointId)
{
    if (!IsValid(Player) || CheckpointId.IsNone())
    {
        return false;
    }

    USinoMudoProgressionComponent* Progression =
        Player->FindComponentByClass<USinoMudoProgressionComponent>();
    if (!IsValid(Progression))
    {
        return false;
    }

    USinoMudoSaveGame* SaveData = Cast<USinoMudoSaveGame>(
        UGameplayStatics::CreateSaveGameObject(USinoMudoSaveGame::StaticClass()));
    if (!IsValid(SaveData))
    {
        return false;
    }

    SaveData->CheckpointId = CheckpointId;
    SaveData->PlayerTransform = Player->GetActorTransform();
    SaveData->UnlockedAbilities = Progression->UnlockedAbilities;
    SaveData->ActivatedMechanisms = Progression->ActivatedMechanisms;
    SaveData->OpenedShortcuts = Progression->OpenedShortcuts;
    SaveData->DiscoveredAreas = Progression->DiscoveredAreas;

    return UGameplayStatics::SaveGameToSlot(SaveData, SaveSlotName, LocalUserIndex);
}

bool USinoMudoSaveSubsystem::LoadCheckpoint(ACharacter* Player)
{
    if (!IsValid(Player) || !UGameplayStatics::DoesSaveGameExist(SaveSlotName, LocalUserIndex))
    {
        return false;
    }

    USinoMudoSaveGame* SaveData = Cast<USinoMudoSaveGame>(
        UGameplayStatics::LoadGameFromSlot(SaveSlotName, LocalUserIndex));
    if (!IsValid(SaveData) || SaveData->SaveSchemaVersion != 1 ||
        SaveData->CheckpointId.IsNone() || SaveData->PlayerTransform.ContainsNaN())
    {
        return false;
    }

    USinoMudoProgressionComponent* Progression =
        Player->FindComponentByClass<USinoMudoProgressionComponent>();
    if (!IsValid(Progression))
    {
        return false;
    }

    Player->SetActorTransform(
        SaveData->PlayerTransform,
        false,
        nullptr,
        ETeleportType::TeleportPhysics);

    Progression->UnlockedAbilities = SaveData->UnlockedAbilities;
    Progression->ActivatedMechanisms = SaveData->ActivatedMechanisms;
    Progression->OpenedShortcuts = SaveData->OpenedShortcuts;
    Progression->DiscoveredAreas = SaveData->DiscoveredAreas;

    return true;
}

bool USinoMudoSaveSubsystem::HasCheckpoint() const
{
    return UGameplayStatics::DoesSaveGameExist(SaveSlotName, LocalUserIndex);
}
