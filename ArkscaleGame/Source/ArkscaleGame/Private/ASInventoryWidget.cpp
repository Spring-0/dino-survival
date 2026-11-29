#include "ASInventoryWidget.h"

#include "Blueprint/WidgetTree.h"
#include "Components/Border.h"
#include "Components/CanvasPanel.h"
#include "Components/CanvasPanelSlot.h"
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
    else if (WidgetTree && !GetWidgetFromName(TEXT("EntryList")))
    {
        UOverlay* Root = WidgetTree->ConstructWidget<UOverlay>();
        UOverlaySlot* DesignerSlot = Root->AddChildToOverlay(WidgetTree->RootWidget);
        DesignerSlot->SetHorizontalAlignment(HAlign_Fill);
        DesignerSlot->SetVerticalAlignment(VAlign_Fill);
        WidgetTree->RootWidget = Root;
    }

    return Super::RebuildWidget();
}

void UASInventoryWidget::NativeConstruct()
{
    SetIsFocusable(true);
    EntryList = Cast<UVerticalBox>(GetWidgetFromName(TEXT("EntryList")));
    if (!EntryList && WidgetTree)
    {
        if (!WidgetTree->RootWidget)
        {
            WidgetTree->RootWidget = WidgetTree->ConstructWidget<UCanvasPanel>();
        }

        UVerticalBox* List = WidgetTree->ConstructWidget<UVerticalBox>(UVerticalBox::StaticClass(), TEXT("EntryList"));
        if (UOverlay* Root = Cast<UOverlay>(WidgetTree->RootWidget))
        {
            UOverlaySlot* ListSlot = Root->AddChildToOverlay(List);
            ListSlot->SetHorizontalAlignment(HAlign_Center);
            ListSlot->SetVerticalAlignment(VAlign_Center);
        }
        else if (UCanvasPanel* Canvas = Cast<UCanvasPanel>(WidgetTree->RootWidget))
        {
            UCanvasPanelSlot* ListSlot = Canvas->AddChildToCanvas(List);
            ListSlot->SetAnchors(FAnchors(0.5f));
            ListSlot->SetAlignment(FVector2D(0.5f, 0.5f));
            ListSlot->SetAutoSize(true);
        }
        EntryList = List;
    }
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
