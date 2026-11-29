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
    virtual void Tick(float DeltaSeconds) override;
    virtual void SpawnPlayerCameraManager() override;

private:
    UPROPERTY(EditDefaultsOnly, Category = "Respawn")
    float RespawnZThreshold = -1000.0f;

    float LastRespawnAttemptTime = -2.0f;
};
