#include "ASPlayerController.h"

#include "ASCharacter.h"
#include "ASCraftingComponent.h"
#include "ASInventoryComponent.h"
#include "ASInventoryWidget.h"
#include "ASItemDefinition.h"
#include "ASRecipeDefinition.h"
#include "ASXPComponent.h"
#include "Camera/PlayerCameraManager.h"
#include "Components/InputComponent.h"
#include "Engine/World.h"
#include "GameFramework/GameModeBase.h"
#include "GameFramework/Pawn.h"
#include "InputCoreTypes.h"
#include "UObject/ConstructorHelpers.h"

namespace
{
const FKey NumberKeys[] = {EKeys::One, EKeys::Two, EKeys::Three, EKeys::Four, EKeys::Five,
    EKeys::Six, EKeys::Seven, EKeys::Eight, EKeys::Nine};
}

AASPlayerController::AASPlayerController()
{
    bShowMouseCursor = false;
    CraftingComponent = CreateDefaultSubobject<UASCraftingComponent>(TEXT("CraftingComponent"));
    static ConstructorHelpers::FClassFinder<UASInventoryWidget> DefaultWidget(TEXT("/Game/UI/W_Inventory.W_Inventory_C"));
    InventoryWidgetClass = DefaultWidget.Succeeded() ? DefaultWidget.Class.Get() : UASInventoryWidget::StaticClass();
}

void AASPlayerController::SetupInputComponent()
{
    Super::SetupInputComponent();

    for (int32 Index = 0; Index < UE_ARRAY_COUNT(NumberKeys); ++Index)
    {
        FInputKeyBinding Binding(FInputChord(NumberKeys[Index]), IE_Pressed);
        Binding.KeyDelegate.GetDelegateForManualSet().BindUObject(this, &AASPlayerController::SelectNumberedSlot, Index);
        InputComponent->KeyBindings.Add(MoveTemp(Binding));
    }
}

int32 AASPlayerController::GetNumberKeyIndex(const FKey& Key)
{
    for (int32 Index = 0; Index < UE_ARRAY_COUNT(NumberKeys); ++Index)
    {
        if (NumberKeys[Index] == Key)
        {
            return Index;
        }
    }
    return INDEX_NONE;
}

bool AASPlayerController::IsInventoryOpen() const
{
    return InventoryWidget && InventoryWidget->IsInViewport();
}

void AASPlayerController::ToggleInventory()
{
    if (!IsLocalController())
    {
        return;
    }

    if (IsInventoryOpen())
    {
        InventoryWidget->RequestClose();
        return;
    }

    if (AASCharacter* PossessedCharacter = Cast<AASCharacter>(GetPawn()); PossessedCharacter && PossessedCharacter->CancelPlacement())
    {
        return;
    }

    if (!InventoryWidget)
    {
        InventoryWidget = CreateWidget<UASInventoryWidget>(this, InventoryWidgetClass);
        if (!InventoryWidget)
        {
            return;
        }
        InventoryWidget->CloseRequested.AddUObject(this, &AASPlayerController::CloseInventory);
    }

    InventoryWidget->AddToViewport();
    FInputModeGameAndUI InputMode;
    InputMode.SetWidgetToFocus(InventoryWidget->TakeWidget());
    InputMode.SetHideCursorDuringCapture(false);
    bShowMouseCursor = true;
    SetInputMode(InputMode);

    const AASCharacter* PossessedCharacter = Cast<AASCharacter>(GetPawn());
    RefreshInventory(PossessedCharacter ? PossessedCharacter->GetInventoryComponent() : nullptr);
    RefreshRecipes();
}

void AASPlayerController::SetPawn(APawn* InPawn)
{
    if (const AASCharacter* PreviousCharacter = Cast<AASCharacter>(GetPawn()))
    {
        if (UASInventoryComponent* Inventory = PreviousCharacter->GetInventoryComponent())
        {
            Inventory->OnInventoryChanged.RemoveDynamic(this, &AASPlayerController::RefreshInventory);
        }
    }

    Super::SetPawn(InPawn);

    const AASCharacter* PossessedCharacter = Cast<AASCharacter>(GetPawn());
    UASInventoryComponent* Inventory = PossessedCharacter ? PossessedCharacter->GetInventoryComponent() : nullptr;
    CraftingComponent->SetInventory(Inventory);
    if (Inventory)
    {
        Inventory->OnInventoryChanged.AddUniqueDynamic(this, &AASPlayerController::RefreshInventory);
    }
    RefreshInventory(Inventory);
    RefreshRecipes();
}

void AASPlayerController::RefreshInventory(const UASInventoryComponent* Inventory)
{
    if (!IsInventoryOpen())
    {
        return;
    }

    TArray<FASInventoryEntryUI> Entries;
    if (Inventory)
    {
        Entries.Reserve(Inventory->GetEntries().Num());
        for (const FASInventoryEntry& Entry : Inventory->GetEntries())
        {
            if (Entry.Item)
            {
                Entries.Add({Entry.Item->DisplayName, Entry.Count, Entry.Item->Description});
            }
        }
    }

    InventoryWidget->SetEntries(Entries);
}

void AASPlayerController::RefreshRecipes()
{
    if (!IsInventoryOpen())
    {
        return;
    }

    VisibleRecipes.Reset();
    TArray<FASCraftRow> Rows;
    if (const AASCharacter* PossessedCharacter = Cast<AASCharacter>(GetPawn()))
    {
        const int32 Level = PossessedCharacter->GetXPComponent()->GetLevel();
        auto Recipes = CraftingComponent->GetAllRecipes();
        Recipes.Sort([](const TSoftObjectPtr<UASRecipeDefinition>& Left, const TSoftObjectPtr<UASRecipeDefinition>& Right)
        {
            return Left.ToString() < Right.ToString();
        });
        for (const TSoftObjectPtr<UASRecipeDefinition>& RecipeAsset : Recipes)
        {
            UASRecipeDefinition* Recipe = RecipeAsset.LoadSynchronous();
            if (!Recipe || (Recipe->bHiddenUntilLevel && !CraftingComponent->MeetsLevel(Recipe, Level)))
            {
                continue;
            }

            FASCraftRow& Row = Rows.AddDefaulted_GetRef();
            VisibleRecipes.Add(Recipe);
            Row.RecipeNumber = Rows.Num();
            const UASItemDefinition* Result = Recipe->Result.LoadSynchronous();
            Row.DisplayName = Result ? Result->DisplayName : FText::FromName(Recipe->RecipeId);
            Row.RequiredLevel = Recipe->RequiredPlayerLevel;
            Row.Station = Recipe->StationTag.IsValid() ? FText::FromName(Recipe->StationTag.GetTagName())
                : NSLOCTEXT("Inventory", "HandStation", "Hand");

            TArray<FText> Ingredients;
            for (const FASEIngredient& Ingredient : Recipe->Ingredients)
            {
                const UASItemDefinition* Item = Ingredient.Item.LoadSynchronous();
                Ingredients.Add(FText::Format(NSLOCTEXT("Inventory", "IngredientFormat", "{0} x {1}"),
                    Item ? Item->DisplayName : NSLOCTEXT("Inventory", "UnknownIngredient", "Unknown item"),
                    FText::AsNumber(Ingredient.Count)));
            }
            Row.Ingredients = FText::Join(NSLOCTEXT("Inventory", "IngredientSeparator", ", "), Ingredients);
        }
    }
    InventoryWidget->SetRecipes(Rows);
}

void AASPlayerController::SelectNumberedSlot(int32 SlotIndex)
{
    AASCharacter* PossessedCharacter = Cast<AASCharacter>(GetPawn());
    if (!PossessedCharacter)
    {
        return;
    }
    if (!IsInventoryOpen())
    {
        PossessedCharacter->SelectHotbarSlot(SlotIndex);
        return;
    }
    if (!VisibleRecipes.IsValidIndex(SlotIndex))
    {
        return;
    }

    const UASRecipeDefinition* Recipe = VisibleRecipes[SlotIndex];
    UASXPComponent* XP = PossessedCharacter->GetXPComponent();
    static const FGameplayTag HandStation = FGameplayTag::RequestGameplayTag(FName(TEXT("Crafting.Station.Hand")));
    if (CraftingComponent->MeetsLevel(Recipe, XP->GetLevel()) && (!Recipe->StationTag.IsValid() || Recipe->StationTag == HandStation)
        && CraftingComponent->TryCraft(Recipe))
    {
        XP->GrantXP(2.0f, EASXPSource::Craft);
        RefreshRecipes();
    }
}

void AASPlayerController::CloseInventory()
{
    if (AASCharacter* PossessedCharacter = Cast<AASCharacter>(GetPawn()))
    {
        PossessedCharacter->CancelPlacement();
    }
    InventoryWidget->RemoveFromParent();
    VisibleRecipes.Reset();
    bShowMouseCursor = false;
    SetInputMode(FInputModeGameOnly());
}

void AASPlayerController::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);

    UWorld* World = GetWorld();
    if (!HasAuthority() || !World || !World->IsGameWorld())
    {
        return;
    }

    const float Now = World->GetTimeSeconds();
    if (Now - LastRespawnAttemptTime < 2.0f)
    {
        return;
    }

    if (APawn* CurrentPawn = GetPawn())
    {
        if (CurrentPawn->GetActorLocation().Z < RespawnZThreshold)
        {
            CurrentPawn->Destroy();
        }
        return;
    }

    if (AGameModeBase* GameMode = World->GetAuthGameMode())
    {
        LastRespawnAttemptTime = Now;
        GameMode->RestartPlayer(this);
    }
}

void AASPlayerController::SpawnPlayerCameraManager()
{
    Super::SpawnPlayerCameraManager();

    if (PlayerCameraManager)
    {
        PlayerCameraManager->ViewPitchMin = -70.0f;
        PlayerCameraManager->ViewPitchMax = 30.0f;
    }
}
