#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "TimerManager.h"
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

    UPROPERTY(BlueprintAssignable, Category = "Stats")
    FASStatChanged OnStatChanged;

protected:
    virtual void BeginPlay() override;
    virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

private:
    UPROPERTY(EditDefaultsOnly, Category = "Stats", meta = (ClampMin = "0.0"))
    float HungerDecayPerSecond = 0.25f;

    UPROPERTY(EditDefaultsOnly, Category = "Stats", meta = (ClampMin = "0.0"))
    float StarvationHealthDrainPerSecond = 0.25f;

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

    FTimerHandle HungerTimerHandle;

    void TickHunger();
    void ApplyDelta(EASStatType StatType, FASStatValue& Stat, float Delta);
    void SetStatValue(EASStatType StatType, FASStatValue& Stat, float NewCurrent, float NewMax);
};
