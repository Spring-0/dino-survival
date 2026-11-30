#include "ASCharacter.h"

#include "Animation/AnimInstance.h"
#include "ASHarvestable.h"
#include "ASInventoryComponent.h"
#include "ASItemDefinition.h"
#include "ASPickup.h"
#include "ASPlayerController.h"
#include "ASStatsComponent.h"
#include "ASXPComponent.h"
#include "Camera/CameraComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "Components/StaticMeshComponent.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "Engine/LocalPlayer.h"
#include "Engine/SkeletalMesh.h"
#include "Engine/StaticMesh.h"
#include "Engine/World.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/Controller.h"
#include "GameFramework/SpringArmComponent.h"
#include "GameFramework/PlayerController.h"
#include "InputAction.h"
#include "InputCoreTypes.h"
#include "InputMappingContext.h"
#include "InputModifiers.h"
#include "Kismet/KismetMathLibrary.h"
#include "UObject/ConstructorHelpers.h"

AASCharacter::AASCharacter()
{
    PrimaryActorTick.bCanEverTick = true;

    bUseControllerRotationYaw = false;
    GetCharacterMovement()->bOrientRotationToMovement = true;
    GetCharacterMovement()->RotationRate = FRotator(0.0f, 360.0f, 0.0f);
    GetCharacterMovement()->MaxWalkSpeed = MaxWalkSpeed;
    GetCharacterMovement()->JumpZVelocity = 450.0f;
    GetCharacterMovement()->MaxSwimSpeed = 250.0f;

    static ConstructorHelpers::FObjectFinder<USkeletalMesh> MannequinMesh(
        TEXT("/Game/Mannequin/Character/Mesh/SK_Mannequin.SK_Mannequin"));
    static ConstructorHelpers::FClassFinder<UAnimInstance> MannequinAnimClass(
        TEXT("/Game/Mannequin/Animations/ThirdPerson_AnimBP.ThirdPerson_AnimBP_C"));

    GetMesh()->SetSkeletalMesh(MannequinMesh.Object);
    GetMesh()->SetAnimInstanceClass(MannequinAnimClass.Class);
    GetMesh()->SetRelativeLocationAndRotation(FVector(0.0f, 0.0f, -89.0f), FRotator(0.0f, -90.0f, 0.0f));

    CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
    CameraBoom->SetupAttachment(RootComponent);
    CameraBoom->TargetArmLength = 300.0f;
    CameraBoom->bUsePawnControlRotation = true;

    FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
    FollowCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);
    FollowCamera->bUsePawnControlRotation = false;

    InventoryComponent = CreateDefaultSubobject<UASInventoryComponent>(TEXT("InventoryComponent"));
    StatsComponent = CreateDefaultSubobject<UASStatsComponent>(TEXT("StatsComponent"));
    XPComponent = CreateDefaultSubobject<UASXPComponent>(TEXT("XPComponent"));

    ToolVisual = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("ToolVisual"));
    ToolVisual->SetupAttachment(GetMesh(), TEXT("hand_r"));
    static ConstructorHelpers::FObjectFinder<UStaticMesh> ToolCube(TEXT("/Engine/BasicShapes/Cube.Cube"));
    ToolVisual->SetStaticMesh(ToolCube.Object);
    ToolVisual->SetRelativeScale3D(FVector(0.2f));
    ToolVisual->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    ToolVisual->SetVisibility(false);
}

void AASCharacter::BeginPlay()
{
    CurrentToolTag = FGameplayTag::RequestGameplayTag(FName(TEXT("Item.Tool.Hand")));
    EnsureDefaultInputAssets();
    Super::BeginPlay();
    AddDefaultInputMappingContext();
}

void AASCharacter::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);

    if (!HasAuthority() && !IsLocallyControlled())
    {
        return;
    }

    const bool bMoving = GetVelocity().SizeSquared2D() > 1.0;
    const bool bSprinting = bSprintHeld && bMoving && !bSprintExhausted && StatsComponent->GetStamina().Current > 0.0f;
    bSprintExhausted |= bSprintHeld && StatsComponent->GetStamina().Current <= 0.0f;
    if (HasAuthority())
    {
        StatsComponent->UpdateSurvival(DeltaSeconds, bMoving, bSprinting);
    }
    bSprintExhausted |= bSprintHeld && StatsComponent->GetStamina().Current <= 0.0f;
    GetCharacterMovement()->MaxWalkSpeed = bSprinting && !bSprintExhausted ? MaxSprintSpeed : MaxWalkSpeed;
}

void AASCharacter::UnPossessed()
{
    StopSprint();
    if (APlayerController* PlayerController = Cast<APlayerController>(Controller))
    {
        if (ULocalPlayer* LocalPlayer = PlayerController->GetLocalPlayer())
        {
            if (UEnhancedInputLocalPlayerSubsystem* Subsystem = LocalPlayer->GetSubsystem<UEnhancedInputLocalPlayerSubsystem>())
            {
                if (ActiveMappingContext)
                {
                    Subsystem->RemoveMappingContext(ActiveMappingContext);
                }
            }
        }
    }
    Super::UnPossessed();
}

void AASCharacter::EnsureDefaultInputAssets()
{
    if (ActiveMappingContext)
    {
        return;
    }

    if (!AttackAction)
    {
        AttackAction = NewObject<UInputAction>(this, NAME_None, RF_Transient);
        AttackAction->ValueType = EInputActionValueType::Boolean;
    }

    if (DefaultMappingContext)
    {
        ActiveMappingContext = DefaultMappingContext;
        if (!DefaultMappingContext->GetMappings().ContainsByPredicate([this](const FEnhancedActionKeyMapping& Mapping)
        {
            return Mapping.Action == AttackAction && Mapping.Key == EKeys::LeftMouseButton;
        }))
        {
            ActiveMappingContext = DuplicateObject<UInputMappingContext>(DefaultMappingContext, this);
            ActiveMappingContext->SetFlags(RF_Transient);
            ActiveMappingContext->MapKey(AttackAction, EKeys::LeftMouseButton);
        }
        return;
    }

    MoveAction = NewObject<UInputAction>(this, NAME_None, RF_Transient);
    MoveAction->ValueType = EInputActionValueType::Axis2D;
    MoveAction->AccumulationBehavior = EInputActionAccumulationBehavior::Cumulative;

    LookAction = NewObject<UInputAction>(this, NAME_None, RF_Transient);
    LookAction->ValueType = EInputActionValueType::Axis2D;

    SprintAction = NewObject<UInputAction>(this, NAME_None, RF_Transient);
    SprintAction->ValueType = EInputActionValueType::Boolean;

    JumpAction = NewObject<UInputAction>(this, NAME_None, RF_Transient);
    JumpAction->ValueType = EInputActionValueType::Boolean;

    InventoryToggleAction = NewObject<UInputAction>(this, NAME_None, RF_Transient);
    InventoryToggleAction->ValueType = EInputActionValueType::Boolean;

    InteractAction = NewObject<UInputAction>(this, NAME_None, RF_Transient);
    InteractAction->ValueType = EInputActionValueType::Boolean;

    ActiveMappingContext = NewObject<UInputMappingContext>(this, NAME_None, RF_Transient);

    ActiveMappingContext->MapKey(MoveAction, EKeys::W).Modifiers.Add(
        NewObject<UInputModifierSwizzleAxis>(ActiveMappingContext, NAME_None, RF_Transient));
    ActiveMappingContext->MapKey(MoveAction, EKeys::A).Modifiers.Add(
        NewObject<UInputModifierNegate>(ActiveMappingContext, NAME_None, RF_Transient));
    FEnhancedActionKeyMapping& BackwardMapping = ActiveMappingContext->MapKey(MoveAction, EKeys::S);
    BackwardMapping.Modifiers.Add(NewObject<UInputModifierNegate>(ActiveMappingContext, NAME_None, RF_Transient));
    BackwardMapping.Modifiers.Add(NewObject<UInputModifierSwizzleAxis>(ActiveMappingContext, NAME_None, RF_Transient));
    ActiveMappingContext->MapKey(MoveAction, EKeys::D);

    ActiveMappingContext->MapKey(LookAction, EKeys::Mouse2D);
    ActiveMappingContext->MapKey(JumpAction, EKeys::SpaceBar);
    ActiveMappingContext->MapKey(SprintAction, EKeys::LeftShift);
    ActiveMappingContext->MapKey(InventoryToggleAction, EKeys::Tab);
    ActiveMappingContext->MapKey(InteractAction, EKeys::E);
    ActiveMappingContext->MapKey(AttackAction, EKeys::LeftMouseButton);
}

void AASCharacter::AddDefaultInputMappingContext()
{
    if (APlayerController* PlayerController = Cast<APlayerController>(Controller))
    {
        if (ULocalPlayer* LocalPlayer = PlayerController->GetLocalPlayer())
        {
            if (UEnhancedInputLocalPlayerSubsystem* Subsystem = LocalPlayer->GetSubsystem<UEnhancedInputLocalPlayerSubsystem>())
            {
                if (ActiveMappingContext)
                {
                    Subsystem->AddMappingContext(ActiveMappingContext, 0);
                }
            }
        }
    }
}

void AASCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
    Super::SetupPlayerInputComponent(PlayerInputComponent);

    if (UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(PlayerInputComponent))
    {
        EnsureDefaultInputAssets();
        // A spawned pawn can finish BeginPlay before it has a local controller.
        if (HasActorBegunPlay())
        {
            AddDefaultInputMappingContext();
        }

        if (MoveAction)
        {
            EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Triggered, this, &AASCharacter::Move);
        }

        if (LookAction)
        {
            EnhancedInputComponent->BindAction(LookAction, ETriggerEvent::Triggered, this, &AASCharacter::Look);
        }

        if (SprintAction)
        {
            EnhancedInputComponent->BindAction(SprintAction, ETriggerEvent::Started, this, &AASCharacter::StartSprint);
            EnhancedInputComponent->BindAction(SprintAction, ETriggerEvent::Completed, this, &AASCharacter::StopSprint);
            EnhancedInputComponent->BindAction(SprintAction, ETriggerEvent::Canceled, this, &AASCharacter::StopSprint);
        }

        if (JumpAction)
        {
            EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Started, this, &ACharacter::Jump);
            EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Completed, this, &ACharacter::StopJumping);
        }

        if (InventoryToggleAction)
        {
            EnhancedInputComponent->BindAction(InventoryToggleAction, ETriggerEvent::Started, this, &AASCharacter::OnInventoryToggle);
        }

        if (InteractAction)
        {
            EnhancedInputComponent->BindAction(InteractAction, ETriggerEvent::Started, this, &AASCharacter::OnInteract);
        }

        EnhancedInputComponent->BindAction(AttackAction, ETriggerEvent::Started, this, &AASCharacter::OnAttack);
    }
}

void AASCharacter::Move(const FInputActionValue& Value)
{
    const FVector2D MovementVector = Value.Get<FVector2D>();

    if (Controller)
    {
        const FRotator Rotation = Controller->GetControlRotation();
        const FRotator YawRotation(0.0f, Rotation.Yaw, 0.0f);

        const FVector ForwardDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);
        const FVector RightDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);

        AddMovementInput(ForwardDirection, MovementVector.Y);
        AddMovementInput(RightDirection, MovementVector.X);
    }
}

void AASCharacter::Look(const FInputActionValue& Value)
{
    const FVector2D LookAxisVector = Value.Get<FVector2D>();

    AddControllerYawInput(LookAxisVector.X);
    AddControllerPitchInput(bInvertLookPitch ? LookAxisVector.Y : -LookAxisVector.Y);
}

void AASCharacter::StartSprint()
{
    bSprintHeld = true;
}

void AASCharacter::StopSprint()
{
    bSprintHeld = false;
    bSprintExhausted = false;
    GetCharacterMovement()->MaxWalkSpeed = MaxWalkSpeed;
}

void AASCharacter::OnInventoryToggle()
{
    if (AASPlayerController* PlayerController = Cast<AASPlayerController>(Controller))
    {
        PlayerController->ToggleInventory();
    }
}

void AASCharacter::OnInteract()
{
    if (!HasAuthority())
    {
        return;
    }

    const FVector Start = GetPawnViewLocation();
    const FVector End = Start + FollowCamera->GetForwardVector() * 250.0f;
    FHitResult Hit;
    if (GetWorld()->SweepSingleByChannel(Hit, Start, End, FQuat::Identity, ECC_Visibility,
        FCollisionShape::MakeSphere(40.0f), FCollisionQueryParams(SCENE_QUERY_STAT(InventoryInteract), false, this)))
    {
        if (AASPickup* Pickup = Cast<AASPickup>(Hit.GetActor()))
        {
            Pickup->TryPickup(InventoryComponent);
        }
    }
}

void AASCharacter::OnAttack()
{
    const AASPlayerController* PlayerController = Cast<AASPlayerController>(Controller);
    if (!HasAuthority() || (PlayerController && PlayerController->IsInventoryOpen()))
    {
        return;
    }

    UWorld* World = GetWorld();
    const double Now = World->GetTimeSeconds();
    if (Now < NextAttackTime)
    {
        return;
    }
    NextAttackTime = Now + 0.5;

    const FVector Start = GetActorLocation();
    const FVector End = Start + GetActorForwardVector() * 220.0f;
    FHitResult Hit;
    if (!World->SweepSingleByChannel(Hit, Start, End, FQuat::Identity, ECC_Visibility,
        FCollisionShape::MakeSphere(40.0f), FCollisionQueryParams(SCENE_QUERY_STAT(HarvestAttack), false, this)))
    {
        return;
    }

    AActor* HitActor = Hit.GetActor();
    if (!HitActor || !HitActor->Implements<UASHarvestable>())
    {
        return;
    }

    TArray<FASYield> Yields;
    IASHarvestable::Execute_ApplyHarvestHit(HitActor, this, CurrentToolTag, Hit, Yields);
    bool bAddedYield = false;
    for (const FASYield& Yield : Yields)
    {
        bAddedYield |= InventoryComponent->TryAddItem(Yield.Item.LoadSynchronous(), Yield.Count);
    }
    if (bAddedYield)
    {
        XPComponent->GrantXP(2.0f, EASXPSource::Harvest);
    }
}

void AASCharacter::SelectHotbarSlot(int32 SlotIndex)
{
    if (!HasAuthority() || SlotIndex < 0 || SlotIndex >= 5)
    {
        return;
    }

    for (const FASInventoryEntry& Entry : InventoryComponent->GetEntries())
    {
        const UASItemDefinition* Item = Entry.Item;
        if (!Item || !Item->ToolTag.IsValid() || SlotIndex-- != 0)
        {
            continue;
        }

        static const FGameplayTag BerryTag = FGameplayTag::RequestGameplayTag(FName(TEXT("Item.Food.Berry")));
        static const FGameplayTag CookedMeatTag = FGameplayTag::RequestGameplayTag(FName(TEXT("Item.Food.CookedMeat")));
        static const FGameplayTag RawMeatTag = FGameplayTag::RequestGameplayTag(FName(TEXT("Item.Food.RawMeat")));
        const FGameplayTag Tag = Item->ToolTag;
        const float HungerGain = Tag == BerryTag ? 8.0f : (Tag == CookedMeatTag ? 30.0f : (Tag == RawMeatTag ? 10.0f : 0.0f));
        if (HungerGain > 0.0f)
        {
            if (InventoryComponent->TryRemoveItem(Item->ItemId, 1))
            {
                StatsComponent->ApplyHungerDelta(HungerGain);
                if (Tag == CookedMeatTag)
                {
                    StatsComponent->ApplyHealthDelta(5.0f);
                }
            }
        }
        else
        {
            CurrentToolTag = Tag;
            ToolVisual->SetVisibility(true);
        }
        return;
    }
}
