#include "Game/SinoMudoHUD.h"

#include "CanvasItem.h"
#include "Engine/Canvas.h"
#include "Engine/Engine.h"

ASinoMudoHUD::ASinoMudoHUD()
{
    PrimaryActorTick.bCanEverTick = true;
}

void ASinoMudoHUD::ShowCheckpointFeedback(bool bSucceeded, FName CheckpointId)
{
    bStatusSucceeded = bSucceeded;
    StatusTimeRemaining = 2.8f;

    if (bSucceeded)
    {
        StatusText = FString::Printf(
            TEXT("PROGRESSO REGISTRADO  |  %s"),
            *CheckpointId.ToString());
    }
    else
    {
        StatusText = TEXT("FALHA AO REGISTRAR  |  TENTE NOVAMENTE");
    }
}

void ASinoMudoHUD::ShowRecoveryFeedback(bool bSucceeded)
{
    bStatusSucceeded = bSucceeded;
    StatusTimeRemaining = 2.8f;
    StatusText = bSucceeded
        ? TEXT("PROGRESSO RECUPERADO")
        : TEXT("FALHA NA RECUPERACAO");
}

void ASinoMudoHUD::SetInteractionPrompt(const FText& Prompt)
{
    InteractionPrompt = Prompt.IsEmpty() ? FString() : Prompt.ToString();
}

void ASinoMudoHUD::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    StatusTimeRemaining = FMath::Max(0.0f, StatusTimeRemaining - DeltaSeconds);
}

void ASinoMudoHUD::DrawHUD()
{
    Super::DrawHUD();

    if (!Canvas || StatusTimeRemaining <= 0.0f || !GEngine)
    {
        return;
    }

    const FLinearColor TextColor = bStatusSucceeded
        ? FLinearColor(0.48f, 0.82f, 0.70f, 1.0f)
        : FLinearColor(0.86f, 0.48f, 0.38f, 1.0f);

    FCanvasTextItem TextItem(
        FVector2D::ZeroVector,
        FText::FromString(StatusText),
        GEngine->GetMediumFont(),
        TextColor);
    TextItem.Scale = FVector2D(1.0f, 1.0f);
    TextItem.bCentreX = true;
    TextItem.bCentreY = true;

    const float FadeStart = 0.55f;
    const float Alpha = StatusTimeRemaining < FadeStart
        ? StatusTimeRemaining / FadeStart
        : 1.0f;
    TextItem.SetColor(TextColor.CopyWithNewOpacity(Alpha));

    Canvas->DrawItem(
        TextItem,
        FVector2D(Canvas->ClipX * 0.5f, Canvas->ClipY * 0.84f));
}
