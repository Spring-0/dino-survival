#include "ASPlayerController.h"

#include "Camera/PlayerCameraManager.h"

AASPlayerController::AASPlayerController()
{
    bShowMouseCursor = false;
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
