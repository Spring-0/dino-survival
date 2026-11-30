#include "ASCraftingComponent.h"

#include "ASInventoryComponent.h"
#include "ASItemDefinition.h"
#include "ASRecipeDefinition.h"
#include "AssetRegistry/AssetRegistryModule.h"
#include "Engine/AssetManager.h"
#include "GameFramework/Actor.h"
#include "UObject/UObjectGlobals.h"

namespace
{
struct FCraftPlan
{
    TMap<FName, int32> Costs;
    const UASItemDefinition* Result = nullptr;
    int32 ResultCount = 0;

    bool Apply(UASInventoryComponent& Inventory) const
    {
        for (const TPair<FName, int32>& Cost : Costs)
        {
            if (!Inventory.TryRemoveItem(Cost.Key, Cost.Value))
            {
                return false;
            }
        }
        return Inventory.TryAddItem(Result, ResultCount);
    }
};

bool PrepareCraft(UASInventoryComponent* Inventory, const UASRecipeDefinition* Recipe, FCraftPlan& Plan, int32& MissingIndex)
{
    MissingIndex = INDEX_NONE;
    if (!IsValid(Inventory) || !IsValid(Recipe) || Recipe->ResultCount <= 0)
    {
        return false;
    }

    TArray<FName> IngredientIds;
    IngredientIds.Reserve(Recipe->Ingredients.Num());
    for (const FASEIngredient& Ingredient : Recipe->Ingredients)
    {
        const UASItemDefinition* Item = Ingredient.Item.LoadSynchronous();
        IngredientIds.Add(IsValid(Item) ? Item->ItemId : NAME_None);
    }
    Plan.Result = Recipe->Result.LoadSynchronous();
    Plan.ResultCount = Recipe->ResultCount;
    if (!IsValid(Inventory))
    {
        return false;
    }

    for (int32 Index = 0; Index < IngredientIds.Num(); ++Index)
    {
        const FName ItemId = IngredientIds[Index];
        const int32 Count = Recipe->Ingredients[Index].Count;
        int32& Total = Plan.Costs.FindOrAdd(ItemId);
        if (ItemId.IsNone() || Count <= 0 || Count > Inventory->CountItem(ItemId) - Total)
        {
            MissingIndex = Index;
            return false;
        }
        Total += Count;
    }

    if (!IsValid(Plan.Result) || Plan.Result->ItemId.IsNone() || Plan.Result->MaxStack <= 0)
    {
        return false;
    }

    // Replay against a detached copy to account for stacks and slots freed by consumption.
    UASInventoryComponent* Snapshot = DuplicateObject<UASInventoryComponent>(Inventory, GetTransientPackage());
    Snapshot->OnInventoryChanged.Clear();
    return Plan.Apply(*Snapshot);
}
}

void UASCraftingComponent::SetInventory(UASInventoryComponent* InInventory)
{
    Inventory = InInventory;
}

bool UASCraftingComponent::CanCraft(const UASRecipeDefinition* Recipe, int32& MissingIndex) const
{
    FCraftPlan Plan;
    return PrepareCraft(Inventory, Recipe, Plan, MissingIndex);
}

bool UASCraftingComponent::TryCraft(const UASRecipeDefinition* Recipe)
{
    UASInventoryComponent* Target = Inventory;
    if (!IsValid(Target) || (Target->GetOwner() && !Target->GetOwner()->HasAuthority()))
    {
        return false;
    }

    FCraftPlan Plan;
    int32 MissingIndex;
    if (!PrepareCraft(Target, Recipe, Plan, MissingIndex))
    {
        return false;
    }

    FASInventoryChanged Listeners = Target->OnInventoryChanged;
    Target->OnInventoryChanged.Clear();
    const bool bCrafted = Plan.Apply(*Target);
    Target->OnInventoryChanged = MoveTemp(Listeners);
    if (ensure(bCrafted))
    {
        Target->OnInventoryChanged.Broadcast(Target);
    }
    return bCrafted;
}

bool UASCraftingComponent::MeetsLevel(const UASRecipeDefinition* Recipe, int32 PlayerLevel) const
{
    return IsValid(Recipe) && PlayerLevel >= Recipe->RequiredPlayerLevel;
}

TArray<TSoftObjectPtr<UASRecipeDefinition>> UASCraftingComponent::GetAllRecipes() const
{
    TArray<FSoftObjectPath> Paths;
    UAssetManager::Get().GetPrimaryAssetPathList(FPrimaryAssetType(TEXT("Recipe")), Paths);

    TArray<TSoftObjectPtr<UASRecipeDefinition>> Recipes;
    Recipes.Reserve(Paths.Num());
    for (const FSoftObjectPath& Path : Paths)
    {
        TSoftObjectPtr<UASRecipeDefinition> Recipe(Path);
        if (IsValid(Recipe.LoadSynchronous()))
        {
            Recipes.Add(Recipe);
        }
    }
    if (Recipes.IsEmpty())
    {
        TArray<FAssetData> Assets;
        FModuleManager::LoadModuleChecked<FAssetRegistryModule>(TEXT("AssetRegistry")).Get().GetAssetsByClass(
            UASRecipeDefinition::StaticClass()->GetClassPathName(), Assets, true);
        for (const FAssetData& Asset : Assets)
        {
            Recipes.Emplace(Asset.GetSoftObjectPath());
        }
    }
    return Recipes;
}
