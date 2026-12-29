#include "KonyaOpenWorldGameMode.h"
#include "KonyaPlayerCharacter.h"

AKonyaOpenWorldGameMode::AKonyaOpenWorldGameMode()
{
    DefaultPawnClass = AKonyaPlayerCharacter::StaticClass();
}
