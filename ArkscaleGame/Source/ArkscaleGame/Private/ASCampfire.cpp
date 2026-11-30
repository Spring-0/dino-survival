#include "ASCampfire.h"

#include "ASInventoryComponent.h"
#include "ASItemDefinition.h"
#include "Components/BoxComponent.h"
#include "Components/PointLightComponent.h"
#include "Components/SceneComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Engine/World.h"
#include "Net/UnrealNetwork.h"
#include "UObject/ConstructorHelpers.h"

namespace
{
constexpr float WoodBurnSeconds = 45.0f;
constexpr int32 MaxLoadedWood = 4;
constexpr float MeatCookSeconds = 20.0f;
constexpr int32 MaxQueuedMeat = 3;
constexpr float BurnUpdateInterval = 0.25f;
constexpr float LitIntensity = 1500.0f;
}

AASCampfire::AASCampfire()
{
    bReplicates = true;
    SetRootComponent(CreateDefaultSubobject<USceneComponent>(TEXT("Root")));

    Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
    Mesh->SetupAttachment(RootComponent);
    static ConstructorHelpers::FObjectFinder<UStaticMesh> CampfireCube(TEXT("/Engine/BasicShapes/Cube.Cube"));
    Mesh->SetStaticMesh(CampfireCube.Object);
    Mesh->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
    Mesh->SetCollisionResponseToAllChannels(ECR_Ignore);
    Mesh->SetCollisionResponseToChannel(ECC_Visibility, ECR_Block);

    InteractionVolume = CreateDefaultSubobject<UBoxComponent>(TEXT("InteractionVolume"));
    InteractionVolume->SetupAttachment(RootComponent);
    InteractionVolume->InitBoxExtent(FVector(120.0, 120.0, 80.0));
    InteractionVolume->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
    InteractionVolume->SetCollisionResponseToAllChannels(ECR_Ignore);
    InteractionVolume->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);
    InteractionVolume->SetGenerateOverlapEvents(true);

    FlameLight = CreateDefaultSubobject<UPointLightComponent>(TEXT("FlameLight"));
    FlameLight->SetupAttachment(RootComponent);
    FlameLight->SetMobility(EComponentMobility::Movable);
    FlameLight->SetAttenuationRadius(800.0f);
    FlameLight->SetIntensity(0.0f);

    CookedItem = TSoftObjectPtr<UASItemDefinition>(FSoftObjectPath(TEXT("/Game/Data/Items/CookedMeat.CookedMeat")));
}

void AASCampfire::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
    Super::GetLifetimeReplicatedProps(OutLifetimeProps);
    DOREPLIFETIME(AASCampfire, RemainingFuelSeconds);
    DOREPLIFETIME(AASCampfire, QueuedRawMeat);
    DOREPLIFETIME(AASCampfire, PendingCookedMeat);
}

void AASCampfire::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
    GetWorldTimerManager().ClearTimer(BurnTimer);
    Super::EndPlay(EndPlayReason);
}

int32 AASCampfire::AddFuel(int32 WoodCount)
{
    if (!HasAuthority() || !HasActorBegunPlay() || WoodCount <= 0)
    {
        return 0;
    }

    AdvanceBurn();
    const float FuelCapacity = WoodBurnSeconds * MaxLoadedWood;
    const int32 Accepted = FMath::Min(WoodCount, FMath::FloorToInt((FuelCapacity - RemainingFuelSeconds) / WoodBurnSeconds));
    if (Accepted > 0)
    {
        const bool bWasUnlit = RemainingFuelSeconds <= 0.0f;
        RemainingFuelSeconds += Accepted * WoodBurnSeconds;
        if (bWasUnlit)
        {
            OnRep_RemainingFuelSeconds();
            GetWorldTimerManager().SetTimer(BurnTimer, this, &AASCampfire::AdvanceBurn, BurnUpdateInterval, true);
        }
    }
    return Accepted;
}

bool AASCampfire::TryStartCook(int32 RawMeatCount)
{
    if (!CanQueue(RawMeatCount) || !CookedItem.LoadSynchronous())
    {
        return false;
    }

    QueueMeat(RawMeatCount);
    return true;
}

bool AASCampfire::TryCookRequest(UASInventoryComponent* Inv, int32 Count)
{
    if (!IsValid(Inv) || !CanQueue(Count) || !CookedItem.LoadSynchronous())
    {
        return false;
    }

    TGuardValue<bool> TransferGuard(bTransferringInventory, true);
    if (!Inv->TryRemoveItem(RawMeatId, Count))
    {
        return false;
    }

    QueueMeat(Count);
    return true;
}

bool AASCampfire::TryCollectCooked(UASInventoryComponent* Inv)
{
    if (!HasAuthority() || !HasActorBegunPlay() || bTransferringInventory || !IsValid(Inv) || PendingCookedMeat <= 0)
    {
        return false;
    }

    TGuardValue<bool> TransferGuard(bTransferringInventory, true);
    const UASItemDefinition* Item = CookedItem.LoadSynchronous();
    if (!Inv->TryAddItem(Item, PendingCookedMeat))
    {
        return false;
    }

    PendingCookedMeat = 0;
    return true;
}

bool AASCampfire::CanQueue(int32 Count) const
{
    return HasAuthority() && HasActorBegunPlay() && !bTransferringInventory
        && Count > 0 && Count <= MaxQueuedMeat - QueuedRawMeat
        && PendingCookedMeat <= MAX_int32 - QueuedRawMeat - Count;
}

void AASCampfire::QueueMeat(int32 Count)
{
    AdvanceBurn();
    QueuedRawMeat += Count;
}

void AASCampfire::AdvanceBurn()
{
    const double Now = GetWorld()->GetTimeSeconds();
    const float Burned = FMath::Min(RemainingFuelSeconds, static_cast<float>(Now - LastBurnUpdate));
    LastBurnUpdate = Now;
    RemainingFuelSeconds -= Burned;

    if (QueuedRawMeat > 0)
    {
        CookProgressSeconds += Burned;
        while (QueuedRawMeat > 0 && CookProgressSeconds >= MeatCookSeconds)
        {
            CookProgressSeconds -= MeatCookSeconds;
            --QueuedRawMeat;
            ++PendingCookedMeat;
        }
        if (QueuedRawMeat == 0)
        {
            CookProgressSeconds = 0.0f;
        }
    }

    if (Burned > 0.0f && RemainingFuelSeconds <= 0.0f)
    {
        GetWorldTimerManager().ClearTimer(BurnTimer);
        OnRep_RemainingFuelSeconds();
    }
}

void AASCampfire::OnRep_RemainingFuelSeconds()
{
    FlameLight->SetIntensity(RemainingFuelSeconds > 0.0f ? LitIntensity : 0.0f);
}
