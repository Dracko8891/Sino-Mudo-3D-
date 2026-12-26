#include "World/SinoMudoFinalBellEncounter.h"

#include "Character/SinoMudoCharacter.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Engine/World.h"
#include "Game/SinoMudoGameMode.h"
#include "Game/SinoMudoHUD.h"
#include "GameFramework/PlayerController.h"
#include "UObject/ConstructorHelpers.h"

namespace
{
constexpr float GFinalBellFrequenciesHz[] = {220.0f, 440.0f, 660.0f};
}

ASinoMudoFinalBellEncounter::ASinoMudoFinalBellEncounter()
{
    PrimaryActorTick.bCanEverTick = false;

    BellCore = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("BellCore"));
    SetRootComponent(BellCore);
    BellCore->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    BellCore->SetGenerateOverlapEvents(false);
    BellCore->SetRelativeLocation(FVector(0.0f, 0.0f, 110.0f));
    BellCore->SetRelativeScale3D(FVector(1.15f, 1.15f, 2.2f));

    static ConstructorHelpers::FObjectFinder<UStaticMesh> BellMesh(
        TEXT("/Engine/BasicShapes/Cylinder.Cylinder"));
    if (BellMesh.Succeeded())
    {
        BellCore->SetStaticMesh(BellMesh.Object);
    }

    AcousticListener = CreateDefaultSubobject<USinoMudoAcousticComponent>(TEXT("AcousticListener"));
}

void ASinoMudoFinalBellEncounter::BeginPlay()
{
    Super::BeginPlay();

    if (AcousticListener)
    {
        AcousticListener->AcousticStimulusReceived.AddDynamic(
            this, &ASinoMudoFinalBellEncounter::HandleAcousticStimulus);
    }

    if (UWorld* World = GetWorld())
    {
        if (APlayerController* PC = World->GetFirstPlayerController())
        {
            if (ASinoMudoHUD* HUD = Cast<ASinoMudoHUD>(PC->GetHUD()))
            {
                HUD->SetObjectiveText(FText::FromString(
                    TEXT("Sino Final: 1/2/3 selecionam 220/440/660 Hz; Q emite a nota.")));
                HUD->ShowNarrativeRow(TEXT("LORE_FINAL_001"), 7.0f);
            }
        }
    }
}

void ASinoMudoFinalBellEncounter::HandleAcousticStimulus(
    const FSinoMudoAcousticStimulus& Stimulus)
{
    if (bEncounterComplete || Stimulus.ReceivedStrength < MinimumReceivedStrength ||
        !Cast<ASinoMudoCharacter>(Stimulus.SourceActor.Get()))
    {
        return;
    }

    const float ExpectedHz = GFinalBellFrequenciesHz[ResonanceStep];
    const bool bCorrectTone =
        FMath::Abs(Stimulus.FrequencyHz - ExpectedHz) <= FrequencyToleranceHz;

    if (!bCorrectTone)
    {
        ResonanceStep = 0;
        UpdateObjective();
        return;
    }

    ++ResonanceStep;
    if (ResonanceStep >= UE_ARRAY_COUNT(GFinalBellFrequenciesHz))
    {
        CompleteEncounter();
        return;
    }

    if (UWorld* World = GetWorld())
    {
        if (APlayerController* PC = World->GetFirstPlayerController())
        {
            if (ASinoMudoHUD* HUD = Cast<ASinoMudoHUD>(PC->GetHUD()))
            {
                const FName NarrativeRow = ResonanceStep == 1
                    ? FName(TEXT("LORE_FINAL_002"))
                    : FName(TEXT("LORE_FINAL_003"));
                HUD->ShowNarrativeRow(NarrativeRow, 5.5f);
            }
        }
    }
    UpdateObjective();
}

void ASinoMudoFinalBellEncounter::UpdateObjective()
{
    if (UWorld* World = GetWorld())
    {
        if (APlayerController* PC = World->GetFirstPlayerController())
        {
            if (ASinoMudoHUD* HUD = Cast<ASinoMudoHUD>(PC->GetHUD()))
            {
                static const TCHAR* StepHints[] = {
                    TEXT("Primeira nota: 220 Hz"),
                    TEXT("Segunda nota: 440 Hz"),
                    TEXT("Terceira nota: 660 Hz")
                };
                const int32 SafeStep = FMath::Clamp(ResonanceStep, 0, 2);
                HUD->SetObjectiveText(FText::FromString(FString::Printf(
                    TEXT("Sino Final  |  %d/3  |  %s"),
                    ResonanceStep, StepHints[SafeStep])));
            }
        }
    }
}

void ASinoMudoFinalBellEncounter::CompleteEncounter()
{
    if (bEncounterComplete)
    {
        return;
    }

    bEncounterComplete = true;
    if (AcousticListener)
    {
        AcousticListener->SetListeningEnabled(false);
    }

    if (UWorld* World = GetWorld())
    {
        if (ASinoMudoGameMode* GameMode = World->GetAuthGameMode<ASinoMudoGameMode>())
        {
            GameMode->CompleteDemo(this);
        }
        else if (APlayerController* PC = World->GetFirstPlayerController())
        {
            if (ASinoMudoHUD* HUD = Cast<ASinoMudoHUD>(PC->GetHUD()))
            {
                HUD->ShowDemoComplete();
            }
        }
    }

    UE_LOG(LogTemp, Log, TEXT("Sino Mudo: final bell sequence completed; demo ending triggered."));
}
