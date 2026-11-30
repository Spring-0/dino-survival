#pragma once

#include "CoreMinimal.h"
#include "Engine/HitResult.h"
#include "GameplayTagContainer.h"
#include "UObject/Interface.h"
#include "ASHarvestable.generated.h"

class AActor;
class UASItemDefinition;

USTRUCT(BlueprintType)
struct ARKSCALEGAME_API FASYield
{
    GENERATED_BODY()

    UPROPERTY(BlueprintReadWrite, Category = "Harvest")
    TSoftObjectPtr<UASItemDefinition> Item;

    UPROPERTY(BlueprintReadWrite, Category = "Harvest")
    int32 Count = 0;
};

UINTERFACE(Blueprintable)
class ARKSCALEGAME_API UASHarvestable : public UInterface
{
    GENERATED_BODY()
};

class ARKSCALEGAME_API IASHarvestable
{
    GENERATED_BODY()

public:
    UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "Harvest")
    void ApplyHarvestHit(AActor* Instigator, const FGameplayTag& ToolTag, const FHitResult& Hit, TArray<FASYield>& OutYields);

    UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "Harvest")
    void GetHarvestPrompt(FText& OutPrompt) const;

    UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "Harvest")
    void GetHarvestHealth(float& OutHealth) const;
};
