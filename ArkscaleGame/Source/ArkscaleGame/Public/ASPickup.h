#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "ASPickup.generated.h"

class UASInventoryComponent;
class UASItemDefinition;
class UBoxComponent;
class UStaticMeshComponent;

UCLASS()
class ARKSCALEGAME_API AASPickup : public AActor
{
    GENERATED_BODY()

public:
    AASPickup();

    virtual void Tick(float DeltaSeconds) override;

    UFUNCTION(BlueprintCallable, Category = "Pickup")
    bool TryPickup(UASInventoryComponent* Inventory);

private:
    UPROPERTY(VisibleAnywhere, Category = "Pickup")
    TObjectPtr<UBoxComponent> CollisionBox;

    UPROPERTY(VisibleAnywhere, Category = "Pickup")
    TObjectPtr<UStaticMeshComponent> Mesh;

    UPROPERTY(EditInstanceOnly, Category = "Pickup")
    TObjectPtr<const UASItemDefinition> Item;

    UPROPERTY(EditInstanceOnly, Category = "Pickup")
    FName FallbackItemId = TEXT("demo_shard");

    UPROPERTY(EditInstanceOnly, Category = "Pickup", meta = (ClampMin = "1"))
    int32 Count = 1;

    bool bPickupInProgress = false;
};
