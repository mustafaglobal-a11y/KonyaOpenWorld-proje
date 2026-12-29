#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "KonyaOpenWorldGameMode.generated.h"

UCLASS()
class KONYAOPENWORLD_API AKonyaOpenWorldGameMode : public AGameModeBase
{
    GENERATED_BODY()

public:
    AKonyaOpenWorldGameMode();

protected:
    virtual void BeginPlay() override;
};
