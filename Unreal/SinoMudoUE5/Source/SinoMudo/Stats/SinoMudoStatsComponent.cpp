#include "Stats/SinoMudoStatsComponent.h"
#include "Combat/SinoMudoCombatComponent.h"
#include "Forms/SinoMudoFormComponent.h"
#include "Inventory/SinoMudoInventoryComponent.h"
#include "GameFramework/Character.h"

USinoMudoStatsComponent::USinoMudoStatsComponent()
{
    PrimaryComponentTick.bCanEverTick=true;
    PrimaryComponentTick.TickInterval=0.2f;
}
void USinoMudoStatsComponent::BeginPlay()
{
    Super::BeginPlay();
    SynchronizeRuntimeComponents();
}
void USinoMudoStatsComponent::TickComponent(float Dt,ELevelTick Type,FActorComponentTickFunction* Fn)
{
    Super::TickComponent(Dt,Type,Fn);
    SyncAccumulator+=Dt;
    if(SyncAccumulator>=0.2f){SyncAccumulator=0.0f;SynchronizeRuntimeComponents();}
}
void USinoMudoStatsComponent::SynchronizeRuntimeComponents()
{
    AActor* Owner=GetOwner(); if(!Owner)return;
    if(auto* Combat=Owner->FindComponentByClass<USinoMudoCombatComponent>())
    {
        Combat->MaxHealth=FMath::Max(1.0f,MaxHP);
        CurrentHP=Combat->GetCurrentHealth();
    }
    if(auto* Forms=Owner->FindComponentByClass<USinoMudoFormComponent>())
    {
        Forms->MaxMP=FMath::Max(1.0f,MaxMP);
        CurrentMP=Forms->GetCurrentMP();
    }
    if(auto* Inventory=Owner->FindComponentByClass<USinoMudoInventoryComponent>())
    {
        Hearts=Inventory->Hearts;
    }
}
void USinoMudoStatsComponent::AddExperience(int32 Amount)
{
    if(Amount<=0||Level>=99)return;
    Experience+=Amount;
    while(Level<99&&Experience>=Level*100)
    {
        Experience-=Level*100;
        ++Level;
        MaxHP+=5.0f; MaxMP+=2.0f;
        STR+=1; CON+=1; INT+=1; LCK+=1;
    }
    SynchronizeRuntimeComponents();
}
bool USinoMudoStatsComponent::ApplyDamage(float RawDamage)
{
    if(!FMath::IsFinite(RawDamage)||RawDamage<=0.0f)return false;
    AActor* Owner=GetOwner(); if(!Owner)return false;
    auto* Combat=Owner->FindComponentByClass<USinoMudoCombatComponent>();
    if(!Combat)return false;
    const float Effective=RawDamage*(bPetrified?2.0f:1.0f)*(1.0f-GetDamageReduction());
    return Combat->ApplyHit(Effective,FName(*FGuid::NewGuid().ToString()),Owner);
}
bool USinoMudoStatsComponent::RestoreHealth(float Amount)
{
    if(!FMath::IsFinite(Amount)||Amount<=0.0f)return false;
    auto* Combat=GetOwner()?GetOwner()->FindComponentByClass<USinoMudoCombatComponent>():nullptr;
    return Combat&&Combat->RestoreHealth(Amount);
}
bool USinoMudoStatsComponent::RestoreMana(float Amount)
{
    if(!FMath::IsFinite(Amount)||Amount<=0.0f)return false;
    auto* Forms=GetOwner()?GetOwner()->FindComponentByClass<USinoMudoFormComponent>():nullptr;
    if(!Forms)return false;
    Forms->RestoreMP(Amount); return true;
}
bool USinoMudoStatsComponent::ConsumeMana(float Amount)
{
    if(!FMath::IsFinite(Amount)||Amount<=0.0f)return false;
    auto* Forms=GetOwner()?GetOwner()->FindComponentByClass<USinoMudoFormComponent>():nullptr;
    return Forms&&Forms->SpendMP(Amount);
}
void USinoMudoStatsComponent::AddHearts(int32 Amount)
{
    if(Amount<=0)return;
    if(auto* Inventory=GetOwner()?GetOwner()->FindComponentByClass<USinoMudoInventoryComponent>():nullptr)
        Inventory->Hearts=FMath::Clamp(Inventory->Hearts+Amount,0,9999);
    SynchronizeRuntimeComponents();
}
bool USinoMudoStatsComponent::ConsumeHearts(int32 Amount)
{
    if(Amount<=0)return false;
    auto* Inventory=GetOwner()?GetOwner()->FindComponentByClass<USinoMudoInventoryComponent>():nullptr;
    if(!Inventory||Inventory->Hearts<Amount)return false;
    Inventory->Hearts-=Amount; SynchronizeRuntimeComponents(); return true;
}
void USinoMudoStatsComponent::ApplyStatus(FName Id)
{
    if(Id==TEXT("poison"))bPoisoned=true;
    else if(Id==TEXT("curse"))bCursed=true;
    else if(Id==TEXT("stone"))
    {
        bPetrified=true;
        if(ACharacter* Character=Cast<ACharacter>(GetOwner()))
        {
            if(UCharacterMovementComponent* Movement=Character->GetCharacterMovement())
            {if(!bMovementFrozenByPetrify)PreviousMovementMode=Movement->MovementMode;Movement->DisableMovement();bMovementFrozenByPetrify=true;}
        }
    }
    if(auto* Combat=GetOwner()?GetOwner()->FindComponentByClass<USinoMudoCombatComponent>():nullptr)Combat->AddDebuff(Id);
}
void USinoMudoStatsComponent::ClearStatus(FName Id)
{
    if(Id==TEXT("poison"))bPoisoned=false;
    else if(Id==TEXT("curse"))bCursed=false;
    else if(Id==TEXT("stone"))
    {
        bPetrified=false;
        if(bMovementFrozenByPetrify)
        {
            if(ACharacter* Character=Cast<ACharacter>(GetOwner()))
                if(UCharacterMovementComponent* Movement=Character->GetCharacterMovement())
                    Movement->SetMovementMode(PreviousMovementMode==MOVE_None?MOVE_Walking:PreviousMovementMode);
            bMovementFrozenByPetrify=false;
        }
    }
    if(auto* Combat=GetOwner()?GetOwner()->FindComponentByClass<USinoMudoCombatComponent>():nullptr)Combat->RemoveDebuff(Id);
}
void USinoMudoStatsComponent::GrantPerfectPrologueBonus()
{
    if(bPerfectPrologueBonusGranted)return;
    bPerfectPrologueBonusGranted=true; STR+=5; CON+=5; INT+=5; LCK+=5;
}
void USinoMudoStatsComponent::RestoreSnapshot(int32 InLevel,int32 InXP,float InMaxHP,float InHP,float InMaxMP,float InMP,int32 InSTR,int32 InCON,int32 InINT,int32 InLCK,bool bInBonusGranted)
{
    Level=FMath::Clamp(InLevel,1,99); Experience=FMath::Max(0,InXP);
    MaxHP=FMath::Max(1.0f,InMaxHP); CurrentHP=FMath::Clamp(InHP,0.0f,MaxHP);
    MaxMP=FMath::Max(1.0f,InMaxMP); CurrentMP=FMath::Clamp(InMP,0.0f,MaxMP);
    STR=FMath::Clamp(InSTR,1,999); CON=FMath::Clamp(InCON,1,999);
    INT=FMath::Clamp(InINT,1,999); LCK=FMath::Clamp(InLCK,1,999);
    bPerfectPrologueBonusGranted=bInBonusGranted;
    if(auto* Combat=GetOwner()?GetOwner()->FindComponentByClass<USinoMudoCombatComponent>():nullptr)
    {
        Combat->MaxHealth=MaxHP;
        Combat->SetHealthForSave(CurrentHP);
    }
    if(auto* Forms=GetOwner()?GetOwner()->FindComponentByClass<USinoMudoFormComponent>():nullptr)
    {
        Forms->MaxMP=MaxMP;
        Forms->SetCurrentMP(CurrentMP);
    }
    SynchronizeRuntimeComponents();
}
float USinoMudoStatsComponent::GetPhysicalDamage(float Base)const
{
    if(bCursed)return 0.0f; const float StatusScale=bPoisoned?0.5f:1.0f; return FMath::Max(0.0f,Base)*StatusScale*(1.0f+FMath::Clamp(STR,1,999)*0.025f);
}
float USinoMudoStatsComponent::GetMagicDamage(float Base)const
{
    const float StatusScale=bPoisoned?0.5f:1.0f; return FMath::Max(0.0f,Base)*StatusScale*(1.0f+FMath::Clamp(INT,1,999)*0.03f);
}
float USinoMudoStatsComponent::GetRareDropMultiplier()const
{
    return 1.0f+FMath::Clamp(LCK,1,999)*0.015f;
}
float USinoMudoStatsComponent::GetDamageReduction()const
{
    return FMath::Clamp(CON*0.004f,0.0f,0.65f);
}
