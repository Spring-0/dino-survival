#include "ASInventoryComponent.h"

#include "ASItemDefinition.h"
#include "GameFramework/Actor.h"
#include "Net/UnrealNetwork.h"

UASInventoryComponent::UASInventoryComponent()
{
    SetIsReplicatedByDefault(true);
}

void UASInventoryComponent::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
    Super::GetLifetimeReplicatedProps(OutLifetimeProps);

    DOREPLIFETIME(UASInventoryComponent, Entries);
    DOREPLIFETIME(UASInventoryComponent, ReplicationCounter);
}

bool UASInventoryComponent::TryAddItem(const UASItemDefinition* Item, int32 Count)
{
    if (!IsValid(Item) || Item->ItemId.IsNone() || Item->MaxStack <= 0 || Count <= 0
        || (GetOwner() && !GetOwner()->HasAuthority()))
    {
        return false;
    }

    const int32 FreeSlots = FMath::Max(0, MaxSlots) - Entries.Num();
    int64 Available = static_cast<int64>(FMath::Max(0, FreeSlots)) * Item->MaxStack;
    for (const FASInventoryEntry& Entry : Entries)
    {
        if (Entry.Item && Entry.Item->ItemId == Item->ItemId)
        {
            Available += FMath::Max(0, Entry.Item->MaxStack - Entry.Count);
        }
    }
    if (Available < Count)
    {
        return false;
    }

    for (FASInventoryEntry& Entry : Entries)
    {
        if (Count == 0)
        {
            break;
        }
        if (Entry.Item && Entry.Item->ItemId == Item->ItemId)
        {
            const int32 Added = FMath::Clamp(Entry.Item->MaxStack - Entry.Count, 0, Count);
            Entry.Count += Added;
            Count -= Added;
        }
    }
    while (Count > 0)
    {
        FASInventoryEntry& Entry = Entries.AddDefaulted_GetRef();
        Entry.Item = Item;
        Entry.Count = FMath::Min(Count, Item->MaxStack);
        Count -= Entry.Count;
    }

    ++ReplicationCounter;
    OnInventoryChanged.Broadcast(this);
    return true;
}

bool UASInventoryComponent::TryRemoveItem(FName ItemId, int32 Count)
{
    if (ItemId.IsNone() || Count <= 0 || (GetOwner() && !GetOwner()->HasAuthority())
        || CountItem(ItemId) < Count)
    {
        return false;
    }

    for (int32 Index = Entries.Num() - 1; Index >= 0 && Count > 0; --Index)
    {
        FASInventoryEntry& Entry = Entries[Index];
        if (Entry.Item && Entry.Item->ItemId == ItemId)
        {
            const int32 Removed = FMath::Min(Count, Entry.Count);
            Count -= Removed;
            Entry.Count -= Removed;
            if (Entry.Count == 0)
            {
                Entries.RemoveAt(Index);
            }
        }
    }

    ++ReplicationCounter;
    OnInventoryChanged.Broadcast(this);
    return true;
}

int32 UASInventoryComponent::CountItem(FName ItemId) const
{
    int64 Total = 0;
    for (const FASInventoryEntry& Entry : Entries)
    {
        if (Entry.Item && Entry.Item->ItemId == ItemId)
        {
            Total += Entry.Count;
        }
    }
    return static_cast<int32>(FMath::Min<int64>(Total, MAX_int32));
}

void UASInventoryComponent::OnRep_Entries()
{
    OnInventoryChanged.Broadcast(this);
}
