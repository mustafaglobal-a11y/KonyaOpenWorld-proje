#include "KonyaOpenWorldGameMode.h"
#include "KonyaDayNightCycle.h"
#include "KonyaHUD.h"
#include "KonyaPedestrian.h"
#include "KonyaPlayerCharacter.h"
#include "KonyaPrototypeWorld.h"
#include "KonyaVehiclePawn.h"
#include "Engine/World.h"
#include "GameFramework/PlayerController.h"

AKonyaOpenWorldGameMode::AKonyaOpenWorldGameMode()
{
    DefaultPawnClass = AKonyaPlayerCharacter::StaticClass();
    HUDClass = AKonyaHUD::StaticClass();
}
void AKonyaOpenWorldGameMode::BeginPlay()
{
    Super::BeginPlay();
    UWorld* World = GetWorld();
    if (!World) return;
    World->SpawnActor<AKonyaPrototypeWorld>(AKonyaPrototypeWorld::StaticClass(), FVector::ZeroVector, FRotator::ZeroRotator);
    World->SpawnActor<AKonyaDayNightCycle>(AKonyaDayNightCycle::StaticClass(), FVector(0,0,2500), FRotator::ZeroRotator);
    if (APlayerController* PC = World->GetFirstPlayerController())
    {
        PC->bShowMouseCursor = false;
        PC->SetInputMode(FInputModeGameOnly());
        FActorSpawnParameters Params;
        Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;
        if (AKonyaPlayerCharacter* Player = World->SpawnActor<AKonyaPlayerCharacter>(
            AKonyaPlayerCharacter::StaticClass(), FVector(0.0f, -1050.0f, 135.0f), FRotator::ZeroRotator, Params))
            PC->Possess(Player);
    }
    const FVector VehicleSpawns[] = {
        FVector(350,-1050,5), FVector(6500,800,5), FVector(-6200,-800,5),
        FVector(9000,6100,5), FVector(-9000,6100,5), FVector(3000,-9000,5)
    };
    for (const FVector& Location : VehicleSpawns)
        World->SpawnActor<AKonyaVehiclePawn>(AKonyaVehiclePawn::StaticClass(), Location, FRotator(0, FMath::FRandRange(0,360), 0));
    for (int32 I=0; I<24; ++I)
    {
        const float X=FMath::FRandRange(-12500.0f,12500.0f);
        const float Y=(I%2==0 ? 650.0f : -650.0f)+FMath::FRandRange(-90.0f,90.0f);
        FActorSpawnParameters Params;
        Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;
        World->SpawnActor<AKonyaPedestrian>(AKonyaPedestrian::StaticClass(), FVector(X,Y,115.0f), FRotator(0,FMath::FRandRange(0,360),0), Params);
    }
}