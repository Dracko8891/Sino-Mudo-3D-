#include "Inventory/SinoMudoInventoryComponent.h"
#include "Character/SinoMudoCharacter.h"
#include "Forms/SinoMudoFormComponent.h"
#include "Acoustics/SinoMudoAcousticComponent.h"
#include "Forms/SinoMudoFormComponent.h"
#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Components/CapsuleComponent.h"
#include "EngineUtils.h"
#include "Combat/SinoMudoCombatComponent.h"
#include "Kismet/GameplayStatics.h"
#include "TimerManager.h"
USinoMudoInventoryComponent::USinoMudoInventoryComponent(){PrimaryComponentTick.bCanEverTick=false;}
bool USinoMudoInventoryComponent::EquipItem(ESinoMudoEquipmentSlot Slot,FName Id){if(Id.IsNone())return false;FSinoMudoEquippedItem* Existing=EquippedItems.FindByPredicate([Slot](const FSinoMudoEquippedItem& X){return X.Slot==Slot;});if(Existing)Existing->ItemId=Id;else{FSinoMudoEquippedItem X;X.Slot=Slot;X.ItemId=Id;EquippedItems.Add(X);}return true;}
bool USinoMudoInventoryComponent::UnequipSlot(ESinoMudoEquipmentSlot Slot){return EquippedItems.RemoveAll([Slot](const FSinoMudoEquippedItem& X){return X.Slot==Slot;})>0;}
bool USinoMudoInventoryComponent::UnlockRelic(ESinoMudoRelic R){if(Relics.Contains(R))return false;Relics.Add(R);return true;}
bool USinoMudoInventoryComponent::HasRelic(ESinoMudoRelic R)const{return Relics.Contains(R);}
void USinoMudoInventoryComponent::AddConsumable(FName Id,int32 Count){if(!Id.IsNone()&&Count>0){int32 Multiplier=1;for(const FSinoMudoEquippedItem& E:EquippedItems)if(E.Slot==ESinoMudoEquipmentSlot::AccessoryTwo&&E.ItemId==TEXT("consumable_doubler"))Multiplier=2;Consumables.FindOrAdd(Id)+=Count*Multiplier;}}
bool USinoMudoInventoryComponent::UseConsumable(FName Id){int32* N=Consumables.Find(Id);if(!N||*N<=0)return false;--(*N);return true;}
bool USinoMudoInventoryComponent::UseSubWeapon(ESinoMudoSubWeapon W)
{
 ACharacter* C=Cast<ACharacter>(GetOwner());if(!C||!C->GetWorld())return false;
 const int32 Cost=(W==ESinoMudoSubWeapon::StasisChronometer)?5:2;
 if(Hearts<Cost)return false;Hearts-=Cost;
 if(W==ESinoMudoSubWeapon::StasisChronometer){for(TActorIterator<AActor> It(C->GetWorld());It;++It)if(AActor* A=*It)if(A!=C&&A->ActorHasTag(TEXT("SinoMudoEnemy")))A->CustomTimeDilation=0.15f;return true;}
 if(W==ESinoMudoSubWeapon::SonicBoomerang){if(auto* A=C->FindComponentByClass<USinoMudoAcousticComponent>())return A->EmitAcousticEvent(ESinoMudoAcousticEvent::EchoPulse,660.0f,0.9f,1200.0f);return false;}
 return true;
}
FText USinoMudoInventoryComponent::GetEquipmentSummary()const{FString S;static const TCHAR* Names[]={TEXT("Direita"),TEXT("Esquerda"),TEXT("Cabeça"),TEXT("Armadura"),TEXT("Capa"),TEXT("Acessório 1"),TEXT("Acessório 2")};for(const auto& X:EquippedItems)S+=FString::Printf(TEXT("%s: %s  "),Names[static_cast<int32>(X.Slot)],*X.ItemId.ToString());return FText::FromString(S.IsEmpty()?TEXT("Equipamentos vazios"):S);}

float USinoMudoInventoryComponent::GetWeaponDamageMultiplier()const
{
 float M=HasRelic(ESinoMudoRelic::DamageOrb)?1.15f:1.0f;
 for(const FSinoMudoEquippedItem& E:EquippedItems){if(E.Slot==ESinoMudoEquipmentSlot::RightHand){if(E.ItemId==TEXT("elemental_sword"))M*=1.12f;else if(E.ItemId==TEXT("drain_sword"))M*=1.08f;else if(E.ItemId==TEXT("rapid_blade"))M*=0.82f;}if((E.Slot==ESinoMudoEquipmentSlot::AccessoryOne||E.Slot==ESinoMudoEquipmentSlot::AccessoryTwo)&&(E.ItemId==TEXT("ring_fire")||E.ItemId==TEXT("ring_ice")||E.ItemId==TEXT("ring_thunder")))M*=1.05f;}
 return M;
}
int32 USinoMudoInventoryComponent::GetWeaponHitCount()const
{
 for(const FSinoMudoEquippedItem& E:EquippedItems)if(E.Slot==ESinoMudoEquipmentSlot::RightHand&&E.ItemId==TEXT("rapid_blade"))return 3;
 return 1;
}
float USinoMudoInventoryComponent::GetMagicGuardMultiplier()const
{
 for(const FSinoMudoEquippedItem& E:EquippedItems)if(E.Slot==ESinoMudoEquipmentSlot::LeftHand&&E.ItemId.ToString().Contains(TEXT("shield")))
 {
  const auto* Forms=GetOwner()?GetOwner()->FindComponentByClass<USinoMudoFormComponent>():nullptr;
  return Forms&&Forms->GetCurrentMP()>0.0f?0.65f:0.9f;
 }
 return 1.0f;
}

bool USinoMudoInventoryComponent::ActivateRelic(ESinoMudoRelic Relic)
{
    if(!HasRelic(Relic))return false;
    ACharacter* C=Cast<ACharacter>(GetOwner());if(!C||!C->GetWorld())return false;
    if(Relic==ESinoMudoRelic::SealKey)
    {
        TArray<AActor*> Seals;UGameplayStatics::GetAllActorsWithTag(C->GetWorld(),TEXT("SealedPassage"),Seals);
        bool bOpened=false;for(AActor* A:Seals)if(IsValid(A)&&FVector::DistSquared(A->GetActorLocation(),C->GetActorLocation())<2200.0f*2200.0f){A->Tags.AddUnique(TEXT("SealKeyActivated"));bOpened=true;}return bOpened;
    }
    if(Relic==ESinoMudoRelic::IdentificationScroll)
    {
        TArray<AActor*> Items;UGameplayStatics::GetAllActorsWithTag(C->GetWorld(),TEXT("UnidentifiedRelic"),Items);
        bool bIdentified=false;for(AActor* A:Items)if(IsValid(A)&&FVector::DistSquared(A->GetActorLocation(),C->GetActorLocation())<1800.0f*1800.0f){A->SetActorHiddenInGame(false);A->Tags.AddUnique(TEXT("Identified"));bIdentified=true;}return bIdentified;
    }
    return Relic==ESinoMudoRelic::DoubleJump||Relic==ESinoMudoRelic::VerticalSuperJump||Relic==ESinoMudoRelic::DamageOrb;
}
