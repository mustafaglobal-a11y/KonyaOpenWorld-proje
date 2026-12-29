#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "KonyaDayNightCycle.generated.h"
class UDirectionalLightComponent;
class USkyLightComponent;

UCLASS()
class KONYAOPENWORLD_API AKonyaDayNightCycle : public AActor
{
    GENERATED_BODY()
public:
    AKonyaDayNightCycle();
    virtual void Tick(float DeltaSeconds) override;
private:
    UPROPERTY(VisibleAnywhere) TObjectPtr<UDirectionalLightComponent> Sun;
    UPROPERTY(VisibleAnywhere) TObjectPtr<USkyLightComponent> Sky;
    UPROPERTY(EditAnywhere, Category="Day Night", meta=(ClampMin="60.0")) float FullDayDuration = 1200.0f;
    float Elapsed = 0.0f;
};