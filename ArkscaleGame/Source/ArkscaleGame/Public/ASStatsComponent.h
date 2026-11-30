#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "ASStatsComponent.generated.h"

UENUM(BlueprintType)
enum class EASStatType : uint8
{
    Health,
    Hunger,
    Stamina
};

USTRUCT(BlueprintType)
struct ARKSCALEGAME_API FASStatValue
{
    GENERATED_BODY()

    UPROPERTY(BlueprintReadOnly, Category = "Stats")
    float Current = 100.0f;

    UPROPERTY(BlueprintReadOnly, Category = "Stats")
    float Max = 100.0f;
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FASStatChanged, EASStatType, StatType, float, NewCurrent, float, NewMax);

UCLASS(ClassGroup = (ArkScale), meta = (BlueprintSpawnableComponent))
class ARKSCALEGAME_API UASStatsComponent : public UActorComponent
{
    GENERATED_BODY()

public:
    UASStatsComponent();

    virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

    UFUNCTION(BlueprintPure, Category = "Stats")
    FASStatValue GetHealth() const { return Health; }

    UFUNCTION(BlueprintPure, Category = "Stats")
    FASStatValue GetHunger() const { return Hunger; }

    UFUNCTION(BlueprintPure, Category = "Stats")
    FASStatValue GetStamina() const { return Stamina; }

    UFUNCTION(BlueprintCallable, BlueprintAuthorityOnly, Category = "Stats")
    void ApplyHealthDelta(float Delta);

    UFUNCTION(BlueprintCallable, BlueprintAuthorityOnly, Category = "Stats")
    void ApplyHungerDelta(float Delta);

    UFUNCTION(BlueprintCallable, BlueprintAuthorityOnly, Category = "Stats")
    void ApplyStaminaDelta(float Delta);

    UFUNCTION(BlueprintCallable, BlueprintAuthorityOnly, Category = "Stats")
    void SetStatMax(EASStatType StatType, float NewMax);

    void UpdateSurvival(float DeltaSeconds, bool bMoving, bool bSprinting);

    UPROPERTY(BlueprintAssignable, Category = "Stats")
    FASStatChanged OnStatChanged;

private:
    UPROPERTY(EditDefaultsOnly, Category = "Stats", meta = (ClampMin = "0.0"))
    float HungerDecayPerSecond = 0.10f;

    UPROPERTY(EditDefaultsOnly, Category = "Stats", meta = (ClampMin = "0.0"))
    float MovingHungerMultiplier = 1.5f;

    UPROPERTY(EditDefaultsOnly, Category = "Stats", meta = (ClampMin = "0.0"))
    float SprintHungerMultiplier = 3.0f;

    UPROPERTY(EditDefaultsOnly, Category = "Stats", meta = (ClampMin = "0.0"))
    float StarvationHealthDrainPerSecond = 0.5f;

    UPROPERTY(EditDefaultsOnly, Category = "Stats", meta = (ClampMin = "0.0"))
    float SprintStaminaDrainPerSecond = 10.0f;

    UPROPERTY(EditDefaultsOnly, Category = "Stats", meta = (ClampMin = "0.0"))
    float IdleStaminaRegenPerSecond = 15.0f;

    UPROPERTY(EditDefaultsOnly, Category = "Stats", meta = (ClampMin = "0.0"))
    float MovingStaminaRegenPerSecond = 6.0f;

    UPROPERTY(EditDefaultsOnly, Category = "Stats", meta = (ClampMin = "0.0"))
    float HealthRegenPerSecond = 0.5f;

    UPROPERTY(EditDefaultsOnly, Category = "Stats", meta = (ClampMin = "0.0"))
    float HealthRegenHungerThreshold = 80.0f;

    UPROPERTY(ReplicatedUsing = OnRep_Health)
    FASStatValue Health;

    UPROPERTY(ReplicatedUsing = OnRep_Hunger)
    FASStatValue Hunger;

    UPROPERTY(ReplicatedUsing = OnRep_Stamina)
    FASStatValue Stamina;

    UFUNCTION()
    void OnRep_Health();

    UFUNCTION()
    void OnRep_Hunger();

    UFUNCTION()
    void OnRep_Stamina();

    void ApplyDelta(EASStatType StatType, FASStatValue& Stat, float Delta);
    void SetStatValue(EASStatType StatType, FASStatValue& Stat, float NewCurrent, float NewMax);
};
