#include "ASRecipeDefinition.h"

FPrimaryAssetId UASRecipeDefinition::GetPrimaryAssetId() const
{
    return FPrimaryAssetId(TEXT("Recipe"), RecipeId);
}
