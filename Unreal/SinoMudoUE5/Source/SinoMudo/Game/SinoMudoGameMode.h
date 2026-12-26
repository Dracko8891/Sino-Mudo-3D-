#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "SinoMudoGameMode.generated.h"

UCLASS()
class SINOMUDO_API ASinoMudoGameMode : public AGameModeBase
{
    GENERATED_BODY()

public:
    ASinoMudoGameMode();

    UFUNCTION(BlueprintCallable, Category="Sino Mudo|Finale")
    bool CompleteDemo(AActor* CompletingActor);

    UFUNCTION(BlueprintPure, Category="Sino Mudo|Finale")
    bool IsDemoComplete() const { return bDemoComplete; }

private:
    UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category="Sino Mudo|Finale",
        meta=(AllowPrivateAccess="true"))
    bool bDemoComplete = false;
};
