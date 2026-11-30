#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "GameplayTagContainer.h"
#include "ASRecipeDefinition.generated.h"

class UASItemDefinition;

USTRUCT(BlueprintType)
struct ARKSCALEGAME_API FASEIngredient
{
    GENERATED_BODY()

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Recipe")
    TSoftObjectPtr<UASItemDefinition> Item;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Recipe", meta = (ClampMin = "1"))
    int32 Count = 1;
};

UCLASS(Blueprintable)
class ARKSCALEGAME_API UASRecipeDefinition : public UPrimaryDataAsset
{
    GENERATED_BODY()

public:
    virtual FPrimaryAssetId GetPrimaryAssetId() const override;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Recipe")
    FName RecipeId;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Recipe")
    TArray<FASEIngredient> Ingredients;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Recipe")
    TSoftObjectPtr<UASItemDefinition> Result;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Recipe", meta = (ClampMin = "1"))
    int32 ResultCount = 1;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Recipe", meta = (ClampMin = "1"))
    int32 RequiredPlayerLevel = 1;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Recipe", meta = (Categories = "Crafting.Station"))
    FGameplayTag StationTag;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Recipe")
    bool bHiddenUntilLevel = false;
};
