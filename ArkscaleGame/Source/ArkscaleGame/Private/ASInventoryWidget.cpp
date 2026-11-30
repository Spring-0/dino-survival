#include "ASInventoryWidget.h"

#include "ASPlayerController.h"
#include "Blueprint/WidgetTree.h"
#include "Components/Border.h"
#include "Components/Overlay.h"
#include "Components/OverlaySlot.h"
#include "Components/TextBlock.h"
#include "Components/VerticalBox.h"
#include "Input/Reply.h"
#include "InputCoreTypes.h"

TSharedRef<SWidget> UASInventoryWidget::RebuildWidget()
{
    if (!WidgetTree)
    {
        return Super::RebuildWidget();
    }

    EntryList = Cast<UVerticalBox>(GetWidgetFromName(TEXT("EntryList")));
    UVerticalBox* Content = nullptr;
    if (!WidgetTree->RootWidget)
    {
        UOverlay* Root = WidgetTree->ConstructWidget<UOverlay>();
        WidgetTree->RootWidget = Root;

        UBorder* Panel = WidgetTree->ConstructWidget<UBorder>();
        Panel->SetPadding(FMargin(16.0f));
        Panel->SetBrushColor(FLinearColor(0.025f, 0.035f, 0.04f, 0.95f));
        UOverlaySlot* PanelSlot = Root->AddChildToOverlay(Panel);
        PanelSlot->SetHorizontalAlignment(HAlign_Center);
        PanelSlot->SetVerticalAlignment(VAlign_Center);

        Content = WidgetTree->ConstructWidget<UVerticalBox>();
        Panel->SetContent(Content);
        UTextBlock* Title = WidgetTree->ConstructWidget<UTextBlock>();
        Title->SetText(NSLOCTEXT("Inventory", "PanelTitle", "Inventory (Tab to close)"));
        Content->AddChildToVerticalBox(Title);
    }
    else if (!EntryList)
    {
        UOverlay* Root = WidgetTree->ConstructWidget<UOverlay>();
        UOverlaySlot* DesignerSlot = Root->AddChildToOverlay(WidgetTree->RootWidget);
        DesignerSlot->SetHorizontalAlignment(HAlign_Fill);
        DesignerSlot->SetVerticalAlignment(VAlign_Fill);
        WidgetTree->RootWidget = Root;

        Content = WidgetTree->ConstructWidget<UVerticalBox>();
        UOverlaySlot* ContentSlot = Root->AddChildToOverlay(Content);
        ContentSlot->SetHorizontalAlignment(HAlign_Center);
        ContentSlot->SetVerticalAlignment(VAlign_Center);
    }

    if (Content)
    {
        EntryList = WidgetTree->ConstructWidget<UVerticalBox>(UVerticalBox::StaticClass(), TEXT("EntryList"));
        Content->AddChildToVerticalBox(EntryList);
    }
    EnsureCraftingSection();

    return Super::RebuildWidget();
}

void UASInventoryWidget::EnsureCraftingSection()
{
    CraftingList = Cast<UVerticalBox>(GetWidgetFromName(TEXT("CraftingList")));
    if (!CraftingList)
    {
        CraftingList = WidgetTree->ConstructWidget<UVerticalBox>(UVerticalBox::StaticClass(), TEXT("CraftingList"));
        UPanelWidget* Parent = EntryList->GetParent();
        if (UVerticalBox* Content = Cast<UVerticalBox>(Parent))
        {
            Content->InsertChildAt(Content->GetChildIndex(EntryList) + 1, CraftingList);
        }
        else
        {
            UVerticalBox* StackedContent = WidgetTree->ConstructWidget<UVerticalBox>();
            if (Parent)
            {
                const int32 EntryIndex = Parent->GetChildIndex(EntryList);
                UPanelSlot* EntrySlot = EntryList->Slot;
                Parent->RemoveChildAt(EntryIndex);
                Parent->InsertChildAt(EntryIndex, StackedContent, EntrySlot);
            }
            else
            {
                WidgetTree->RootWidget = StackedContent;
            }
            StackedContent->AddChildToVerticalBox(EntryList);
            StackedContent->AddChildToVerticalBox(CraftingList);
        }
    }

    if (!GetWidgetFromName(TEXT("CraftingHeader")))
    {
        UTextBlock* Header = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(), TEXT("CraftingHeader"));
        Header->SetText(NSLOCTEXT("Inventory", "CraftingHeader", "Crafting"));
        CraftingList->InsertChildAt(0, Header);
    }
}

void UASInventoryWidget::NativeConstruct()
{
    SetIsFocusable(true);
    RefreshEntryList();
    RefreshCraftingList();
    Super::NativeConstruct();
}

FReply UASInventoryWidget::NativeOnPreviewKeyDown(const FGeometry& InGeometry, const FKeyEvent& InKeyEvent)
{
    if (InKeyEvent.GetKey() == EKeys::Tab)
    {
        if (!InKeyEvent.IsRepeat())
        {
            RequestClose();
        }
        return FReply::Handled();
    }

    const int32 Index = AASPlayerController::GetNumberKeyIndex(InKeyEvent.GetKey());
    if (Index != INDEX_NONE)
    {
        if (!InKeyEvent.IsRepeat())
        {
            if (AASPlayerController* Controller = GetOwningPlayer<AASPlayerController>())
            {
                Controller->SelectNumberedSlot(Index);
            }
        }
        return FReply::Handled();
    }

    return Super::NativeOnPreviewKeyDown(InGeometry, InKeyEvent);
}

void UASInventoryWidget::SetEntries(const TArray<FASInventoryEntryUI>& Entries)
{
    InventoryEntries = Entries;
    RefreshEntryList();
    EntriesUpdated();
}

void UASInventoryWidget::RefreshEntryList()
{
    if (!EntryList)
    {
        return;
    }

    EntryList->ClearChildren();
    for (const FASInventoryEntryUI& Entry : InventoryEntries)
    {
        UTextBlock* Row = WidgetTree->ConstructWidget<UTextBlock>();
        Row->SetText(FText::Format(NSLOCTEXT("Inventory", "EntryFormat", "{0} x {1}"),
            Entry.DisplayName, FText::AsNumber(Entry.Count)));
        EntryList->AddChildToVerticalBox(Row);
    }
}

void UASInventoryWidget::SetRecipes(const TArray<FASCraftRow>& Recipes)
{
    CraftRows = Recipes;
    RefreshCraftingList();
}

void UASInventoryWidget::RefreshCraftingList()
{
    if (!CraftingList)
    {
        return;
    }

    const UWidget* Header = GetWidgetFromName(TEXT("CraftingHeader"));
    for (int32 Index = CraftingList->GetChildrenCount() - 1; Index >= 0; --Index)
    {
        if (CraftingList->GetChildAt(Index) != Header)
        {
            CraftingList->RemoveChildAt(Index);
        }
    }

    if (CraftRows.IsEmpty())
    {
        UTextBlock* Placeholder = WidgetTree->ConstructWidget<UTextBlock>();
        Placeholder->SetText(NSLOCTEXT("Inventory", "CraftingPlaceholder", "No recipes yet"));
        CraftingList->AddChildToVerticalBox(Placeholder);
        return;
    }

    for (const FASCraftRow& Recipe : CraftRows)
    {
        UTextBlock* Row = WidgetTree->ConstructWidget<UTextBlock>();
        const FText Details = FText::Format(NSLOCTEXT("Inventory", "CraftingRowFormat", "{0}: {1} (Level {2}, {3})"),
            Recipe.DisplayName, Recipe.Ingredients, FText::AsNumber(Recipe.RequiredLevel), Recipe.Station);
        Row->SetText(Recipe.RecipeNumber >= 1 && Recipe.RecipeNumber <= 9
            ? FText::Format(NSLOCTEXT("Inventory", "CraftingNumberedRowFormat", "{0}. {1}"), FText::AsNumber(Recipe.RecipeNumber), Details)
            : Details);
        CraftingList->AddChildToVerticalBox(Row);
    }
}

void UASInventoryWidget::RequestClose()
{
    OnCloseRequested();
    CloseRequested.Broadcast();
}
