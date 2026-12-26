#include "World/SinoMudoResonanceMarker.h"

#include "Components/SceneComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "GameFramework/Character.h"
#include "GameFramework/PlayerController.h"
#include "Engine/World.h"
#include "TimerManager.h"
#include "UObject/ConstructorHelpers.h"
#include "World/SinoMudoProgressionComponent.h"

bool ASinoMudoResonanceMarker::IsDiscovered() const
{
    if (bIsDiscovered)
    {
        return true;
    }

    const UWorld* World = GetWorld();
    const APlayerController* PlayerController = World ? World->GetFirstPlayerController() : nullptr;
    const AActor* PlayerPawn = PlayerController ? PlayerController->GetPawn() : nullptr;
    const USinoMudoProgressionComponent* Progression =
        PlayerPawn ? PlayerPawn->FindComponentByClass<USinoMudoProgressionComponent>() : nullptr;
    return IsValid(Progression) && Progression->IsAreaDiscovered(AreaId);
}

ASinoMudoResonanceMarker::ASinoMudoResonanceMarker()
{
    PrimaryActorTick.bCanEverTick = false;

    SceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("SceneRoot"));
    SetRootComponent(SceneRoot);

    MarkerMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MarkerMesh"));
    MarkerMesh->SetupAttachment(SceneRoot);
    MarkerMesh->SetRelativeScale3D(FVector(0.38f));
    MarkerMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    MarkerMesh->SetGenerateOverlapEvents(false);
    MarkerMesh->SetHiddenInGame(true);

    static ConstructorHelpers::FObjectFinder<UStaticMesh> SphereAsset(
        TEXT("/Engine/BasicShapes/Sphere.Sphere"));
    if (SphereAsset.Succeeded())
    {
        MarkerMesh->SetStaticMesh(SphereAsset.Object);
    }
}

FText ASinoMudoResonanceMarker::GetInteractionPrompt_Implementation() const
{
    if (IsDiscovered())
    {
        return FText::FromString(TEXT("Rastro registrado"));
    }

    return bIsRevealed
        ? FText::FromString(TEXT("Investigar rastro"))
        : FText::FromString(TEXT("Rastro oculto"));
}

bool ASinoMudoResonanceMarker::CanInteract_Implementation(AActor* Interactor) const
{
    if (!IsValid(Interactor) || !Interactor->IsA(ACharacter::StaticClass()) ||
        !bIsRevealed || IsDiscovered() || AreaId.IsNone() || IsActorBeingDestroyed())
    {
        return false;
    }

    const USinoMudoProgressionComponent* Progression =
        Interactor->FindComponentByClass<USinoMudoProgressionComponent>();
    return IsValid(Progression) && !Progression->IsAreaDiscovered(AreaId);
}

void ASinoMudoResonanceMarker::Interact_Implementation(AActor* Interactor)
{
    if (!CanInteract_Implementation(Interactor))
    {
        return;
    }

    USinoMudoProgressionComponent* Progression =
        Interactor->FindComponentByClass<USinoMudoProgressionComponent>();
    if (!IsValid(Progression) || !Progression->MarkAreaDiscovered(AreaId))
    {
        return;
    }

    bIsDiscovered = true;
    GetWorldTimerManager().ClearTimer(RevealTimerHandle);
    UE_LOG(LogTemp, Log, TEXT("Sino Mudo: area '%s' discovered via marker '%s'."),
        *AreaId.ToString(), *MarkerId.ToString());
}


void ASinoMudoResonanceMarker::RestoreProgressionState(
    const USinoMudoProgressionComponent* Progression)
{
    if (!IsValid(Progression) || AreaId.IsNone() ||
        !Progression->IsAreaDiscovered(AreaId))
    {
        return;
    }

    bIsDiscovered = true;
    bIsRevealed = false;
    GetWorldTimerManager().ClearTimer(RevealTimerHandle);

    if (MarkerMesh)
    {
        MarkerMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
        MarkerMesh->SetHiddenInGame(true);
    }
}

void ASinoMudoResonanceMarker::RevealForDuration(float DurationSeconds)
{
    if (IsDiscovered() || !MarkerMesh || DurationSeconds <= 0.0f)
    {
        return;
    }

    bIsRevealed = true;
    MarkerMesh->SetHiddenInGame(false);
    MarkerMesh->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
    MarkerMesh->SetCollisionResponseToAllChannels(ECR_Ignore);
    MarkerMesh->SetCollisionResponseToChannel(ECC_Visibility, ECR_Block);

    GetWorldTimerManager().ClearTimer(RevealTimerHandle);
    GetWorldTimerManager().SetTimer(
        RevealTimerHandle,
        this,
        &ASinoMudoResonanceMarker::HideMarker,
        DurationSeconds,
        false);
}

void ASinoMudoResonanceMarker::HideMarker()
{
    if (IsDiscovered() || !MarkerMesh)
    {
        return;
    }

    bIsRevealed = false;
    MarkerMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    MarkerMesh->SetHiddenInGame(true);
}
