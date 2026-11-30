#include "ASStatsComponent.h"

#include "GameFramework/Actor.h"
#include "Net/UnrealNetwork.h"

UASStatsComponent::UASStatsComponent()
{
    SetIsReplicatedByDefault(true);
}

void UASStatsComponent::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
    Super::GetLifetimeReplicatedProps(OutLifetimeProps);

    DOREPLIFETIME(UASStatsComponent, Health);
    DOREPLIFETIME(UASStatsComponent, Hunger);
    DOREPLIFETIME(UASStatsComponent, Stamina);
}

void UASStatsComponent::ApplyHealthDelta(float Delta)
{
    ApplyDelta(EASStatType::Health, Health, Delta);
}

void UASStatsComponent::ApplyHungerDelta(float Delta)
{
    ApplyDelta(EASStatType::Hunger, Hunger, Delta);
}

void UASStatsComponent::ApplyStaminaDelta(float Delta)
{
    ApplyDelta(EASStatType::Stamina, Stamina, Delta);
}

void UASStatsComponent::SetStatMax(EASStatType StatType, float NewMax)
{
    if (!FMath::IsFinite(NewMax))
    {
        return;
    }

    switch (StatType)
    {
    case EASStatType::Health:
        SetStatValue(StatType, Health, Health.Current, NewMax);
        break;
    case EASStatType::Hunger:
        SetStatValue(StatType, Hunger, Hunger.Current, NewMax);
        break;
    case EASStatType::Stamina:
        SetStatValue(StatType, Stamina, Stamina.Current, NewMax);
        break;
    }
}

void UASStatsComponent::ApplyDelta(EASStatType StatType, FASStatValue& Stat, float Delta)
{
    if (FMath::IsFinite(Delta))
    {
        SetStatValue(StatType, Stat, Stat.Current + Delta, Stat.Max);
    }
}

void UASStatsComponent::SetStatValue(EASStatType StatType, FASStatValue& Stat, float NewCurrent, float NewMax)
{
    if (!GetOwner() || !GetOwner()->HasAuthority())
    {
        return;
    }

    NewMax = FMath::Max(0.0f, NewMax);
    NewCurrent = FMath::Clamp(NewCurrent, 0.0f, NewMax);
    if (Stat.Current != NewCurrent || Stat.Max != NewMax)
    {
        Stat.Current = NewCurrent;
        Stat.Max = NewMax;
        OnStatChanged.Broadcast(StatType, NewCurrent, NewMax);
    }
}

void UASStatsComponent::UpdateSurvival(float DeltaSeconds, bool bMoving, bool bSprinting)
{
    if (!GetOwner() || !GetOwner()->HasAuthority() || DeltaSeconds <= 0.0f)
    {
        return;
    }

    const float StaminaRate = bSprinting ? -SprintStaminaDrainPerSecond
        : (bMoving ? MovingStaminaRegenPerSecond : IdleStaminaRegenPerSecond);
    ApplyStaminaDelta(StaminaRate * DeltaSeconds);

    const float HungerRate = HungerDecayPerSecond * (bSprinting ? SprintHungerMultiplier
        : (bMoving ? MovingHungerMultiplier : 1.0f));
    const float PreviousHunger = Hunger.Current;
    ApplyHungerDelta(-HungerRate * DeltaSeconds);

    if (Hunger.Current == 0.0f)
    {
        const float StarvedSeconds = PreviousHunger == 0.0f ? DeltaSeconds
            : FMath::Max(0.0f, DeltaSeconds - PreviousHunger / HungerRate);
        ApplyHealthDelta(-StarvationHealthDrainPerSecond * StarvedSeconds);
    }
    else if (PreviousHunger >= HealthRegenHungerThreshold)
    {
        const float WellFedSeconds = Hunger.Current >= HealthRegenHungerThreshold ? DeltaSeconds
            : (PreviousHunger - HealthRegenHungerThreshold) / HungerRate;
        ApplyHealthDelta(HealthRegenPerSecond * WellFedSeconds);
    }
}

void UASStatsComponent::OnRep_Health()
{
    OnStatChanged.Broadcast(EASStatType::Health, Health.Current, Health.Max);
}

void UASStatsComponent::OnRep_Hunger()
{
    OnStatChanged.Broadcast(EASStatType::Hunger, Hunger.Current, Hunger.Max);
}

void UASStatsComponent::OnRep_Stamina()
{
    OnStatChanged.Broadcast(EASStatType::Stamina, Stamina.Current, Stamina.Max);
}
