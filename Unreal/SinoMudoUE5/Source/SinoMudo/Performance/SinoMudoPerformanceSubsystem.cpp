#include "Performance/SinoMudoPerformanceSubsystem.h"

#include "HAL/IConsoleManager.h"
#include "Scalability.h"
#include "Engine/World.h"

void USinoMudoPerformanceSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
    Super::Initialize(Collection);

    const UWorld* World = GetWorld();
    if (!World || !World->IsGameWorld() || World->GetNetMode() == NM_DedicatedServer)
    {
        return;
    }

    const int32 ExistingQuality = Scalability::GetQualityLevels().GetSingleQualityLevel();
    const int32 InitialQuality = ExistingQuality >= 0
        ? FMath::Clamp(ExistingQuality, 0, 2)
        : 1;

    CurrentTier = static_cast<ESinoMudoQualityTier>(InitialQuality);
    // Preserve the player's existing scalability settings until a real tier transition is needed.
}

bool USinoMudoPerformanceSubsystem::IsTickable() const
{
    const UWorld* World = GetWorld();
    return World && World->IsGameWorld() &&
        World->GetNetMode() != NM_DedicatedServer &&
        !World->IsPaused() &&
        bAutomaticScalingEnabled;
}

TStatId USinoMudoPerformanceSubsystem::GetStatId() const
{
    RETURN_QUICK_DECLARE_CYCLE_STAT(USinoMudoPerformanceSubsystem, STATGROUP_Tickables);
}

void USinoMudoPerformanceSubsystem::Tick(float DeltaTime)
{
    if (!bAutomaticScalingEnabled || DeltaTime <= 0.0f)
    {
        return;
    }

    WindowDurationSeconds += DeltaTime;
    AccumulatedFrameTimeSeconds += DeltaTime;
    ++SampledFrames;

    if (WindowDurationSeconds >= EvaluationWindowSeconds)
    {
        EvaluatePerformanceWindow();
    }
}

void USinoMudoPerformanceSubsystem::EvaluatePerformanceWindow()
{
    if (SampledFrames <= 0 || AccumulatedFrameTimeSeconds <= 0.0f)
    {
        WindowDurationSeconds = 0.0f;
        AccumulatedFrameTimeSeconds = 0.0f;
        SampledFrames = 0;
        return;
    }

    const float AverageFrameTime = AccumulatedFrameTimeSeconds / static_cast<float>(SampledFrames);
    LastAverageFPS = 1.0f / FMath::Max(AverageFrameTime, KINDA_SMALL_NUMBER);

    WindowDurationSeconds = 0.0f;
    AccumulatedFrameTimeSeconds = 0.0f;
    SampledFrames = 0;

    const uint8 CurrentIndex = static_cast<uint8>(CurrentTier);
    if (AverageFrameTime > SlowFrameTimeSeconds)
    {
        ++ConsecutiveSlowWindows;
        ConsecutiveStableWindows = 0;

        if (ConsecutiveSlowWindows >= SlowWindowsBeforeDowngrade && CurrentIndex > 0)
        {
            CurrentTier = static_cast<ESinoMudoQualityTier>(CurrentIndex - 1);
            ConsecutiveSlowWindows = 0;
            ApplyQualityTier();
        }
        return;
    }

    if (AverageFrameTime < StableFrameTimeSeconds)
    {
        ++ConsecutiveStableWindows;
        ConsecutiveSlowWindows = 0;

        if (ConsecutiveStableWindows >= StableWindowsBeforeUpgrade && CurrentIndex < 2)
        {
            CurrentTier = static_cast<ESinoMudoQualityTier>(CurrentIndex + 1);
            ConsecutiveStableWindows = 0;
            ApplyQualityTier();
        }
        return;
    }

    // The hysteresis band prevents quality oscillation around one FPS threshold.
    ConsecutiveSlowWindows = 0;
    ConsecutiveStableWindows = 0;
}

void USinoMudoPerformanceSubsystem::SetAutomaticScalingEnabled(bool bEnabled)
{
    bAutomaticScalingEnabled = bEnabled;
    ConsecutiveSlowWindows = 0;
    ConsecutiveStableWindows = 0;
    WindowDurationSeconds = 0.0f;
    AccumulatedFrameTimeSeconds = 0.0f;
    SampledFrames = 0;
}

void USinoMudoPerformanceSubsystem::SetQualityTier(ESinoMudoQualityTier NewTier)
{
    const int32 SafeTier = FMath::Clamp(static_cast<int32>(NewTier), 0, 2);
    CurrentTier = static_cast<ESinoMudoQualityTier>(SafeTier);
    SetAutomaticScalingEnabled(false);
    ApplyQualityTier();
}

void USinoMudoPerformanceSubsystem::ApplyQualityTier()
{
    const int32 QualityIndex = static_cast<int32>(CurrentTier);
    Scalability::FQualityLevels QualityLevels = Scalability::GetQualityLevels();
    QualityLevels.SetFromSingleQualityLevel(QualityIndex);

    float ResolutionScale = 100.0f;
    int32 MotionBlurQuality = 2;
    int32 BloomQuality = 4;
    int32 VolumetricFog = 1;
    int32 DetailMode = 2;

    switch (CurrentTier)
    {
    case ESinoMudoQualityTier::Low:
        ResolutionScale = 65.0f;
        MotionBlurQuality = 0;
        BloomQuality = 1;
        VolumetricFog = 0;
        DetailMode = 0;
        break;

    case ESinoMudoQualityTier::Balanced:
        ResolutionScale = 82.0f;
        MotionBlurQuality = 1;
        BloomQuality = 3;
        VolumetricFog = 1;
        DetailMode = 1;
        break;

    case ESinoMudoQualityTier::High:
    default:
        ResolutionScale = 100.0f;
        MotionBlurQuality = 2;
        BloomQuality = 4;
        VolumetricFog = 1;
        DetailMode = 2;
        break;
    }

    QualityLevels.ResolutionQuality = ResolutionScale;
    Scalability::SetQualityLevels(QualityLevels);

    const auto SetIntCVar = [](const TCHAR* Name, int32 Value)
    {
        if (IConsoleVariable* Variable = IConsoleManager::Get().FindConsoleVariable(Name))
        {
            Variable->Set(Value, ECVF_SetByGameSetting);
        }
    };

    SetIntCVar(TEXT("r.MotionBlurQuality"), MotionBlurQuality);
    SetIntCVar(TEXT("r.BloomQuality"), BloomQuality);
    SetIntCVar(TEXT("r.VolumetricFog"), VolumetricFog);
    SetIntCVar(TEXT("r.DetailMode"), DetailMode);
    SetIntCVar(TEXT("r.AntiAliasingMethod"), 4);
    SetIntCVar(TEXT("r.TemporalAA.Upsampling"), 1);

    UE_LOG(
        LogTemp,
        Log,
        TEXT("[SinoMudo][Performance] Quality tier=%d, resolution scale=%.0f%%, auto=%s"),
        QualityIndex,
        ResolutionScale,
        bAutomaticScalingEnabled ? TEXT("true") : TEXT("false"));
}
