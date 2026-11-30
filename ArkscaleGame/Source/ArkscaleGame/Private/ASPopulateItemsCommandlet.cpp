#include "ASPopulateItemsCommandlet.h"

#if WITH_EDITOR
#include "ASItemDefinition.h"
#include "ASRecipeDefinition.h"
#include "AssetRegistry/AssetRegistryModule.h"
#include "GameplayTagsManager.h"
#include "HAL/FileManager.h"
#include "Misc/PackageName.h"
#include "Misc/Paths.h"
#include "UObject/Package.h"
#include "UObject/SavePackage.h"
#endif

DEFINE_LOG_CATEGORY_STATIC(LogASPopulateContent, Log, All);

#if WITH_EDITOR
namespace
{
struct FItemSpec
{
    const TCHAR* Name;
    const TCHAR* Id;
    const TCHAR* DisplayName;
    const TCHAR* Category;
    int32 MaxStack = 30;
    const TCHAR* Tag = nullptr;
};

struct FIngredientSpec
{
    const TCHAR* ItemName = nullptr;
    int32 Count = 0;
};

struct FRecipeSpec
{
    const TCHAR* Name;
    int32 RequiredLevel;
    FIngredientSpec Ingredients[3];
};

const FItemSpec ItemSpecs[] = {
    {TEXT("Wood"), TEXT("wood"), TEXT("Wood"), TEXT("Resource"), 50},
    {TEXT("Thatch"), TEXT("thatch"), TEXT("Thatch"), TEXT("Resource"), 50},
    {TEXT("Stone"), TEXT("stone"), TEXT("Stone"), TEXT("Resource"), 50},
    {TEXT("Flint"), TEXT("flint"), TEXT("Flint"), TEXT("Resource"), 50},
    {TEXT("Fiber"), TEXT("fiber"), TEXT("Fiber"), TEXT("Resource"), 50},
    {TEXT("Berry"), TEXT("berry"), TEXT("Berry"), TEXT("Food"), 30, TEXT("Item.Food.Berry")},
    {TEXT("RawMeat"), TEXT("raw_meat"), TEXT("Raw Meat"), TEXT("Food"), 30, TEXT("Item.Food.RawMeat")},
    {TEXT("CookedMeat"), TEXT("cooked_meat"), TEXT("Cooked Meat"), TEXT("Food"), 30, TEXT("Item.Food.CookedMeat")},
    {TEXT("StonePick"), TEXT("stone_pick"), TEXT("Stone Pick"), TEXT("Tool"), 30, TEXT("Item.Tool.Pick")},
    {TEXT("StoneHatchet"), TEXT("stone_hatchet"), TEXT("Stone Hatchet"), TEXT("Tool"), 30, TEXT("Item.Tool.Hatchet")},
    {TEXT("Spear"), TEXT("spear"), TEXT("Spear"), TEXT("Tool"), 30, TEXT("Item.Tool.Spear")},
    {TEXT("Torch"), TEXT("torch"), TEXT("Torch"), TEXT("Tool"), 30, TEXT("Item.Tool.Torch")},
    {TEXT("Campfire"), TEXT("campfire"), TEXT("Campfire"), TEXT("Placeable"), 30, TEXT("Item.Placeable.Campfire")},
    {TEXT("SleepingBag"), TEXT("sleeping_bag"), TEXT("Sleeping Bag"), TEXT("Placeable"), 30, TEXT("Item.Placeable.SleepingBag")},
    {TEXT("StorageBox"), TEXT("storage_box"), TEXT("Storage Box"), TEXT("Placeable"), 30, TEXT("Item.Placeable.StorageBox")},
    {TEXT("ThatchFoundation"), TEXT("thatch_foundation"), TEXT("Thatch Foundation"), TEXT("Placeable"), 30, TEXT("Item.Placeable.ThatchFoundation")},
    {TEXT("ThatchWall"), TEXT("thatch_wall"), TEXT("Thatch Wall"), TEXT("Placeable"), 30, TEXT("Item.Placeable.ThatchWall")},
    {TEXT("ThatchCeiling"), TEXT("thatch_ceiling"), TEXT("Thatch Ceiling"), TEXT("Placeable"), 30, TEXT("Item.Placeable.ThatchCeiling")},
    {TEXT("ThatchDoorframe"), TEXT("thatch_doorframe"), TEXT("Thatch Doorframe"), TEXT("Placeable"), 30, TEXT("Item.Placeable.ThatchDoorframe")},
    {TEXT("ThatchDoor"), TEXT("thatch_door"), TEXT("Thatch Door"), TEXT("Placeable"), 30, TEXT("Item.Placeable.ThatchDoor")},
};

const FRecipeSpec RecipeSpecs[] = {
    {TEXT("StonePick"), 1, {{TEXT("Flint"), 1}, {TEXT("Wood"), 2}, {TEXT("Fiber"), 5}}},
    {TEXT("StoneHatchet"), 2, {{TEXT("Flint"), 1}, {TEXT("Wood"), 3}, {TEXT("Fiber"), 5}}},
    {TEXT("Spear"), 2, {{TEXT("Flint"), 1}, {TEXT("Wood"), 6}, {TEXT("Fiber"), 8}}},
    {TEXT("Torch"), 1, {{TEXT("Wood"), 1}, {TEXT("Fiber"), 2}}},
    {TEXT("Campfire"), 2, {{TEXT("Stone"), 8}, {TEXT("Wood"), 6}, {TEXT("Fiber"), 4}}},
    {TEXT("ThatchFoundation"), 2, {{TEXT("Thatch"), 12}, {TEXT("Wood"), 2}, {TEXT("Fiber"), 4}}},
    {TEXT("ThatchWall"), 2, {{TEXT("Thatch"), 8}, {TEXT("Wood"), 2}, {TEXT("Fiber"), 3}}},
    {TEXT("ThatchCeiling"), 2, {{TEXT("Thatch"), 8}, {TEXT("Wood"), 3}, {TEXT("Fiber"), 3}}},
    {TEXT("ThatchDoorframe"), 2, {{TEXT("Thatch"), 6}, {TEXT("Wood"), 1}, {TEXT("Fiber"), 2}}},
    {TEXT("ThatchDoor"), 2, {{TEXT("Thatch"), 4}, {TEXT("Wood"), 1}, {TEXT("Fiber"), 2}}},
    {TEXT("SleepingBag"), 3, {{TEXT("Fiber"), 20}}},
    {TEXT("StorageBox"), 3, {{TEXT("Wood"), 12}, {TEXT("Thatch"), 6}}},
};

template <typename T, typename FConfigure>
T* SaveDefinition(const TCHAR* Folder, const TCHAR* Name, FConfigure Configure)
{
    const FString PackageName = FString::Printf(TEXT("/Game/Data/%s/%s"), Folder, Name);
    const FString Filename = FPackageName::LongPackageNameToFilename(PackageName, FPackageName::GetAssetPackageExtension());
    const bool bExists = FPackageName::DoesPackageExist(PackageName);
    UPackage* Package = bExists ? LoadPackage(nullptr, *PackageName, LOAD_None) : CreatePackage(*PackageName);
    T* Asset = nullptr;
    if (Package)
    {
        Asset = bExists ? FindObject<T>(Package, Name) : NewObject<T>(Package, FName(Name), RF_Public | RF_Standalone);
    }
    if (!Asset)
    {
        UE_LOG(LogASPopulateContent, Error, TEXT("Could not open %s as %s"), *PackageName, *T::StaticClass()->GetName());
        return nullptr;
    }

    Configure(*Asset);
    if (!bExists)
    {
        FAssetRegistryModule::AssetCreated(Asset);
    }

    FSavePackageArgs SaveArgs;
    SaveArgs.TopLevelFlags = RF_Public | RF_Standalone;
    if (!IFileManager::Get().MakeDirectory(*FPaths::GetPath(Filename), true)
        || !UPackage::SavePackage(Package, Asset, *Filename, SaveArgs))
    {
        UE_LOG(LogASPopulateContent, Error, TEXT("Could not save %s"), *Filename);
        return nullptr;
    }

    return Asset;
}
}
#endif

int32 UPopulateContentCommandlet::Main(const FString& Params)
{
#if WITH_EDITOR
    const UGameplayTagsManager& Tags = UGameplayTagsManager::Get();
    TMap<FName, UASItemDefinition*> Items;
    for (const FItemSpec& Spec : ItemSpecs)
    {
        UASItemDefinition* Item = SaveDefinition<UASItemDefinition>(TEXT("Items"), Spec.Name, [&](UASItemDefinition& Asset)
        {
            Asset.ItemId = FName(Spec.Id);
            Asset.DisplayName = FText::FromString(Spec.DisplayName);
            Asset.Category = FName(Spec.Category);
            Asset.MaxStack = Spec.MaxStack;
            Asset.ToolTag = Spec.Tag ? Tags.RequestGameplayTag(FName(Spec.Tag), false) : FGameplayTag();
        });
        if (!Item)
        {
            return 1;
        }
        Items.Add(FName(Spec.Name), Item);
    }

    const FGameplayTag HandStation = Tags.RequestGameplayTag(FName(TEXT("Crafting.Station.Hand")), false);
    for (const FRecipeSpec& Spec : RecipeSpecs)
    {
        const UASItemDefinition* Result = Items.FindChecked(FName(Spec.Name));
        if (!SaveDefinition<UASRecipeDefinition>(TEXT("Recipes"), Spec.Name, [&](UASRecipeDefinition& Asset)
        {
            Asset.RecipeId = Result->ItemId;
            Asset.Result = Result;
            Asset.ResultCount = 1;
            Asset.RequiredPlayerLevel = Spec.RequiredLevel;
            Asset.StationTag = HandStation;
            Asset.bHiddenUntilLevel = false;
            Asset.Ingredients.Reset();
            for (const FIngredientSpec& Ingredient : Spec.Ingredients)
            {
                if (Ingredient.ItemName)
                {
                    FASEIngredient& Entry = Asset.Ingredients.AddDefaulted_GetRef();
                    Entry.Item = Items.FindChecked(FName(Ingredient.ItemName));
                    Entry.Count = Ingredient.Count;
                }
            }
        }))
        {
            return 1;
        }
    }

    UE_LOG(LogASPopulateContent, Display, TEXT("Saved %d item and %d recipe definitions"), Items.Num(), static_cast<int32>(UE_ARRAY_COUNT(RecipeSpecs)));
    return 0;
#else
    UE_LOG(LogASPopulateContent, Error, TEXT("PopulateContent requires an editor build"));
    return 1;
#endif
}
