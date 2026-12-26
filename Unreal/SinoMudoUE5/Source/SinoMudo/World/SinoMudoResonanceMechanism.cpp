#include "World/SinoMudoResonanceMechanism.h"

#include "Components/SceneComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "GameFramework/Character.h"
#include "UObject/ConstructorHelpers.h"
#include "World/SinoMudoProgressionComponent.h"

ASinoMudoResonanceMechanism::ASinoMudoResonanceMechanism()
{
    PrimaryActorTick.bCanEverTick = false;

    SceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("SceneRoot"));
    SetRootComponent(SceneRoot);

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

FText ASinoMudoResonanceMechanism::GetInteractionPrompt_Implementation() const
{
    return bActivated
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

void ASinoMudoResonanceMechanism::Interact_Implementation(AActor* Interactor)
{
    if (!CanInteract_Implementation(Interactor))
    {
        return;
    }

    USinoMudoProgressionComponent* Progression =
        Interactor->FindComponentByClass<USinoMudoProgressionComponent>();
    if (!IsValid(Progression))
    {
        return;
    }

    const bool bMarked = Progression->MarkMechanismActivated(MechanismId);
    const bool bGranted = Progression->GrantAbility(GrantedAbilityId);
    if (!bMarked || !bGranted)
    {
        UE_LOG(LogTemp, Warning, TEXT("Sino Mudo: resonance activation rejected for '%s'."), *MechanismId.ToString());
        return;
    }

    bActivated = true;
    OnResonanceActivated(Interactor);
    UE_LOG(LogTemp, Log, TEXT("Sino Mudo: mechanism '%s' granted ability '%s'."),
        *MechanismId.ToString(), *GrantedAbilityId.ToString());
}
