#include "ASInventoryWidget.h"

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
    if (WidgetTree && !WidgetTree->RootWidget)
    {
        UOverlay* Root = WidgetTree->ConstructWidget<UOverlay>();
        WidgetTree->RootWidget = Root;

        UBorder* Panel = WidgetTree->ConstructWidget<UBorder>();
        Panel->SetPadding(FMargin(16.0f));
        Panel->SetBrushColor(FLinearColor(0.025f, 0.035f, 0.04f, 0.95f));
        UOverlaySlot* PanelSlot = Root->AddChildToOverlay(Panel);
        PanelSlot->SetHorizontalAlignment(HAlign_Center);
        PanelSlot->SetVerticalAlignment(VAlign_Center);

        UVerticalBox* Content = WidgetTree->ConstructWidget<UVerticalBox>();
        Panel->SetContent(Content);
        UTextBlock* Title = WidgetTree->ConstructWidget<UTextBlock>();
        Title->SetText(NSLOCTEXT("Inventory", "PanelTitle", "Inventory (Tab to close)"));
        Content->AddChildToVerticalBox(Title);
        Content->AddChildToVerticalBox(WidgetTree->ConstructWidget<UVerticalBox>(UVerticalBox::StaticClass(), TEXT("EntryList")));
    }

    return Super::RebuildWidget();
}

void UASInventoryWidget::NativeConstruct()
{
    SetIsFocusable(true);
    EntryList = Cast<UVerticalBox>(GetWidgetFromName(TEXT("EntryList")));
    RefreshEntryList();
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

void UASInventoryWidget::RequestClose()
{
    OnCloseRequested();
    CloseRequested.Broadcast();
}
