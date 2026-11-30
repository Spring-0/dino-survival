#pragma once

#include "CoreMinimal.h"
#include "CommonUserWidget.h"
#include "ASInventoryWidget.generated.h"

class UVerticalBox;

USTRUCT(BlueprintType)
struct ARKSCALEGAME_API FASInventoryEntryUI
{
    GENERATED_BODY()

    UPROPERTY(BlueprintReadOnly, Category = "Inventory")
    FText DisplayName;

    UPROPERTY(BlueprintReadOnly, Category = "Inventory")
    int32 Count = 0;

    UPROPERTY(BlueprintReadOnly, Category = "Inventory")
    FText Description;
};

USTRUCT(BlueprintType)
struct ARKSCALEGAME_API FASCraftRow
{
    GENERATED_BODY()

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Crafting")
    int32 RecipeNumber = 0;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Crafting")
    FText DisplayName;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Crafting")
    FText Ingredients;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Crafting")
    int32 RequiredLevel = 1;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Crafting")
    FText Station;
};

UCLASS(Blueprintable)
class ARKSCALEGAME_API UASInventoryWidget : public UCommonUserWidget
{
    GENERATED_BODY()

public:
    UFUNCTION(BlueprintCallable, Category = "Inventory")
    void SetEntries(const TArray<FASInventoryEntryUI>& Entries);

    UFUNCTION(BlueprintCallable, Category = "Crafting")
    void SetRecipes(const TArray<FASCraftRow>& Recipes);

    UFUNCTION(BlueprintCallable, Category = "Inventory")
    void RequestClose();

    FSimpleMulticastDelegate CloseRequested;

protected:
    virtual TSharedRef<SWidget> RebuildWidget() override;
    virtual void NativeConstruct() override;
    virtual FReply NativeOnPreviewKeyDown(const FGeometry& InGeometry, const FKeyEvent& InKeyEvent) override;

    UPROPERTY(BlueprintReadOnly, Category = "Inventory")
    TArray<FASInventoryEntryUI> InventoryEntries;

    UFUNCTION(BlueprintImplementableEvent, Category = "Inventory")
    void EntriesUpdated();

    UFUNCTION(BlueprintImplementableEvent, Category = "Inventory")
    void OnCloseRequested();

private:
    void EnsureCraftingSection();
    void RefreshEntryList();
    void RefreshCraftingList();

    UPROPERTY(Transient)
    TObjectPtr<UVerticalBox> EntryList;

    UPROPERTY(Transient)
    TObjectPtr<UVerticalBox> CraftingList;

    UPROPERTY(Transient)
    TArray<FASCraftRow> CraftRows;
};
