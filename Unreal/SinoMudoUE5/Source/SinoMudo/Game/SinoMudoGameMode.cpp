#include "Game/SinoMudoGameMode.h"

#include "Character/SinoMudoCharacter.h"
#include "Game/SinoMudoHUD.h"
#include "GameFramework/PlayerController.h"
#include "Engine/World.h"

ASinoMudoGameMode::ASinoMudoGameMode()
{
    DefaultPawnClass = ASinoMudoCharacter::StaticClass();
    HUDClass = ASinoMudoHUD::StaticClass();
}

bool ASinoMudoGameMode::CompleteDemo(AActor* CompletingActor)
{
    if (bDemoComplete || !IsValid(CompletingActor))
    {
        return false;
    }

    bDemoComplete = true;
    if (UWorld* World = GetWorld())
    {
        if (APlayerController* PC = World->GetFirstPlayerController())
        {
            if (ASinoMudoHUD* HUD = Cast<ASinoMudoHUD>(PC->GetHUD()))
            {
                HUD->ShowDemoComplete();
                if (!HUD->ShowNarrativeRow(TEXT("LORE_FINAL_004"), 12.0f))
                {
                    HUD->ShowSubtitle(TEXT("O Arquivista"),
                        FText::FromString(TEXT("O último sino encontrou sua voz. O silêncio agora pertence a quem sabe escutar.")),
                        12.0f);
                }
            }
        }
    }

    UE_LOG(LogTemp, Log, TEXT("Sino Mudo: demo completed by '%s'."), *GetNameSafe(CompletingActor));
    return true;
}
