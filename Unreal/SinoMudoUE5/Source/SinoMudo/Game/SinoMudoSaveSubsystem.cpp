#include "Game/SinoMudoSaveSubsystem.h"

#include "Game/SinoMudoSaveGame.h"
#include "World/SinoMudoProgressionComponent.h"
#include "Forms/SinoMudoFormComponent.h"
#include "Familiars/SinoMudoFamiliarComponent.h"
#include "Inventory/SinoMudoInventoryComponent.h"
#include "Stats/SinoMudoStatsComponent.h"
#include "Relics/SinoMudoRelicSubsystem.h"
#include "Engine/GameInstance.h"
#include "GameFramework/Character.h"
#include "Kismet/GameplayStatics.h"

const FString USinoMudoSaveSubsystem::SaveSlotName = TEXT("SinoMudo_Checkpoint_01");
const FString USinoMudoSaveSubsystem::BackupSlotName = TEXT("SinoMudo_Checkpoint_01_Backup");

namespace
{
    constexpr int32 CurrentSaveSchema = 5;

    USinoMudoSaveGame* ReadValidSave(const FString& SlotName, int32 UserIndex)
    {
        if (!UGameplayStatics::DoesSaveGameExist(SlotName, UserIndex))
        {
            return nullptr;
        }

        USinoMudoSaveGame* Data = Cast<USinoMudoSaveGame>(
            UGameplayStatics::LoadGameFromSlot(SlotName, UserIndex));
        if (!IsValid(Data) ||
            (Data->SaveSchemaVersion < 2 || Data->SaveSchemaVersion > CurrentSaveSchema) ||
            Data->CheckpointId.IsNone() ||
            Data->PlayerTransform.ContainsNaN() ||
            Data->CheckpointTransform.ContainsNaN())
        {
            return nullptr;
        }

        if (Data->SaveSchemaVersion < CurrentSaveSchema)
        {
            if (Data->SaveSchemaVersion < 4) Data->UnlockedForms.AddUnique(ESinoMudoForm::Human);
            Data->SaveSchemaVersion = CurrentSaveSchema;
        }
        return Data;
    }
}

bool USinoMudoSaveSubsystem::SaveCheckpoint(ACharacter* Player, FName CheckpointId, const FTransform& CheckpointTransform)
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

    USinoMudoSaveGame* NewSave = Cast<USinoMudoSaveGame>(
        UGameplayStatics::CreateSaveGameObject(USinoMudoSaveGame::StaticClass()));
    if (!IsValid(NewSave))
    {
        return false;
    }

    const USinoMudoSaveGame* PreviousSave = ReadValidSave(SaveSlotName, LocalUserIndex);
    NewSave->SaveSchemaVersion = CurrentSaveSchema;
    NewSave->SaveGeneration = PreviousSave ? PreviousSave->SaveGeneration + 1 : 1;
    NewSave->SavedAtUtc = FDateTime::UtcNow();
    NewSave->CheckpointId = CheckpointId;
    NewSave->PlayerTransform = Player->GetActorTransform();
    NewSave->CheckpointTransform = CheckpointTransform;
    NewSave->UnlockedAbilities = Progression->UnlockedAbilities;
    NewSave->ActivatedMechanisms = Progression->ActivatedMechanisms;
    NewSave->OpenedShortcuts = Progression->OpenedShortcuts;
    NewSave->DiscoveredAreas = Progression->DiscoveredAreas;
    NewSave->DefeatedSensoryEnemies = Progression->DefeatedSensoryEnemies;
    if (auto* F=Player->FindComponentByClass<USinoMudoFormComponent>()) NewSave->UnlockedForms=F->UnlockedForms;
    if (auto* F=Player->FindComponentByClass<USinoMudoFamiliarComponent>()) {NewSave->FamiliarProgress=F->Progress;NewSave->ActiveFamiliarId=F->ActiveFamiliarId;}
    if (auto* I=Player->FindComponentByClass<USinoMudoInventoryComponent>()) {NewSave->EquippedItems=I->EquippedItems;NewSave->UnlockedRelics=I->Relics;NewSave->Consumables=I->Consumables;NewSave->Hearts=I->Hearts;}
    if (auto* GI=Player->GetGameInstance())if(auto* R=GI->GetSubsystem<USinoMudoRelicSubsystem>())
    {
        NewSave->UnlockedRelicIds=R->UnlockedRelicIds.Array();
        NewSave->NormalCastleRooms=R->NormalRooms.Array();
        NewSave->InvertedCastleRooms=R->InvertedRooms.Array();
    }
    if (auto* S=Player->FindComponentByClass<USinoMudoStatsComponent>())
    {
        NewSave->RPGLevel=S->Level; NewSave->RPGExperience=S->Experience;
        NewSave->RPGMaxHP=S->MaxHP; NewSave->RPGCurrentHP=S->CurrentHP;
        NewSave->RPGMaxMP=S->MaxMP; NewSave->RPGCurrentMP=S->CurrentMP;
        NewSave->RPGSTR=S->STR; NewSave->RPGCON=S->CON; NewSave->RPGINT=S->INT; NewSave->RPGLCK=S->LCK;
        NewSave->bPerfectPrologueBonusGranted=S->bPerfectPrologueBonusGranted;
        NewSave->bPoisoned=S->bPoisoned; NewSave->bCursed=S->bCursed; NewSave->bPetrified=S->bPetrified;
    }

    // Preserve the last known-good primary before replacing it.
    if (PreviousSave &&
        !UGameplayStatics::SaveGameToSlot(
            const_cast<USinoMudoSaveGame*>(PreviousSave),
            BackupSlotName,
            LocalUserIndex))
    {
        UE_LOG(LogTemp, Warning, TEXT("Sino Mudo: could not refresh checkpoint backup."));
    }

    const bool bPrimarySaved = UGameplayStatics::SaveGameToSlot(
        NewSave, SaveSlotName, LocalUserIndex);

    if (!bPrimarySaved)
    {
        UE_LOG(LogTemp, Error, TEXT("Sino Mudo: primary checkpoint write failed."));
        return false;
    }

    // First successful save also seeds the backup slot.
    if (!PreviousSave)
    {
        UGameplayStatics::SaveGameToSlot(NewSave, BackupSlotName, LocalUserIndex);
    }

    return true;
}

bool USinoMudoSaveSubsystem::LoadCheckpoint(ACharacter* Player)
{
    if (!IsValid(Player))
    {
        return false;
    }

    USinoMudoSaveGame* SaveData = ReadValidSave(SaveSlotName, LocalUserIndex);
    if (!SaveData)
    {
        SaveData = ReadValidSave(BackupSlotName, LocalUserIndex);
        if (!SaveData)
        {
            UE_LOG(LogTemp, Warning, TEXT("Sino Mudo: no valid checkpoint save found."));
            return false;
        }

        UE_LOG(LogTemp, Warning, TEXT("Sino Mudo: restored checkpoint from backup slot."));
    }

    USinoMudoProgressionComponent* Progression =
        Player->FindComponentByClass<USinoMudoProgressionComponent>();
    if (!IsValid(Progression))
    {
        return false;
    }

    bool bTeleported = Player->TeleportTo(
        SaveData->PlayerTransform.GetLocation(),
        SaveData->PlayerTransform.Rotator(),
        false,
        false);

    if (!bTeleported)
    {
        UE_LOG(LogTemp, Warning, TEXT("Sino Mudo: saved player position blocked; trying checkpoint fallback."));
        bTeleported = Player->TeleportTo(
            SaveData->CheckpointTransform.GetLocation(),
            SaveData->CheckpointTransform.Rotator(),
            false,
            false);
    }

    if (!bTeleported)
    {
        UE_LOG(LogTemp, Error, TEXT("Sino Mudo: player and checkpoint recovery positions are blocked."));
        return false;
    }

    Progression->UnlockedAbilities = SaveData->UnlockedAbilities;
    Progression->ActivatedMechanisms = SaveData->ActivatedMechanisms;
    Progression->OpenedShortcuts = SaveData->OpenedShortcuts;
    Progression->DiscoveredAreas = SaveData->DiscoveredAreas;
    Progression->DefeatedSensoryEnemies = SaveData->DefeatedSensoryEnemies;
    if (auto* F=Player->FindComponentByClass<USinoMudoFormComponent>()) {F->UnlockedForms=SaveData->UnlockedForms;if(F->UnlockedForms.IsEmpty())F->UnlockedForms.Add(ESinoMudoForm::Human);F->ReturnToHuman();}
    if (auto* F=Player->FindComponentByClass<USinoMudoFamiliarComponent>()) {F->Progress=SaveData->FamiliarProgress;if(F->Progress.IsEmpty())F->UnlockFamiliar(ESinoMudoFamiliar::GuideFairy);F->ActiveFamiliarId=SaveData->ActiveFamiliarId;F->SetActiveFamiliar(static_cast<ESinoMudoFamiliar>(F->ActiveFamiliarId));}
    if (auto* I=Player->FindComponentByClass<USinoMudoInventoryComponent>()) {I->EquippedItems=SaveData->EquippedItems;I->Relics=SaveData->UnlockedRelics;I->Consumables=SaveData->Consumables;I->Hearts=SaveData->Hearts;}
    if (auto* GI=Player->GetGameInstance())if(auto* R=GI->GetSubsystem<USinoMudoRelicSubsystem>())
    {
        R->UnlockedRelicIds.Reset(); for(const FName Id:SaveData->UnlockedRelicIds)R->UnlockedRelicIds.Add(Id);
        R->NormalRooms.Reset(); for(const FName Id:SaveData->NormalCastleRooms)R->NormalRooms.Add(Id);
        R->InvertedRooms.Reset(); for(const FName Id:SaveData->InvertedCastleRooms)R->InvertedRooms.Add(Id);
    }
    if (auto* S=Player->FindComponentByClass<USinoMudoStatsComponent>())
    {
        S->RestoreSnapshot(SaveData->RPGLevel,SaveData->RPGExperience,SaveData->RPGMaxHP,SaveData->RPGCurrentHP,
            SaveData->RPGMaxMP,SaveData->RPGCurrentMP,SaveData->RPGSTR,SaveData->RPGCON,SaveData->RPGINT,SaveData->RPGLCK,
            SaveData->bPerfectPrologueBonusGranted);
        S->bPoisoned=SaveData->bPoisoned; S->bCursed=SaveData->bCursed; S->bPetrified=false;
        if(SaveData->bPoisoned)S->ApplyStatus(TEXT("poison"));
        if(SaveData->bCursed)S->ApplyStatus(TEXT("curse"));
        if(SaveData->bPetrified)S->ApplyStatus(TEXT("stone"));
    }

    return true;
}

bool USinoMudoSaveSubsystem::HasCheckpoint() const
{
    return ReadValidSave(SaveSlotName, LocalUserIndex) != nullptr ||
        ReadValidSave(BackupSlotName, LocalUserIndex) != nullptr;
}

bool USinoMudoSaveSubsystem::DeleteCheckpoint()
{
    const bool bPrimaryDeleted = !UGameplayStatics::DoesSaveGameExist(SaveSlotName, LocalUserIndex) ||
        UGameplayStatics::DeleteGameInSlot(SaveSlotName, LocalUserIndex);
    const bool bBackupDeleted = !UGameplayStatics::DoesSaveGameExist(BackupSlotName, LocalUserIndex) ||
        UGameplayStatics::DeleteGameInSlot(BackupSlotName, LocalUserIndex);
    return bPrimaryDeleted && bBackupDeleted;
}
