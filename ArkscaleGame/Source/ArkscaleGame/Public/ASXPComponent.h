#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "ASXPComponent.generated.h"

UENUM(BlueprintType)
enum class EASXPSource : uint8
{
    Harvest,
    Craft,
    Kill
};

USTRUCT()
struct FASXPProgress
{
    GENERATED_BODY()

    UPROPERTY()
    float XP = 0.0f;

    UPROPERTY()
    int32 Level = 1;
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FASXPChanged, float, NewXP);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FASLevelUp, int32, NewLevel);

UCLASS(ClassGroup = (ArkScale), meta = (BlueprintSpawnableComponent))
class ARKSCALEGAME_API UASXPComponent : public UActorComponent
{
    GENERATED_BODY()

public:
    UASXPComponent();

    virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

    UFUNCTION(BlueprintCallable, BlueprintAuthorityOnly, Category = "Progression")
    void GrantXP(float Amount, EASXPSource Source);

    UFUNCTION(BlueprintPure, Category = "Progression")
    float GetXP() const { return Progress.XP; }

    UFUNCTION(BlueprintPure, Category = "Progression")
    int32 GetLevel() const { return Progress.Level; }

    UFUNCTION(BlueprintPure, Category = "Progression")
    bool IsLevelAtLeast(int32 RequiredLevel) const { return Progress.Level >= RequiredLevel; }

    UPROPERTY(BlueprintAssignable, Category = "Progression")
    FASXPChanged OnXPChanged;

    UPROPERTY(BlueprintAssignable, Category = "Progression")
    FASLevelUp OnLevelUp;

private:
    // Placeholder cumulative XP per level, starting with level 1 at index 0.
    UPROPERTY(EditDefaultsOnly, Category = "Progression")
    TArray<float> LevelThresholds = {0.0f, 100.0f, 200.0f, 300.0f, 400.0f, 500.0f, 600.0f, 700.0f, 800.0f, 900.0f};

    UPROPERTY(ReplicatedUsing = OnRep_Progress)
    FASXPProgress Progress;

    UFUNCTION()
    void OnRep_Progress(const FASXPProgress& PreviousProgress);
};
