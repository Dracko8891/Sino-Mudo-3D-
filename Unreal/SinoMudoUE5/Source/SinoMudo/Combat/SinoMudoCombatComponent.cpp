#include "Combat/SinoMudoCombatComponent.h"

#include "Engine/World.h"
#include "GameFramework/Actor.h"
#include "TimerManager.h"
#include "Forms/SinoMudoFormComponent.h"
#include "Inventory/SinoMudoInventoryComponent.h"

USinoMudoCombatComponent::USinoMudoCombatComponent()
{
    PrimaryComponentTick.bCanEverTick = false;
}

void USinoMudoCombatComponent::BeginPlay()
{
    Super::BeginPlay();
    MaxHealth = FMath::Max(1.0f, MaxHealth);
    CurrentHealth = MaxHealth;
    bDefeated = false;
    OnHealthChanged.Broadcast(CurrentHealth, MaxHealth);
}

bool USinoMudoCombatComponent::ApplyHit(
    float Damage,
    FName AttackInstanceId,
    AActor* DamageSource)
{
    if (!FMath::IsFinite(Damage) || Damage <= 0.0f ||
        AttackInstanceId.IsNone() || bInvulnerable || bDefeated ||
        RecentAttackInstances.Contains(AttackInstanceId))
    {
        return false;
    }

    if (!IsValid(DamageSource) || !IsValid(GetOwner()))
    {
        return false;
    }

    RecentAttackInstances.Add(AttackInstanceId);
    constexpr int32 MaxRememberedAttackInstances = 64;
    if (RecentAttackInstances.Num() > MaxRememberedAttackInstances)
    {
        RecentAttackInstances.RemoveAt(0, RecentAttackInstances.Num() - MaxRememberedAttackInstances);
    }

    if (USinoMudoFormComponent* Forms=GetOwner()->FindComponentByClass<USinoMudoFormComponent>()) { float Remaining=Damage; if(Forms->TryAbsorbDamage(Remaining)&&Remaining<=KINDA_SMALL_NUMBER)return true; Damage=Remaining; }
    if (USinoMudoInventoryComponent* Inventory=GetOwner()->FindComponentByClass<USinoMudoInventoryComponent>()) Damage*=Inventory->GetMagicGuardMultiplier();
    CurrentHealth = FMath::Clamp(CurrentHealth - Damage, 0.0f, MaxHealth);
    OnHealthChanged.Broadcast(CurrentHealth, MaxHealth);

    if (CurrentHealth <= 0.0f)
    {
        bDefeated = true;
        GetWorld()->GetTimerManager().ClearTimer(InvulnerabilityTimer);
        bInvulnerable = false;
        OnDefeated.Broadcast(GetOwner());
    }

    return true;
}

void USinoMudoCombatComponent::GrantInvulnerability(float DurationSeconds)
{
    if (bDefeated || !GetWorld() || !FMath::IsFinite(DurationSeconds) || DurationSeconds <= 0.0f)
    {
        return;
    }

    bInvulnerable = true;
    GetWorld()->GetTimerManager().ClearTimer(InvulnerabilityTimer);
    GetWorld()->GetTimerManager().SetTimer(
        InvulnerabilityTimer,
        this,
        &USinoMudoCombatComponent::EndInvulnerability,
        FMath::Clamp(DurationSeconds, 0.01f, 2.0f),
        false);
}

void USinoMudoCombatComponent::EndInvulnerability()
{
    bInvulnerable = false;
}

bool USinoMudoCombatComponent::RestoreHealth(float Amount){if(!FMath::IsFinite(Amount)||Amount<=0||bDefeated)return false;float Old=CurrentHealth;CurrentHealth=FMath::Min(MaxHealth,CurrentHealth+Amount);if(CurrentHealth>Old)OnHealthChanged.Broadcast(CurrentHealth,MaxHealth);return CurrentHealth>Old;}
bool USinoMudoCombatComponent::Revive(float Amount){if(!bDefeated||!FMath::IsFinite(Amount)||Amount<=0)return false;bDefeated=false;CurrentHealth=FMath::Clamp(Amount,1.0f,MaxHealth);OnHealthChanged.Broadcast(CurrentHealth,MaxHealth);return true;}
void USinoMudoCombatComponent::ClearDebuffs(){ActiveDebuffs.Reset();}
void USinoMudoCombatComponent::AddDebuff(FName Id){if(!Id.IsNone())ActiveDebuffs.AddUnique(Id);}

void USinoMudoCombatComponent::SetHealthForSave(float Health)
{
    if(!FMath::IsFinite(Health))return;
    CurrentHealth=FMath::Clamp(Health,0.0f,MaxHealth);
    bDefeated=CurrentHealth<=0.0f;
    OnHealthChanged.Broadcast(CurrentHealth,MaxHealth);
}

void USinoMudoCombatComponent::RemoveDebuff(FName DebuffId)
{
    if(!DebuffId.IsNone())ActiveDebuffs.Remove(DebuffId);
}
