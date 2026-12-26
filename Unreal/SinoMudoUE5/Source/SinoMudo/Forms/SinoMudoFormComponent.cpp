#include "Forms/SinoMudoFormComponent.h"
#include "Acoustics/SinoMudoAcousticComponent.h"
#include "Combat/SinoMudoCombatComponent.h"
#include "Kismet/GameplayStatics.h"
#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Components/CapsuleComponent.h"
#include "Engine/World.h"

USinoMudoFormComponent::USinoMudoFormComponent()
{
    PrimaryComponentTick.bCanEverTick = true;
    PrimaryComponentTick.TickInterval = 0.05f;
    UnlockedForms.Add(ESinoMudoForm::Human);
}
void USinoMudoFormComponent::BeginPlay()
{
    Super::BeginPlay();
    if (ACharacter* C = Cast<ACharacter>(GetOwner()))
    {
        BaseWalkSpeed = C->GetCharacterMovement()->MaxWalkSpeed;
        BaseGravityScale = C->GetCharacterMovement()->GravityScale;
        BaseCapsuleHalfHeight = C->GetCapsuleComponent()->GetUnscaledCapsuleHalfHeight();
    }
    CurrentMP = FMath::Clamp(CurrentMP, 0.0f, MaxMP);
    ApplyFormMovement();
}
void USinoMudoFormComponent::TickComponent(float Dt, ELevelTick Type, FActorComponentTickFunction* Fn)
{
    Super::TickComponent(Dt, Type, Fn);
    RegenerateMP(Dt);
    ChargeCooldown = FMath::Max(0.0f, ChargeCooldown-Dt);
    SonarCooldown = FMath::Max(0.0f, SonarCooldown-Dt);
    if (ActiveForm == ESinoMudoForm::Mist && MistDurationRemaining > 0.0f)
    {
        MistDurationRemaining = FMath::Max(0.0f, MistDurationRemaining - Dt);
        if (MistDurationRemaining <= 0.0f) ReturnToHuman();
    }
    GasCooldown = FMath::Max(0.0f, GasCooldown-Dt);
    FireCooldown = FMath::Max(0.0f, FireCooldown-Dt);
    WingCooldown = FMath::Max(0.0f, WingCooldown-Dt);
    EchoWaveCooldown = FMath::Max(0.0f, EchoWaveCooldown-Dt);
}
void USinoMudoFormComponent::RegenerateMP(float Dt)
{
    const float Rate = ActiveForm == ESinoMudoForm::Human ? 8.0f : 3.0f;
    CurrentMP = FMath::Min(MaxMP, CurrentMP + Rate * Dt);
}
bool USinoMudoFormComponent::UnlockForm(ESinoMudoForm Form)
{
    if (Form == ESinoMudoForm::Human || UnlockedForms.Contains(Form)) return false;
    UnlockedForms.Add(Form); return true;
}
bool USinoMudoFormComponent::SetForm(ESinoMudoForm Form)
{
    if (!UnlockedForms.Contains(Form) || !GetOwner()) return false;
    if (Form == ActiveForm) return true;
    const float Cost = Form == ESinoMudoForm::Mist ? FMath::Max(4.0f, 12.0f - MistPowerRank * 1.2f) : 8.0f;
    if (Form != ESinoMudoForm::Human && CurrentMP < Cost) return false;
    if (Form != ESinoMudoForm::Human) CurrentMP -= Cost;
    ActiveForm = Form; if (Form == ESinoMudoForm::Mist) MistDurationRemaining = 8.0f + 2.0f * FMath::Clamp(MistPowerRank, 0, 5); ApplyFormMovement(); return true;
}
bool USinoMudoFormComponent::ReturnToHuman()
{
    ActiveForm = ESinoMudoForm::Human; MistDurationRemaining = 0.0f; ApplyFormMovement(); return true;
}
void USinoMudoFormComponent::ApplyFormMovement()
{
    ACharacter* C = Cast<ACharacter>(GetOwner()); if (!C) return;
    auto* Move = C->GetCharacterMovement(); auto* Capsule = C->GetCapsuleComponent();
    Capsule->SetCollisionResponseToChannel(ECC_GameTraceChannel1, ActiveForm == ESinoMudoForm::Mist ? ECR_Ignore : ECR_Block);
    if (ActiveForm == ESinoMudoForm::Bat)
    {
        Capsule->SetCapsuleHalfHeight(BaseCapsuleHalfHeight * 0.65f, true);
        Move->SetMovementMode(MOVE_Flying); Move->GravityScale = 0.15f; Move->MaxFlySpeed = BaseWalkSpeed * 1.15f;
    }
    else
    {
        Move->SetMovementMode(MOVE_Walking); Move->GravityScale = BaseGravityScale;
        const float CapsuleScale = ActiveForm == ESinoMudoForm::Wolf ? 0.55f : (ActiveForm == ESinoMudoForm::Mist ? 0.72f : 1.0f);
        Capsule->SetCapsuleHalfHeight(BaseCapsuleHalfHeight * CapsuleScale, true);
        Move->MaxWalkSpeed = BaseWalkSpeed * (ActiveForm == ESinoMudoForm::Wolf ? (1.45f + 0.10f * FMath::Clamp(WolfPowerRank, 0, 5)) : 1.0f);
        if (ActiveForm == ESinoMudoForm::Mist) Move->GravityScale = 0.35f;
    }
}
bool USinoMudoFormComponent::PerformWolfCharge()
{
    if (ActiveForm != ESinoMudoForm::Wolf || ChargeCooldown > 0.0f || CurrentMP < 10.0f) return false;
    ACharacter* C = Cast<ACharacter>(GetOwner()); if (!C) return false;
    CurrentMP -= 10.0f; ChargeCooldown = 1.2f;
    C->LaunchCharacter(C->GetActorForwardVector()*1250.0f + FVector(0,0,90), true, true);
    TArray<FHitResult> Hits; FCollisionQueryParams Params(SCENE_QUERY_STAT(WolfCharge), false, C);
    const FVector Start=C->GetActorLocation(), End=Start+C->GetActorForwardVector()*190.0f;
    C->GetWorld()->SweepMultiByChannel(Hits,Start,End,FQuat::Identity,ECC_GameTraceChannel2,FCollisionShape::MakeSphere(85.0f),Params);
    for (const FHitResult& Hit:Hits) if (AActor* A=Hit.GetActor()) if (A->ActorHasTag(TEXT("FragileBarrier"))) A->Destroy();
    return true;
}
bool USinoMudoFormComponent::EmitBatSonar()
{
    if (ActiveForm != ESinoMudoForm::Bat || SonarCooldown > 0.0f || CurrentMP < 10.0f) return false;
    ACharacter* C=Cast<ACharacter>(GetOwner()); if (!C) return false;
    USinoMudoAcousticComponent* Acoustic=C->FindComponentByClass<USinoMudoAcousticComponent>();
    if (!Acoustic) return false;
    CurrentMP-=10.0f; SonarCooldown=2.0f;
    return Acoustic->EmitAcousticEvent(ESinoMudoAcousticEvent::EchoPulse,660.0f,1.0f,1600.0f);
}
void USinoMudoFormComponent::RestoreMP(float Amount){if(FMath::IsFinite(Amount)&&Amount>0)CurrentMP=FMath::Min(MaxMP,CurrentMP+Amount);}
bool USinoMudoFormComponent::TryAbsorbDamage(float& Damage)
{
    if (ActiveForm != ESinoMudoForm::Mist || CurrentMP <= 0.0f || Damage <= 0.0f) return false;
    const float Absorbed=FMath::Min(Damage,CurrentMP*2.0f);
    CurrentMP-=Absorbed*0.5f; Damage-=Absorbed;
    return Damage <= KINDA_SMALL_NUMBER;
}

bool USinoMudoFormComponent::PerformMistGasCloud()
{
    if (ActiveForm != ESinoMudoForm::Mist || GasCooldown > 0.0f || CurrentMP < 12.0f) return false;
    ACharacter* C = Cast<ACharacter>(GetOwner());
    if (!C || !C->GetWorld()) return false;
    CurrentMP -= FMath::Max(6.0f, 12.0f - MistPowerRank); GasCooldown = 3.0f;
    TArray<FOverlapResult> Hits;
    FCollisionQueryParams Params(SCENE_QUERY_STAT(SinoMudoGasCloud), false, C);
    const FVector Center = C->GetActorLocation() + C->GetActorForwardVector() * 180.0f;
    C->GetWorld()->OverlapMultiByObjectType(Hits, Center, FQuat::Identity,
        FCollisionObjectQueryParams(ECC_Pawn), FCollisionShape::MakeSphere(260.0f), Params);
    for (const FOverlapResult& Hit : Hits)
    {
        AActor* Target = Hit.GetActor();
        if (IsValid(Target) && Target->ActorHasTag(TEXT("SinoMudoEnemy")))
            if (USinoMudoCombatComponent* Combat = Target->FindComponentByClass<USinoMudoCombatComponent>())
                Combat->ApplyHit(18.0f, FName(*FGuid::NewGuid().ToString()), C);
    }
    return true;
}

bool USinoMudoFormComponent::PerformBatFire()
{
    if (ActiveForm != ESinoMudoForm::Bat || FireCooldown > 0.0f || CurrentMP < 6.0f) return false;
    ACharacter* C = Cast<ACharacter>(GetOwner());
    if (!C || !C->GetWorld()) return false;
    CurrentMP -= 6.0f; FireCooldown = 0.55f;
    const FVector Start = C->GetActorLocation() + C->GetActorForwardVector() * 80.0f;
    const FVector End = Start + C->GetActorForwardVector() * 1400.0f;
    FHitResult Hit;
    FCollisionQueryParams Params(SCENE_QUERY_STAT(SinoMudoBatFire), false, C);
    if (C->GetWorld()->LineTraceSingleByChannel(Hit, Start, End, ECC_Visibility, Params))
        if (AActor* Target = Hit.GetActor())
            if (USinoMudoCombatComponent* Combat = Target->FindComponentByClass<USinoMudoCombatComponent>())
                Combat->ApplyHit(24.0f, FName(*FGuid::NewGuid().ToString()), C);
    return true;
}

bool USinoMudoFormComponent::PerformWingSmash()
{
    if (ActiveForm != ESinoMudoForm::Bat || WingCooldown > 0.0f || CurrentMP < 8.0f) return false;
    ACharacter* C = Cast<ACharacter>(GetOwner());
    if (!C) return false;
    CurrentMP -= 8.0f; WingCooldown = 1.5f;
    C->LaunchCharacter(C->GetActorForwardVector() * 1550.0f + FVector(0, 0, 160.0f), true, true);
    TArray<FOverlapResult> Hits;
    FCollisionQueryParams Params(SCENE_QUERY_STAT(SinoMudoWingSmash), false, C);
    C->GetWorld()->OverlapMultiByObjectType(Hits,
        C->GetActorLocation() + C->GetActorForwardVector() * 180.0f,
        FQuat::Identity, FCollisionObjectQueryParams(ECC_Pawn),
        FCollisionShape::MakeSphere(145.0f), Params);
    for (const FOverlapResult& Hit : Hits)
        if (AActor* Target = Hit.GetActor())
            if (USinoMudoCombatComponent* Combat = Target->FindComponentByClass<USinoMudoCombatComponent>())
                Combat->ApplyHit(32.0f, FName(*FGuid::NewGuid().ToString()), C);
    return true;
}

void USinoMudoFormComponent::SetWolfPowerRank(int32 Rank)
{
    WolfPowerRank = FMath::Clamp(Rank, 0, 5);
    if (ActiveForm == ESinoMudoForm::Wolf) ApplyFormMovement();
}

void USinoMudoFormComponent::SetMistPowerRank(int32 Rank)
{
    MistPowerRank = FMath::Clamp(Rank, 0, 5);
}

bool USinoMudoFormComponent::SpendMP(float Amount)
{
    if(!FMath::IsFinite(Amount)||Amount<=0.0f||CurrentMP<Amount)return false;
    CurrentMP-=Amount; return true;
}
void USinoMudoFormComponent::SetCurrentMP(float Amount)
{
    if(FMath::IsFinite(Amount))CurrentMP=FMath::Clamp(Amount,0.0f,MaxMP);
}

void USinoMudoFormComponent::SetForceEchoUnlocked(bool bUnlocked)
{
    bForceEchoUnlocked=bUnlocked;
}
bool USinoMudoFormComponent::PerformEchoWave()
{
    if(ActiveForm!=ESinoMudoForm::Bat||!bForceEchoUnlocked||EchoWaveCooldown>0.0f||CurrentMP<12.0f)return false;
    ACharacter* C=Cast<ACharacter>(GetOwner());if(!C||!C->GetWorld())return false;
    CurrentMP-=12.0f;EchoWaveCooldown=4.0f;
    TArray<FOverlapResult> Hits;
    FCollisionQueryParams Params(SCENE_QUERY_STAT(SinoMudoForceEcho),false,C);
    C->GetWorld()->OverlapMultiByObjectType(Hits,C->GetActorLocation(),FQuat::Identity,
        FCollisionObjectQueryParams(ECC_Pawn),FCollisionShape::MakeSphere(520.0f),Params);
    for(const FOverlapResult& Hit:Hits)
        if(AActor* Target=Hit.GetActor();IsValid(Target)&&Target->ActorHasTag(TEXT("SinoMudoEnemy")))
            if(USinoMudoCombatComponent* Combat=Target->FindComponentByClass<USinoMudoCombatComponent>())
                Combat->ApplyHit(30.0f,FName(*FGuid::NewGuid().ToString()),C);
    TArray<AActor*> Breakables;UGameplayStatics::GetAllActorsWithTag(C->GetWorld(),TEXT("EchoBreakable"),Breakables);
    for(AActor* A:Breakables)if(IsValid(A)&&FVector::DistSquared(A->GetActorLocation(),C->GetActorLocation())<=520.0f*520.0f)
    {if(A->ActorHasTag(TEXT("EchoCrystal")))A->Destroy();else A->SetActorHiddenInGame(false);}
    return true;
}
