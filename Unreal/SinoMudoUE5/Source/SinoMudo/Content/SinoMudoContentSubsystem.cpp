#include "Content/SinoMudoContentSubsystem.h"

#include "Engine/DataTable.h"

DEFINE_LOG_CATEGORY_STATIC(LogSinoMudoContent, Log, All);

void USinoMudoContentSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
    Super::Initialize(Collection);

    NarrativeDataTable = Cast<UDataTable>(NarrativeDataTablePath.TryLoad());
    if (IsValid(NarrativeDataTable) &&
        NarrativeDataTable->GetRowStruct() != FSinoMudoNarrativeRow::StaticStruct())
    {
        UE_LOG(LogSinoMudoContent, Error, TEXT("Narrative DataTable has the wrong row struct: %s"),
            *NarrativeDataTablePath.ToString());
        NarrativeDataTable = nullptr;
    }
    if (!IsValid(NarrativeDataTable))
    {
        UE_LOG(LogSinoMudoContent, Warning,
            TEXT("Narrative DataTable unavailable. Import and configure DT_EastArsenal_Narrative."));
    }

    MaterialPuzzleDataTable = Cast<UDataTable>(MaterialPuzzleDataTablePath.TryLoad());
    if (IsValid(MaterialPuzzleDataTable) &&
        MaterialPuzzleDataTable->GetRowStruct() != FSinoMudoMaterialPuzzleRow::StaticStruct())
    {
        UE_LOG(LogSinoMudoContent, Error, TEXT("Material puzzle DataTable has the wrong row struct: %s"),
            *MaterialPuzzleDataTablePath.ToString());
        MaterialPuzzleDataTable = nullptr;
    }
    if (!IsValid(MaterialPuzzleDataTable))
    {
        UE_LOG(LogSinoMudoContent, Warning,
            TEXT("Material puzzle DataTable unavailable. Import and configure DT_EastArsenal_MaterialPuzzles."));
    }
}

void USinoMudoContentSubsystem::Deinitialize()
{
    NarrativeDataTable = nullptr;
    MaterialPuzzleDataTable = nullptr;
    Super::Deinitialize();
}

bool USinoMudoContentSubsystem::GetNarrativeEntry(
    FName RowName, FString& OutSpeaker, FText& OutDialogue,
    FName& OutTrigger, int32& OutSequence) const
{
    if (!IsValid(NarrativeDataTable) || RowName.IsNone())
    {
        return false;
    }

    const FSinoMudoNarrativeRow* Row =
        NarrativeDataTable->FindRow<FSinoMudoNarrativeRow>(RowName, TEXT("SinoMudo narrative lookup"), false);
    if (!Row)
    {
        return false;
    }

    OutSpeaker = Row->Speaker;
    OutDialogue = Row->Dialogue;
    OutTrigger = Row->Trigger;
    OutSequence = Row->Sequence;
    return true;
}

bool USinoMudoContentSubsystem::GetMaterialPuzzleEntry(
    FName RowName, FName& OutMaterialId, float& OutResonantFrequencyHz,
    float& OutFrequencyToleranceHz, int32& OutRequiredStrikes,
    float& OutTransmission, FText& OutHint, FText& OutSolution) const
{
    if (!IsValid(MaterialPuzzleDataTable) || RowName.IsNone())
    {
        return false;
    }

    const FSinoMudoMaterialPuzzleRow* Row =
        MaterialPuzzleDataTable->FindRow<FSinoMudoMaterialPuzzleRow>(RowName, TEXT("SinoMudo material puzzle lookup"), false);
    if (!Row)
    {
        return false;
    }

    OutMaterialId = Row->MaterialId;
    OutResonantFrequencyHz = Row->ResonantFrequencyHz;
    OutFrequencyToleranceHz = Row->FrequencyToleranceHz;
    OutRequiredStrikes = Row->RequiredStrikes;
    OutTransmission = Row->Transmission;
    OutHint = Row->Hint;
    OutSolution = Row->Solution;
    return true;
}
