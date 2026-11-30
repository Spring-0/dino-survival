#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "ASInventoryComponent.generated.h"

class UASInventoryComponent;
class UASItemDefinition;

USTRUCT(BlueprintType)
struct ARKSCALEGAME_API FASInventoryEntry
{
    GENERATED_BODY()

    UPROPERTY()
    TObjectPtr<const UASItemDefinition> Item;

    UPROPERTY()
    int32 Count = 0;
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FASInventoryChanged, const UASInventoryComponent*, Inventory);

UCLASS(ClassGroup = (ArkScale))
class ARKSCALEGAME_API UASInventoryComponent : public UActorComponent
{
    GENERATED_BODY()

public:
    UASInventoryComponent();

    virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

    bool TryAddItem(const UASItemDefinition* Item, int32 Count);
    bool TryRemoveItem(FName ItemId, int32 Count);

    UFUNCTION(BlueprintPure, Category = "Inventory")
    int32 CountItem(FName ItemId) const;

    const TArray<FASInventoryEntry>& GetEntries() const { return Entries; }

    UPROPERTY(BlueprintAssignable, Category = "Inventory")
    FASInventoryChanged OnInventoryChanged;

private:
    UPROPERTY(EditDefaultsOnly, Category = "Inventory", meta = (ClampMin = "0"))
    int32 MaxSlots = 20;

    UPROPERTY(ReplicatedUsing = OnRep_Entries)
    TArray<FASInventoryEntry> Entries;

    UPROPERTY(Replicated)
    uint32 ReplicationCounter = 0;

    UFUNCTION()
    void OnRep_Entries();
};
