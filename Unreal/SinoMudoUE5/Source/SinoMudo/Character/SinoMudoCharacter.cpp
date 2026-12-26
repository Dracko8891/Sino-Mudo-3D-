#include "Character/SinoMudoCharacter.h"
#include "Combat/SinoMudoCombatComponent.h"
#include "AI/SinoMudoSensoryEnemy.h"
#include "Acoustics/SinoMudoAcousticComponent.h"
#include "Forms/SinoMudoFormComponent.h"
#include "Familiars/SinoMudoFamiliarComponent.h"
#include "Inventory/SinoMudoInventoryComponent.h"
#include "Stats/SinoMudoStatsComponent.h"
#include "Spells/SinoMudoCommandBufferComponent.h"
#include "Relics/SinoMudoRelicSubsystem.h"

#include "Camera/CameraComponent.h"
#include "Components/InputComponent.h"
#include "InputCoreTypes.h"
#include "Kismet/GameplayStatics.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Engine/SkeletalMesh.h"
#include "Animation/AnimInstance.h"
#include "Components/SkeletalMeshComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/Controller.h"
#include "GameFramework/SpringArmComponent.h"
#include "UObject/ConstructorHelpers.h"
#include "World/SinoMudoInteractable.h"
#include "World/SinoMudoProgressionComponent.h"
#include "Game/SinoMudoSaveSubsystem.h"
#include "Game/SinoMudoHUD.h"
#include "GameFramework/PlayerController.h"
#include "Engine/GameInstance.h"
#include "Engine/World.h"
#include "EngineUtils.h"
#include "World/SinoMudoResonanceMarker.h"
#include "World/SinoMudoGate.h"
#include "World/SinoMudoResonanceMechanism.h"

ASinoMudoCharacter::ASinoMudoCharacter()
{
    PrimaryActorTick.bCanEverTick = true;
    ArticulatedVisual = GetMesh();
    if (ArticulatedVisual) ArticulatedVisual->SetVisibility(false, true);

    ProgressionComponent = CreateDefaultSubobject<USinoMudoProgressionComponent>(TEXT("ProgressionComponent"));
    CombatComponent = CreateDefaultSubobject<USinoMudoCombatComponent>(TEXT("CombatComponent"));
    AcousticComponent = CreateDefaultSubobject<USinoMudoAcousticComponent>(TEXT("AcousticComponent"));
    FormComponent = CreateDefaultSubobject<USinoMudoFormComponent>(TEXT("FormComponent"));
    FamiliarComponent = CreateDefaultSubobject<USinoMudoFamiliarComponent>(TEXT("FamiliarComponent"));
    InventoryComponent = CreateDefaultSubobject<USinoMudoInventoryComponent>(TEXT("InventoryComponent"));
    StatsComponent = CreateDefaultSubobject<USinoMudoStatsComponent>(TEXT("StatsComponent"));
    CommandBufferComponent = CreateDefaultSubobject<USinoMudoCommandBufferComponent>(TEXT("CommandBufferComponent"));

    bUseControllerRotationPitch = false;
    bUseControllerRotationYaw = false;
    bUseControllerRotationRoll = false;

    GetCharacterMovement()->bOrientRotationToMovement = true;
    GetCharacterMovement()->RotationRate = FRotator(0.0f, 540.0f, 0.0f);
    GetCharacterMovement()->MaxWalkSpeed = 420.0f;
    GetCharacterMovement()->MaxStepHeight = 45.0f;
    GetCharacterMovement()->SetWalkableFloorAngle(48.0f);
    GetCharacterMovement()->BrakingDecelerationWalking = 1800.0f;

    CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
    CameraBoom->SetupAttachment(RootComponent);
    CameraBoom->TargetArmLength = 420.0f;
    CameraBoom->bUsePawnControlRotation = true;
    CameraBoom->bEnableCameraLag = true;
    CameraBoom->CameraLagSpeed = 12.0f;

    FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
    FollowCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);
    FollowCamera->bUsePawnControlRotation = false;

    // Primitive engine meshes provide a visible, license-safe player proxy before animation assets exist.
    static ConstructorHelpers::FObjectFinder<UStaticMesh> BodyMeshAsset(
        TEXT("/Engine/BasicShapes/Cylinder.Cylinder"));
    static ConstructorHelpers::FObjectFinder<UStaticMesh> HeadMeshAsset(
        TEXT("/Engine/BasicShapes/Sphere.Sphere"));
    static ConstructorHelpers::FObjectFinder<UStaticMesh> LimbMeshAsset(
        TEXT("/Engine/BasicShapes/Cube.Cube"));

    BodyVisual = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("BodyVisual"));
    HeadVisual = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("HeadVisual"));
    LeftArmVisual = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("LeftArmVisual"));
    RightArmVisual = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("RightArmVisual"));
    LeftLegVisual = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("LeftLegVisual"));
    RightLegVisual = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("RightLegVisual"));

    if (BodyMeshAsset.Succeeded())
    {
        ConfigureVisualPart(BodyVisual, BodyMeshAsset.Object, FVector(0.0f, 0.0f, 5.0f), FVector(0.34f, 0.28f, 0.62f));
    }
    if (HeadMeshAsset.Succeeded())
    {
        ConfigureVisualPart(HeadVisual, HeadMeshAsset.Object, FVector(0.0f, 0.0f, 68.0f), FVector(0.24f, 0.24f, 0.24f));
    }
    if (LimbMeshAsset.Succeeded())
    {
        ConfigureVisualPart(LeftArmVisual, LimbMeshAsset.Object, FVector(0.0f, -35.0f, 3.0f), FVector(0.13f, 0.13f, 0.48f));
        ConfigureVisualPart(RightArmVisual, LimbMeshAsset.Object, FVector(0.0f, 35.0f, 3.0f), FVector(0.13f, 0.13f, 0.48f));
        ConfigureVisualPart(LeftLegVisual, LimbMeshAsset.Object, FVector(0.0f, -15.0f, -58.0f), FVector(0.16f, 0.16f, 0.55f));
        ConfigureVisualPart(RightLegVisual, LimbMeshAsset.Object, FVector(0.0f, 15.0f, -58.0f), FVector(0.16f, 0.16f, 0.55f));
    }
}

void ASinoMudoCharacter::ApplyArticulatedCharacter()
{
    if (!ArticulatedVisual) ArticulatedVisual = GetMesh();
    if (!ArticulatedVisual || !ImportedCharacterMesh) return;
    ArticulatedVisual->SetSkeletalMesh(ImportedCharacterMesh);
    if (ImportedAnimationClass) ArticulatedVisual->SetAnimInstanceClass(ImportedAnimationClass);
    ArticulatedVisual->SetVisibility(true, true);
    ArticulatedVisual->SetHiddenInGame(false, true);
    for (UStaticMeshComponent* Proxy : {BodyVisual.Get(),HeadVisual.Get(),LeftArmVisual.Get(),RightArmVisual.Get(),LeftLegVisual.Get(),RightLegVisual.Get()})
    {
        if (Proxy) { Proxy->SetVisibility(false, true); Proxy->SetHiddenInGame(true, true); }
    }
}

void ASinoMudoCharacter::ConfigureVisualPart(
    UStaticMeshComponent* Component,
    UStaticMesh* Mesh,
    const FVector& RelativeLocation,
    const FVector& RelativeScale)
{
    if (!Component || !Mesh)
    {
        return;
    }

    Component->SetupAttachment(GetCapsuleComponent());
    Component->SetStaticMesh(Mesh);
    Component->SetRelativeLocation(RelativeLocation);
    Component->SetRelativeScale3D(RelativeScale);
    Component->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    Component->SetGenerateOverlapEvents(false);
    Component->SetHiddenInGame(false);
    Component->SetVisibility(true);
    Component->SetCastShadow(true);
}

void ASinoMudoCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
    Super::SetupPlayerInputComponent(PlayerInputComponent);

    check(PlayerInputComponent);
    PlayerInputComponent->BindAxis(TEXT("MoveForward"), this, &ASinoMudoCharacter::MoveForward);
    PlayerInputComponent->BindAxis(TEXT("MoveRight"), this, &ASinoMudoCharacter::MoveRight);
    PlayerInputComponent->BindAxis(TEXT("Turn"), this, &APawn::AddControllerYawInput);
    PlayerInputComponent->BindAxis(TEXT("LookUp"), this, &APawn::AddControllerPitchInput);
    PlayerInputComponent->BindAction(TEXT("Jump"), IE_Pressed, this, &ASinoMudoCharacter::Jump);
    PlayerInputComponent->BindAction(TEXT("Jump"), IE_Released, this, &ASinoMudoCharacter::JumpReleased);
    PlayerInputComponent->BindAction(TEXT("Interact"), IE_Pressed, this, &ASinoMudoCharacter::Interact);
    PlayerInputComponent->BindAction(TEXT("RestartCheckpoint"), IE_Pressed, this, &ASinoMudoCharacter::RestartAtCheckpoint);
    PlayerInputComponent->BindAction(TEXT("EchoPulse"), IE_Pressed, this, &ASinoMudoCharacter::EchoPulse);
    PlayerInputComponent->BindAction(TEXT("EchoToneLow"), IE_Pressed, this, &ASinoMudoCharacter::SelectEchoToneLow);
    PlayerInputComponent->BindAction(TEXT("EchoToneMid"), IE_Pressed, this, &ASinoMudoCharacter::SelectEchoToneMid);
    PlayerInputComponent->BindAction(TEXT("EchoToneHigh"), IE_Pressed, this, &ASinoMudoCharacter::SelectEchoToneHigh);
    PlayerInputComponent->BindAction(TEXT("FormWolf"), IE_Pressed, this, &ASinoMudoCharacter::SelectWolfForm);
    PlayerInputComponent->BindAction(TEXT("FormMist"), IE_Pressed, this, &ASinoMudoCharacter::SelectMistForm);
    PlayerInputComponent->BindAction(TEXT("FormBat"), IE_Pressed, this, &ASinoMudoCharacter::SelectBatForm);
    PlayerInputComponent->BindAction(TEXT("FormHuman"), IE_Pressed, this, &ASinoMudoCharacter::SelectHumanForm);
    PlayerInputComponent->BindAction(TEXT("WolfCharge"), IE_Pressed, this, &ASinoMudoCharacter::WolfCharge);
    PlayerInputComponent->BindAction(TEXT("BatSonar"), IE_Pressed, this, &ASinoMudoCharacter::BatSonar);
    PlayerInputComponent->BindAction(TEXT("LightAttack"), IE_Pressed, this, &ASinoMudoCharacter::LightAttack);
    PlayerInputComponent->BindAction(TEXT("HeavyAttack"), IE_Pressed, this, &ASinoMudoCharacter::HeavyAttack);
    PlayerInputComponent->BindAction(TEXT("Dodge"), IE_Pressed, this, &ASinoMudoCharacter::Dodge);
    PlayerInputComponent->BindKey(EKeys::Tab, IE_Pressed, this, &ASinoMudoCharacter::ToggleInventoryMenu);
    PlayerInputComponent->BindKey(EKeys::I, IE_Pressed, this, &ASinoMudoCharacter::ToggleInventoryMenu);
    PlayerInputComponent->BindKey(EKeys::Escape, IE_Pressed, this, &ASinoMudoCharacter::TogglePauseMenu);
    PlayerInputComponent->BindKey(EKeys::A, IE_Pressed, this, &ASinoMudoCharacter::RecordSpellLeft);
    PlayerInputComponent->BindKey(EKeys::D, IE_Pressed, this, &ASinoMudoCharacter::RecordSpellRight);
    PlayerInputComponent->BindKey(EKeys::W, IE_Pressed, this, &ASinoMudoCharacter::RecordSpellUp);
    PlayerInputComponent->BindKey(EKeys::W, IE_Released, this, &ASinoMudoCharacter::RecordSpellUpReleased);
    PlayerInputComponent->BindKey(EKeys::S, IE_Pressed, this, &ASinoMudoCharacter::RecordSpellDown);
    PlayerInputComponent->BindKey(EKeys::T, IE_Pressed, this, &ASinoMudoCharacter::RecordSpellHoldUp);
    PlayerInputComponent->BindKey(EKeys::G, IE_Pressed, this, &ASinoMudoCharacter::ActivateShieldCombo);
}

void ASinoMudoCharacter::ToggleInventoryMenu()
{
    if (APlayerController* PC=Cast<APlayerController>(GetController()))
        if (ASinoMudoHUD* HUD=Cast<ASinoMudoHUD>(PC->GetHUD())) HUD->ToggleRPGMenu(true);
}

void ASinoMudoCharacter::ActivateShieldCombo(){if(InventoryComponent)InventoryComponent->ActivateShieldRodCombo();}

void ASinoMudoCharacter::TogglePauseMenu()
{
    if (APlayerController* PC=Cast<APlayerController>(GetController()))
    {
        if (ASinoMudoHUD* HUD=Cast<ASinoMudoHUD>(PC->GetHUD()))
        {
            const bool bWasOpen=HUD->IsRPGMenuOpen();
            if (bWasOpen) { HUD->CloseRPGMenu(); UGameplayStatics::SetGamePaused(this,false); }
            else { HUD->ToggleRPGMenu(false); UGameplayStatics::SetGamePaused(this,true); }
        }
    }
}

void ASinoMudoCharacter::MoveForward(float Value)
{
    if (!Controller || FMath::IsNearlyZero(Value))
    {
        return;
    }

    const FRotator YawRotation(0.0f, Controller->GetControlRotation().Yaw, 0.0f);
    AddMovementInput(FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X), Value);
}

void ASinoMudoCharacter::MoveRight(float Value)
{
    if (!Controller || FMath::IsNearlyZero(Value))
    {
        return;
    }

    const FRotator YawRotation(0.0f, Controller->GetControlRotation().Yaw, 0.0f);
    AddMovementInput(FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y), Value);
}

void ASinoMudoCharacter::UpdateInteractionPrompt()
{
    APlayerController* PlayerController = Cast<APlayerController>(GetController());
    ASinoMudoHUD* HUD = PlayerController ? Cast<ASinoMudoHUD>(PlayerController->GetHUD()) : nullptr;
    if (!HUD)
    {
        return;
    }

    if (!GetWorld() || !FollowCamera)
    {
        HUD->SetInteractionPrompt(FText::GetEmpty());
        return;
    }

    const FVector TraceStart = FollowCamera->GetComponentLocation();
    const FVector TraceEnd = TraceStart + (FollowCamera->GetForwardVector() * 250.0f);
    FCollisionQueryParams QueryParams(SCENE_QUERY_STAT(SinoMudoInteractionPrompt), false, this);
    FHitResult Hit;
    if (!GetWorld()->LineTraceSingleByChannel(Hit, TraceStart, TraceEnd, ECC_Visibility, QueryParams))
    {
        HUD->SetInteractionPrompt(FText::GetEmpty());
        return;
    }

    AActor* Target = Hit.GetActor();
    if (!IsValid(Target) || !Target->GetClass()->ImplementsInterface(USinoMudoInteractable::StaticClass()))
    {
        HUD->SetInteractionPrompt(FText::GetEmpty());
        return;
    }

    const FText TargetPrompt = ISinoMudoInteractable::Execute_GetInteractionPrompt(Target);
    const bool bCanInteract = ISinoMudoInteractable::Execute_CanInteract(Target, this);
    const FText DisplayPrompt = bCanInteract
        ? FText::Format(NSLOCTEXT("SinoMudo", "InteractPrompt", "[E] {0}"), TargetPrompt)
        : TargetPrompt;
    HUD->SetInteractionPrompt(DisplayPrompt);
}

void ASinoMudoCharacter::Interact()
{
    if (!GetWorld())
    {
        return;
    }

    const FVector TraceStart = FollowCamera
        ? FollowCamera->GetComponentLocation()
        : GetActorLocation();
    const FVector TraceDirection = FollowCamera
        ? FollowCamera->GetForwardVector()
        : GetActorForwardVector();
    const FVector TraceEnd = TraceStart + (TraceDirection * 250.0f);

    FCollisionQueryParams QueryParams(SCENE_QUERY_STAT(SinoMudoInteraction), false, this);
    FHitResult Hit;
    if (!GetWorld()->LineTraceSingleByChannel(
        Hit,
        TraceStart,
        TraceEnd,
        ECC_Visibility,
        QueryParams))
    {
        return;
    }

    AActor* Target = Hit.GetActor();
    if (!IsValid(Target) ||
        !Target->GetClass()->ImplementsInterface(USinoMudoInteractable::StaticClass()))
    {
        return;
    }

    if (ISinoMudoInteractable::Execute_CanInteract(Target, this))
    {
        PlayInteractionPose();
        ISinoMudoInteractable::Execute_Interact(Target, this);
    }
}


void ASinoMudoCharacter::SelectEchoToneLow()
{
    SetEchoTone(220.0f);
}

void ASinoMudoCharacter::SelectEchoToneMid()
{
    SetEchoTone(440.0f);
}

void ASinoMudoCharacter::SelectEchoToneHigh()
{
    SetEchoTone(660.0f);
}

void ASinoMudoCharacter::SetEchoTone(float FrequencyHz)
{
    if (!FMath::IsFinite(FrequencyHz))
    {
        return;
    }

    EchoFrequencyHz = FMath::Clamp(FrequencyHz, 220.0f, 660.0f);
    if (APlayerController* PlayerController = Cast<APlayerController>(GetController()))
    {
        if (ASinoMudoHUD* HUD = Cast<ASinoMudoHUD>(PlayerController->GetHUD()))
        {
            HUD->ShowResonanceFeedback(TEXT("echo_tone"), EchoFrequencyHz);
        }
    }
}

void ASinoMudoCharacter::EchoPulse()
{
    if (!ProgressionComponent || !ProgressionComponent->HasAbility(FName(TEXT("echo_pulse"))))
    {
        if (APlayerController* PlayerController = Cast<APlayerController>(GetController()))
        {
            if (ASinoMudoHUD* HUD = Cast<ASinoMudoHUD>(PlayerController->GetHUD()))
            {
                HUD->ShowAbilityFeedback(false, -1);
            }
        }
        return;
    }

    UWorld* World = GetWorld();
    if (!World)
    {
        return;
    }

    constexpr float PulseRadius = 1800.0f;
    constexpr float RevealDuration = 7.0f;
    if (AcousticComponent)
    {
        AcousticComponent->EmitAcousticEvent(ESinoMudoAcousticEvent::EchoPulse, EchoFrequencyHz, 1.0f, PulseRadius);
    }
    const float PulseRadiusSquared = FMath::Square(PulseRadius);
    int32 RevealedMarkers = 0;

    for (TActorIterator<ASinoMudoResonanceMarker> It(World); It; ++It)
    {
        ASinoMudoResonanceMarker* Marker = *It;
        if (IsValid(Marker) && !Marker->IsDiscovered() &&
            FVector::DistSquared(GetActorLocation(), Marker->GetActorLocation()) <= PulseRadiusSquared)
        {
            Marker->RevealForDuration(RevealDuration);
            ++RevealedMarkers;
        }
    }

    if (APlayerController* PlayerController = Cast<APlayerController>(GetController()))
    {
        if (ASinoMudoHUD* HUD = Cast<ASinoMudoHUD>(PlayerController->GetHUD()))
        {
            HUD->ShowAbilityFeedback(RevealedMarkers > 0, RevealedMarkers);
            HUD->ShowAcousticWave(1.0f);
        }
    }
}

void ASinoMudoCharacter::Jump()
{
    if(CommandBufferComponent)CommandBufferComponent->PushJumpPressed();
    if(!GetCharacterMovement()||!InventoryComponent)return;
    if(GetCharacterMovement()->IsMovingOnGround())JumpsUsed=0;
    const int32 Allowed=InventoryComponent->HasRelic(ESinoMudoRelic::DoubleJump)?2:1;
    if(JumpsUsed>=Allowed)return;
    if(JumpsUsed==0&&InventoryComponent->HasRelic(ESinoMudoRelic::VerticalSuperJump))
        LaunchCharacter(FVector(0.0f,0.0f,GetCharacterMovement()->JumpZVelocity*1.55f),false,true);
    else ACharacter::Jump();
    ++JumpsUsed;
}

void ASinoMudoCharacter::JumpReleased(){if(CommandBufferComponent)CommandBufferComponent->PushJumpReleased();ACharacter::StopJumping();}
void ASinoMudoCharacter::RecordSpellLeft()
{
    if(!CommandBufferComponent)return;
    APlayerController* PC=Cast<APlayerController>(GetController());
    if(PC&&PC->IsInputKeyDown(EKeys::W)){CommandBufferComponent->PushDiagonalInput(true,false);bUpConsumedByDiagonal=true;}
    else if(PC&&PC->IsInputKeyDown(EKeys::S))CommandBufferComponent->PushDiagonalInput(false,false);
    else CommandBufferComponent->PushHorizontalInput(false);
}
void ASinoMudoCharacter::RecordSpellRight()
{
    if(!CommandBufferComponent)return;
    APlayerController* PC=Cast<APlayerController>(GetController());
    if(PC&&PC->IsInputKeyDown(EKeys::W)){CommandBufferComponent->PushDiagonalInput(true,true);bUpConsumedByDiagonal=true;}
    else if(PC&&PC->IsInputKeyDown(EKeys::S))CommandBufferComponent->PushDiagonalInput(false,true);
    else CommandBufferComponent->PushHorizontalInput(true);
}
void ASinoMudoCharacter::RecordSpellUp()
{
    if(!CommandBufferComponent)return;
    APlayerController* PC=Cast<APlayerController>(GetController());
    if(PC&&(PC->IsInputKeyDown(EKeys::A)||PC->IsInputKeyDown(EKeys::D)))
    {
        CommandBufferComponent->PushDiagonalInput(true,PC->IsInputKeyDown(EKeys::D));bUpConsumedByDiagonal=true;
    }
    else CommandBufferComponent->BeginUpHold();
}
void ASinoMudoCharacter::RecordSpellUpReleased()
{
    if(!CommandBufferComponent)return;
    if(bUpConsumedByDiagonal){bUpConsumedByDiagonal=false;return;}
    CommandBufferComponent->EndUpHold();
}
void ASinoMudoCharacter::RecordSpellDown()
{
    if(!CommandBufferComponent)return;
    APlayerController* PC=Cast<APlayerController>(GetController());
    if(PC&&(PC->IsInputKeyDown(EKeys::A)||PC->IsInputKeyDown(EKeys::D)))
        CommandBufferComponent->PushDiagonalInput(false,PC->IsInputKeyDown(EKeys::D));
    else CommandBufferComponent->PushVerticalInput(false);
}
void ASinoMudoCharacter::RecordSpellHoldUp(){if(CommandBufferComponent)CommandBufferComponent->PushHoldUp();}

void ASinoMudoCharacter::SelectWolfForm(){if(FormComponent)FormComponent->SetForm(ESinoMudoForm::Wolf);}
void ASinoMudoCharacter::SelectMistForm(){if(FormComponent)FormComponent->SetForm(ESinoMudoForm::Mist);}
void ASinoMudoCharacter::SelectBatForm()
{
    if(!FormComponent)return;
    if(GetGameInstance())if(auto* Relics=GetGameInstance()->GetSubsystem<USinoMudoRelicSubsystem>())
        FormComponent->SetForceEchoUnlocked(Relics->HasRelic(TEXT("force_of_echo")));
    FormComponent->SetForm(ESinoMudoForm::Bat);
}
void ASinoMudoCharacter::SelectHumanForm(){if(FormComponent)FormComponent->ReturnToHuman();}
void ASinoMudoCharacter::WolfCharge(){if(FormComponent)FormComponent->PerformWolfCharge();}
void ASinoMudoCharacter::BatSonar(){if(FormComponent)FormComponent->EmitBatSonar();}

void ASinoMudoCharacter::LightAttack()
{
    if(CommandBufferComponent&&CommandBufferComponent->PushAttackInput())return;
    if (LightComboResetRemaining <= 0.0f)
    {
        LightComboStep = 0;
    }
    LightComboStep = static_cast<uint8>((LightComboStep % 3) + 1);
    LightComboResetRemaining = 0.9f;
    const float Damage = (LightComboStep == 3 ? 22.0f : 15.0f) * (InventoryComponent ? InventoryComponent->GetWeaponDamageMultiplier() * InventoryComponent->GetWeaponHitCount() : 1.0f);
    PerformAttack(Damage, 185.0f, 105.0f);
}

void ASinoMudoCharacter::HeavyAttack()
{
    if(CommandBufferComponent&&CommandBufferComponent->PushAttackInput())return;
    LightComboStep = 0;
    LightComboResetRemaining = 0.0f;
    PerformAttack(32.0f * (InventoryComponent ? InventoryComponent->GetWeaponDamageMultiplier() : 1.0f), 205.0f, 125.0f);
}

void ASinoMudoCharacter::PerformAttack(float Damage, float Reach, float Radius)
{
    UWorld* World = GetWorld();
    if (!World || !CombatComponent || CombatComponent->IsDefeated())
    {
        return;
    }

    const FVector Center = GetActorLocation() + GetActorForwardVector() * Reach +
        FVector(0.0f, 0.0f, 42.0f);
    FCollisionQueryParams Params(SCENE_QUERY_STAT(SinoMudoPlayerAttack), false, this);
    TArray<FOverlapResult> Overlaps;
    World->OverlapMultiByObjectType(
        Overlaps,
        Center,
        FQuat::Identity,
        FCollisionObjectQueryParams(ECC_Pawn),
        FCollisionShape::MakeSphere(Radius),
        Params);

    const FName AttackId(*FString::Printf(TEXT("player_attack_%u"), ++AttackSequence));
    TSet<AActor*> ProcessedTargets;
    for (const FOverlapResult& Overlap : Overlaps)
    {
        AActor* Target = Overlap.GetActor();
        if (!IsValid(Target) || Target == this || ProcessedTargets.Contains(Target))
        {
            continue;
        }
        ProcessedTargets.Add(Target);

        USinoMudoCombatComponent* TargetCombat = Target->FindComponentByClass<USinoMudoCombatComponent>();
        if (IsValid(TargetCombat))
        {
            const float ScaledDamage=StatsComponent?StatsComponent->GetPhysicalDamage(Damage):Damage;
            const bool bAppliedHit = TargetCombat->ApplyHit(ScaledDamage, AttackId, this);
            if(bAppliedHit&&Tags.Contains(TEXT("DarkMetamorphosis"))&&Target->ActorHasTag(TEXT("Bleeds")))
                CombatComponent->RestoreHealth(8.0f);
            if (bAppliedHit && InventoryComponent && CombatComponent &&
                InventoryComponent->EquippedItems.ContainsByPredicate([](const FSinoMudoEquippedItem& Item)
                {
                    return Item.Slot == ESinoMudoEquipmentSlot::RightHand && Item.ItemId == TEXT("drain_sword");
                }))
            {
                CombatComponent->RestoreHealth(Damage * 0.12f);
            }
            if (bAppliedHit && TargetCombat->IsDefeated() && FamiliarComponent)
            {
                FamiliarComponent->GrantCombatExperience(30);
                if(StatsComponent)StatsComponent->AddExperience(30);
            }
        }
    }
}

void ASinoMudoCharacter::Dodge()
{
    if (!GetWorld() || !CombatComponent || CombatComponent->IsDefeated() ||
        DodgeCooldownRemaining > 0.0f)
    {
        return;
    }

    FVector Direction = GetLastMovementInputVector();
    Direction.Z = 0.0f;
    if (Direction.IsNearlyZero())
    {
        Direction = GetActorForwardVector();
    }
    Direction.Normalize();

    DodgeCooldownRemaining = 1.05f;
    CombatComponent->GrantInvulnerability(0.32f);
    LaunchCharacter(Direction * 650.0f + FVector(0.0f, 0.0f, 75.0f), true, true);
}

void ASinoMudoCharacter::SynchronizeProgressionWorldState()
{
    UWorld* World = GetWorld();
    if (!World || !ProgressionComponent)
    {
        return;
    }

    for (TActorIterator<ASinoMudoGate> It(World); It; ++It)
    {
        if (ASinoMudoGate* Gate = *It)
        {
            Gate->RestoreProgressionState(ProgressionComponent);
        }
    }

    for (TActorIterator<ASinoMudoResonanceMarker> It(World); It; ++It)
    {
        if (ASinoMudoResonanceMarker* Marker = *It)
        {
            Marker->RestoreProgressionState(ProgressionComponent);
        }
    }

    for (TActorIterator<ASinoMudoSensoryEnemy> It(World); It; ++It)
    {
        if (ASinoMudoSensoryEnemy* Enemy = *It)
        {
            Enemy->RefreshSavedProgressionState();
        }
    }

    for (TActorIterator<ASinoMudoResonanceMechanism> It(World); It; ++It)
    {
        if (ASinoMudoResonanceMechanism* Mechanism = *It)
        {
            Mechanism->RestoreProgressionState(ProgressionComponent);
        }
    }
}

void ASinoMudoCharacter::BeginPlay()
{
    Super::BeginPlay();
    ApplyArticulatedCharacter();

    if (bAutoRestoreCheckpointOnBeginPlay)
    {
        RestoreLastCheckpoint();
    }
}

bool ASinoMudoCharacter::RestoreLastCheckpoint()
{
    UWorld* World = GetWorld();
    UGameInstance* GameInstance = World ? World->GetGameInstance() : nullptr;
    USinoMudoSaveSubsystem* SaveSubsystem =
        GameInstance ? GameInstance->GetSubsystem<USinoMudoSaveSubsystem>() : nullptr;

    if (!SaveSubsystem || !SaveSubsystem->HasCheckpoint())
    {
        return false;
    }

    const bool bRestored = SaveSubsystem->LoadCheckpoint(this);
    if (bRestored)
    {
        SynchronizeProgressionWorldState();
    }
    if (APlayerController* PlayerController = Cast<APlayerController>(GetController()))
    {
        if (ASinoMudoHUD* HUD = Cast<ASinoMudoHUD>(PlayerController->GetHUD()))
        {
            HUD->ShowRecoveryFeedback(bRestored);
        }
    }
    return bRestored;
}

void ASinoMudoCharacter::RestartAtCheckpoint()
{
    RestoreLastCheckpoint();
}

void ASinoMudoCharacter::PlayInteractionPose()
{
    InteractionPoseRemaining = 0.72f;
}

void ASinoMudoCharacter::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    DodgeCooldownRemaining = FMath::Max(0.0f, DodgeCooldownRemaining - DeltaSeconds);
    LightComboResetRemaining = FMath::Max(0.0f, LightComboResetRemaining - DeltaSeconds);

    // A contextual prompt does not need a physics trace every rendered frame.
    InteractionPromptAccumulator += DeltaSeconds;

    if (InteractionPromptAccumulator >= 0.1f)
    {
        InteractionPromptAccumulator = FMath::Fmod(InteractionPromptAccumulator, 0.1f);
        UpdateInteractionPrompt();
        if (APlayerController* PC=Cast<APlayerController>(GetController())) if (ASinoMudoHUD* HUD=Cast<ASinoMudoHUD>(PC->GetHUD())) if(FormComponent&&FamiliarComponent&&InventoryComponent) { const TCHAR* Forms[]={TEXT("Humana"),TEXT("Lobo"),TEXT("Névoa"),TEXT("Morcego")}; HUD->SetRPGStatus(FormComponent->GetCurrentMP(),FormComponent->GetMaxMP(),FText::FromString(Forms[static_cast<int32>(FormComponent->GetActiveForm())]),FamiliarComponent->GetActiveFamiliarName(),InventoryComponent->GetEquipmentSummary()); if(CombatComponent) HUD->SetCombatStatus(CombatComponent->GetCurrentHealth(),CombatComponent->MaxHealth,InventoryComponent->Hearts); }
    }

    if (!BodyVisual || !HeadVisual || !LeftArmVisual || !RightArmVisual ||
        !LeftLegVisual || !RightLegVisual)
    {
        return;
    }

    AnimationClock += DeltaSeconds;
    if (AcousticComponent && !GetCharacterMovement()->IsFalling())
    {
        const float HorizontalSpeed = FVector(GetVelocity().X, GetVelocity().Y, 0.0f).Size();
        if (HorizontalSpeed > 110.0f)
        {
            FootstepAccumulator += DeltaSeconds;
            if (FootstepAccumulator >= 0.42f)
            {
                FootstepAccumulator = FMath::Fmod(FootstepAccumulator, 0.42f);
                AcousticComponent->EmitAcousticEvent(ESinoMudoAcousticEvent::Footstep, 115.0f, 0.38f, 720.0f);
            }
        }
        else
        {
            FootstepAccumulator = 0.0f;
        }
    }
    const FVector HorizontalVelocity(GetVelocity().X, GetVelocity().Y, 0.0f);
    const float SpeedAlpha = FMath::Clamp(
        HorizontalVelocity.Size() / FMath::Max(GetCharacterMovement()->MaxWalkSpeed, 1.0f),
        0.0f,
        1.0f);
    const bool bAirborne = GetCharacterMovement()->IsFalling();

    const float Frequency = SpeedAlpha > 0.08f ? WalkCycleFrequency : 2.0f;
    const float Phase = AnimationClock * Frequency;
    const float Swing = SpeedAlpha * 28.0f;
    const float LeftLegPitch = FMath::Sin(Phase) * Swing;
    const float RightLegPitch = FMath::Sin(Phase + PI) * Swing;
    const float ArmSwing = SpeedAlpha * 20.0f;
    InteractionPoseRemaining = FMath::Max(0.0f, InteractionPoseRemaining - DeltaSeconds);
    const float InteractionAlpha = 1.0f - FMath::Clamp(InteractionPoseRemaining / 0.72f, 0.0f, 1.0f);
    const float InteractionEnvelope = FMath::Sin(InteractionAlpha * PI);

    LeftLegVisual->SetRelativeRotation(FRotator(LeftLegPitch, 0.0f, 0.0f));
    RightLegVisual->SetRelativeRotation(FRotator(RightLegPitch, 0.0f, 0.0f));
    const FRotator LeftArmLocomotion(-FMath::Sin(Phase) * ArmSwing, 0.0f, 0.0f);
    const FRotator LeftArmInteraction(-48.0f, 0.0f, -12.0f);
    LeftArmVisual->SetRelativeRotation(FMath::Lerp(LeftArmLocomotion, LeftArmInteraction, InteractionEnvelope));
    RightArmVisual->SetRelativeRotation(FRotator(-FMath::Sin(Phase + PI) * ArmSwing, 0.0f, 0.0f));

    const float IdleBreath = (1.0f - SpeedAlpha) * FMath::Sin(AnimationClock * 2.2f) * 0.012f;
    BodyVisual->SetRelativeScale3D(FVector(0.34f, 0.28f, 0.62f + IdleBreath));
    HeadVisual->SetRelativeLocation(FVector(0.0f, 0.0f, 68.0f + IdleBreath * 120.0f));

    if (bAirborne)
    {
        const float AirPose = GetVelocity().Z >= 0.0f ? -18.0f : 12.0f;
        LeftLegVisual->SetRelativeRotation(FRotator(AirPose, 0.0f, 0.0f));
        RightLegVisual->SetRelativeRotation(FRotator(AirPose, 0.0f, 0.0f));
        LeftArmVisual->SetRelativeRotation(FRotator(-22.0f, 0.0f, -8.0f));
        RightArmVisual->SetRelativeRotation(FRotator(-22.0f, 0.0f, 8.0f));
    }
}
