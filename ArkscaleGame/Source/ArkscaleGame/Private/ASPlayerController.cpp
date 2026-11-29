#include "ASPlayerController.h"

#include "ASCharacter.h"
#include "ASInventoryComponent.h"
#include "ASInventoryWidget.h"
#include "ASItemDefinition.h"
#include "Camera/PlayerCameraManager.h"
#include "Engine/World.h"
#include "GameFramework/GameModeBase.h"
#include "GameFramework/Pawn.h"

AASPlayerController::AASPlayerController()
{
    bShowMouseCursor = false;
    InventoryWidgetClass = UASInventoryWidget::StaticClass();
}

void AASPlayerController::ToggleInventory()
{
    if (!IsLocalController())
    {
        return;
    }

    if (InventoryWidget && InventoryWidget->IsInViewport())
    {
        InventoryWidget->RequestClose();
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

    TArray<FASInventoryEntryUI> Entries;
    const AASCharacter* PossessedCharacter = Cast<AASCharacter>(GetPawn());
    const UASInventoryComponent* Inventory = PossessedCharacter ? PossessedCharacter->GetInventoryComponent() : nullptr;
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

    InventoryWidget->AddToViewport();
    FInputModeGameAndUI InputMode;
    InputMode.SetWidgetToFocus(InventoryWidget->TakeWidget());
    InputMode.SetHideCursorDuringCapture(false);
    bShowMouseCursor = true;
    SetInputMode(InputMode);
    InventoryWidget->SetEntries(Entries);
}

void AASPlayerController::CloseInventory()
{
    InventoryWidget->RemoveFromParent();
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
