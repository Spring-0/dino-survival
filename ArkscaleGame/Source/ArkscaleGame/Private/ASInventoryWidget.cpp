#include "ASInventoryWidget.h"

void UASInventoryWidget::NativeConstruct()
{
    Super::NativeConstruct();
    SetIsFocusable(true);
}

void UASInventoryWidget::SetEntries(const TArray<FASInventoryEntryUI>& Entries)
{
    InventoryEntries = Entries;
    EntriesUpdated();
}

void UASInventoryWidget::RequestClose()
{
    OnCloseRequested();
}
