#pragma once

#include "CoreMinimal.h"
#include "Subsystems/WorldSubsystem.h"
#include "SinoMudoPerformanceSubsystem.generated.h"

UENUM(BlueprintType)
enum class ESinoMudoQualityTier : uint8
{
    Low UMETA(DisplayName = "Low"),
    Balanced UMETA(DisplayName = "Balanced"),
    High UMETA(DisplayName = "High")
};

/**
 * Runtime scalability controller.
 *
 * Samples world frame time in windows and applies conservative quality changes
 * with hysteresis. It never changes gameplay-critical collision, interaction,
 * progression, or visibility rules.
 */
UCLASS()
class SINOMUDO_API USinoMudoPerformanceSubsystem : public UTickableWorldSubsystem
{
    GENERATED_BODY()

public:
    virtual void Initialize(FSubsystemCollectionBase& Collection) override;
    virtual void Tick(float DeltaTime) override;
    virtual TStatId GetStatId() const override;
    virtual bool IsTickable() const override;

    UFUNCTION(BlueprintPure, Category = "Sino Mudo|Performance")
    ESinoMudoQualityTier GetCurrentQualityTier() const { return CurrentTier; }

    UFUNCTION(BlueprintPure, Category = "Sino Mudo|Performance")
    float GetLastAverageFPS() const { return LastAverageFPS; }

    UFUNCTION(BlueprintPure, Category = "Sino Mudo|Performance")
    bool IsAutomaticScalingEnabled() const { return bAutomaticScalingEnabled; }

    UFUNCTION(BlueprintCallable, Category = "Sino Mudo|Performance")
    void SetAutomaticScalingEnabled(bool bEnabled);

    /** Manual selection disables automatic changes until re-enabled. */
    UFUNCTION(BlueprintCallable, Category = "Sino Mudo|Performance")
    void SetQualityTier(ESinoMudoQualityTier NewTier);

private:
    void EvaluatePerformanceWindow();
    void ApplyQualityTier();

    UPROPERTY(EditDefaultsOnly, Category = "Sino Mudo|Performance")
    bool bAutomaticScalingEnabled = true;

    UPROPERTY(VisibleInstanceOnly, Category = "Sino Mudo|Performance")
    ESinoMudoQualityTier CurrentTier = ESinoMudoQualityTier::Balanced;

    UPROPERTY(VisibleInstanceOnly, Category = "Sino Mudo|Performance")
    float LastAverageFPS = 0.0f;

    float WindowDurationSeconds = 0.0f;
    float AccumulatedFrameTimeSeconds = 0.0f;
    int32 SampledFrames = 0;
    int32 ConsecutiveSlowWindows = 0;
    int32 ConsecutiveStableWindows = 0;

    static constexpr float EvaluationWindowSeconds = 2.0f;
    static constexpr float SlowFrameTimeSeconds = 0.024f;
    static constexpr float StableFrameTimeSeconds = 0.018f;
    static constexpr int32 SlowWindowsBeforeDowngrade = 2;
    static constexpr int32 StableWindowsBeforeUpgrade = 8;
};
