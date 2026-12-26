#include "Acoustics/SinoMudoAcousticComponent.h"

#include "Acoustics/SinoMudoAcousticSubsystem.h"
#include "Engine/World.h"
#include "Game/SinoMudoHUD.h"
#include "GameFramework/PlayerController.h"
#include "Kismet/GameplayStatics.h"
#include "Sound/SoundBase.h"

USinoMudoAcousticComponent::USinoMudoAcousticComponent()
{
    PrimaryComponentTick.bCanEverTick = false;
}

void USinoMudoAcousticComponent::BeginPlay()
{
    Super::BeginPlay();
    if (bListenForAcoustics && GetWorld())
    {
        if (USinoMudoAcousticSubsystem* Acoustics = GetWorld()->GetSubsystem<USinoMudoAcousticSubsystem>())
        {
            Acoustics->RegisterListener(this);
            bRegistered = true;
        }
    }
}

void USinoMudoAcousticComponent::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
    if (bRegistered && GetWorld())
    {
        if (USinoMudoAcousticSubsystem* Acoustics = GetWorld()->GetSubsystem<USinoMudoAcousticSubsystem>())
        {
            Acoustics->UnregisterListener(this);
        }
    }
    bRegistered = false;
    Super::EndPlay(EndPlayReason);
}

void USinoMudoAcousticComponent::SetListeningEnabled(bool bEnabled)
{
    if (bListenForAcoustics == bEnabled)
    {
        return;
    }
    bListenForAcoustics = bEnabled;
    if (!GetWorld())
    {
        return;
    }
    if (USinoMudoAcousticSubsystem* Acoustics = GetWorld()->GetSubsystem<USinoMudoAcousticSubsystem>())
    {
        if (bEnabled)
        {
            Acoustics->RegisterListener(this);
            bRegistered = true;
        }
        else if (bRegistered)
        {
            Acoustics->UnregisterListener(this);
            bRegistered = false;
        }
    }
}

float USinoMudoAcousticComponent::GetMaterialTransmission() const
{
    switch (MaterialProfile)
    {
    case ESinoMudoAcousticMaterial::BasaltAbsorptive: return 0.18f;
    case ESinoMudoAcousticMaterial::SlateConductive: return 0.88f;
    case ESinoMudoAcousticMaterial::AgedCopper: return 0.94f;
    case ESinoMudoAcousticMaterial::Neutral:
    default: return 0.62f;
    }
}

bool USinoMudoAcousticComponent::EvaluateStimulus(FSinoMudoAcousticStimulus& Stimulus) const
{
    const AActor* Owner = GetOwner();
    if (!bListenForAcoustics || !IsValid(Owner) || !FMath::IsFinite(Stimulus.FrequencyHz) ||
        !FMath::IsFinite(Stimulus.ReceivedStrength))
    {
        return false;
    }

    Stimulus.FrequencyErrorHz = FMath::Abs(Stimulus.FrequencyHz - ResonantFrequencyHz);
    return Stimulus.ReceivedStrength >= Sensitivity;
}

void USinoMudoAcousticComponent::ReceiveStimulus(const FSinoMudoAcousticStimulus& Stimulus)
{
    FSinoMudoAcousticStimulus Evaluated = Stimulus;
    if (!EvaluateStimulus(Evaluated))
    {
        return;
    }
    AcousticStimulusReceived.Broadcast(Evaluated);
    OnAcousticStimulus(Evaluated);
    if (Evaluated.FrequencyErrorHz <= FrequencyToleranceHz &&
        MaterialProfile != ESinoMudoAcousticMaterial::BasaltAbsorptive)
    {
        ResonanceDetected.Broadcast(Evaluated);
        OnResonanceDetected(Evaluated);
        FName MaterialId = TEXT("neutral");
        switch (MaterialProfile)
        {
        case ESinoMudoAcousticMaterial::BasaltAbsorptive: MaterialId = TEXT("basalt_absorptive"); break;
        case ESinoMudoAcousticMaterial::SlateConductive: MaterialId = TEXT("slate_conductive"); break;
        case ESinoMudoAcousticMaterial::AgedCopper: MaterialId = TEXT("aged_copper"); break;
        default: break;
        }
        if (ResonanceSound && GetWorld())
        {
            const float Pitch = FMath::Clamp(Evaluated.FrequencyHz / FMath::Max(ResonantFrequencyHz, 1.0f), 0.75f, 1.25f);
            UGameplayStatics::PlaySoundAtLocation(this, ResonanceSound, GetOwner()->GetActorLocation(), 1.0f, Pitch);
        }
        if (GetWorld())
        {
            if (APlayerController* PC = GetWorld()->GetFirstPlayerController())
            {
                if (ASinoMudoHUD* HUD = Cast<ASinoMudoHUD>(PC->GetHUD()))
                {
                    HUD->ShowResonanceFeedback(MaterialId, Evaluated.FrequencyHz);
                }
            }
        }
    }
}

bool USinoMudoAcousticComponent::EmitAcousticEvent(
    ESinoMudoAcousticEvent EventType, float FrequencyHz, float Strength, float Radius)
{
    if (!GetOwner() || !GetWorld() || !FMath::IsFinite(FrequencyHz) ||
        !FMath::IsFinite(Strength) || !FMath::IsFinite(Radius) ||
        FrequencyHz <= 0.0f || Strength <= 0.0f || Radius <= 0.0f)
    {
        return false;
    }

    USinoMudoAcousticSubsystem* Acoustics = GetWorld()->GetSubsystem<USinoMudoAcousticSubsystem>();
    return IsValid(Acoustics) && Acoustics->Emit(GetOwner(), EventType, FrequencyHz,
        FMath::Clamp(Strength, 0.0f, 1.0f), FMath::Clamp(Radius, 50.0f, 5000.0f));
}
