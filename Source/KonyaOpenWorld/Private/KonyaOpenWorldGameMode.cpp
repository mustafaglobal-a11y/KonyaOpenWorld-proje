#include "KonyaOpenWorldGameMode.h"

#include "KonyaPlayerCharacter.h"
#include "KonyaPrototypeWorld.h"
#include "Engine/World.h"
#include "GameFramework/PlayerController.h"

AKonyaOpenWorldGameMode::AKonyaOpenWorldGameMode()
{
    DefaultPawnClass = AKonyaPlayerCharacter::StaticClass();
}

void AKonyaOpenWorldGameMode::BeginPlay()
{
    Super::BeginPlay();

    UWorld* World = GetWorld();
    if (!World)
    {
        return;
    }

    // Spawn the procedural greybox so a blank project can be explored immediately.
    World->SpawnActor<AKonyaPrototypeWorld>(
        AKonyaPrototypeWorld::StaticClass(),
        FVector::ZeroVector,
        FRotator::ZeroRotator);

    if (APlayerController* PlayerController = World->GetFirstPlayerController())
    {
        const FVector SpawnLocation(0.0, -700.0, 180.0);
        const FRotator SpawnRotation(0.0, 0.0, 0.0);

        if (AKonyaPlayerCharacter* Player = World->SpawnActor<AKonyaPlayerCharacter>(
            AKonyaPlayerCharacter::StaticClass(),
            SpawnLocation,
            SpawnRotation))
        {
            PlayerController->Possess(Player);
        }
    }
}
