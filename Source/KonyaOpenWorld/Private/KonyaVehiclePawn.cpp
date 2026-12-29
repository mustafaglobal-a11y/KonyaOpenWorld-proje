#include "KonyaVehiclePawn.h"
#include "KonyaPlayerCharacter.h"
#include "Camera/CameraComponent.h"
#include "Components/StaticMeshComponent.h"
#include "GameFramework/FloatingPawnMovement.h"
#include "GameFramework/PlayerController.h"
#include "GameFramework/SpringArmComponent.h"
#include "Engine/World.h"
#include "Engine/StaticMesh.h"
#include "UObject/ConstructorHelpers.h"

AKonyaVehiclePawn::AKonyaVehiclePawn()
{
    PrimaryActorTick.bCanEverTick = false;
    VehicleBody = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("VehicleBody"));
    SetRootComponent(VehicleBody);
    VehicleBody->SetCollisionProfileName(TEXT("Pawn"));
    VehicleBody->SetSimulatePhysics(false);
    VehicleBody->SetRelativeScale3D(FVector(2.15f, 1.05f, 0.62f));
    static ConstructorHelpers::FObjectFinder<UStaticMesh> Cube(TEXT("/Engine/BasicShapes/Cube.Cube"));
    if (Cube.Succeeded()) VehicleBody->SetStaticMesh(Cube.Object);

    Movement = CreateDefaultSubobject<UFloatingPawnMovement>(TEXT("VehicleMovement"));
    Movement->MaxSpeed = 1850.0f;
    Movement->Acceleration = 900.0f;
    Movement->Deceleration = 1250.0f;
    Movement->TurningBoost = 3.0f;

    CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("VehicleCameraBoom"));
    CameraBoom->SetupAttachment(RootComponent);
    CameraBoom->TargetArmLength = 650.0f;
    CameraBoom->SetRelativeLocation(FVector(0.0f, 0.0f, 130.0f));
    CameraBoom->bUsePawnControlRotation = false;
    FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("VehicleCamera"));
    FollowCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);
    FollowCamera->bUsePawnControlRotation = false;
}

void AKonyaVehiclePawn::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
    Super::SetupPlayerInputComponent(PlayerInputComponent);
    PlayerInputComponent->BindAxis(TEXT("MoveForward"), this, &AKonyaVehiclePawn::Drive);
    PlayerInputComponent->BindAxis(TEXT("MoveRight"), this, &AKonyaVehiclePawn::Steer);
    PlayerInputComponent->BindAction(TEXT("Interact"), IE_Pressed, this, &AKonyaVehiclePawn::ExitVehicle);
}
void AKonyaVehiclePawn::Drive(float Value)
{
    if (!FMath::IsNearlyZero(Value)) AddMovementInput(GetActorForwardVector(), Value);
}
void AKonyaVehiclePawn::Steer(float Value)
{
    if (FMath::IsNearlyZero(Value)) return;
    const float SpeedFactor = FMath::Clamp(Movement->Velocity.Size() / 900.0f, 0.2f, 1.0f);
    AddActorLocalRotation(FRotator(0.0f, Value * 68.0f * GetWorld()->GetDeltaSeconds() * SpeedFactor, 0.0f));
}
void AKonyaVehiclePawn::ExitVehicle()
{
    APlayerController* PC = Cast<APlayerController>(GetController());
    if (!PC || !GetWorld()) return;
    const FVector ExitLocation = GetActorLocation() - GetActorForwardVector() * 260.0f + FVector(0.0f, 0.0f, 120.0f);
    FActorSpawnParameters Params;
    Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;
    if (AKonyaPlayerCharacter* Character = GetWorld()->SpawnActor<AKonyaPlayerCharacter>(
        AKonyaPlayerCharacter::StaticClass(), ExitLocation, GetActorRotation(), Params))
    {
        PC->Possess(Character);
    }
}