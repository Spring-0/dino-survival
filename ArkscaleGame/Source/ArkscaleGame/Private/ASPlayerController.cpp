#include "ASPlayerController.h"

#include "Camera/PlayerCameraManager.h"
#include "Engine/World.h"
#include "GameFramework/GameModeBase.h"
#include "GameFramework/Pawn.h"

AASPlayerController::AASPlayerController()
{
    bShowMouseCursor = false;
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
