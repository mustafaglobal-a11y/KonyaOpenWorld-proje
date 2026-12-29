#include "KonyaPedestrian.h"
#include "Components/CapsuleComponent.h"
#include "Components/StaticMeshComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Engine/StaticMesh.h"
#include "UObject/ConstructorHelpers.h"

AKonyaPedestrian::AKonyaPedestrian()
{
    PrimaryActorTick.bCanEverTick = true;
    GetCharacterMovement()->MaxWalkSpeed = 185.0f;
    GetCharacterMovement()->bOrientRotationToMovement = true;
    GetCharacterMovement()->RotationRate = FRotator(0.0f, 360.0f, 0.0f);
    GetCapsuleComponent()->SetCapsuleRadius(34.0f);
    GetCapsuleComponent()->SetCapsuleHalfHeight(92.0f);
    UStaticMeshComponent* Body = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("PedestrianBody"));
    Body->SetupAttachment(RootComponent);
    Body->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    Body->SetRelativeLocation(FVector(0.0f, 0.0f, -10.0f));
    Body->SetRelativeScale3D(FVector(0.38f, 0.30f, 0.90f));
    UStaticMeshComponent* Head = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("PedestrianHead"));
    Head->SetupAttachment(RootComponent);
    Head->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    Head->SetRelativeLocation(FVector(0.0f, 0.0f, 65.0f));
    Head->SetRelativeScale3D(FVector(0.30f));
    static ConstructorHelpers::FObjectFinder<UStaticMesh> Cube(TEXT("/Engine/BasicShapes/Cube.Cube"));
    if (Cube.Succeeded()) { Body->SetStaticMesh(Cube.Object); Head->SetStaticMesh(Cube.Object); }
}
void AKonyaPedestrian::BeginPlay()
{
    Super::BeginPlay();
    ChooseTarget();
}
void AKonyaPedestrian::ChooseTarget()
{
    const FVector Origin = GetActorLocation();
    WanderTarget = Origin + FVector(FMath::FRandRange(-900.0f, 900.0f), FMath::FRandRange(-900.0f, 900.0f), 0.0f);
    WanderTarget.Z = Origin.Z;
    RetargetTimer = FMath::FRandRange(5.0f, 11.0f);
}
void AKonyaPedestrian::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    RetargetTimer -= DeltaSeconds;
    if (RetargetTimer <= 0.0f || FVector::Dist2D(GetActorLocation(), WanderTarget) < 100.0f) ChooseTarget();
    AddMovementInput((WanderTarget - GetActorLocation()).GetSafeNormal2D(), 0.45f);
}