#include "KonyaPrototypeWorld.h"

#include "Components/InstancedStaticMeshComponent.h"
#include "Components/SceneComponent.h"
#include "Engine/StaticMesh.h"
#include "UObject/ConstructorHelpers.h"

AKonyaPrototypeWorld::AKonyaPrototypeWorld()
{
    PrimaryActorTick.bCanEverTick = false;

    SceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("SceneRoot"));
    SetRootComponent(SceneRoot);

    Ground = CreateDefaultSubobject<UInstancedStaticMeshComponent>(TEXT("Ground"));
    Ground->SetupAttachment(SceneRoot);

    Roads = CreateDefaultSubobject<UInstancedStaticMeshComponent>(TEXT("Roads"));
    Roads->SetupAttachment(SceneRoot);

    Buildings = CreateDefaultSubobject<UInstancedStaticMeshComponent>(TEXT("Buildings"));
    Buildings->SetupAttachment(SceneRoot);

    Parks = CreateDefaultSubobject<UInstancedStaticMeshComponent>(TEXT("Parks"));
    Parks->SetupAttachment(SceneRoot);

    Plazas = CreateDefaultSubobject<UInstancedStaticMeshComponent>(TEXT("Plazas"));
    Plazas->SetupAttachment(SceneRoot);

    static ConstructorHelpers::FObjectFinder<UStaticMesh> CubeMesh(
        TEXT("/Engine/BasicShapes/Cube.Cube"));

    if (CubeMesh.Succeeded())
    {
        Ground->SetStaticMesh(CubeMesh.Object);
        Roads->SetStaticMesh(CubeMesh.Object);
        Buildings->SetStaticMesh(CubeMesh.Object);
        Parks->SetStaticMesh(CubeMesh.Object);
        Plazas->SetStaticMesh(CubeMesh.Object);
    }

    Ground->SetCollisionProfileName(TEXT("BlockAll"));
    Roads->SetCollisionProfileName(TEXT("BlockAll"));
    Buildings->SetCollisionProfileName(TEXT("BlockAll"));
    Parks->SetCollisionProfileName(TEXT("BlockAll"));
    Plazas->SetCollisionProfileName(TEXT("BlockAll"));
}

void AKonyaPrototypeWorld::OnConstruction(const FTransform& Transform)
{
    Super::OnConstruction(Transform);
    BuildPrototypeCity();
}

void AKonyaPrototypeWorld::AddBox(
    UInstancedStaticMeshComponent* Component,
    const FVector& Location,
    const FVector& Size)
{
    if (!Component || !Component->GetStaticMesh())
    {
        return;
    }

    const FVector Scale = Size / 100.0;
    Component->AddInstance(FTransform(FRotator::ZeroRotator, Location, Scale));
}

void AKonyaPrototypeWorld::BuildPrototypeCity()
{
    Ground->ClearInstances();
    Roads->ClearInstances();
    Buildings->ClearInstances();
    Parks->ClearInstances();
    Plazas->ClearInstances();

    // A broad, flat test surface. Replace with licensed elevation data in the GIS phase.
    AddBox(Ground, FVector(0.0, 0.0, -100.0), FVector(22000.0, 22000.0, 100.0));

    // A regular road grid creates a navigable first test area.
    constexpr float HalfExtent = 10500.0f;
    constexpr float RoadWidth = 900.0f;
    for (int32 Index = -4; Index <= 4; ++Index)
    {
        const float Offset = static_cast<float>(Index) * 2400.0f;
        AddBox(Roads, FVector(Offset, 0.0, -35.0), FVector(RoadWidth, HalfExtent * 2.0, 30.0));
        AddBox(Roads, FVector(0.0, Offset, -35.0), FVector(HalfExtent * 2.0, RoadWidth, 30.0));
    }

    // Small green pockets in the blockout; landscaping is intentionally generic.
    for (int32 X = -3; X <= 3; X += 2)
    {
        for (int32 Y = -3; Y <= 3; Y += 2)
        {
            const FVector Center(X * 2400.0f + 1200.0f, Y * 2400.0f + 1200.0f, -12.0f);
            AddBox(Parks, Center, FVector(650.0, 650.0, 24.0));
        }
    }

    // Two larger plaza pads are visual placeholders, not surveyed landmark footprints.
    AddBox(Plazas, FVector(-1200.0, 1200.0, 2.0), FVector(1500.0, 1250.0, 24.0));
    AddBox(Plazas, FVector(3600.0, -1200.0, 2.0), FVector(1350.0, 1100.0, 24.0));

    // Deterministic building blocks: enough collision geometry for walking tests.
    for (int32 BlockX = -4; BlockX < 4; ++BlockX)
    {
        for (int32 BlockY = -4; BlockY < 4; ++BlockY)
        {
            const float BaseX = BlockX * 2400.0f + 1200.0f;
            const float BaseY = BlockY * 2400.0f + 1200.0f;

            for (int32 BuildingIndex = 0; BuildingIndex < 5; ++BuildingIndex)
            {
                const int32 Column = BuildingIndex % 3;
                const int32 Row = BuildingIndex / 3;
                const float Width = 360.0f + ((BlockX + BlockY + BuildingIndex + 24) % 3) * 70.0f;
                const float Depth = 380.0f + ((BlockX * 2 + BlockY + BuildingIndex + 32) % 3) * 60.0f;
                const float Height = 420.0f + ((BlockX * 7 + BlockY * 11 + BuildingIndex * 97 + 1000) % 6) * 150.0f;
                const FVector Location(
                    BaseX - 560.0f + Column * 520.0f,
                    BaseY - 360.0f + Row * 700.0f,
                    Height * 0.5f - 10.0f);
                AddBox(Buildings, Location, FVector(Width, Depth, Height));
            }
        }
    }
}
