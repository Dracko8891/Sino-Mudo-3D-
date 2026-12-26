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
    ACharacter* C=Cast<ACharacter>(GetOwner());
    if(!C||!C->GetWorld())return false;
    int32 Cost = 2;
    switch (W)
    {
        case ESinoMudoSubWeapon::Axe: Cost = 4; break;
        case ESinoMudoSubWeapon::FireFlask: Cost = 3; break;
        case ESinoMudoSubWeapon::StasisChronometer: Cost = 20; break;
        case ESinoMudoSubWeapon::RicochetStone: Cost = 2; break;
        case ESinoMudoSubWeapon::OrbitalTome: Cost = 5; break;
        case ESinoMudoSubWeapon::SacredAshes: Cost = 3; break;
        case ESinoMudoSubWeapon::DirectedBolt: Cost = 5; break;
        case ESinoMudoSubWeapon::SupremeCross: Cost = 100; break;
        default: break;
    }
    if(Hearts<Cost)return false;

    if(W==ESinoMudoSubWeapon::StasisChronometer)
    {
        Hearts-=Cost;
        for(TActorIterator<AActor> It(C->GetWorld());It;++It)
        {
            AActor* A=*It;
            if(!IsValid(A)||A==C||!A->ActorHasTag(TEXT("SinoMudoEnemy")))continue;
            A->CustomTimeDilation=0.15f;
            TWeakObjectPtr<AActor> WeakActor(A);
            FTimerHandle StasisHandle;
            C->GetWorld()->GetTimerManager().SetTimer(
                StasisHandle,
                FTimerDelegate::CreateWeakLambda(A,[WeakActor]()
                {
                    if(WeakActor.IsValid())WeakActor->CustomTimeDilation=1.0f;
                }),
                2.5f,
                false);
        }
        return true;
    }
    if(W==ESinoMudoSubWeapon::SonicBoomerang)
    {
        auto* Acoustic=C->FindComponentByClass<USinoMudoAcousticComponent>();
        if(!Acoustic)return false;
        const bool bEmitted=Acoustic->EmitAcousticEvent(ESinoMudoAcousticEvent::EchoPulse,660.0f,0.9f,1200.0f);
        if(bEmitted)Hearts-=Cost;
        return bEmitted;
    }
    if(W==ESinoMudoSubWeapon::Dagger||W==ESinoMudoSubWeapon::Axe||W==ESinoMudoSubWeapon::FireFlask||W==ESinoMudoSubWeapon::RicochetStone||W==ESinoMudoSubWeapon::OrbitalTome||W==ESinoMudoSubWeapon::SacredAshes||W==ESinoMudoSubWeapon::DirectedBolt||W==ESinoMudoSubWeapon::SupremeCross)
    {
        TArray<FOverlapResult> Hits;
        FCollisionQueryParams Params(SCENE_QUERY_STAT(SinoMudoSubWeapon),false,C);
        const FVector Center=C->GetActorLocation()+C->GetActorForwardVector()*220.0f;
        const float Radius=W==ESinoMudoSubWeapon::SupremeCross?650.0f:(W==ESinoMudoSubWeapon::OrbitalTome?300.0f:(W==ESinoMudoSubWeapon::Axe?180.0f:(W==ESinoMudoSubWeapon::FireFlask||W==ESinoMudoSubWeapon::SacredAshes?150.0f:85.0f)));
        C->GetWorld()->OverlapMultiByObjectType(Hits,Center,FQuat::Identity,
            FCollisionObjectQueryParams(ECC_Pawn),FCollisionShape::MakeSphere(Radius),Params);
        Hearts-=Cost;
        const float Damage=W==ESinoMudoSubWeapon::SupremeCross?110.0f:(W==ESinoMudoSubWeapon::OrbitalTome?28.0f:(W==ESinoMudoSubWeapon::FireFlask||W==ESinoMudoSubWeapon::SacredAshes?26.0f:(W==ESinoMudoSubWeapon::Axe?22.0f:14.0f)));
        for(const FOverlapResult& Hit:Hits)
        {
            AActor* Target=Hit.GetActor();
            if(!IsValid(Target))continue;
            if(auto* Combat=Target->FindComponentByClass<USinoMudoCombatComponent>())
                Combat->ApplyHit(Damage,FName(*FGuid::NewGuid().ToString()),C);
        }
        return true;
    }
    return false;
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
 for(const FSinoMudoEquippedItem& E:EquippedItems)if(E.Slot==ESinoMudoEquipmentSlot::RightHand&&(E.ItemId==TEXT("rapid_blade")||E.ItemId==TEXT("gale_blade")))return 4;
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

namespace
{
    FString ResolveSinoMudoEquipmentAsset(FName ItemId)
    {
        const FString Id = ItemId.ToString().ToLower();
        if (Id.Contains(TEXT("short_sword"))) return TEXT("WP_ShortSword");
        if (Id.Contains(TEXT("shadow_blade"))) return TEXT("WP_ShadowBlade");
        if (Id.Contains(TEXT("gale_blade")) || Id.Contains(TEXT("rapid_blade"))) return TEXT("WP_GaleBlade");
        if (Id.Contains(TEXT("rune_rod")) || Id.Contains(TEXT("shield_rod"))) return TEXT("WP_RuneRod");
        if (Id.Contains(TEXT("dagger"))) return TEXT("WP_Dagger");
        if (Id.Contains(TEXT("throwing_axe"))) return TEXT("WP_ThrowingAxe");
        if (Id.Contains(TEXT("sacred_cross"))) return TEXT("WP_SacredCross");
        if (Id.Contains(TEXT("leather_shield"))) return TEXT("SH_LeatherShield");
        if (Id.Contains(TEXT("iron_shield"))) return TEXT("SH_IronShield");
        if (Id.Contains(TEXT("medusa_shield"))) return TEXT("SH_MedusaShield");
        if (Id.Contains(TEXT("dark_shield"))) return TEXT("SH_DarkShield");
        if (Id.Contains(TEXT("sovereign_shield")) || Id.Contains(TEXT("supreme_shield"))) return TEXT("SH_SovereignShield");
        if (Id.Contains(TEXT("echo_bell"))) return TEXT("RL_EchoBell");
        if (Id.Contains(TEXT("spirit_orb"))) return TEXT("RL_SpiritOrb");
        if (Id.Contains(TEXT("clock_ring")) || Id.Contains(TEXT("gold_ring")) || Id.Contains(TEXT("silver_ring"))) return TEXT("RL_ClockRing");
        if (Id.Contains(TEXT("truth_glass")) || Id.Contains(TEXT("truth_lens"))) return TEXT("RL_TruthGlasses");
        if (Id.Contains(TEXT("fairy"))) return TEXT("FM_GuideFairy");
        if (Id.Contains(TEXT("incubus"))) return TEXT("FM_ElementalIncubus");
        if (Id.Contains(TEXT("autonomous_blade")) || Id.Contains(TEXT("autonomous_sword"))) return TEXT("FM_AutonomousSword");
        if (Id.Contains(TEXT("bat"))) return TEXT("FM_EchoBat");
        if (Id.Contains(TEXT("wraith")) || Id.Contains(TEXT("specter"))) return TEXT("FM_DrainingWraith");
        return FString();
    }
}
FString USinoMudoInventoryComponent::GetItemMeshAssetPath(FName ItemId) const
{
    const FString Asset = ResolveSinoMudoEquipmentAsset(ItemId);
    return Asset.IsEmpty() ? FString() : FString::Printf(TEXT("/Game/SinoMudo/Meshes/Equipment/%s.%s"), *Asset, *Asset);
}
FString USinoMudoInventoryComponent::GetItemIconAssetPath(FName ItemId) const
{
    const FString Asset = ResolveSinoMudoEquipmentAsset(ItemId);
    return Asset.IsEmpty() ? FString() : FString::Printf(TEXT("/Game/SinoMudo/UI/Icons/%s.%s"), *Asset, *Asset);
}

bool USinoMudoInventoryComponent::ActivateShieldRodCombo()
{
    ACharacter* C=Cast<ACharacter>(GetOwner()); if(!C||!C->GetWorld())return false;
    const bool bRod=EquippedItems.ContainsByPredicate([](const FSinoMudoEquippedItem& E)
    {return E.Slot==ESinoMudoEquipmentSlot::RightHand&&(E.ItemId==TEXT("rune_rod")||E.ItemId==TEXT("shield_rod"));});
    const FSinoMudoEquippedItem* Shield=EquippedItems.FindByPredicate([](const FSinoMudoEquippedItem& E)
    {return E.Slot==ESinoMudoEquipmentSlot::LeftHand&&E.ItemId.ToString().Contains(TEXT("shield"));});
    if(!bRod||!Shield)return false;
    const FString Id=Shield->ItemId.ToString();
    TArray<AActor*> Targets;UGameplayStatics::GetAllActorsWithTag(C->GetWorld(),TEXT("SinoMudoEnemy"),Targets);
    bool bApplied=false;
    if(Id.Contains(TEXT("sovereign"))||Id.Contains(TEXT("supreme")))
    {
        if(auto* PlayerCombat=C->FindComponentByClass<USinoMudoCombatComponent>()){PlayerCombat->GrantInvulnerability(3.0f);PlayerCombat->RestoreHealth(35.0f);}
        for(AActor* A:Targets)if(IsValid(A)&&FVector::DistSquared(A->GetActorLocation(),C->GetActorLocation())<850.0f*850.0f)
            if(auto* Combat=A->FindComponentByClass<USinoMudoCombatComponent>())bApplied|=Combat->ApplyHit(255.0f,FName(*FGuid::NewGuid().ToString()),C);
    }
    else if(Id.Contains(TEXT("iron")))
    {
        for(AActor* A:Targets)if(IsValid(A)&&FVector::DistSquared(A->GetActorLocation(),C->GetActorLocation())<600.0f*600.0f)
            if(auto* Combat=A->FindComponentByClass<USinoMudoCombatComponent>())bApplied|=Combat->ApplyHit(140.0f,FName(*FGuid::NewGuid().ToString()),C);
    }
    else if(Id.Contains(TEXT("medusa")))
    {
        for(AActor* A:Targets)if(IsValid(A))
        {
            const FVector Delta=(A->GetActorLocation()-C->GetActorLocation()).GetSafeNormal();
            if(FVector::DotProduct(C->GetActorForwardVector(),Delta)<0.72f)continue;
            if(auto* Combat=A->FindComponentByClass<USinoMudoCombatComponent>()){Combat->AddDebuff(TEXT("stone"));bApplied|=Combat->ApplyHit(40.0f,FName(*FGuid::NewGuid().ToString()),C);}
        }
    }
    else if(Id.Contains(TEXT("dark")))
    {
        for(AActor* A:Targets)if(IsValid(A)&&FVector::DistSquared(A->GetActorLocation(),C->GetActorLocation())<720.0f*720.0f)
            if(auto* Combat=A->FindComponentByClass<USinoMudoCombatComponent>())bApplied|=Combat->ApplyHit(92.0f,FName(*FGuid::NewGuid().ToString()),C);
    }
    return bApplied;
}
