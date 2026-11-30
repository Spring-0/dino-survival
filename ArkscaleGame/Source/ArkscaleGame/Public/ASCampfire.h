#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "TimerManager.h"
#include "ASCampfire.generated.h"

class UASInventoryComponent;
class UASItemDefinition;
class UBoxComponent;
class UPointLightComponent;
class UStaticMeshComponent;

UCLASS(Blueprintable)
class ARKSCALEGAME_API AASCampfire : public AActor
{
    GENERATED_BODY()

public:
    AASCampfire();

    virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

    UFUNCTION(BlueprintCallable, BlueprintAuthorityOnly, Category = "Campfire")
    int32 AddFuel(int32 WoodCount);

    UFUNCTION(BlueprintCallable, BlueprintAuthorityOnly, Category = "Campfire", meta = (DisplayName = "Queue Supplied Raw Meat"))
    bool TryStartCook(int32 RawMeatCount);

    UFUNCTION(BlueprintCallable, BlueprintAuthorityOnly, Category = "Campfire")
    bool TryCookRequest(UASInventoryComponent* Inv, int32 Count);

    UFUNCTION(BlueprintCallable, BlueprintAuthorityOnly, Category = "Campfire")
    bool TryCollectCooked(UASInventoryComponent* Inv);

protected:
    virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Campfire")
    TObjectPtr<UStaticMeshComponent> Mesh;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Campfire")
    TObjectPtr<UBoxComponent> InteractionVolume;

    UPROPERTY(EditDefaultsOnly, Category = "Campfire")
    TSoftObjectPtr<UASItemDefinition> CookedItem;

    UPROPERTY(EditDefaultsOnly, Category = "Campfire")
    FName RawMeatId = TEXT("raw_meat");

    UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, ReplicatedUsing = OnRep_RemainingFuelSeconds, Category = "Campfire")
    float RemainingFuelSeconds = 0.0f;

    UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Replicated, Category = "Campfire")
    int32 QueuedRawMeat = 0;

    UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Replicated, Category = "Campfire")
    int32 PendingCookedMeat = 0;

private:
    UPROPERTY(VisibleAnywhere, Category = "Campfire")
    TObjectPtr<UPointLightComponent> FlameLight;

    UFUNCTION()
    void OnRep_RemainingFuelSeconds();

    void AdvanceBurn();
    bool CanQueue(int32 Count) const;
    void QueueMeat(int32 Count);

    FTimerHandle BurnTimer;
    double LastBurnUpdate = 0.0;
    float CookProgressSeconds = 0.0f;
    bool bTransferringInventory = false;
};
