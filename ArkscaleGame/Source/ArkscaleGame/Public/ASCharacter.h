#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "GameplayTagContainer.h"
#include "InputActionValue.h"
#include "ASCharacter.generated.h"

class UCameraComponent;
class USpringArmComponent;
class UInputMappingContext;
class UInputAction;
class UASInventoryComponent;
class UASStatsComponent;
class UASXPComponent;
class UStaticMeshComponent;
class AStaticMeshActor;
class UMaterialInterface;

UCLASS()
class ARKSCALEGAME_API AASCharacter : public ACharacter
{
    GENERATED_BODY()

public:
    AASCharacter();

    UASInventoryComponent* GetInventoryComponent() const { return InventoryComponent; }
    UASXPComponent* GetXPComponent() const { return XPComponent; }
    void SelectHotbarSlot(int32 SlotIndex);
    bool CancelPlacement();

protected:
    virtual void BeginPlay() override;
    virtual void Tick(float DeltaSeconds) override;
    virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
    virtual void UnPossessed() override;
    virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

    void Move(const FInputActionValue& Value);
    void Look(const FInputActionValue& Value);
    void StartSprint();
    void StopSprint();
    void OnInventoryToggle();
    void OnInteract();
    void OnAttack();

    UPROPERTY(VisibleAnywhere)
    TObjectPtr<USpringArmComponent> CameraBoom;

    UPROPERTY(VisibleAnywhere)
    TObjectPtr<UCameraComponent> FollowCamera;

    UPROPERTY(EditDefaultsOnly, Category = "Input")
    TObjectPtr<UInputMappingContext> DefaultMappingContext;

    UPROPERTY(EditDefaultsOnly, Category = "Input")
    TObjectPtr<UInputAction> MoveAction;

    UPROPERTY(EditDefaultsOnly, Category = "Input")
    TObjectPtr<UInputAction> LookAction;

    UPROPERTY(EditAnywhere, Category = "Input")
    bool bInvertLookPitch = false;

    UPROPERTY(EditDefaultsOnly, Category = "Input")
    TObjectPtr<UInputAction> SprintAction;

    UPROPERTY(EditDefaultsOnly, Category = "Input")
    TObjectPtr<UInputAction> JumpAction;

    UPROPERTY(EditDefaultsOnly, Category = "Input")
    TObjectPtr<UInputAction> InventoryToggleAction;

    UPROPERTY(EditDefaultsOnly, Category = "Input")
    TObjectPtr<UInputAction> InteractAction;

    UPROPERTY(EditDefaultsOnly, Category = "Input")
    TObjectPtr<UInputAction> AttackAction;

    UPROPERTY(EditAnywhere, Category = "Movement")
    float MaxSprintSpeed = 600.0f;

    UPROPERTY(EditAnywhere, Category = "Movement")
    float MaxWalkSpeed = 400.0f;

private:
    UPROPERTY(VisibleAnywhere, Category = "Inventory")
    TObjectPtr<UASInventoryComponent> InventoryComponent;

    UPROPERTY(VisibleAnywhere, Category = "Stats")
    TObjectPtr<UASStatsComponent> StatsComponent;

    UPROPERTY(VisibleAnywhere, Category = "Progression")
    TObjectPtr<UASXPComponent> XPComponent;

    UPROPERTY(VisibleAnywhere, Category = "Equipment")
    FGameplayTag CurrentToolTag;

    UPROPERTY(VisibleAnywhere, Category = "Equipment")
    TObjectPtr<UStaticMeshComponent> ToolVisual;

    UPROPERTY(Transient)
    TObjectPtr<UInputMappingContext> ActiveMappingContext;

    UPROPERTY(Transient)
    TObjectPtr<UInputAction> CancelPlacementAction;

    UPROPERTY(Transient)
    TObjectPtr<AStaticMeshActor> PlacementGhost;

    UPROPERTY()
    TObjectPtr<UMaterialInterface> PlacementGhostMaterial;

    FName EquippedItemId;
    bool bSprintHeld = false;
    bool bSprintExhausted = false;
    double NextAttackTime = 0.0;
    double NextCampfireCollectTime = 0.0;

    void EnsureDefaultInputAssets();
    void AddDefaultInputMappingContext();
    void OnCancelPlacement();
    void HandlePlacement();
    bool UpdatePlacementGhost();
};
