#include "KonyaPrototypeWorld.h"
#include "Components/DirectionalLightComponent.h"
#include "Components/InstancedStaticMeshComponent.h"
#include "Components/SceneComponent.h"
#include "Components/SkyLightComponent.h"
#include "Engine/StaticMesh.h"
#include "UObject/ConstructorHelpers.h"

AKonyaPrototypeWorld::AKonyaPrototypeWorld()
{
    PrimaryActorTick.bCanEverTick = false;
    SceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("SceneRoot"));
    SetRootComponent(SceneRoot);

    SunLight = CreateDefaultSubobject<UDirectionalLightComponent>(TEXT("SunLight"));
    SunLight->SetupAttachment(SceneRoot);
    SunLight->SetRelativeRotation(FRotator(-48.0f, -35.0f, 0.0f));
    SunLight->SetIntensity(8.0f);
    SunLight->SetMobility(EComponentMobility::Movable);

    SkyLight = CreateDefaultSubobject<USkyLightComponent>(TEXT("SkyLight"));
    SkyLight->SetupAttachment(SceneRoot);
    SkyLight->SetIntensity(1.0f);
    SkyLight->SetMobility(EComponentMobility::Movable);

    Ground = CreateDefaultSubobject<UInstancedStaticMeshComponent>(TEXT("Ground")); Ground->SetupAttachment(SceneRoot);
    Roads = CreateDefaultSubobject<UInstancedStaticMeshComponent>(TEXT("Roads")); Roads->SetupAttachment(SceneRoot);
    Buildings = CreateDefaultSubobject<UInstancedStaticMeshComponent>(TEXT("Buildings")); Buildings->SetupAttachment(SceneRoot);
    Parks = CreateDefaultSubobject<UInstancedStaticMeshComponent>(TEXT("Parks")); Parks->SetupAttachment(SceneRoot);
    Plazas = CreateDefaultSubobject<UInstancedStaticMeshComponent>(TEXT("Plazas")); Plazas->SetupAttachment(SceneRoot);

    static ConstructorHelpers::FObjectFinder<UStaticMesh> Cube(TEXT("/Engine/BasicShapes/Cube.Cube"));
    if (Cube.Succeeded())
    {
        Ground->SetStaticMesh(Cube.Object); Roads->SetStaticMesh(Cube.Object);
        Buildings->SetStaticMesh(Cube.Object); Parks->SetStaticMesh(Cube.Object);
        Plazas->SetStaticMesh(Cube.Object);
    }
    Ground->SetCollisionProfileName(TEXT("BlockAll")); Roads->SetCollisionProfileName(TEXT("BlockAll"));
    Buildings->SetCollisionProfileName(TEXT("BlockAll")); Parks->SetCollisionProfileName(TEXT("BlockAll"));
    Plazas->SetCollisionProfileName(TEXT("BlockAll"));
}
void AKonyaPrototypeWorld::OnConstruction(const FTransform& Transform)
{
    Super::OnConstruction(Transform);
    BuildPrototypeCity();
}
void AKonyaPrototypeWorld::AddBox(UInstancedStaticMeshComponent* C, const FVector& L, const FVector& S)
{
    if (C && C->GetStaticMesh()) C->AddInstance(FTransform(FRotator::ZeroRotator, L, S / 100.0));
}
void AKonyaPrototypeWorld::BuildPrototypeCity()
{
    Ground->ClearInstances(); Roads->ClearInstances(); Buildings->ClearInstances();
    Parks->ClearInstances(); Plazas->ClearInstances();
    AddBox(Ground, FVector(0,0,-100), FVector(22000,22000,100));
    for (int32 I=-4; I<=4; ++I)
    {
        const float O=I*2400.0f;
        AddBox(Roads,FVector(O,0,-35),FVector(900,21000,30));
        AddBox(Roads,FVector(0,O,-35),FVector(21000,900,30));
    }
    for (int32 X=-3; X<=3; X+=2) for (int32 Y=-3; Y<=3; Y+=2)
        AddBox(Parks,FVector(X*2400.0f+1200,Y*2400.0f+1200,-12),FVector(650,650,24));
    AddBox(Plazas,FVector(-1200,1200,2),FVector(1500,1250,24));
    AddBox(Plazas,FVector(3600,-1200,2),FVector(1350,1100,24));
    for (int32 BX=-4; BX<4; ++BX) for (int32 BY=-4; BY<4; ++BY)
    {
        const float CX=BX*2400.0f+1200, CY=BY*2400.0f+1200;
        for (int32 N=0; N<5; ++N)
        {
            const int32 Col=N%3, Row=N/3;
            const float H=420.0f+((BX*7+BY*11+N*97+1000)%6)*150.0f;
            AddBox(Buildings,FVector(CX-560+Col*520,CY-360+Row*700,H*0.5f-10),
                FVector(360+((BX+BY+N+24)%3)*70,380+((BX*2+BY+N+32)%3)*60,H));
        }
    }
}
