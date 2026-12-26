#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Components/StaticMeshComponent.h"
#include "SinoMudoFamiliarBase.generated.h"

UENUM(BlueprintType)
enum class ESinoMudoFamiliar : uint8 { GuideFairy, SingingFairy, ElementalIncubus, MaskedImp, AutonomousSword, EchoBat, DrainingWraith };

UCLASS()
class SINOMUDO_API ASinoMudoFamiliarBase : public AActor
{
    GENERATED_BODY()
public:
    ASinoMudoFamiliarBase();
    virtual void Tick(float DeltaSeconds) override;
    UFUNCTION(BlueprintCallable, Category="Sino Mudo|Familiar") void Configure(ESinoMudoFamiliar InKind, int32 InLevel);
    UFUNCTION(BlueprintPure, Category="Sino Mudo|Familiar") ESinoMudoFamiliar GetKind() const { return Kind; }
    UFUNCTION(BlueprintPure, Category="Sino Mudo|Familiar") int32 GetLevel() const { return Level; }
private:
    UPROPERTY(VisibleAnywhere, Category="Sino Mudo|Familiar")
    TObjectPtr<UStaticMeshComponent> FamiliarVisual;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Sino Mudo|Familiar", meta=(AllowPrivateAccess="true")) ESinoMudoFamiliar Kind=ESinoMudoFamiliar::GuideFairy;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Sino Mudo|Familiar", meta=(AllowPrivateAccess="true")) int32 Level=1;
    float OrbitPhase=0.0f;
};
