#include "KonyaPlayerCharacter.h"
#include "KonyaVehiclePawn.h"
#include "Camera/CameraComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Engine/World.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/Controller.h"
#include "GameFramework/PlayerController.h"
#include "GameFramework/SpringArmComponent.h"
#include "Kismet/GameplayStatics.h"
#include "UObject/ConstructorHelpers.h"

AKonyaPlayerCharacter::AKonyaPlayerCharacter()
{
    PrimaryActorTick.bCanEverTick = false;
    bUseControllerRotationPitch = false;
    bUseControllerRotationYaw = false;
    bUseControllerRotationRoll = false;
    GetCharacterMovement()->bOrientRotationToMovement = true;
    GetCharacterMovement()->RotationRate = FRotator(0.0f, 540.0f, 0.0f);
    GetCharacterMovement()->JumpZVelocity = 620.0f;
    GetCharacterMovement()->AirControl = 0.25f;
    GetCharacterMovement()->MaxWalkSpeed = 520.0f;
    CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
    CameraBoom->SetupAttachment(RootComponent);
    CameraBoom->TargetArmLength = 360.0f;
    CameraBoom->bUsePawnControlRotation = true;
    FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
    FollowCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);
    FollowCamera->bUsePawnControlRotation = false;
    BodyBlockout = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("BodyBlockout"));
    BodyBlockout->SetupAttachment(RootComponent);
    BodyBlockout->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    BodyBlockout->SetRelativeLocation(FVector(0.0f, 0.0f, -12.0f));
    BodyBlockout->SetRelativeScale3D(FVector(0.48f, 0.32f, 1.25f));
    HeadBlockout = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("HeadBlockout"));
    HeadBlockout->SetupAttachment(RootComponent);
    HeadBlockout->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    HeadBlockout->SetRelativeLocation(FVector(0.0f, 0.0f, 70.0f));
    HeadBlockout->SetRelativeScale3D(FVector(0.42f));
    static ConstructorHelpers::FObjectFinder<UStaticMesh> Cube(TEXT("/Engine/BasicShapes/Cube.Cube"));
    if (Cube.Succeeded()) { BodyBlockout->SetStaticMesh(Cube.Object); HeadBlockout->SetStaticMesh(Cube.Object); }
}
void AKonyaPlayerCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
    Super::SetupPlayerInputComponent(PlayerInputComponent);
    PlayerInputComponent->BindAxis(TEXT("MoveForward"), this, &AKonyaPlayerCharacter::MoveForward);
    PlayerInputComponent->BindAxis(TEXT("MoveRight"), this, &AKonyaPlayerCharacter::MoveRight);
    PlayerInputComponent->BindAxis(TEXT("Turn"), this, &AKonyaPlayerCharacter::Turn);
    PlayerInputComponent->BindAxis(TEXT("LookUp"), this, &AKonyaPlayerCharacter::LookUp);
    PlayerInputComponent->BindAction(TEXT("Jump"), IE_Pressed, this, &ACharacter::Jump);
    PlayerInputComponent->BindAction(TEXT("Jump"), IE_Released, this, &ACharacter::StopJumping);
    PlayerInputComponent->BindAction(TEXT("Interact"), IE_Pressed, this, &AKonyaPlayerCharacter::Interact);
}
void AKonyaPlayerCharacter::MoveForward(float Value)
{
    if (Controller && !FMath::IsNearlyZero(Value))
    {
        const FRotator YawRotation(0.0f, Controller->GetControlRotation().Yaw, 0.0f);
        AddMovementInput(FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X), Value);
    }
}
void AKonyaPlayerCharacter::MoveRight(float Value)
{
    if (Controller && !FMath::IsNearlyZero(Value))
    {
        const FRotator YawRotation(0.0f, Controller->GetControlRotation().Yaw, 0.0f);
        AddMovementInput(FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y), Value);
    }
}
void AKonyaPlayerCharacter::Turn(float Value) { AddControllerYawInput(Value); }
void AKonyaPlayerCharacter::LookUp(float Value) { AddControllerPitchInput(Value); }
void AKonyaPlayerCharacter::Interact()
{
    TArray<AActor*> Vehicles;
    UGameplayStatics::GetAllActorsOfClass(this, AKonyaVehiclePawn::StaticClass(), Vehicles);
    AKonyaVehiclePawn* Nearest = nullptr;
    float BestDistance = 500.0f;
    for (AActor* Actor : Vehicles)
    {
        const float Distance = FVector::Dist(GetActorLocation(), Actor->GetActorLocation());
        if (Distance < BestDistance) { BestDistance = Distance; Nearest = Cast<AKonyaVehiclePawn>(Actor); }
    }
    APlayerController* PC = Cast<APlayerController>(GetController());
    if (PC && Nearest) PC->Possess(Nearest);
}