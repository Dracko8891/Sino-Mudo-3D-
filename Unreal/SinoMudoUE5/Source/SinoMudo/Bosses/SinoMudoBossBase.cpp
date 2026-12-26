#include "Bosses/SinoMudoBossBase.h"

ASinoMudoBossBase::ASinoMudoBossBase()
{
    PrimaryActorTick.bCanEverTick = true;
    PrimaryActorTick.TickInterval = 0.05f;
}
void ASinoMudoBossBase::BeginPlay()
{
    Super::BeginPlay();
    CurrentHealth = FMath::Max(1.0f, MaxHealth);
    if (Phases.IsEmpty())
    {
        FSinoMudoBossPhase P0; P0.PhaseId = TEXT("phase_1"); P0.HealthThreshold = 0.66f; P0.AttackId = TEXT("heavy_swing"); Phases.Add(P0);
        FSinoMudoBossPhase P1; P1.PhaseId = TEXT("phase_2"); P1.HealthThreshold = 0.33f; P1.AttackId = TEXT("resonance_burst"); Phases.Add(P1);
    }
}
void ASinoMudoBossBase::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    if (TelegraphRemaining > 0.0f) TelegraphRemaining = FMath::Max(0.0f, TelegraphRemaining - DeltaSeconds);
}
float ASinoMudoBossBase::ApplyBossDamage(float BaseDamage, FName Element)
{
    if (bDefeated || !FMath::IsFinite(BaseDamage) || BaseDamage <= 0.0f) return 0.0f;
    const float Multiplier = WeakElements.Contains(Element) ? 1.5f : 1.0f;
    const float Applied = FMath::Min(CurrentHealth, BaseDamage * Multiplier);
    CurrentHealth -= Applied;
    const float Ratio = CurrentHealth / FMath::Max(1.0f, MaxHealth);
    while (Phases.IsValidIndex(PhaseIndex) && Ratio <= Phases[PhaseIndex].HealthThreshold)
    {
        OnPhaseChanged.Broadcast(Phases[PhaseIndex].PhaseId, PhaseIndex);
        ++PhaseIndex;
    }
    if (CurrentHealth <= 0.0f)
    {
        bDefeated = true;
        SetActorTickEnabled(false);
        OnDefeated.Broadcast();
    }
    return Applied;
}
void ASinoMudoBossBase::StartTelegraph(FName AttackId, float Duration)
{
    if (bDefeated || AttackId.IsNone()) return;
    PendingAttack = AttackId;
    TelegraphRemaining = FMath::Clamp(Duration, 0.1f, 8.0f);
    OnTelegraph.Broadcast(PendingAttack);
}
