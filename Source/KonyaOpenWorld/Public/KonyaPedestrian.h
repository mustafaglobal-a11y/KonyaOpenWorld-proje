#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "KonyaPedestrian.generated.h"

UCLASS()
class KONYAOPENWORLD_API AKonyaPedestrian : public ACharacter
{
    GENERATED_BODY()
public:
    AKonyaPedestrian();
    virtual void BeginPlay() override;
    virtual void Tick(float DeltaSeconds) override;
private:
    FVector WanderTarget;
    float RetargetTimer = 0.0f;
    void ChooseTarget();
};