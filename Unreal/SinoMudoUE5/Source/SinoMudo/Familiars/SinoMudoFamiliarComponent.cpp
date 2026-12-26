#include "Familiars/SinoMudoFamiliarComponent.h"
#include "Engine/World.h"
#include "GameFramework/Character.h"
#include "Combat/SinoMudoCombatComponent.h"
#include "Inventory/SinoMudoInventoryComponent.h"
#include "Forms/SinoMudoFormComponent.h"
#include "Stats/SinoMudoStatsComponent.h"
#include "Stats/SinoMudoStatsComponent.h"
#include "EngineUtils.h"
#include "Kismet/GameplayStatics.h"
#include "World/SinoMudoInteractable.h"
#include "Game/SinoMudoHUD.h"
#include "GameFramework/PlayerController.h"
USinoMudoFamiliarComponent::USinoMudoFamiliarComponent(){PrimaryComponentTick.bCanEverTick=true;PrimaryComponentTick.TickInterval=0.0667f;}
void USinoMudoFamiliarComponent::BeginPlay(){Super::BeginPlay();if(Progress.IsEmpty()){UnlockFamiliar(ESinoMudoFamiliar::GuideFairy);}SpawnActiveFamiliar();}
void USinoMudoFamiliarComponent::TickComponent(float Dt,ELevelTick Type,FActorComponentTickFunction* Fn)
{
    Super::TickComponent(Dt,Type,Fn);
    RestMelodyCooldown=FMath::Max(0.0f,RestMelodyCooldown-Dt);
    ACharacter* C=Cast<ACharacter>(GetOwner());if(!C)return;
    if(static_cast<ESinoMudoFamiliar>(ActiveFamiliarId)==ESinoMudoFamiliar::SingingFairy&&
       RestMelodyCooldown<=0.0f&&C->ActorHasTag(TEXT("SittingAtRest"))&&CanUseSkill(TEXT("rest_song")))
    { if(PlayRestMelody())RestMelodyCooldown=18.0f; }
    const auto Kind=static_cast<ESinoMudoFamiliar>(ActiveFamiliarId);
    if(Kind==ESinoMudoFamiliar::EchoBat){auto* Forms=C->FindComponentByClass<USinoMudoFormComponent>();if(Forms&&Forms->GetActiveForm()!=ESinoMudoForm::Bat){for(auto& Bat:EchoSwarm)if(IsValid(Bat))Bat->Destroy();EchoSwarm.Reset();}if(Forms&&Forms->GetActiveForm()==ESinoMudoForm::Bat&&CanUseSkill(TEXT("synchronized_bats"))){const int32 Desired=GetActiveFamiliarLevel()>=70?4:(GetActiveFamiliarLevel()>=40?2:1);for(int32 i=EchoSwarm.Num();i<Desired;++i){FActorSpawnParameters Params;Params.Owner=C;auto* Bat=C->GetWorld()->SpawnActor<ASinoMudoFamiliarBase>(ASinoMudoFamiliarBase::StaticClass(),C->GetActorLocation()+FVector(0,i*40.0f,100),FRotator::ZeroRotator,Params);if(Bat){Bat->Configure(ESinoMudoFamiliar::EchoBat,GetActiveFamiliarLevel());EchoSwarm.Add(Bat);}}}}
    AttackAccumulator+=Dt;
    if(AttackAccumulator>=1.0f)
    {
        AttackAccumulator=0.0f;
        if(Kind==ESinoMudoFamiliar::AutonomousSword||Kind==ESinoMudoFamiliar::EchoBat||Kind==ESinoMudoFamiliar::DrainingWraith||Kind==ESinoMudoFamiliar::ElementalIncubus||Kind==ESinoMudoFamiliar::MaskedImp)
        {
            TArray<AActor*> Targets;UGameplayStatics::GetAllActorsWithTag(C->GetWorld(),TEXT("SinoMudoEnemy"),Targets);
            AActor* Nearest=nullptr;float Best=700.0f*700.0f;
            for(AActor* A:Targets)if(IsValid(A)){const float D=FVector::DistSquared(A->GetActorLocation(),C->GetActorLocation());if(D<Best){Best=D;Nearest=A;}}
            if(Nearest){const float Base=Kind==ESinoMudoFamiliar::AutonomousSword?13.0f:(Kind==ESinoMudoFamiliar::EchoBat?9.0f:7.0f);ApplyFamiliarHit(Nearest,Base+GetActiveFamiliarLevel()*0.35f);if(Kind==ESinoMudoFamiliar::EchoBat){for(int32 i=0;i<EchoSwarm.Num();++i)if(IsValid(EchoSwarm[i]))if(auto* TargetCombat=Nearest->FindComponentByClass<USinoMudoCombatComponent>())TargetCombat->ApplyHit(5.0f+GetActiveFamiliarLevel()*0.12f,FName(*FGuid::NewGuid().ToString()),C);}}
        }
    }
    SupportAccumulator+=Dt;if(SupportAccumulator<0.5f)return;SupportAccumulator=0.0f;
    auto* PlayerCombat=C->FindComponentByClass<USinoMudoCombatComponent>();auto* Inventory=C->FindComponentByClass<USinoMudoInventoryComponent>();
    if(!PlayerCombat||!Inventory)return;
    if(Kind==ESinoMudoFamiliar::GuideFairy||Kind==ESinoMudoFamiliar::SingingFairy)
    {
        if(PlayerCombat->IsDefeated()&&Inventory->UseConsumable(TEXT("life_fruit")))PlayerCombat->Revive(35.0f);
        else if(PlayerCombat->GetCurrentHealth()<=PlayerCombat->MaxHealth*0.25f&&Inventory->UseConsumable(TEXT("healing_potion")))PlayerCombat->RestoreHealth(35.0f);
        if(auto* Stats=C->FindComponentByClass<USinoMudoStatsComponent>())
        {
            if(Stats->bPoisoned)Stats->ClearStatus(TEXT("poison"));
            if(Stats->bCursed)Stats->ClearStatus(TEXT("curse"));
            if(Stats->bPetrified)Stats->ClearStatus(TEXT("stone"));
        }
        PlayerCombat->ClearDebuffs();
    }
}
FSinoMudoFamiliarProgress* USinoMudoFamiliarComponent::FindProgress(ESinoMudoFamiliar Kind){return Progress.FindByPredicate([Kind](const FSinoMudoFamiliarProgress& P){return P.Kind==Kind;});}
bool USinoMudoFamiliarComponent::UnlockFamiliar(ESinoMudoFamiliar Kind){if(FindProgress(Kind))return false;FSinoMudoFamiliarProgress P;P.Kind=Kind;P.bUnlocked=true;Progress.Add(P);return true;}
bool USinoMudoFamiliarComponent::SetActiveFamiliar(ESinoMudoFamiliar Kind){FSinoMudoFamiliarProgress* P=FindProgress(Kind);if(!P||!P->bUnlocked)return false;ActiveFamiliarId=static_cast<int32>(Kind);SpawnActiveFamiliar();return true;}
void USinoMudoFamiliarComponent::SpawnActiveFamiliar(){if(IsValid(ActiveActor))ActiveActor->Destroy();for(auto& Bat:EchoSwarm)if(IsValid(Bat))Bat->Destroy();EchoSwarm.Reset();if(!GetWorld())return;FSinoMudoFamiliarProgress* P=FindProgress(static_cast<ESinoMudoFamiliar>(ActiveFamiliarId));if(!P||!P->bUnlocked)return;FActorSpawnParameters Params;Params.Owner=GetOwner();ActiveActor=GetWorld()->SpawnActor<ASinoMudoFamiliarBase>(ASinoMudoFamiliarBase::StaticClass(),GetOwner()->GetActorLocation()+FVector(0,0,80),FRotator::ZeroRotator,Params);if(ActiveActor)ActiveActor->Configure(P->Kind,P->Level);if(P->Kind==ESinoMudoFamiliar::AutonomousSword&&P->Level>=50)ActivateFamiliarSkill(TEXT("equipped_blade"));}
void USinoMudoFamiliarComponent::GrantCombatExperience(int32 Amount){if(Amount<=0)return;FSinoMudoFamiliarProgress* P=FindProgress(static_cast<ESinoMudoFamiliar>(ActiveFamiliarId));if(!P||!P->bUnlocked)return;P->Experience+=Amount;while(P->Level<99&&P->Experience>=P->Level*100){P->Experience-=P->Level*100;++P->Level;}if(ActiveActor)ActiveActor->Configure(P->Kind,P->Level);if(P->Kind==ESinoMudoFamiliar::AutonomousSword&&P->Level>=50)ActivateFamiliarSkill(TEXT("equipped_blade"));}
FText USinoMudoFamiliarComponent::GetActiveFamiliarName() const{static const TCHAR* Names[]={TEXT("Fada Guia"),TEXT("Fada Cantora"),TEXT("Íncubo Elemental"),TEXT("Diabinho Mascarado"),TEXT("Espada Autônoma"),TEXT("Morcego Eco"),TEXT("Espectro Drenador")};const int32 I=FMath::Clamp(ActiveFamiliarId,0,6);return FText::FromString(Names[I]);}
int32 USinoMudoFamiliarComponent::GetActiveFamiliarLevel() const{const FSinoMudoFamiliarProgress* P=Progress.FindByPredicate([this](const FSinoMudoFamiliarProgress& X){return static_cast<int32>(X.Kind)==ActiveFamiliarId;});return P?P->Level:0;}
bool USinoMudoFamiliarComponent::CanUseSkill(FName Id) const
{
    const FSinoMudoFamiliarProgress* P=Progress.FindByPredicate([this](const FSinoMudoFamiliarProgress& X){return static_cast<int32>(X.Kind)==ActiveFamiliarId;});
    if(!P||!P->bUnlocked)return false;
    if(Id==TEXT("rest_song"))return P->Kind==ESinoMudoFamiliar::SingingFairy&&P->Level>=5;
    if(Id==TEXT("fire"))return (P->Kind==ESinoMudoFamiliar::ElementalIncubus||P->Kind==ESinoMudoFamiliar::MaskedImp)&&P->Level>=20;
    if(Id==TEXT("ice"))return (P->Kind==ESinoMudoFamiliar::ElementalIncubus||P->Kind==ESinoMudoFamiliar::MaskedImp)&&P->Level>=40;
    if(Id==TEXT("thunder"))return (P->Kind==ESinoMudoFamiliar::ElementalIncubus||P->Kind==ESinoMudoFamiliar::MaskedImp)&&P->Level>=60;
    if(Id==TEXT("synchronized_bats"))return P->Kind==ESinoMudoFamiliar::EchoBat&&P->Level>=20;
    if(Id==TEXT("life_drain"))return P->Kind==ESinoMudoFamiliar::DrainingWraith&&P->Level>=70;
    if(Id==TEXT("equipped_blade")||Id==TEXT("sword_brothers"))return P->Kind==ESinoMudoFamiliar::AutonomousSword&&P->Level>=50;
    return true;
}

bool USinoMudoFamiliarComponent::PlayRestMelody()
{
    if(!CanUseSkill(TEXT("rest_song")))return false;
    ACharacter* C=Cast<ACharacter>(GetOwner());if(!C||!C->ActorHasTag(TEXT("SittingAtRest")))return false;
    if(auto* Stats=C->FindComponentByClass<USinoMudoStatsComponent>())
    {
        if(Stats->bPoisoned)Stats->ClearStatus(TEXT("poison"));
        if(Stats->bCursed)Stats->ClearStatus(TEXT("curse"));
        if(Stats->bPetrified)Stats->ClearStatus(TEXT("stone"));
    }
    if(auto* P=C->FindComponentByClass<USinoMudoCombatComponent>())P->ClearDebuffs();
    if(auto* F=C->FindComponentByClass<USinoMudoFormComponent>())F->RestoreMP(25.0f);
    if(UWorld* World=C->GetWorld())if(APlayerController* PC=World->GetFirstPlayerController())if(ASinoMudoHUD* HUD=Cast<ASinoMudoHUD>(PC->GetHUD()))HUD->ShowSubtitle(TEXT("Fada Cantora"),FText::FromString(TEXT("Noturno Acústico")),4.0f);
    return true;
}
bool USinoMudoFamiliarComponent::ActivateFamiliarSkill(FName Id)
{
    if(!CanUseSkill(Id))return false;
    ACharacter* C=Cast<ACharacter>(GetOwner());if(!C||!C->GetWorld())return false;
    const auto Kind=static_cast<ESinoMudoFamiliar>(ActiveFamiliarId);
    if(Id==TEXT("reveal_fragile")&&(Kind==ESinoMudoFamiliar::GuideFairy||Kind==ESinoMudoFamiliar::SingingFairy)){TArray<AActor*> Walls;UGameplayStatics::GetAllActorsWithTag(C->GetWorld(),TEXT("FragileBarrier"),Walls);bool bFound=false;for(AActor* A:Walls)if(IsValid(A)&&FVector::DistSquared(A->GetActorLocation(),C->GetActorLocation())<2200.0f*2200.0f){A->SetActorHiddenInGame(false);bFound=true;}return bFound;}
    if((Id==TEXT("remote_switch")||Id==TEXT("hidden_lever"))&&(Kind==ESinoMudoFamiliar::ElementalIncubus||Kind==ESinoMudoFamiliar::MaskedImp))
    {
        TArray<AActor*> Switches;UGameplayStatics::GetAllActorsWithTag(C->GetWorld(),TEXT("RemoteSwitch"),Switches);
        for(AActor* A:Switches)if(IsValid(A)&&FVector::DistSquared(A->GetActorLocation(),C->GetActorLocation())<2500.0f*2500.0f){A->Tags.AddUnique(TEXT("Activated"));return true;}return false;
    }
    if(Id==TEXT("synchronized_bats"))
    {
        auto* Forms=C->FindComponentByClass<USinoMudoFormComponent>();if(!Forms||Forms->GetActiveForm()!=ESinoMudoForm::Bat)return false;
        const int32 Count=GetActiveFamiliarLevel()>=70?4:(GetActiveFamiliarLevel()>=40?2:1);
        for(int32 i=EchoSwarm.Num();i<Count;++i){FActorSpawnParameters P;P.Owner=C;auto* Bat=C->GetWorld()->SpawnActor<ASinoMudoFamiliarBase>(ASinoMudoFamiliarBase::StaticClass(),C->GetActorLocation()+FVector(0,i*35.0f,100),FRotator::ZeroRotator,P);if(Bat){Bat->Configure(ESinoMudoFamiliar::EchoBat,GetActiveFamiliarLevel());EchoSwarm.Add(Bat);}}
        return EchoSwarm.Num()>0;
    }
    if(Id==TEXT("equipped_blade")&&Kind==ESinoMudoFamiliar::AutonomousSword){if(auto* I=C->FindComponentByClass<USinoMudoInventoryComponent>())return I->EquipItem(ESinoMudoEquipmentSlot::RightHand,TEXT("autonomous_sword"));}
    if(Id==TEXT("sword_brothers")&&Kind==ESinoMudoFamiliar::AutonomousSword)
    {
        TArray<AActor*> Targets;UGameplayStatics::GetAllActorsWithTag(C->GetWorld(),TEXT("SinoMudoEnemy"),Targets);
        bool bHit=false;
        for(AActor* Target:Targets)if(IsValid(Target)&&FVector::DistSquared(Target->GetActorLocation(),C->GetActorLocation())<1800.0f*1800.0f)
            if(auto* Combat=Target->FindComponentByClass<USinoMudoCombatComponent>())
                bHit|=Combat->ApplyHit(45.0f+GetActiveFamiliarLevel()*0.8f,FName(*FGuid::NewGuid().ToString()),C);
        if(auto* PlayerCombat=C->FindComponentByClass<USinoMudoCombatComponent>())PlayerCombat->GrantInvulnerability(1.2f);
        return bHit;
    }
    if(Id==TEXT("fire")||Id==TEXT("ice")||Id==TEXT("thunder")){TArray<AActor*> Targets;UGameplayStatics::GetAllActorsWithTag(C->GetWorld(),TEXT("SinoMudoEnemy"),Targets);const float Damage=Id==TEXT("fire")?28.0f:(Id==TEXT("ice")?22.0f:36.0f);bool bHit=false;for(AActor* A:Targets)if(IsValid(A)&&FVector::DistSquared(A->GetActorLocation(),C->GetActorLocation())<950.0f*950.0f)if(auto* Combat=A->FindComponentByClass<USinoMudoCombatComponent>())bHit|=Combat->ApplyHit(Damage,FName(*FGuid::NewGuid().ToString()),C);return bHit;}
    return false;
}
bool USinoMudoFamiliarComponent::ApplyFamiliarHit(AActor* Target,float Damage)
{
    if(!IsValid(Target)||!FMath::IsFinite(Damage)||Damage<=0)return false;
    ACharacter* C=Cast<ACharacter>(GetOwner());if(!C)return false;
    auto* TargetCombat=Target->FindComponentByClass<USinoMudoCombatComponent>();if(!TargetCombat)return false;
    const FName AttackId(*FGuid::NewGuid().ToString());const bool bHit=TargetCombat->ApplyHit(Damage,AttackId,C);
    if(bHit&&TargetCombat->IsDefeated())GrantCombatExperience(15);
    if(bHit&&static_cast<ESinoMudoFamiliar>(ActiveFamiliarId)==ESinoMudoFamiliar::DrainingWraith&&CanUseSkill(TEXT("life_drain")))
        if(auto* PlayerCombat=C->FindComponentByClass<USinoMudoCombatComponent>())PlayerCombat->RestoreHealth(8.0f);
    return bHit;
}
