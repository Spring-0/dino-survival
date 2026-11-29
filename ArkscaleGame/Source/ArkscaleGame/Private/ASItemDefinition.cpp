#include "ASItemDefinition.h"

FPrimaryAssetId UASItemDefinition::GetPrimaryAssetId() const
{
    return FPrimaryAssetId(TEXT("Item"), ItemId);
}
