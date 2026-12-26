#include "Game/SinoMudoHUD.h"

#include "CanvasItem.h"
#include "Content/SinoMudoContentSubsystem.h"
#include "Engine/Canvas.h"
#include "Engine/Engine.h"
#include "Engine/GameInstance.h"
#include "Engine/World.h"
#include "Engine/Texture2D.h"
#include "Inventory/SinoMudoInventoryComponent.h"
#include "Relics/SinoMudoRelicSubsystem.h"
#include "Engine/GameInstance.h"

ASinoMudoHUD::ASinoMudoHUD()
{
    PrimaryActorTick.bCanEverTick = true;
}

void ASinoMudoHUD::ShowCheckpointFeedback(bool bSucceeded, FName CheckpointId)
{
    bStatusSucceeded = bSucceeded;
    StatusTimeRemaining = 2.8f;
    StatusText = bSucceeded
        ? FString::Printf(TEXT("PROGRESSO REGISTRADO  |  %s"), *CheckpointId.ToString())
        : TEXT("FALHA AO REGISTRAR  |  TENTE NOVAMENTE");
}

void ASinoMudoHUD::ShowRecoveryFeedback(bool bSucceeded)
{
    bStatusSucceeded = bSucceeded;
    StatusTimeRemaining = 2.8f;
    StatusText = bSucceeded ? TEXT("PROGRESSO RECUPERADO") : TEXT("FALHA NA RECUPERACAO");
}

void ASinoMudoHUD::ShowAbilityFeedback(bool bSucceeded, int32 RevealedMarkers)
{
    bStatusSucceeded = bSucceeded;
    StatusTimeRemaining = 2.8f;
    StatusText = RevealedMarkers < 0
        ? TEXT("PULSO DE ECO AINDA NAO DESBLOQUEADO")
        : (bSucceeded
            ? FString::Printf(TEXT("PULSO DE ECO  |  %d RASTROS REVELADOS"), RevealedMarkers)
            : TEXT("PULSO DE ECO  |  NENHUM RASTRO AO ALCANCE"));
}

void ASinoMudoHUD::ShowAbilityUnlockedFeedback(FName AbilityId)
{
    bStatusSucceeded = true;
    StatusTimeRemaining = 3.5f;
    StatusText = AbilityId == FName(TEXT("echo_pulse"))
        ? TEXT("HABILIDADE ADQUIRIDA  |  PULSO DE ECO")
        : FString::Printf(TEXT("HABILIDADE ADQUIRIDA  |  %s"), *AbilityId.ToString());
}

void ASinoMudoHUD::ShowResonanceFeedback(FName MaterialId, float FrequencyHz)
{
    bStatusSucceeded = true;
    StatusTimeRemaining = 1.6f;
    StatusText = FString::Printf(TEXT("RESSONANCIA  |  %s  |  %.0f Hz"),
        *MaterialId.ToString(), FrequencyHz);
}

void ASinoMudoHUD::ShowAcousticWave(float Strength)
{
    AcousticWaveTimeRemaining = 0.85f;
    AcousticWaveStrength = FMath::Clamp(Strength, 0.0f, 1.0f);
}

void ASinoMudoHUD::SetInteractionPrompt(const FText& Prompt)
{
    InteractionPrompt = Prompt.IsEmpty() ? FString() : Prompt.ToString();
}

void ASinoMudoHUD::SetObjectiveText(const FText& Objective)
{
    ObjectiveText = Objective.ToString();
}

void ASinoMudoHUD::SetRPGStatus(float CurrentMP,float MaxMP,const FText& Form,const FText& Familiar,const FText& Equipment){RPGCurrentMP=FMath::Max(0.0f,CurrentMP);RPGMaxMP=FMath::Max(1.0f,MaxMP);ActiveFormText=Form.ToString();ActiveFamiliarText=Familiar.ToString();EquipmentText=Equipment.ToString();}

void ASinoMudoHUD::ToggleRPGMenu(bool bInventory)
{
    bRPGMenuOpen = !bRPGMenuOpen;
    bInventoryMenu = bInventory;
}

void ASinoMudoHUD::CloseRPGMenu() { bRPGMenuOpen = false; }

void ASinoMudoHUD::SetCombatStatus(float CurrentHP, float MaxHP, int32 Hearts)
{
    RPGMaxHP = FMath::Max(1.0f, MaxHP);
    RPGCurrentHP = FMath::Clamp(CurrentHP, 0.0f, RPGMaxHP);
    RPGHearts = FMath::Max(0, Hearts);
}

void ASinoMudoHUD::ShowSubtitle(const FString& Speaker, const FText& Dialogue, float Duration)
{
    SubtitleSpeaker = Speaker;
    SubtitleText = Dialogue.ToString();
    SubtitleTimeRemaining = FMath::Clamp(Duration, 0.5f, 30.0f);
}

bool ASinoMudoHUD::ShowNarrativeRow(FName RowName, float Duration)
{
    UWorld* World = GetWorld();
    UGameInstance* GameInstance = World ? World->GetGameInstance() : nullptr;
    USinoMudoContentSubsystem* Content =
        GameInstance ? GameInstance->GetSubsystem<USinoMudoContentSubsystem>() : nullptr;

    FString Speaker;
    FText Dialogue;
    FName Trigger;
    int32 Sequence = 0;
    if (!Content || !Content->GetNarrativeEntry(RowName, Speaker, Dialogue, Trigger, Sequence))
    {
        UE_LOG(LogTemp, Warning, TEXT("Sino Mudo HUD: narrative row '%s' unavailable."), *RowName.ToString());
        return false;
    }

    ShowSubtitle(Speaker, Dialogue, Duration);
    return true;
}

void ASinoMudoHUD::ShowDemoComplete()
{
    bDemoComplete = true;
    ObjectiveText = TEXT("DEMO CONCLUÍDA");
    if (SubtitleText.IsEmpty())
    {
        SubtitleSpeaker = TEXT("O Arquivista");
        SubtitleText = TEXT("O último sino encontrou sua voz. O silêncio agora pertence a quem sabe escutar.");
        SubtitleTimeRemaining = 12.0f;
    }
}

void ASinoMudoHUD::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    StatusTimeRemaining = FMath::Max(0.0f, StatusTimeRemaining - DeltaSeconds);
    AcousticWaveTimeRemaining = FMath::Max(0.0f, AcousticWaveTimeRemaining - DeltaSeconds);
    SubtitleTimeRemaining = FMath::Max(0.0f, SubtitleTimeRemaining - DeltaSeconds);
}

void ASinoMudoHUD::DrawHUD()
{
    Super::DrawHUD();

    if (!Canvas || !GEngine)
    {
        return;
    }

    if (!ObjectiveText.IsEmpty())
    {
        FCanvasTextItem ObjectiveItem(
            FVector2D(28.0f, 24.0f), FText::FromString(ObjectiveText),
            GEngine->GetMediumFont(), FLinearColor(0.92f, 0.88f, 0.76f, 0.98f));
        ObjectiveItem.Scale = FVector2D(0.88f, 0.88f);
        Canvas->DrawItem(ObjectiveItem);
    }

    if (StatusTimeRemaining > 0.0f)
    {
        const FLinearColor TextColor = bStatusSucceeded
            ? FLinearColor(0.48f, 0.82f, 0.70f, 1.0f)
            : FLinearColor(0.86f, 0.48f, 0.38f, 1.0f);
        FCanvasTextItem StatusItem(FVector2D::ZeroVector, FText::FromString(StatusText),
            GEngine->GetMediumFont(), TextColor);
        StatusItem.Scale = FVector2D(1.0f, 1.0f);
        StatusItem.bCentreX = true;
        StatusItem.bCentreY = true;
        const float FadeStart = 0.55f;
        const float Alpha = StatusTimeRemaining < FadeStart
            ? StatusTimeRemaining / FadeStart : 1.0f;
        StatusItem.SetColor(TextColor.CopyWithNewOpacity(Alpha));
        Canvas->DrawItem(StatusItem, FVector2D(Canvas->ClipX * 0.5f, Canvas->ClipY * 0.80f));
    }

    if (AcousticWaveTimeRemaining > 0.0f)
    {
        const float Progress = 1.0f - (AcousticWaveTimeRemaining / 0.85f);
        const float Alpha = FMath::Clamp(AcousticWaveTimeRemaining / 0.85f, 0.0f, 1.0f) *
            AcousticWaveStrength;
        const FVector2D Center(Canvas->ClipX * 0.5f, Canvas->ClipY * 0.52f);
        for (int32 Ring = 0; Ring < 3; ++Ring)
        {
            const float Radius = 16.0f + Progress * (72.0f + Ring * 22.0f);
            for (int32 Segment = 0; Segment < 40; ++Segment)
            {
                const float A0 = (2.0f * PI * Segment) / 40.0f;
                const float A1 = (2.0f * PI * (Segment + 1)) / 40.0f;
                FCanvasLineItem Line(
                    Center + FVector2D(FMath::Cos(A0), FMath::Sin(A0)) * Radius,
                    Center + FVector2D(FMath::Cos(A1), FMath::Sin(A1)) * Radius);
                Line.SetColor(FLinearColor(0.47f, 0.78f, 0.70f, Alpha));
                Canvas->DrawItem(Line);
            }
        }
    }

    if (!InteractionPrompt.IsEmpty())
    {
        FCanvasTextItem PromptItem(FVector2D::ZeroVector, FText::FromString(InteractionPrompt),
            GEngine->GetMediumFont(), FLinearColor(0.92f, 0.88f, 0.76f, 0.96f));
        PromptItem.Scale = FVector2D(0.9f, 0.9f);
        PromptItem.bCentreX = true;
        PromptItem.bCentreY = true;
        Canvas->DrawItem(PromptItem, FVector2D(Canvas->ClipX * 0.5f, Canvas->ClipY * 0.72f));
    }

    if (SubtitleTimeRemaining > 0.0f)
    {
        const float Alpha = FMath::Clamp(SubtitleTimeRemaining / 1.0f, 0.0f, 1.0f);
        FCanvasTextItem SpeakerItem(FVector2D::ZeroVector, FText::FromString(SubtitleSpeaker),
            GEngine->GetMediumFont(), FLinearColor(0.70f, 0.84f, 0.80f, Alpha));
        SpeakerItem.bCentreX = true;
        Canvas->DrawItem(SpeakerItem, FVector2D(Canvas->ClipX * 0.5f, Canvas->ClipY * 0.845f));

        FCanvasTextItem SubtitleItem(FVector2D::ZeroVector, FText::FromString(SubtitleText),
            GEngine->GetSmallFont(), FLinearColor(0.96f, 0.94f, 0.88f, Alpha));
        SubtitleItem.bCentreX = true;
        Canvas->DrawItem(SubtitleItem, FVector2D(Canvas->ClipX * 0.5f, Canvas->ClipY * 0.885f));
    }

    const float BarW=220.0f, BarH=9.0f, BarX=28.0f, BarY=Canvas->ClipY-92.0f;
    FCanvasTileItem HPBack(FVector2D(BarX,BarY-16.0f),FVector2D(BarW,BarH),FLinearColor(0.08f,0.10f,0.14f,0.9f)); Canvas->DrawItem(HPBack);
    FCanvasTileItem HPFill(FVector2D(BarX,BarY-16.0f),FVector2D(BarW*FMath::Clamp(RPGCurrentHP/RPGMaxHP,0.0f,1.0f),BarH),FLinearColor(0.72f,0.22f,0.25f,0.98f)); Canvas->DrawItem(HPFill);
    FCanvasTextItem HPText(FVector2D(BarX,BarY-38.0f),FText::FromString(FString::Printf(TEXT("HP %.0f/%.0f   ♥ %d"),RPGCurrentHP,RPGMaxHP,RPGHearts)),GEngine->GetSmallFont(),FLinearColor(0.95f,0.86f,0.84f)); Canvas->DrawItem(HPText);
    FCanvasTileItem Back(FVector2D(BarX,BarY),FVector2D(BarW,BarH),FLinearColor(0.08f,0.10f,0.14f,0.9f));Canvas->DrawItem(Back);
    FCanvasTileItem Fill(FVector2D(BarX,BarY),FVector2D(BarW*FMath::Clamp(RPGCurrentMP/RPGMaxMP,0.0f,1.0f),BarH),FLinearColor(0.28f,0.68f,0.82f,0.95f));Canvas->DrawItem(Fill);
    FCanvasTextItem RPG(FVector2D(BarX,BarY-24.0f),FText::FromString(FString::Printf(TEXT("MP %.0f/%.0f   Forma: %s   Familiar: %s"),RPGCurrentMP,RPGMaxMP,*ActiveFormText,*ActiveFamiliarText)),GEngine->GetSmallFont(),FLinearColor(0.90f,0.92f,0.96f));Canvas->DrawItem(RPG);
    float MapPercent=0.0f;
    if(GetWorld()&&GetWorld()->GetGameInstance())if(auto* Relics=GetWorld()->GetGameInstance()->GetSubsystem<USinoMudoRelicSubsystem>())MapPercent=Relics->GetMapCompletionPercent();
    FCanvasTextItem MapLabel(FVector2D(BarX,BarY+34.0f),FText::FromString(FString::Printf(TEXT("MAPA %.1f%%"),MapPercent)),GEngine->GetSmallFont(),FLinearColor(0.82f,0.72f,0.50f));Canvas->DrawItem(MapLabel);
    if(!EquipmentText.IsEmpty()){FCanvasTextItem Eq(FVector2D(BarX,BarY+13.0f),FText::FromString(EquipmentText),GEngine->GetSmallFont(),FLinearColor(0.72f,0.78f,0.84f));Eq.Scale=FVector2D(0.75f,0.75f);Canvas->DrawItem(Eq);}

    if (bRPGMenuOpen)
    {
        FCanvasTileItem Shade(FVector2D(0,0),FVector2D(Canvas->ClipX,Canvas->ClipY),FLinearColor(0.025f,0.035f,0.055f,0.94f)); Canvas->DrawItem(Shade);
        const FString Heading = bInventoryMenu ? TEXT("INVENTÁRIO DO ARQUIVISTA") : TEXT("JOGO PAUSADO");
        FCanvasTextItem Title(FVector2D::ZeroVector,FText::FromString(Heading),GEngine->GetLargeFont(),FLinearColor(0.86f,0.76f,0.56f,1)); Title.bCentreX=true; Canvas->DrawItem(Title,FVector2D(Canvas->ClipX*.5f,Canvas->ClipY*.22f));
        const TCHAR* Lines[] = {TEXT("MÃO DIREITA  |  Slot de equipamento ativo"),TEXT("MÃO ESQUERDA |  Escudos e foco mágico"),TEXT("RELÍQUIAS     |  Pulo Duplo, Super Pulo, Chave de Selos, Orbe"),TEXT("SUB-ARMAS     |  Adaga, Machado, Frasco Ígneo, Bumerangue, Cronômetro"),TEXT("FAMILIAR      |  Fada Guia, Fada Cantora, Íncubo, Diabinho, Espada, Morcego, Espectro"),TEXT("GRÁFICOS      |  Baixo / Médio / Alto (definido no menu de opções)"),TEXT("TAB / I fecha o inventário   |   ESC fecha pausa")};
        for(int32 i=0;i<UE_ARRAY_COUNT(Lines);++i){FCanvasTextItem Row(FVector2D::ZeroVector,FText::FromString(Lines[i]),GEngine->GetMediumFont(),FLinearColor(.83f,.87f,.92f,1));Row.bCentreX=true;Canvas->DrawItem(Row,FVector2D(Canvas->ClipX*.5f,Canvas->ClipY*(.34f+i*.055f)));}
    }


    if (PlayerOwner && PlayerOwner->GetPawn())
    {
        if (USinoMudoInventoryComponent* Inventory = PlayerOwner->GetPawn()->FindComponentByClass<USinoMudoInventoryComponent>())
        {
            const FSinoMudoEquippedItem* Right = Inventory->EquippedItems.FindByPredicate([](const FSinoMudoEquippedItem& E){ return E.Slot == ESinoMudoEquipmentSlot::RightHand; });
            const FSinoMudoEquippedItem* Left = Inventory->EquippedItems.FindByPredicate([](const FSinoMudoEquippedItem& E){ return E.Slot == ESinoMudoEquipmentSlot::LeftHand; });
            const FString RightId = Right ? Right->ItemId.ToString() : FString();
            const FString LeftId = Left ? Left->ItemId.ToString() : FString();
            if (RightId != CachedRightHandItemId)
            {
                CachedRightHandItemId = RightId;
                CachedRightHandIcon = Right ? LoadObject<UTexture2D>(nullptr, *Inventory->GetItemIconAssetPath(Right->ItemId)) : nullptr;
            }
            if (LeftId != CachedLeftHandItemId)
            {
                CachedLeftHandItemId = LeftId;
                CachedLeftHandIcon = Left ? LoadObject<UTexture2D>(nullptr, *Inventory->GetItemIconAssetPath(Left->ItemId)) : nullptr;
            }
            if (CachedRightHandIcon)
            {
                FCanvasTileItem Item(FVector2D(Canvas->ClipX - 112.0f, Canvas->ClipY - 102.0f), CachedRightHandIcon->GetResource(), FVector2D(44.0f,44.0f), FLinearColor::White);
                Item.BlendMode = SE_BLEND_Translucent; Canvas->DrawItem(Item);
            }
            if (CachedLeftHandIcon)
            {
                FCanvasTileItem Item(FVector2D(Canvas->ClipX - 60.0f, Canvas->ClipY - 102.0f), CachedLeftHandIcon->GetResource(), FVector2D(44.0f,44.0f), FLinearColor::White);
                Item.BlendMode = SE_BLEND_Translucent; Canvas->DrawItem(Item);
            }
        }
    }

    if (bDemoComplete)
    {
        FCanvasTextItem EndingItem(FVector2D::ZeroVector, FText::FromString(TEXT("SINO MUDO  |  FIM DA DEMO")),
            GEngine->GetLargeFont(), FLinearColor(0.78f, 0.90f, 0.82f, 0.98f));
        EndingItem.bCentreX = true;
        EndingItem.bCentreY = true;
        Canvas->DrawItem(EndingItem, FVector2D(Canvas->ClipX * 0.5f, Canvas->ClipY * 0.42f));
    }
}
