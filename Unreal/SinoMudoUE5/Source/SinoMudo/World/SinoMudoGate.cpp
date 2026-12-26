#include "World/SinoMudoGate.h"

#include "Components/SceneComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Engine/World.h"
#include "GameFramework/PlayerController.h"
#include "UObject/ConstructorHelpers.h"
#include "World/SinoMudoProgressionComponent.h"

namespace
{
    bool ActorHasAbility(const AActor* Actor, FName AbilityId)
    {
        if (!IsValid(Actor) || AbilityId.IsNone())
        {
            return false;
        }

        const USinoMudoProgressionComponent* Progression =
            Actor->FindComponentByClass<USinoMudoProgressionComponent>();
        return IsValid(Progression) && Progression->HasAbility(AbilityId);
    }
}

ASinoMudoGate::ASinoMudoGate()
{
    PrimaryActorTick.bCanEverTick = false;

    SceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("SceneRoot"));
    SetRootComponent(SceneRoot);

    HingeRoot = CreateDefaultSubobject<USceneComponent>(TEXT("HingeRoot"));
    HingeRoot->SetupAttachment(SceneRoot);
    HingeRoot->SetRelativeLocation(FVector(0.0f, -75.0f, 0.0f));

    GateMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("GateMesh"));
    GateMesh->SetupAttachment(HingeRoot);
    GateMesh->SetRelativeLocation(FVector(0.0f, 75.0f, 0.0f));
    GateMesh->SetCollisionProfileName(TEXT("BlockAll"));
    GateMesh->SetMobility(EComponentMobility::Movable);
    GateMesh->SetRelativeScale3D(FVector(0.20f, 1.50f, 3.00f));

    static ConstructorHelpers::FObjectFinder<UStaticMesh> CubeAsset(
        TEXT("/Engine/BasicShapes/Cube.Cube"));
    if (CubeAsset.Succeeded())
    {
        GateMesh->SetStaticMesh(CubeAsset.Object);
    }
}

FText ASinoMudoGate::GetInteractionPrompt_Implementation() const
{
    if (bIsOpen)
    {
        return FText::FromString(TEXT("Passagem liberada"));
    }

    const AActor* PlayerPawn = nullptr;
    if (const UWorld* World = GetWorld())
    {
        if (const APlayerController* PlayerController = World->GetFirstPlayerController())
        {
            PlayerPawn = PlayerController->GetPawn();
        }
    }

    const bool bAbilityUnlocked = ActorHasAbility(PlayerPawn, RequiredAbilityId);
    if (!bIsUnlocked && !bAbilityUnlocked)
    {
        return FText::FromString(TEXT("Mecanismo bloqueado"));
    }

    return FText::FromString(TEXT("Abrir passagem"));
}

bool ASinoMudoGate::CanInteract_Implementation(AActor* Interactor) const
{
    if (!IsValid(Interactor) || IsActorBeingDestroyed() || bIsOpen)
    {
        return false;
    }

    return bIsUnlocked || ActorHasAbility(Interactor, RequiredAbilityId);
}

void ASinoMudoGate::Interact_Implementation(AActor* Interactor)
{
    if (!CanInteract_Implementation(Interactor))
    {
        return;
    }

    USinoMudoProgressionComponent* Progression =
        Interactor->FindComponentByClass<USinoMudoProgressionComponent>();
    if (IsValid(Progression) && !ShortcutId.IsNone() &&
        !Progression->IsShortcutOpened(ShortcutId))
    {
        Progression->MarkShortcutOpened(ShortcutId);
    }

    SetGateOpen(true);
}

void ASinoMudoGate::SetUnlocked(bool bUnlocked)
{
    bIsUnlocked = bUnlocked;
    if (!bIsUnlocked && RequiredAbilityId.IsNone())
    {
        SetGateOpen(false);
    }
}

void ASinoMudoGate::SetGateOpen(bool bOpen)
{
    bIsOpen = bOpen;
    if (GateMesh && HingeRoot)
    {
        const float Yaw = bIsOpen ? OpenYawDegrees : 0.0f;
        HingeRoot->SetRelativeRotation(FRotator(0.0f, Yaw, 0.0f));
        GateMesh->SetCollisionEnabled(
            bIsOpen ? ECollisionEnabled::NoCollision : ECollisionEnabled::QueryAndPhysics);
    }
}

void ASinoMudoGate::RestoreProgressionState(const USinoMudoProgressionComponent* Progression)
{
    if (IsValid(Progression) && !ShortcutId.IsNone() &&
        Progression->IsShortcutOpened(ShortcutId))
    {
        SetGateOpen(true);
    }
}
