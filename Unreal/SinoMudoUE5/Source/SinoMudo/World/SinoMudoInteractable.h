#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "SinoMudoInteractable.generated.h"

UINTERFACE(BlueprintType)
class SINOMUDO_API USinoMudoInteractable : public UInterface
{
    GENERATED_BODY()
};

class SINOMUDO_API ISinoMudoInteractable
{
    GENERATED_BODY()

public:
    UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "Sino Mudo|Interaction")
    FText GetInteractionPrompt() const;

    UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "Sino Mudo|Interaction")
    bool CanInteract(AActor* Interactor) const;

    UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "Sino Mudo|Interaction")
    void Interact(AActor* Interactor);
};
