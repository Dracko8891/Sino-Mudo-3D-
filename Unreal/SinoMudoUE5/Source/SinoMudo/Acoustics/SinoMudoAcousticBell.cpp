#include "Acoustics/SinoMudoAcousticBell.h"
#include "Acoustics/SinoMudoAcousticComponent.h"
#include "Components/AudioComponent.h"
#include "Components/SceneComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "GameFramework/Character.h"
#include "Sound/SoundWaveProcedural.h"
#include "UObject/ConstructorHelpers.h"
ASinoMudoAcousticBell::ASinoMudoAcousticBell()
{
    PrimaryActorTick.bCanEverTick = false;
    SceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("SceneRoot"));
    SetRootComponent(SceneRoot);
    BellMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("BellMesh"));
    BellMesh->SetupAttachment(SceneRoot);
    BellMesh->SetCollisionProfileName(TEXT("BlockAll"));
    BellMesh->SetRelativeScale3D(FVector(0.65f, 0.65f, 0.9f));
    BellAudio = CreateDefaultSubobject<UAudioComponent>(TEXT("BellAudio"));
    BellAudio->SetupAttachment(SceneRoot);
    BellAudio->bAutoActivate = false;
    AcousticEmitter = CreateDefaultSubobject<USinoMudoAcousticComponent>(TEXT("AcousticEmitter"));
    static ConstructorHelpers::FObjectFinder<UStaticMesh> BellAsset(TEXT("/Game/SinoMudo/Meshes/SM_MonumentalBell.SM_MonumentalBell"));
    static ConstructorHelpers::FObjectFinder<UStaticMesh> FallbackAsset(TEXT("/Engine/BasicShapes/Cylinder.Cylinder"));
    if (BellAsset.Succeeded()) BellMesh->SetStaticMesh(BellAsset.Object);
    else if (FallbackAsset.Succeeded()) BellMesh->SetStaticMesh(FallbackAsset.Object);
}
FText ASinoMudoAcousticBell::GetInteractionPrompt_Implementation() const
{
    return FText::FromString(TEXT("Tocar o sino"));
}
bool ASinoMudoAcousticBell::CanInteract_Implementation(AActor* Interactor) const
{
    return IsValid(Interactor) && Interactor->IsA(ACharacter::StaticClass());
}
void ASinoMudoAcousticBell::Interact_Implementation(AActor* Interactor)
{
    if (CanInteract_Implementation(Interactor)) StrikeBell();
}
void ASinoMudoAcousticBell::StrikeBell()
{
    PlayProceduralBellTone();
    if (AcousticEmitter)
    {
        AcousticEmitter->EmitAcousticEvent(ESinoMudoAcousticEvent::Bell, ToneFrequencyHz, 1.0f, PulseRadius);
    }
}
void ASinoMudoAcousticBell::PlayProceduralBellTone()
{
    if (!BellAudio || ToneFrequencyHz <= 0.0f || ToneDurationSeconds <= 0.0f) return;
    constexpr int32 SampleRate = 22050;
    const int32 SampleCount = FMath::Clamp(FMath::RoundToInt(ToneDurationSeconds * SampleRate), 1, SampleRate * 4);
    TArray<int16> Samples;
    Samples.SetNumUninitialized(SampleCount);
    const float Fundamental = FMath::Clamp(ToneFrequencyHz, 80.0f, 1800.0f);
    for (int32 Index = 0; Index < SampleCount; ++Index)
    {
        const float Time = static_cast<float>(Index) / SampleRate;
        const float Envelope = FMath::Exp(-3.2f * Time / ToneDurationSeconds);
        const float Signal = (FMath::Sin(2.0f * PI * Fundamental * Time)
            + 0.32f * FMath::Sin(2.0f * PI * Fundamental * 2.01f * Time)
            + 0.12f * FMath::Sin(2.0f * PI * Fundamental * 3.98f * Time)) * Envelope * 0.42f;
        Samples[Index] = static_cast<int16>(FMath::Clamp(Signal, -1.0f, 1.0f) * 32767.0f);
    }
    USoundWaveProcedural* Wave = NewObject<USoundWaveProcedural>(this);
    if (!Wave) return;
    Wave->SetSampleRate(SampleRate);
    Wave->NumChannels = 1;
    Wave->Duration = ToneDurationSeconds;
    Wave->QueueAudio(reinterpret_cast<const uint8*>(Samples.GetData()), Samples.Num() * sizeof(int16));
    BellAudio->Stop();
    BellAudio->SetSound(Wave);
    BellAudio->Play();
}
