#pragma once

#include "CoreMinimal.h"
#include "ASHarvestable.h"
#include "GameFramework/Actor.h"
#include "TimerManager.h"
#include "ASResourceNode.generated.h"

class UBoxComponent;
class UStaticMeshComponent;

USTRUCT(BlueprintType)
struct ARKSCALEGAME_API FASYieldRule
{
    GENERATED_BODY()

    UPROPERTY(EditDefaultsOnly, Category = "Harvest")
    FGameplayTag ToolTag;

    UPROPERTY(EditDefaultsOnly, Category = "Harvest")
    TSoftObjectPtr<UASItemDefinition> Item;

    UPROPERTY(EditDefaultsOnly, Category = "Harvest", meta = (ClampMin = "1"))
    int32 MinCount = 1;

    UPROPERTY(EditDefaultsOnly, Category = "Harvest", meta = (ClampMin = "1"))
    int32 MaxCount = 1;

    UPROPERTY(EditDefaultsOnly, Category = "Harvest", meta = (ClampMin = "0.0"))
    float Weight = 1.0f;
};

UCLASS(Blueprintable)
class ARKSCALEGAME_API AASResourceNode : public AActor, public IASHarvestable
{
    GENERATED_BODY()

public:
    AASResourceNode();

    virtual void ApplyHarvestHit_Implementation(AActor* InstigatorActor, const FGameplayTag& ToolTag, const FHitResult& Hit, TArray<FASYield>& OutYields) override;
    virtual void GetHarvestPrompt_Implementation(FText& OutPrompt) const override;
    virtual void GetHarvestHealth_Implementation(float& OutHealth) const override;

protected:
    virtual void BeginPlay() override;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Harvest")
    TObjectPtr<UStaticMeshComponent> Mesh;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Harvest")
    TObjectPtr<UBoxComponent> CollisionBox;

    UPROPERTY(EditDefaultsOnly, Category = "Harvest")
    TArray<FASYieldRule> YieldRules;

    UPROPERTY(EditDefaultsOnly, Category = "Harvest", meta = (ClampMin = "1"))
    int32 HitsToDeplete = 3;

    UPROPERTY(EditDefaultsOnly, Category = "Harvest", meta = (ClampMin = "0.01"))
    float RespawnSeconds = 60.0f;

private:
    void Respawn();

    int32 RemainingHits = 0;
    FTimerHandle RespawnTimer;
};
