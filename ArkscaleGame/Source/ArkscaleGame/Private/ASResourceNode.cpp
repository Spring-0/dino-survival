#include "ASResourceNode.h"

#include "ASItemDefinition.h"
#include "Components/BoxComponent.h"
#include "Components/SceneComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/CollisionProfile.h"

AASResourceNode::AASResourceNode()
{
    SetRootComponent(CreateDefaultSubobject<USceneComponent>(TEXT("SceneRoot")));

    Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
    Mesh->SetupAttachment(GetRootComponent());
    Mesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);

    CollisionBox = CreateDefaultSubobject<UBoxComponent>(TEXT("CollisionBox"));
    CollisionBox->SetupAttachment(GetRootComponent());
    CollisionBox->InitBoxExtent(FVector(50.0f));
    CollisionBox->SetCollisionProfileName(UCollisionProfile::BlockAllDynamic_ProfileName);
    CollisionBox->SetGenerateOverlapEvents(false);
}

void AASResourceNode::BeginPlay()
{
    Super::BeginPlay();
    RemainingHits = FMath::Max(1, HitsToDeplete);
}

void AASResourceNode::ApplyHarvestHit_Implementation(AActor* InstigatorActor, const FGameplayTag& ToolTag, const FHitResult& Hit, TArray<FASYield>& OutYields)
{
    OutYields.Reset();
    if (!HasAuthority() || RemainingHits <= 0)
    {
        return;
    }

    const FASYieldRule* SelectedRule = nullptr;
    double TotalWeight = 0.0;
    bool bHasExactRule = false;
    for (const FASYieldRule& Rule : YieldRules)
    {
        if (Rule.Item.IsNull() || Rule.Weight <= 0.0f || !FMath::IsFinite(Rule.Weight))
        {
            continue;
        }

        const bool bExact = Rule.ToolTag.MatchesTagExact(ToolTag);
        if (!bExact && (bHasExactRule || Rule.ToolTag.IsValid()))
        {
            continue;
        }

        // Exact matches replace the fallback pool; sample each pool by cumulative weight.
        if (bExact && !bHasExactRule)
        {
            bHasExactRule = true;
            SelectedRule = nullptr;
            TotalWeight = 0.0;
        }

        TotalWeight += Rule.Weight;
        if (!SelectedRule || FMath::FRand() * TotalWeight < Rule.Weight)
        {
            SelectedRule = &Rule;
        }
    }

    if (!SelectedRule)
    {
        return;
    }

    const int32 MinCount = FMath::Max(1, SelectedRule->MinCount);
    const int32 MaxCount = FMath::Max(MinCount, SelectedRule->MaxCount);
    FASYield& Yield = OutYields.AddDefaulted_GetRef();
    Yield.Item = SelectedRule->Item;
    Yield.Count = FMath::RandRange(MinCount, MaxCount);

    if (--RemainingHits == 0)
    {
        SetActorHiddenInGame(true);
        SetActorEnableCollision(false);
        GetWorldTimerManager().SetTimer(RespawnTimer, this, &AASResourceNode::Respawn, FMath::Max(0.01f, RespawnSeconds));
    }
}

void AASResourceNode::GetHarvestPrompt_Implementation(FText& OutPrompt) const
{
    OutPrompt = RemainingHits > 0 ? NSLOCTEXT("Harvest", "ResourceNodePrompt", "Harvest") : FText::GetEmpty();
}

void AASResourceNode::GetHarvestHealth_Implementation(float& OutHealth) const
{
    OutHealth = static_cast<float>(RemainingHits);
}

void AASResourceNode::Respawn()
{
    RemainingHits = FMath::Max(1, HitsToDeplete);
    SetActorHiddenInGame(false);
    SetActorEnableCollision(true);
}
