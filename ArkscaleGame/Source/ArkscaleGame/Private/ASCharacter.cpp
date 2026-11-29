#include "ASCharacter.h"

#include "Animation/AnimInstance.h"
#include "ASInventoryComponent.h"
#include "ASPickup.h"
#include "ASPlayerController.h"
#include "Camera/CameraComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "Engine/LocalPlayer.h"
#include "Engine/SkeletalMesh.h"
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
    PrimaryActorTick.bCanEverTick = false;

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
}

void AASCharacter::BeginPlay()
{
    EnsureDefaultInputAssets();
    Super::BeginPlay();
    AddDefaultInputMappingContext();
}

void AASCharacter::EnsureDefaultInputAssets()
{
    if (DefaultMappingContext)
    {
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

    DefaultMappingContext = NewObject<UInputMappingContext>(this, NAME_None, RF_Transient);

    DefaultMappingContext->MapKey(MoveAction, EKeys::W).Modifiers.Add(
        NewObject<UInputModifierSwizzleAxis>(DefaultMappingContext, NAME_None, RF_Transient));
    DefaultMappingContext->MapKey(MoveAction, EKeys::A).Modifiers.Add(
        NewObject<UInputModifierNegate>(DefaultMappingContext, NAME_None, RF_Transient));
    FEnhancedActionKeyMapping& BackwardMapping = DefaultMappingContext->MapKey(MoveAction, EKeys::S);
    BackwardMapping.Modifiers.Add(NewObject<UInputModifierNegate>(DefaultMappingContext, NAME_None, RF_Transient));
    BackwardMapping.Modifiers.Add(NewObject<UInputModifierSwizzleAxis>(DefaultMappingContext, NAME_None, RF_Transient));
    DefaultMappingContext->MapKey(MoveAction, EKeys::D);

    DefaultMappingContext->MapKey(LookAction, EKeys::Mouse2D);
    DefaultMappingContext->MapKey(JumpAction, EKeys::SpaceBar);
    DefaultMappingContext->MapKey(SprintAction, EKeys::LeftShift);
    DefaultMappingContext->MapKey(InventoryToggleAction, EKeys::Tab);
    DefaultMappingContext->MapKey(InteractAction, EKeys::E);
}

void AASCharacter::AddDefaultInputMappingContext()
{
    if (APlayerController* PlayerController = Cast<APlayerController>(Controller))
    {
        if (ULocalPlayer* LocalPlayer = PlayerController->GetLocalPlayer())
        {
            if (UEnhancedInputLocalPlayerSubsystem* Subsystem = LocalPlayer->GetSubsystem<UEnhancedInputLocalPlayerSubsystem>())
            {
                if (DefaultMappingContext)
                {
                    Subsystem->AddMappingContext(DefaultMappingContext, 0);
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
    GetCharacterMovement()->MaxWalkSpeed = MaxSprintSpeed;
}

void AASCharacter::StopSprint()
{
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
