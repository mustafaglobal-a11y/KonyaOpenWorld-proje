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
    if (!World) return;
    World->SpawnActor<AKonyaPrototypeWorld>(AKonyaPrototypeWorld::StaticClass(), FVector::ZeroVector, FRotator::ZeroRotator);
    if (APlayerController* PC = World->GetFirstPlayerController())
    {
        if (AKonyaPlayerCharacter* Player = World->SpawnActor<AKonyaPlayerCharacter>(
            AKonyaPlayerCharacter::StaticClass(), FVector(0.0, -700.0, 180.0), FRotator::ZeroRotator))
        {
            PC->Possess(Player);
        }
    }
}
