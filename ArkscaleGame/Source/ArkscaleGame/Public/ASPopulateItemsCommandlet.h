#pragma once

#include "Commandlets/Commandlet.h"
#include "ASPopulateItemsCommandlet.generated.h"

UCLASS()
class ARKSCALEGAME_API UPopulateContentCommandlet : public UCommandlet
{
    GENERATED_BODY()

public:
    virtual int32 Main(const FString& Params) override;
};
