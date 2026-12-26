#include "Bosses/SinoMudoBossBase.h"

#include "Bosses/SinoMudoBossPhaseRow.h"
#include "Engine/DataTable.h"

ASinoMudoBossBase::ASinoMudoBossBase()
{
    PrimaryActorTick.bCanEverTick = true;
    PrimaryActorTick.TickInterval = 0.05f;
}

void ASinoMudoBossBase::BeginPlay()
{
    Super::BeginPlay();
    if (!LoadEncounterDefinition() && Phases.IsEmpty())
    {
        FSinoMudoBossPhase P0;
        P0.PhaseId = TEXT("phase_1");
        P0.HealthThreshold = 0.66f;
        P0.AttackId = TEXT("heavy_swing");
        Phases.Add(P0);

        FSinoMudoBossPhase P1;
        P1.PhaseId = TEXT("phase_2");
        P1.HealthThreshold = 0.33f;
        P1.AttackId = TEXT("resonance_burst");
        Phases.Add(P1);
    }

    MaxHealth = FMath::Max(1.0f, MaxHealth);
    CurrentHealth = MaxHealth;
}

bool ASinoMudoBossBase::LoadEncounterDefinition()
{
    if (!EncounterTable || BossId.IsNone())
    {
        return false;
    }

    TArray<FSinoMudoBossPhaseRow*> Rows;
    EncounterTable->GetAllRows<FSinoMudoBossPhaseRow>(
        TEXT("ASinoMudoBossBase::LoadEncounterDefinition"), Rows);
    Rows.RemoveAll([this](const FSinoMudoBossPhaseRow* Row)
    {
        return !Row || Row->BossId != BossId;
    });
    Rows.Sort([](const FSinoMudoBossPhaseRow* A, const FSinoMudoBossPhaseRow* B)
    {
        return A && B ? A->PhaseIndex < B->PhaseIndex : A != nullptr;
    });

    if (Rows.Num() < 2)
    {
        return false;
    }

    TArray<FSinoMudoBossPhase> LoadedPhases;
    TArray<FName> LoadedWeakElements;
    TArray<FName> LoadedDropIds;
    TSet<int32> SeenPhaseIndices;
    float LoadedMaxHealth = 0.0f;
    float PreviousThreshold = 1.0f;

    for (const FSinoMudoBossPhaseRow* Row : Rows)
    {
        if (!Row || Row->PhaseIndex < 1 || SeenPhaseIndices.Contains(Row->PhaseIndex) ||
            Row->PhaseId.IsNone() || Row->AttackId.IsNone() ||
            !FMath::IsFinite(Row->HealthThreshold) ||
            Row->HealthThreshold <= 0.0f || Row->HealthThreshold >= PreviousThreshold ||
            !FMath::IsFinite(Row->TelegraphSeconds) || Row->TelegraphSeconds <= 0.0f ||
            !FMath::IsFinite(Row->BossMaxHealth) || Row->BossMaxHealth <= 0.0f)
        {
            return false;
        }

        if (LoadedMaxHealth <= 0.0f)
        {
            LoadedMaxHealth = Row->BossMaxHealth;
        }
        else if (!FMath::IsNearlyEqual(LoadedMaxHealth, Row->BossMaxHealth))
        {
            return false;
        }

        SeenPhaseIndices.Add(Row->PhaseIndex);
        FSinoMudoBossPhase Phase;
        Phase.HealthThreshold = Row->HealthThreshold;
        Phase.PhaseId = Row->PhaseId;
        Phase.TelegraphDuration = Row->TelegraphSeconds;
        Phase.AttackId = Row->AttackId;
        LoadedPhases.Add(Phase);

        if (!Row->WeakElement.IsNone())
        {
            LoadedWeakElements.AddUnique(Row->WeakElement);
        }
        if (!Row->DropItemId.IsNone())
        {
            LoadedDropIds.AddUnique(Row->DropItemId);
        }
        PreviousThreshold = Row->HealthThreshold;
    }

    if (LoadedPhases.Num() < 2)
    {
        return false;
    }

    Phases = MoveTemp(LoadedPhases);
    WeakElements = MoveTemp(LoadedWeakElements);
    DropItemIds = MoveTemp(LoadedDropIds);
    MaxHealth = LoadedMaxHealth;
    CurrentHealth = MaxHealth;
    PhaseIndex = 0;
    return true;
}

FName ASinoMudoBossBase::GetCurrentPhaseId() const
{
    return Phases.IsValidIndex(PhaseIndex - 1)
        ? Phases[PhaseIndex - 1].PhaseId
        : FName(TEXT("phase_0"));
}

void ASinoMudoBossBase::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    if (TelegraphRemaining > 0.0f)
    {
        TelegraphRemaining = FMath::Max(0.0f, TelegraphRemaining - DeltaSeconds);
        if (TelegraphRemaining <= 0.0f && !PendingAttack.IsNone())
        {
            const FName CompletedAttack = PendingAttack;
            PendingAttack = NAME_None;
            OnTelegraphCompleted.Broadcast(CompletedAttack);
        }
    }
}

float ASinoMudoBossBase::ApplyBossDamage(float BaseDamage, FName Element)
{
    if (bDefeated || !FMath::IsFinite(BaseDamage) || BaseDamage <= 0.0f)
    {
        return 0.0f;
    }

    const float Multiplier = WeakElements.Contains(Element) ? 1.5f : 1.0f;
    const float Applied = FMath::Min(CurrentHealth, BaseDamage * Multiplier);
    CurrentHealth -= Applied;
    const float Ratio = CurrentHealth / FMath::Max(1.0f, MaxHealth);

    while (Phases.IsValidIndex(PhaseIndex) && Ratio <= Phases[PhaseIndex].HealthThreshold)
    {
        OnPhaseChanged.Broadcast(Phases[PhaseIndex].PhaseId, PhaseIndex + 1);
        ++PhaseIndex;
    }

    if (CurrentHealth <= 0.0f)
    {
        bDefeated = true;
        TelegraphRemaining = 0.0f;
        PendingAttack = NAME_None;
        SetActorTickEnabled(false);
        OnDefeated.Broadcast();
    }
    return Applied;
}

void ASinoMudoBossBase::StartTelegraph(FName AttackId, float Duration)
{
    if (bDefeated || AttackId.IsNone() || !FMath::IsFinite(Duration) || Duration <= 0.0f)
    {
        return;
    }

    PendingAttack = AttackId;
    TelegraphRemaining = FMath::Clamp(Duration, 0.1f, 8.0f);
    OnTelegraph.Broadcast(PendingAttack);
}
