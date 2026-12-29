#pragma once
#include "CoreMinimal.h"
#include "GameFramework/HUD.h"
#include "KonyaHUD.generated.h"

UCLASS()
class KONYAOPENWORLD_API AKonyaHUD : public AHUD
{
    GENERATED_BODY()
public:
    virtual void DrawHUD() override;
};