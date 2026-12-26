#include "Acoustics/SinoMudoAcousticSubsystem.h"

#include "Engine/World.h"
#include "Engine/EngineTypes.h"

void USinoMudoAcousticSubsystem::RegisterListener(USinoMudoAcousticComponent* Listener)
{
    if (IsValid(Listener))
    {
        Listeners.RemoveAll([](const TWeakObjectPtr<USinoMudoAcousticComponent>& Item) { return !Item.IsValid(); });
        Listeners.AddUnique(Listener);
    }
}

void USinoMudoAcousticSubsystem::UnregisterListener(USinoMudoAcousticComponent* Listener)
{
    Listeners.RemoveAll([Listener](const TWeakObjectPtr<USinoMudoAcousticComponent>& Item)
    {
        return !Item.IsValid() || Item.Get() == Listener;
    });
}

float USinoMudoAcousticSubsystem::CalculatePathTransmission(const FVector& Origin, const AActor* Target) const
{
    if (!GetWorld() || !IsValid(Target))
    {
        return 0.0f;
    }

    FCollisionQueryParams Params(SCENE_QUERY_STAT(SinoMudoAcousticPath), false);
    Params.AddIgnoredActor(Target);
    FHitResult Hit;
    if (!GetWorld()->LineTraceSingleByChannel(Hit, Origin, Target->GetActorLocation(), ECC_Visibility, Params))
    {
        return 1.0f;
    }

    const AActor* Obstruction = Hit.GetActor();
    if (!IsValid(Obstruction))
    {
        return 0.35f;
    }

    const USinoMudoAcousticComponent* Surface =
        Obstruction->FindComponentByClass<USinoMudoAcousticComponent>();
    return IsValid(Surface) ? Surface->GetMaterialTransmission() : 0.28f;
}

bool USinoMudoAcousticSubsystem::Emit(
    AActor* Source, ESinoMudoAcousticEvent EventType, float FrequencyHz, float Strength, float Radius)
{
    if (!IsValid(Source) || !GetWorld() || !FMath::IsFinite(FrequencyHz) ||
        !FMath::IsFinite(Strength) || !FMath::IsFinite(Radius) ||
        FrequencyHz <= 0.0f || Strength <= 0.0f || Radius <= 0.0f)
    {
        return false;
    }

    const FVector Origin = Source->GetActorLocation();
    const float RadiusSquared = FMath::Square(Radius);
    FSinoMudoAcousticStimulus Base;
    Base.SourceActor = Source;
    Base.Origin = Origin;
    Base.FrequencyHz = FrequencyHz;
    Base.Strength = FMath::Clamp(Strength, 0.0f, 1.0f);
    Base.Radius = Radius;
    Base.EventType = EventType;

    for (int32 Index = Listeners.Num() - 1; Index >= 0; --Index)
    {
        USinoMudoAcousticComponent* Listener = Listeners[Index].Get();
        if (!IsValid(Listener) || !Listener->IsListeningEnabled() || !IsValid(Listener->GetOwner()))
        {
            Listeners.RemoveAtSwap(Index, 1, EAllowShrinking::No);
            continue;
        }

        AActor* Target = Listener->GetOwner();
        if (Target == Source)
        {
            continue;
        }

        const float DistanceSquared = FVector::DistSquared(Origin, Target->GetActorLocation());
        if (DistanceSquared > RadiusSquared)
        {
            continue;
        }

        const float DistanceFactor = 1.0f - FMath::Sqrt(DistanceSquared) / Radius;
        const float Transmission = CalculatePathTransmission(Origin, Target);
        FSinoMudoAcousticStimulus Received = Base;
        Received.ReceivedStrength = Base.Strength * DistanceFactor * Transmission;
        if (Received.ReceivedStrength > 0.0f)
        {
            Listener->ReceiveStimulus(Received);
        }
    }
    return true;
}
