#include "Combat/SinoMudoWarden.h"

#include "Combat/SinoMudoCombatComponent.h"
#include "Components/CapsuleComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/World.h"
#include "Engine/StaticMesh.h"
#include "GameFramework/Character.h"
#include "GameFramework/PlayerController.h"
#include "UObject/ConstructorHelpers.h"

ASinoMudoWarden::ASinoMudoWarden()
{
    PrimaryActorTick.bCanEverTick = true;

    CollisionCapsule = CreateDefaultSubobject<UCapsuleComponent>(TEXT("CollisionCapsule"));
    SetRootComponent(CollisionCapsule);
    CollisionCapsule->InitCapsuleSize(42.0f, 92.0f);
    CollisionCapsule->SetCollisionProfileName(TEXT("Pawn"));
    CollisionCapsule->SetGenerateOverlapEvents(false);

    Visual = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Visual"));
    Visual->SetupAttachment(CollisionCapsule);
    Visual->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    Visual->SetRelativeLocation(FVector(0.0f, 0.0f, -8.0f));
    Visual->SetRelativeScale3D(FVector(0.55f, 0.55f, 0.95f));

    static ConstructorHelpers::FObjectFinder<UStaticMesh> MeshAsset(
        TEXT("/Engine/BasicShapes/Capsule.Capsule"));
    if (MeshAsset.Succeeded())
    {
        Visual->SetStaticMesh(MeshAsset.Object);
    }

    CombatComponent = CreateDefaultSubobject<USinoMudoCombatComponent>(TEXT("CombatComponent"));
    CombatComponent->MaxHealth = 80.0f;
}

void ASinoMudoWarden::BeginPlay()
{
    Super::BeginPlay();
    if (CombatComponent)
    {
        CombatComponent->OnDefeated.AddDynamic(this, &ASinoMudoWarden::HandleDefeated);
    }
    SetState(ESinoMudoWardenState::Observing);
}

void ASinoMudoWarden::SetState(ESinoMudoWardenState NewState, float Duration)
{
    State = NewState;
    StateTimeRemaining = FMath::Max(0.0f, Duration);
}

void ASinoMudoWarden::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);

    if (!CombatComponent || CombatComponent->IsDefeated() ||
        State == ESinoMudoWardenState::Defeated || !GetWorld())
    {
        return;
    }

    APlayerController* PlayerController = GetWorld()->GetFirstPlayerController();
    ACharacter* Player = PlayerController ? Cast<ACharacter>(PlayerController->GetPawn()) : nullptr;
    if (!IsValid(Player))
    {
        SetState(ESinoMudoWardenState::Observing);
        return;
    }

    FVector ToPlayer = Player->GetActorLocation() - GetActorLocation();
    ToPlayer.Z = 0.0f;
    const float Distance = ToPlayer.Size();

    if (Distance > EngageRange)
    {
        SetState(ESinoMudoWardenState::Observing);
        return;
    }

    if (State == ESinoMudoWardenState::Observing)
    {
        SetState(ESinoMudoWardenState::Approaching);
    }

    if (State == ESinoMudoWardenState::Approaching)
    {
        if (Distance <= AttackRange)
        {
            SetState(ESinoMudoWardenState::Telegraphing, TelegraphDuration);
            UE_LOG(LogTemp, Log, TEXT("Sino Mudo: Warden telegraph started."));
            return;
        }

        if (!ToPlayer.IsNearlyZero())
        {
            const FVector Direction = ToPlayer.GetSafeNormal();
            SetActorRotation(Direction.Rotation());
            AddActorWorldOffset(Direction * ApproachSpeed * DeltaSeconds, true);
        }
        return;
    }

    if (State == ESinoMudoWardenState::Telegraphing)
    {
        StateTimeRemaining = FMath::Max(0.0f, StateTimeRemaining - DeltaSeconds);
        if (StateTimeRemaining <= 0.0f)
        {
            ExecuteCommittedAttack(Player);
            SetState(ESinoMudoWardenState::Recovering, RecoveryDuration);
        }
        return;
    }

    if (State == ESinoMudoWardenState::Recovering)
    {
        StateTimeRemaining = FMath::Max(0.0f, StateTimeRemaining - DeltaSeconds);
        if (StateTimeRemaining <= 0.0f)
        {
            SetState(ESinoMudoWardenState::Approaching);
        }
    }
}

void ASinoMudoWarden::ExecuteCommittedAttack(AActor* Target)
{
    if (!IsValid(Target) || !GetWorld())
    {
        return;
    }

    const float DistanceSquared = FVector::DistSquared2D(GetActorLocation(), Target->GetActorLocation());
    if (DistanceSquared > FMath::Square(AttackRange + 45.0f))
    {
        return;
    }

    USinoMudoCombatComponent* TargetCombat = Target->FindComponentByClass<USinoMudoCombatComponent>();
    if (!IsValid(TargetCombat))
    {
        return;
    }

    const FName AttackId(*FString::Printf(TEXT("warden_%u"), ++AttackSequence));
    const bool bApplied = TargetCombat->ApplyHit(AttackDamage, AttackId, this);
    UE_LOG(LogTemp, Log, TEXT("Sino Mudo: Warden attack %s."), bApplied ? TEXT("connected") : TEXT("avoided"));
}

void ASinoMudoWarden::HandleDefeated(AActor* DefeatedActor)
{
    SetState(ESinoMudoWardenState::Defeated);
    SetActorEnableCollision(false);
    SetActorTickEnabled(false);
    UE_LOG(LogTemp, Log, TEXT("Sino Mudo: training Warden defeated."));
}
