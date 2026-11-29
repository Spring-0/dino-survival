#pragma once

#include "CoreMinimal.h"
#include "CommonUserWidget.h"
#include "ASInventoryWidget.generated.h"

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

UCLASS(Abstract, Blueprintable)
class ARKSCALEGAME_API UASInventoryWidget : public UCommonUserWidget
{
    GENERATED_BODY()

public:
    UFUNCTION(BlueprintCallable, Category = "Inventory")
    void SetEntries(const TArray<FASInventoryEntryUI>& Entries);

    UFUNCTION(BlueprintCallable, Category = "Inventory")
    void RequestClose();

protected:
    virtual void NativeConstruct() override;

    UPROPERTY(BlueprintReadOnly, Category = "Inventory")
    TArray<FASInventoryEntryUI> InventoryEntries;

    UFUNCTION(BlueprintImplementableEvent, Category = "Inventory")
    void EntriesUpdated();

    UFUNCTION(BlueprintImplementableEvent, Category = "Inventory")
    void OnCloseRequested();
};
