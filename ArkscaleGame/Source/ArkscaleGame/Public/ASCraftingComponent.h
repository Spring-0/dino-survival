#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "ASCraftingComponent.generated.h"

class UASInventoryComponent;
class UASRecipeDefinition;

UCLASS(ClassGroup = (ArkScale), meta = (BlueprintSpawnableComponent))
class ARKSCALEGAME_API UASCraftingComponent : public UActorComponent
{
    GENERATED_BODY()

public:
    UFUNCTION(BlueprintCallable, Category = "Crafting")
    void SetInventory(UASInventoryComponent* InInventory);

    // MissingIndex is INDEX_NONE unless an ingredient failed validation or was insufficient.
    UFUNCTION(BlueprintCallable, Category = "Crafting")
    bool CanCraft(const UASRecipeDefinition* Recipe, int32& MissingIndex) const;

    // The caller checks progression and station context before attempting the inventory transaction.
    UFUNCTION(BlueprintCallable, Category = "Crafting")
    bool TryCraft(const UASRecipeDefinition* Recipe);

    UFUNCTION(BlueprintPure, Category = "Crafting")
    bool MeetsLevel(const UASRecipeDefinition* Recipe, int32 PlayerLevel) const;

    UFUNCTION(BlueprintCallable, Category = "Crafting")
    TArray<TSoftObjectPtr<UASRecipeDefinition>> GetAllRecipes() const;

private:
    UPROPERTY(Transient)
    TObjectPtr<UASInventoryComponent> Inventory;
};
