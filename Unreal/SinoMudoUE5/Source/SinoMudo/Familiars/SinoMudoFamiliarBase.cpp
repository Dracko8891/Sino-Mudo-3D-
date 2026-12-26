#include "Familiars/SinoMudoFamiliarBase.h"
#include "GameFramework/Character.h"
#include "Engine/StaticMesh.h"
#include "UObject/ConstructorHelpers.h"
ASinoMudoFamiliarBase::ASinoMudoFamiliarBase()
{
    PrimaryActorTick.bCanEverTick=true;
    PrimaryActorTick.TickInterval=0.0667f;
    FamiliarVisual=CreateDefaultSubobject<UStaticMeshComponent>(TEXT("FamiliarVisual"));
    SetRootComponent(FamiliarVisual);
    static ConstructorHelpers::FObjectFinder<UStaticMesh> OrbMesh(TEXT("/Engine/BasicShapes/Sphere.Sphere"));
    if(OrbMesh.Succeeded())FamiliarVisual->SetStaticMesh(OrbMesh.Object);
    FamiliarVisual->SetRelativeScale3D(FVector(0.18f));
    FamiliarVisual->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    SetActorEnableCollision(false);
}
void ASinoMudoFamiliarBase::Configure(ESinoMudoFamiliar InKind,int32 InLevel)
{
    Kind=InKind; Level=FMath::Clamp(InLevel,1,99);
    if(FamiliarVisual)FamiliarVisual->SetRelativeScale3D(InKind==ESinoMudoFamiliar::AutonomousSword?FVector(0.10f,0.42f,0.10f):FVector(0.16f+FMath::Min(Level,70)*0.001f));
}
void ASinoMudoFamiliarBase::Tick(float Dt)
{
    Super::Tick(Dt);
    ACharacter* OwnerCharacter=Cast<ACharacter>(GetOwner()); if(!OwnerCharacter)return;
    OrbitPhase=FMath::Fmod(OrbitPhase+Dt*1.8f,2.0f*PI);
    const FVector Offset(0.0f,FMath::Sin(OrbitPhase)*55.0f,85.0f+FMath::Sin(OrbitPhase*2.0f)*12.0f);
    const FVector Target=OwnerCharacter->GetActorLocation()+OwnerCharacter->GetActorRotation().RotateVector(Offset);
    SetActorLocation(FMath::VInterpTo(GetActorLocation(),Target,Dt,5.0f),false,nullptr,ETeleportType::None);
}
