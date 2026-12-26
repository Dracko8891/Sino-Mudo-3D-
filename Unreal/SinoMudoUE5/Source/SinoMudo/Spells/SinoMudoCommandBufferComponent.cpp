#include "Spells/SinoMudoCommandBufferComponent.h"
#include "Combat/SinoMudoCombatComponent.h"
#include "Forms/SinoMudoFormComponent.h"
#include "Familiars/SinoMudoFamiliarComponent.h"
#include "Stats/SinoMudoStatsComponent.h"
#include "GameFramework/Character.h"
#include "Engine/World.h"
#include "EngineUtils.h"
#include "Kismet/GameplayStatics.h"
#include "TimerManager.h"

USinoMudoCommandBufferComponent::USinoMudoCommandBufferComponent()
{
    PrimaryComponentTick.bCanEverTick=false;
}
void USinoMudoCommandBufferComponent::ClearBuffer(){Inputs.Reset();LastInputTime=0.0f;}
bool USinoMudoCommandBufferComponent::PushInput(ESinoMudoCommandInput Input)
{
    UWorld* World=GetWorld(); if(!World)return false;
    const float Now=World->GetTimeSeconds();
    if(!Inputs.IsEmpty()&&Now-LastInputTime>InputGapWindow)Inputs.Reset();
    Inputs.Add(Input);
    if(Inputs.Num()>12)Inputs.RemoveAt(0,Inputs.Num()-12);
    LastInputTime=Now;
    return TryExecuteBufferedSpell();
}
bool USinoMudoCommandBufferComponent::PushHorizontalInput(bool bRight)
{
    const AActor* Owner=GetOwner(); if(!Owner)return false;
    const bool bFacingRight=Owner->GetActorForwardVector().X>=0.0f;
    return PushInput(bRight==bFacingRight?ESinoMudoCommandInput::Forward:ESinoMudoCommandInput::Back);
}
bool USinoMudoCommandBufferComponent::PushVerticalInput(bool bUp)
{
    return PushInput(bUp?ESinoMudoCommandInput::Up:ESinoMudoCommandInput::Down);
}
bool USinoMudoCommandBufferComponent::PushDiagonalInput(bool bUp,bool bRight)
{
    const AActor* Owner=GetOwner(); if(!Owner)return false;
    const bool bFacingRight=Owner->GetActorForwardVector().X>=0.0f;
    const bool bForward=bRight==bFacingRight;
    if(!Inputs.IsEmpty()&&GetWorld()&&GetWorld()->GetTimeSeconds()-LastInputTime<0.15f)
    {
        const ESinoMudoCommandInput Previous=Inputs.Last();
        if((bForward&&Previous==ESinoMudoCommandInput::Forward)||(!bForward&&Previous==ESinoMudoCommandInput::Back))Inputs.Pop();
    }
    const ESinoMudoCommandInput Input=bUp
        ?(bForward?ESinoMudoCommandInput::UpForward:ESinoMudoCommandInput::UpBack)
        :(bForward?ESinoMudoCommandInput::DownForward:ESinoMudoCommandInput::DownBack);
    return PushInput(Input);
}
bool USinoMudoCommandBufferComponent::PushAttackInput(){return PushInput(ESinoMudoCommandInput::Attack);}
void USinoMudoCommandBufferComponent::PushJumpPressed(){PushInput(ESinoMudoCommandInput::JumpPress);}
void USinoMudoCommandBufferComponent::PushJumpReleased(){PushInput(ESinoMudoCommandInput::JumpRelease);}
bool USinoMudoCommandBufferComponent::PushHoldUp(){return PushInput(ESinoMudoCommandInput::HoldUp);}
void USinoMudoCommandBufferComponent::BeginUpHold(){if(GetWorld()){UpHoldStartedAt=GetWorld()->GetTimeSeconds();bUpHoldActive=true;}}
bool USinoMudoCommandBufferComponent::EndUpHold()
{
    if(!GetWorld()||!bUpHoldActive)return false;
    const float Held=GetWorld()->GetTimeSeconds()-UpHoldStartedAt;bUpHoldActive=false;
    return Held>=1.5f?PushInput(ESinoMudoCommandInput::HoldUp):PushInput(ESinoMudoCommandInput::Up);
}
bool USinoMudoCommandBufferComponent::PushDownForward(){return PushInput(ESinoMudoCommandInput::DownForward);}
bool USinoMudoCommandBufferComponent::Matches(const TArray<ESinoMudoCommandInput>& Seq)const
{
    if(Inputs.Num()<Seq.Num())return false;
    const int32 Start=Inputs.Num()-Seq.Num();
    for(int32 i=0;i<Seq.Num();++i)if(Inputs[Start+i]!=Seq[i])return false;
    return true;
}
bool USinoMudoCommandBufferComponent::TryExecuteBufferedSpell()
{
    const TPair<FName,TArray<ESinoMudoCommandInput>> Spells[]={
      {TEXT("sword_brothers"),{ESinoMudoCommandInput::Down,ESinoMudoCommandInput::DownForward,ESinoMudoCommandInput::Forward,ESinoMudoCommandInput::UpForward,ESinoMudoCommandInput::HoldUp,ESinoMudoCommandInput::Down,ESinoMudoCommandInput::Attack}},
      {TEXT("soul_steal"),{ESinoMudoCommandInput::Back,ESinoMudoCommandInput::Forward,ESinoMudoCommandInput::DownForward,ESinoMudoCommandInput::Down,ESinoMudoCommandInput::DownBack,ESinoMudoCommandInput::Back,ESinoMudoCommandInput::Forward,ESinoMudoCommandInput::Attack}},
      {TEXT("wing_smash"),{ESinoMudoCommandInput::JumpPress,ESinoMudoCommandInput::Up,ESinoMudoCommandInput::UpBack,ESinoMudoCommandInput::Back,ESinoMudoCommandInput::DownBack,ESinoMudoCommandInput::Down,ESinoMudoCommandInput::DownForward,ESinoMudoCommandInput::Forward,ESinoMudoCommandInput::JumpRelease}},
      {TEXT("dark_metamorphosis"),{ESinoMudoCommandInput::Back,ESinoMudoCommandInput::UpBack,ESinoMudoCommandInput::Up,ESinoMudoCommandInput::UpForward,ESinoMudoCommandInput::Forward,ESinoMudoCommandInput::Attack}},
      {TEXT("tetra_spirit"),{ESinoMudoCommandInput::HoldUp,ESinoMudoCommandInput::UpForward,ESinoMudoCommandInput::Forward,ESinoMudoCommandInput::DownForward,ESinoMudoCommandInput::Down,ESinoMudoCommandInput::Attack}},
      {TEXT("hellfire"),{ESinoMudoCommandInput::Up,ESinoMudoCommandInput::Down,ESinoMudoCommandInput::DownForward,ESinoMudoCommandInput::Forward,ESinoMudoCommandInput::Attack}},
      {TEXT("summon_spirit"),{ESinoMudoCommandInput::Back,ESinoMudoCommandInput::Forward,ESinoMudoCommandInput::Up,ESinoMudoCommandInput::Down,ESinoMudoCommandInput::Attack}},
      {TEXT("wolf_charge"),{ESinoMudoCommandInput::Down,ESinoMudoCommandInput::DownForward,ESinoMudoCommandInput::Forward,ESinoMudoCommandInput::Attack}}
    };
    for(const auto& Spell:Spells)
    {
        if(Matches(Spell.Value))
        {
            const bool bCast=ExecuteSpell(Spell.Key);
            ClearBuffer();
            return bCast;
        }
    }
    return false;
}
bool USinoMudoCommandBufferComponent::ApplyMagicDamage(float Damage,float Radius,bool bAllTargets,float HealFraction)
{
    AActor* Owner=GetOwner(); if(!Owner||!GetWorld())return false;
    TArray<AActor*> Targets; UGameplayStatics::GetAllActorsWithTag(GetWorld(),TEXT("SinoMudoEnemy"),Targets);
    AActor* Nearest=nullptr; float Best=Radius*Radius; float Total=0.0f; bool bHit=false;
    for(AActor* Target:Targets)
    {
        if(!IsValid(Target))continue;
        const float Dist=FVector::DistSquared(Target->GetActorLocation(),Owner->GetActorLocation());
        if(Dist>Radius*Radius)continue;
        if(Dist<Best){Best=Dist;Nearest=Target;}
        if(!bAllTargets)continue;
        if(auto* Combat=Target->FindComponentByClass<USinoMudoCombatComponent>())
            if(Combat->ApplyHit(Damage,FName(*FGuid::NewGuid().ToString()),Owner)){Total+=Damage;bHit=true;}
    }
    if(!bAllTargets&&Nearest)
        if(auto* Combat=Nearest->FindComponentByClass<USinoMudoCombatComponent>())
            if(Combat->ApplyHit(Damage,FName(*FGuid::NewGuid().ToString()),Owner)){Total=Damage;bHit=true;}
    if(bHit&&HealFraction>0.0f)
        if(auto* PlayerCombat=Owner->FindComponentByClass<USinoMudoCombatComponent>())PlayerCombat->RestoreHealth(Total*HealFraction);
    return bHit;
}
bool USinoMudoCommandBufferComponent::ExecuteSpell(FName Id)
{
    AActor* Owner=GetOwner(); if(!Owner)return false;
    auto* Form=Owner->FindComponentByClass<USinoMudoFormComponent>();
    auto* Stats=Owner->FindComponentByClass<USinoMudoStatsComponent>();
    auto* Familiar=Owner->FindComponentByClass<USinoMudoFamiliarComponent>();
    auto Spend=[&](float Cost){return Stats?Stats->ConsumeMana(Cost):(Form&&Form->SpendMP(Cost));};
    bool bSuccess=false;
    if(Id==TEXT("wolf_charge"))bSuccess=Form&&Form->PerformWolfCharge();
    else if(Id==TEXT("wing_smash"))bSuccess=Form&&Form->PerformWingSmash();
    else if(Id==TEXT("sword_brothers"))
    {
        if(Familiar&&Familiar->CanUseSkill(TEXT("sword_brothers"))&&Spend(30.0f))bSuccess=Familiar->ActivateFamiliarSkill(TEXT("sword_brothers"));
    }
    else if(Id==TEXT("summon_spirit")&&Spend(5.0f))bSuccess=ApplyMagicDamage(Stats?Stats->GetMagicDamage(24.0f):24.0f,1500.0f,false);
    else if(Id==TEXT("dark_metamorphosis")&&Spend(10.0f))
    {
        Owner->Tags.AddUnique(TEXT("DarkMetamorphosis"));
        TWeakObjectPtr<AActor> WeakOwner(Owner);
        if(GetWorld())GetWorld()->GetTimerManager().SetTimer(MetamorphosisTimer,FTimerDelegate::CreateWeakLambda(this,[WeakOwner](){if(WeakOwner.IsValid())WeakOwner->Tags.Remove(TEXT("DarkMetamorphosis"));}),20.0f,false);
        bSuccess=true;
    }
    else if(Id==TEXT("hellfire")&&Spend(15.0f))
    {
        Owner->SetActorLocation(Owner->GetActorLocation()+Owner->GetActorForwardVector()*360.0f,true);
        ApplyMagicDamage(Stats?Stats->GetMagicDamage(34.0f):34.0f,720.0f,true); bSuccess=true;
    }
    else if(Id==TEXT("tetra_spirit")&&Spend(20.0f))bSuccess=ApplyMagicDamage(Stats?Stats->GetMagicDamage(30.0f):30.0f,1700.0f,true);
    else if(Id==TEXT("soul_steal")&&Spend(50.0f))
    {
        bSuccess=ApplyMagicDamage(Stats?Stats->GetMagicDamage(42.0f):42.0f,2200.0f,true,0.45f);
        TArray<AActor*> Walls;UGameplayStatics::GetAllActorsWithTag(GetWorld(),TEXT("FragileBarrier"),Walls);
        for(AActor* Wall:Walls)if(IsValid(Wall)&&FVector::DistSquared(Wall->GetActorLocation(),Owner->GetActorLocation())<2200.0f*2200.0f)Wall->SetActorHiddenInGame(false);
    }
    if(bSuccess)LastSpellId=Id;
    return bSuccess;
}
