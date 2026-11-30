#include "ASPickup.h"

#include "ASInventoryComponent.h"
#include "ASItemDefinition.h"
#include "Components/BoxComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "UObject/ConstructorHelpers.h"

AASPickup::AASPickup()
{
    PrimaryActorTick.bCanEverTick = true;
    PrimaryActorTick.bStartWithTickEnabled = true;

    CollisionBox = CreateDefaultSubobject<UBoxComponent>(TEXT("CollisionBox"));
    SetRootComponent(CollisionBox);
    CollisionBox->InitBoxExtent(FVector(25.0f));
    CollisionBox->SetCollisionProfileName(TEXT("OverlapAllDynamic"));
    CollisionBox->SetCollisionResponseToChannel(ECC_Visibility, ECR_Block);
    CollisionBox->SetGenerateOverlapEvents(true);

    Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
    Mesh->SetupAttachment(CollisionBox);
    Mesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    Mesh->SetGenerateOverlapEvents(false);
    Mesh->SetRelativeScale3D(FVector(0.5f));

    static ConstructorHelpers::FObjectFinder<UStaticMesh> Cube(TEXT("/Engine/BasicShapes/Cube.Cube"));
    if (Cube.Succeeded())
    {
        Mesh->SetStaticMesh(Cube.Object);
    }
}

void AASPickup::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    Mesh->AddLocalRotation(FRotator(0.0f, 45.0f * DeltaSeconds, 0.0f));
}

bool AASPickup::TryPickup(UASInventoryComponent* Inventory)
{
    if (!HasAuthority() || !IsValid(this) || IsActorBeingDestroyed() || bPickupInProgress || !IsValid(Inventory))
    {
        return false;
    }

    bPickupInProgress = true;
    if (!Item)
    {
        UASItemDefinition* FallbackItem = NewObject<UASItemDefinition>(this, NAME_None, RF_Transient);
        FallbackItem->ItemId = FallbackItemId;
        FallbackItem->DisplayName = NSLOCTEXT("Inventory", "ShardDisplayName", "Shard");
        FallbackItem->MaxStack = 30;
        Item = FallbackItem;
    }

    if (!Inventory->TryAddItem(Item, Count))
    {
        bPickupInProgress = false;
        return false;
    }

    Destroy();
    return true;
}
