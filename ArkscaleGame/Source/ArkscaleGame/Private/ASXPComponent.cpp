#include "ASXPComponent.h"

#include "GameFramework/Actor.h"
#include "Net/UnrealNetwork.h"

UASXPComponent::UASXPComponent()
{
    SetIsReplicatedByDefault(true);
}

void UASXPComponent::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
    Super::GetLifetimeReplicatedProps(OutLifetimeProps);

    DOREPLIFETIME(UASXPComponent, Progress);
}

void UASXPComponent::GrantXP(float Amount, EASXPSource Source)
{
    if (!GetOwner() || !GetOwner()->HasAuthority() || !FMath::IsFinite(Amount) || Amount <= 0.0f
        || (Source != EASXPSource::Harvest && Source != EASXPSource::Craft && Source != EASXPSource::Kill))
    {
        return;
    }

    const float RequestedXP = Progress.XP + Amount;
    float MaxXP = 0.0f;
    int32 NewLevel = 1;
    for (int32 Index = 1; Index < LevelThresholds.Num(); ++Index)
    {
        const float Threshold = LevelThresholds[Index];
        if (!FMath::IsFinite(Threshold) || Threshold <= MaxXP)
        {
            break;
        }

        MaxXP = Threshold;
        if (RequestedXP >= Threshold)
        {
            NewLevel = Index + 1;
        }
    }

    const FASXPProgress PreviousProgress = Progress;
    Progress.XP = FMath::Min(RequestedXP, MaxXP);
    Progress.Level = NewLevel;
    OnRep_Progress(PreviousProgress);
}

void UASXPComponent::OnRep_Progress(const FASXPProgress& PreviousProgress)
{
    const FASXPProgress NewProgress = Progress;
    if (NewProgress.XP != PreviousProgress.XP)
    {
        OnXPChanged.Broadcast(NewProgress.XP);
    }
    if (NewProgress.Level > PreviousProgress.Level)
    {
        OnLevelUp.Broadcast(NewProgress.Level);
    }
}
