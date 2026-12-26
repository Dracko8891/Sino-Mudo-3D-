#include "AI/SinoMudoSensoryEnemy.h"

#include "AIController.h"
#include "Components/AudioComponent.h"
#include "Sound/SoundBase.h"
#include "Combat/SinoMudoCombatComponent.h"
#include "Engine/World.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/PlayerController.h"
#include "World/SinoMudoProgressionComponent.h"

ASinoMudoSensoryEnemy::ASinoMudoSensoryEnemy()
{
    PrimaryActorTick.bCanEverTick = true;
    PrimaryActorTick.TickInterval = FarUpdateInterval;

    HearingComponent = CreateDefaultSubobject<USinoMudoAcousticComponent>(TEXT("HearingComponent"));
    CombatComponent = CreateDefaultSubobject<USinoMudoCombatComponent>(TEXT("CombatComponent"));
    AutoPossessAI = EAutoPossessAI::PlacedInWorldOrSpawned;
    AIControllerClass = AAIController::StaticClass();
    GetCharacterMovement()->MaxWalkSpeed = 260.0f;
}

void ASinoMudoSensoryEnemy::BeginPlay()
{
    Super::BeginPlay();

    if (HearingComponent)
    {
        HearingComponent->SetListeningEnabled(true);
        HearingComponent->AcousticStimulusReceived.AddDynamic(
            this, &ASinoMudoSensoryEnemy::HandleAcousticStimulus);
    }
    if (CombatComponent)
    {
        CombatComponent->OnDefeated.AddDynamic(this, &ASinoMudoSensoryEnemy::HandleDefeated);
    }

    if (ThreatLoopSound)
    {
        ThreatAudioComponent = NewObject<UAudioComponent>(this, TEXT("ThreatAudioComponent"));
        if (ThreatAudioComponent)
        {
            ThreatAudioComponent->SetupAttachment(GetRootComponent());
            ThreatAudioComponent->SetSound(ThreatLoopSound);
            ThreatAudioComponent->bAutoActivate = false;
            ThreatAudioComponent->bAutoDestroy = false;
            ThreatAudioComponent->RegisterComponent();
            ThreatAudioComponent->Play();
            ThreatAudioComponent->SetVolumeMultiplier(0.0f);
        }
    }

    RestoreDefeatedState();
    if (!bPersistentlyDefeated)
    {
        MoveToNextPatrolPoint();
    }
}

void ASinoMudoSensoryEnemy::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    if (bPersistentlyDefeated)
    {
        return;
    }

    StimulusAge += DeltaSeconds;
    const APlayerController* PC = GetWorld() ? GetWorld()->GetFirstPlayerController() : nullptr;
    const APawn* Player = PC ? PC->GetPawn() : nullptr;
    const float PlayerDistance = Player
        ? FVector::Dist(GetActorLocation(), Player->GetActorLocation())
        : TNumericLimits<float>::Max();
    SetActorTickInterval(PlayerDistance <= PursuitRadius ? NearUpdateInterval : FarUpdateInterval);
    if (ThreatAudioComponent)
    {
        const float Proximity = PlayerDistance <= PursuitRadius ? 1.0f - FMath::Clamp(PlayerDistance / PursuitRadius, 0.0f, 1.0f) : 0.0f;
        const float StateWeight = (State == ESinoMudoSensoryState::Pursue || State == ESinoMudoSensoryState::Alert) ? 1.0f : 0.25f;
        const float Tension = Proximity * StateWeight;
        ThreatAudioComponent->SetVolumeMultiplier(Tension * 0.42f);
        ThreatAudioComponent->SetPitchMultiplier(0.85f + Tension * 0.25f);
    }

    if ((State == ESinoMudoSensoryState::Pursue || State == ESinoMudoSensoryState::Alert) &&
        StimulusAge > 8.0f)
    {
        State = ESinoMudoSensoryState::Return;
        MoveToNextPatrolPoint();
        return;
    }

    if (State == ESinoMudoSensoryState::Patrol && PatrolPoints.IsValidIndex(PatrolIndex) &&
        FVector::DistSquared(GetActorLocation(), PatrolPoints[PatrolIndex]) < FMath::Square(110.0f))
    {
        MoveToNextPatrolPoint();
    }
    UpdateSensoryMovement();
}

void ASinoMudoSensoryEnemy::HandleAcousticStimulus(const FSinoMudoAcousticStimulus& Stimulus)
{
    if (bPersistentlyDefeated || Stimulus.ReceivedStrength < 0.22f)
    {
        return;
    }

    LastHeardLocation = Stimulus.Origin;
    StimulusAge = 0.0f;

    if (Stimulus.EventType == ESinoMudoAcousticEvent::EchoPulse ||
        Stimulus.EventType == ESinoMudoAcousticEvent::Bell ||
        Stimulus.ReceivedStrength >= 0.72f)
    {
        State = ESinoMudoSensoryState::Pursue;
    }
    else if (Stimulus.ReceivedStrength >= 0.45f)
    {
        State = ESinoMudoSensoryState::Alert;
    }
    else
    {
        State = ESinoMudoSensoryState::Investigate;
    }
    UpdateSensoryMovement();
}

void ASinoMudoSensoryEnemy::HandleDefeated(AActor* DefeatedActor)
{
    if (DefeatedActor != this)
    {
        return;
    }

    bPersistentlyDefeated = true;
    State = ESinoMudoSensoryState::Return;
    SetActorTickEnabled(false);
    SetActorEnableCollision(false);
    if (ThreatAudioComponent) { ThreatAudioComponent->Stop(); }

    const APlayerController* PC = GetWorld() ? GetWorld()->GetFirstPlayerController() : nullptr;
    const APawn* Player = PC ? PC->GetPawn() : nullptr;
    USinoMudoProgressionComponent* Progression =
        Player ? Player->FindComponentByClass<USinoMudoProgressionComponent>() : nullptr;
    if (IsValid(Progression) && !EnemyId.IsNone())
    {
        Progression->MarkSensoryEnemyDefeated(EnemyId);
    }
}

void ASinoMudoSensoryEnemy::RefreshSavedProgressionState()
{
    RestoreDefeatedState();
}

void ASinoMudoSensoryEnemy::RestoreDefeatedState()
{
    const APlayerController* PC = GetWorld() ? GetWorld()->GetFirstPlayerController() : nullptr;
    const APawn* Player = PC ? PC->GetPawn() : nullptr;
    const USinoMudoProgressionComponent* Progression =
        Player ? Player->FindComponentByClass<USinoMudoProgressionComponent>() : nullptr;

    bPersistentlyDefeated = IsValid(Progression) && !EnemyId.IsNone() &&
        Progression->IsSensoryEnemyDefeated(EnemyId);
    if (bPersistentlyDefeated)
    {
        SetActorHiddenInGame(true);
        SetActorEnableCollision(false);
        SetActorTickEnabled(false);
    }
}

void ASinoMudoSensoryEnemy::MoveToNextPatrolPoint()
{
    if (PatrolPoints.IsEmpty())
    {
        State = ESinoMudoSensoryState::Patrol;
        return;
    }
    PatrolIndex = (PatrolIndex + 1) % PatrolPoints.Num();
    LastHeardLocation = PatrolPoints[PatrolIndex];
    if (State == ESinoMudoSensoryState::Return)
    {
        State = ESinoMudoSensoryState::Patrol;
    }
    UpdateSensoryMovement();
}

void ASinoMudoSensoryEnemy::UpdateSensoryMovement()
{
    AAIController* AI = Cast<AAIController>(GetController());
    if (!AI || bPersistentlyDefeated)
    {
        return;
    }

    if (State == ESinoMudoSensoryState::Patrol && PatrolPoints.IsEmpty())
    {
        AI->StopMovement();
        return;
    }

    if (State == ESinoMudoSensoryState::Patrol ||
        State == ESinoMudoSensoryState::Investigate ||
        State == ESinoMudoSensoryState::Alert ||
        State == ESinoMudoSensoryState::Pursue)
    {
        AI->MoveToLocation(LastHeardLocation, 100.0f, true, true, true, false, nullptr, true);
    }
}
