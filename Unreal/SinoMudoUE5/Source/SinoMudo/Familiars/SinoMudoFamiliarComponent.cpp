#include "Familiars/SinoMudoFamiliarComponent.h"
#include "Engine/World.h"
#include "GameFramework/Character.h"
USinoMudoFamiliarComponent::USinoMudoFamiliarComponent(){PrimaryComponentTick.bCanEverTick=false;}
void USinoMudoFamiliarComponent::BeginPlay(){Super::BeginPlay();if(Progress.IsEmpty()){UnlockFamiliar(ESinoMudoFamiliar::GuideFairy);}SpawnActiveFamiliar();}
FSinoMudoFamiliarProgress* USinoMudoFamiliarComponent::FindProgress(ESinoMudoFamiliar Kind){return Progress.FindByPredicate([Kind](const FSinoMudoFamiliarProgress& P){return P.Kind==Kind;});}
bool USinoMudoFamiliarComponent::UnlockFamiliar(ESinoMudoFamiliar Kind){if(FindProgress(Kind))return false;FSinoMudoFamiliarProgress P;P.Kind=Kind;P.bUnlocked=true;Progress.Add(P);return true;}
bool USinoMudoFamiliarComponent::SetActiveFamiliar(ESinoMudoFamiliar Kind){FSinoMudoFamiliarProgress* P=FindProgress(Kind);if(!P||!P->bUnlocked)return false;ActiveFamiliarId=static_cast<int32>(Kind);SpawnActiveFamiliar();return true;}
void USinoMudoFamiliarComponent::SpawnActiveFamiliar(){if(IsValid(ActiveActor))ActiveActor->Destroy();if(!GetWorld())return;FSinoMudoFamiliarProgress* P=FindProgress(static_cast<ESinoMudoFamiliar>(ActiveFamiliarId));if(!P||!P->bUnlocked)return;FActorSpawnParameters Params;Params.Owner=GetOwner();ActiveActor=GetWorld()->SpawnActor<ASinoMudoFamiliarBase>(ASinoMudoFamiliarBase::StaticClass(),GetOwner()->GetActorLocation()+FVector(0,0,80),FRotator::ZeroRotator,Params);if(ActiveActor)ActiveActor->Configure(P->Kind,P->Level);}
void USinoMudoFamiliarComponent::GrantCombatExperience(int32 Amount){if(Amount<=0)return;FSinoMudoFamiliarProgress* P=FindProgress(static_cast<ESinoMudoFamiliar>(ActiveFamiliarId));if(!P||!P->bUnlocked)return;P->Experience+=Amount;while(P->Level<99&&P->Experience>=P->Level*100){P->Experience-=P->Level*100;++P->Level;}if(ActiveActor)ActiveActor->Configure(P->Kind,P->Level);}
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
    if(Id==TEXT("equipped_blade"))return P->Kind==ESinoMudoFamiliar::AutonomousSword&&P->Level>=50;
    return true;
}
