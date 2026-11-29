#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "ASPlayerController.generated.h"

UCLASS()
class ARKSCALEGAME_API AASPlayerController : public APlayerController
{
    GENERATED_BODY()

public:
    AASPlayerController();

protected:
    virtual void SpawnPlayerCameraManager() override;
};
