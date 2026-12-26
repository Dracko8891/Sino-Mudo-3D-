#include "World/SinoMudoResonanceMechanism.h"
#include "Acoustics/SinoMudoAcousticComponent.h"

#include "Components/SceneComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Engine/World.h"
#include "GameFramework/Character.h"
#include "GameFramework/PlayerController.h"
#include "Game/SinoMudoHUD.h"
#include "UObject/ConstructorHelpers.h"
#include "World/SinoMudoProgressionComponent.h"

ASinoMudoResonanceMechanism::ASinoMudoResonanceMechanism()
{
    PrimaryActorTick.bCanEverTick = false;

    SceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("SceneRoot"));
    SetRootComponent(SceneRoot);

    AcousticComponent = CreateDefaultSubobject<USinoMudoAcousticComponent>(TEXT("AcousticComponent"));
    ResonatorMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("ResonatorMesh"));
    ResonatorMesh->SetupAttachment(SceneRoot);
    ResonatorMesh->SetCollisionProfileName(TEXT("BlockAll"));
    ResonatorMesh->SetRelativeScale3D(FVector(0.55f, 0.55f, 1.35f));
    ResonatorMesh->SetGenerateOverlapEvents(false);

    static ConstructorHelpers::FObjectFinder<UStaticMesh> CylinderAsset(
        TEXT("/Engine/BasicShapes/Cylinder.Cylinder"));
    if (CylinderAsset.Succeeded())
    {
        ResonatorMesh->SetStaticMesh(CylinderAsset.Object);
    }
}

void ASinoMudoResonanceMechanism::BeginPlay()
{
    Super::BeginPlay();
    if (AcousticComponent)
    {
        AcousticComponent->ResonanceDetected.AddDynamic(this, &ASinoMudoResonanceMechanism::HandleAcousticResonance);
    }
}

void ASinoMudoResonanceMechanism::HandleAcousticResonance(const FSinoMudoAcousticStimulus& Stimulus)
{
    AActor* Activator = Stimulus.SourceActor.Get();
    if (IsValid(Activator) && CanInteract_Implementation(Activator))
    {
        Interact_Implementation(Activator);
    }
}

FText ASinoMudoResonanceMechanism::GetInteractionPrompt_Implementation() const
{
    const UWorld* World = GetWorld();
    const APlayerController* PlayerController = World ? World->GetFirstPlayerController() : nullptr;
    const AActor* PlayerPawn = PlayerController ? PlayerController->GetPawn() : nullptr;
    const USinoMudoProgressionComponent* Progression =
        PlayerPawn ? PlayerPawn->FindComponentByClass<USinoMudoProgressionComponent>() : nullptr;
    const bool bAlreadyActivated = bActivated ||
        (IsValid(Progression) && Progression->IsMechanismActivated(MechanismId));

    return bAlreadyActivated
        ? FText::FromString(TEXT("Ressonância estabilizada"))
        : FText::FromString(TEXT("Sintonizar mecanismo"));
}

bool ASinoMudoResonanceMechanism::CanInteract_Implementation(AActor* Interactor) const
{
    if (!IsValid(Interactor) || !Interactor->IsA(ACharacter::StaticClass()) ||
        MechanismId.IsNone() || GrantedAbilityId.IsNone() || IsActorBeingDestroyed())
    {
        return false;
    }

    const USinoMudoProgressionComponent* Progression =
        Interactor->FindComponentByClass<USinoMudoProgressionComponent>();
    return IsValid(Progression) && !Progression->IsMechanismActivated(MechanismId);
}


void ASinoMudoResonanceMechanism::RestoreProgressionState(
    const USinoMudoProgressionComponent* Progression)
{
    bActivated = IsValid(Progression) &&
        !MechanismId.IsNone() &&
        Progression->IsMechanismActivated(MechanismId);
}

void ASinoMudoResonanceMechanism::Interact_Implementation(AActor* Interactor)
{
    if (!CanInteract_Implementation(Interactor))
    {
        return;
    }

    USinoMudoProgressionComponent* Progression =
        Interactor->FindComponentByClass<USinoMudoProgressionComponent>();
    if (!IsValid(Progression) || !Progression->MarkMechanismActivated(MechanismId))
    {
        return;
    }

    if (!Progression->HasAbility(GrantedAbilityId) &&
        !Progression->GrantAbility(GrantedAbilityId))
    {
        UE_LOG(LogTemp, Error, TEXT("Sino Mudo: failed to grant ability '%s'."),
            *GrantedAbilityId.ToString());
        return;
    }

    bActivated = true;
    if (ACharacter* Character = Cast<ACharacter>(Interactor))
    {
        if (APlayerController* PlayerController = Cast<APlayerController>(Character->GetController()))
        {
            if (ASinoMudoHUD* HUD = Cast<ASinoMudoHUD>(PlayerController->GetHUD()))
            {
                HUD->ShowAbilityUnlockedFeedback(GrantedAbilityId);
            }
        }
    }
    OnResonanceActivated(Interactor);
    UE_LOG(LogTemp, Log, TEXT("Sino Mudo: mechanism '%s' granted ability '%s'."),
        *MechanismId.ToString(), *GrantedAbilityId.ToString());
}
