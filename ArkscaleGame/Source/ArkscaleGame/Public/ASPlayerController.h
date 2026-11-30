#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "ASPlayerController.generated.h"

class UASCraftingComponent;
class UASInventoryComponent;
class UASInventoryWidget;
class UASRecipeDefinition;

UCLASS()
class ARKSCALEGAME_API AASPlayerController : public APlayerController
{
    GENERATED_BODY()

public:
    AASPlayerController();
    virtual void SetPawn(APawn* InPawn) override;

    UFUNCTION(BlueprintCallable, Category = "Inventory")
    void ToggleInventory();

    bool IsInventoryOpen() const;
    void SelectNumberedSlot(int32 SlotIndex);
    static int32 GetNumberKeyIndex(const FKey& Key);

protected:
    virtual void SetupInputComponent() override;
    virtual void Tick(float DeltaSeconds) override;
    virtual void SpawnPlayerCameraManager() override;

private:
    void CloseInventory();
    void RefreshRecipes();

    UFUNCTION()
    void RefreshInventory(const UASInventoryComponent* Inventory);

    UPROPERTY(Config, EditAnywhere, Category = "Inventory")
    TSubclassOf<UASInventoryWidget> InventoryWidgetClass;

    UPROPERTY(Transient)
    TObjectPtr<UASInventoryWidget> InventoryWidget;

    UPROPERTY(VisibleAnywhere, Category = "Crafting")
    TObjectPtr<UASCraftingComponent> CraftingComponent;

    UPROPERTY(Transient)
    TArray<TObjectPtr<UASRecipeDefinition>> VisibleRecipes;

    UPROPERTY(EditDefaultsOnly, Category = "Respawn")
    float RespawnZThreshold = -1000.0f;

    float LastRespawnAttemptTime = -2.0f;
};
