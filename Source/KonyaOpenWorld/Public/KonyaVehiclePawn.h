#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "KonyaVehiclePawn.generated.h"

class UCameraComponent;
class UFloatingPawnMovement;
class USpringArmComponent;
class UStaticMeshComponent;

UCLASS()
class KONYAOPENWORLD_API AKonyaVehiclePawn : public APawn
{
    GENERATED_BODY()
public:
    AKonyaVehiclePawn();
protected:
    virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;
private:
    UPROPERTY(VisibleAnywhere, Category="Vehicle") TObjectPtr<UStaticMeshComponent> VehicleBody;
    UPROPERTY(VisibleAnywhere, Category="Vehicle") TObjectPtr<UFloatingPawnMovement> Movement;
    UPROPERTY(VisibleAnywhere, Category="Camera") TObjectPtr<USpringArmComponent> CameraBoom;
    UPROPERTY(VisibleAnywhere, Category="Camera") TObjectPtr<UCameraComponent> FollowCamera;
    void Drive(float Value);
    void Steer(float Value);
    void ExitVehicle();
};