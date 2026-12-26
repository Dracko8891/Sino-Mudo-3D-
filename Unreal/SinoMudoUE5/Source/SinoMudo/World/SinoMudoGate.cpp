#include "World/SinoMudoGate.h"

#include "Components/SceneComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "UObject/ConstructorHelpers.h"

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
    if (!bIsUnlocked)
    {
        return FText::FromString(TEXT("Mecanismo bloqueado"));
    }

    return bIsOpen
        ? FText::FromString(TEXT("Fechar passagem"))
        : FText::FromString(TEXT("Abrir passagem"));
}

bool ASinoMudoGate::CanInteract_Implementation(AActor* Interactor) const
{
    return IsValid(Interactor) && !IsActorBeingDestroyed() && bIsUnlocked;
}

void ASinoMudoGate::Interact_Implementation(AActor* Interactor)
{
    if (!CanInteract_Implementation(Interactor) || !bIsUnlocked)
    {
        return;
    }

    SetGateOpen(!bIsOpen);
}

void ASinoMudoGate::SetUnlocked(bool bUnlocked)
{
    bIsUnlocked = bUnlocked;
    if (!bIsUnlocked)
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
