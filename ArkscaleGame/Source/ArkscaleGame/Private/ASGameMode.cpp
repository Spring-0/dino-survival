#include "ASGameMode.h"

#include "ASCharacter.h"
#include "ASPlayerController.h"

AASGameMode::AASGameMode()
{
    DefaultPawnClass = AASCharacter::StaticClass();
    PlayerControllerClass = AASPlayerController::StaticClass();
}
