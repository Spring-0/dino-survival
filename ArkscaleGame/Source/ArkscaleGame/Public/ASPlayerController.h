#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "ASPlayerController.generated.h"

class UASInventoryWidget;

UCLASS()
class ARKSCALEGAME_API AASPlayerController : public APlayerController
{
    GENERATED_BODY()

public:
    AASPlayerController();

    UFUNCTION(BlueprintCallable, Category = "Inventory")
    void ToggleInventory();

protected:
    virtual void Tick(float DeltaSeconds) override;
    virtual void SpawnPlayerCameraManager() override;

private:
    void CloseInventory();

    UPROPERTY(EditAnywhere, Category = "Inventory")
    TSubclassOf<UASInventoryWidget> InventoryWidgetClass;

    UPROPERTY(Transient)
    TObjectPtr<UASInventoryWidget> InventoryWidget;

    UPROPERTY(EditDefaultsOnly, Category = "Respawn")
    float RespawnZThreshold = -1000.0f;

    float LastRespawnAttemptTime = -2.0f;
};
