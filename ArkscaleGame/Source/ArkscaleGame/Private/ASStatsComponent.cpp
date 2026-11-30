#include "ASStatsComponent.h"

#include "Engine/World.h"
#include "GameFramework/Actor.h"
#include "Net/UnrealNetwork.h"

namespace
{
constexpr float HungerTimerInterval = 1.0f;
}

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

void UASStatsComponent::BeginPlay()
{
    Super::BeginPlay();

    if (GetOwner() && GetOwner()->HasAuthority())
    {
        GetWorld()->GetTimerManager().SetTimer(HungerTimerHandle, this, &UASStatsComponent::TickHunger, HungerTimerInterval, true);
    }
}

void UASStatsComponent::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
    if (UWorld* World = GetWorld())
    {
        World->GetTimerManager().ClearTimer(HungerTimerHandle);
    }

    Super::EndPlay(EndPlayReason);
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

void UASStatsComponent::TickHunger()
{
    float StarvedSeconds = Hunger.Current == 0.0f ? HungerTimerInterval : 0.0f;
    if (Hunger.Current > 0.0f && FMath::IsFinite(HungerDecayPerSecond) && HungerDecayPerSecond > 0.0f)
    {
        const float Decay = HungerDecayPerSecond * HungerTimerInterval;
        if (Hunger.Current < Decay)
        {
            StarvedSeconds = HungerTimerInterval - Hunger.Current / HungerDecayPerSecond;
        }
        ApplyHungerDelta(-Decay);
    }

    if (Hunger.Current == 0.0f && StarvedSeconds > 0.0f && StarvationHealthDrainPerSecond > 0.0f)
    {
        ApplyHealthDelta(-StarvationHealthDrainPerSecond * StarvedSeconds);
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
