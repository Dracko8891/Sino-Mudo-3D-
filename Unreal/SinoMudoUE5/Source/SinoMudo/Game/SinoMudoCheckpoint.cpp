#include "Game/SinoMudoCheckpoint.h"

#include "Components/SceneComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Engine/World.h"
#include "Game/SinoMudoSaveSubsystem.h"
#include "Game/SinoMudoHUD.h"
#include "GameFramework/PlayerController.h"
#include "GameFramework/Character.h"
#include "Engine/GameInstance.h"
#include "UObject/ConstructorHelpers.h"

ASinoMudoCheckpoint::ASinoMudoCheckpoint()
{
    PrimaryActorTick.bCanEverTick = false;

    SceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("SceneRoot"));
    SetRootComponent(SceneRoot);

    VisualMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("VisualMesh"));
    VisualMesh->SetupAttachment(SceneRoot);
    VisualMesh->SetCollisionProfileName(TEXT("BlockAll"));
    VisualMesh->SetRelativeScale3D(FVector(0.42f, 0.42f, 1.25f));
    VisualMesh->SetGenerateOverlapEvents(false);

    static ConstructorHelpers::FObjectFinder<UStaticMesh> CylinderAsset(
        TEXT("/Engine/BasicShapes/Cylinder.Cylinder"));
    if (CylinderAsset.Succeeded())
    {
        VisualMesh->SetStaticMesh(CylinderAsset.Object);
    }

    DisplayName = FText::FromString(TEXT("Câmara de Afinação"));
}

FText ASinoMudoCheckpoint::GetInteractionPrompt_Implementation() const
{
    return FText::FromString(TEXT("Registrar progresso"));
}

bool ASinoMudoCheckpoint::CanInteract_Implementation(AActor* Interactor) const
{
    return IsValid(Interactor) &&
        Interactor->IsA(ACharacter::StaticClass()) &&
        !CheckpointId.IsNone() &&
        !IsActorBeingDestroyed();
}

void ASinoMudoCheckpoint::Interact_Implementation(AActor* Interactor)
{
    bLastSaveSucceeded = false;
    if (!CanInteract_Implementation(Interactor))
    {
        return;
    }

    UWorld* World = GetWorld();
    UGameInstance* GameInstance = World ? World->GetGameInstance() : nullptr;
    USinoMudoSaveSubsystem* SaveSubsystem =
        GameInstance ? GameInstance->GetSubsystem<USinoMudoSaveSubsystem>() : nullptr;
    ACharacter* Player = Cast<ACharacter>(Interactor);

    bLastSaveSucceeded = SaveSubsystem &&
        SaveSubsystem->SaveCheckpoint(
            Player,
            CheckpointId,
            FTransform(GetActorRotation(), GetActorLocation() + GetActorForwardVector() * 160.0f + FVector(0.0f, 0.0f, -40.0f)));

    if (AController* Controller = Player ? Player->GetController() : nullptr)
    {
        if (APlayerController* PlayerController = Cast<APlayerController>(Controller))
        {
            if (ASinoMudoHUD* HUD = Cast<ASinoMudoHUD>(PlayerController->GetHUD()))
            {
                HUD->ShowCheckpointFeedback(bLastSaveSucceeded, CheckpointId);
            }
        }
    }

    if (!bLastSaveSucceeded)
    {
        UE_LOG(LogTemp, Warning, TEXT("Sino Mudo: checkpoint save failed for ID '%s'."), *CheckpointId.ToString());
    }
    else
    {
        UE_LOG(LogTemp, Log, TEXT("Sino Mudo: checkpoint '%s' registered."), *CheckpointId.ToString());
    }
}
