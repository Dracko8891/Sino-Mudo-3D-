#include "Familiars/SinoMudoFamiliarBase.h"
#include "GameFramework/Character.h"
ASinoMudoFamiliarBase::ASinoMudoFamiliarBase()
{
    PrimaryActorTick.bCanEverTick=true;
    PrimaryActorTick.TickInterval=0.0667f;
    SetActorEnableCollision(false);
}
void ASinoMudoFamiliarBase::Configure(ESinoMudoFamiliar InKind,int32 InLevel)
{
    Kind=InKind; Level=FMath::Clamp(InLevel,1,99);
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
