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
    SunLight->SetIntensity(100000.0f);
    SunLight->SetMobility(EComponentMobility::Movable);
    SkyLight = CreateDefaultSubobject<USkyLightComponent>(TEXT("SkyLight"));
    SkyLight->SetupAttachment(SceneRoot);
    SkyLight->SetIntensity(1.0f);
    SkyLight->SetMobility(EComponentMobility::Movable);
    auto MakeInstances = [this](const TCHAR* Name) {
        UInstancedStaticMeshComponent* C = CreateDefaultSubobject<UInstancedStaticMeshComponent>(Name);
        C->SetupAttachment(SceneRoot);
        C->SetCollisionProfileName(TEXT("BlockAll"));
        return C;
    };
    Ground = MakeInstances(TEXT("Ground"));
    Roads = MakeInstances(TEXT("Roads"));
    Buildings = MakeInstances(TEXT("Buildings"));
    Windows = MakeInstances(TEXT("Windows"));
    Parks = MakeInstances(TEXT("Parks"));
    Plazas = MakeInstances(TEXT("Plazas"));
    RoadDetails = MakeInstances(TEXT("RoadDetails"));
    TreeCanopies = MakeInstances(TEXT("TreeCanopies"));
    StreetProps = MakeInstances(TEXT("StreetProps"));
    Windows->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    static ConstructorHelpers::FObjectFinder<UStaticMesh> Cube(TEXT("/Engine/BasicShapes/Cube.Cube"));
    if (Cube.Succeeded())
    {
        Ground->SetStaticMesh(Cube.Object); Roads->SetStaticMesh(Cube.Object);
        Buildings->SetStaticMesh(Cube.Object); Windows->SetStaticMesh(Cube.Object);
        Parks->SetStaticMesh(Cube.Object); Plazas->SetStaticMesh(Cube.Object);
        RoadDetails->SetStaticMesh(Cube.Object); TreeCanopies->SetStaticMesh(Cube.Object);
        StreetProps->SetStaticMesh(Cube.Object);
    }
}
void AKonyaPrototypeWorld::OnConstruction(const FTransform& Transform)
{
    Super::OnConstruction(Transform);
    BuildPrototypeCity();
}
void AKonyaPrototypeWorld::AddBox(UInstancedStaticMeshComponent* C, const FVector& L, const FVector& S)
{
    if (C && C->GetStaticMesh()) C->AddInstance(FTransform(FRotator::ZeroRotator, L, S / 100.0f));
}
void AKonyaPrototypeWorld::BuildPrototypeCity()
{
    Ground->ClearInstances(); Roads->ClearInstances(); Buildings->ClearInstances();
    Windows->ClearInstances(); Parks->ClearInstances(); Plazas->ClearInstances();
    RoadDetails->ClearInstances(); TreeCanopies->ClearInstances(); StreetProps->ClearInstances();
    AddBox(Ground, FVector(0,0,-100), FVector(34000,34000,100));
    constexpr float Spacing = 3000.0f;
    for (int32 I=-5; I<=5; ++I)
    {
        const float O=I*Spacing;
        AddBox(Roads,FVector(O,0,-38),FVector(1050,32000,24));
        AddBox(Roads,FVector(0,O,-38),FVector(32000,1050,24));
        AddBox(RoadDetails,FVector(O-650,0,-18),FVector(130,32000,18));
        AddBox(RoadDetails,FVector(O+650,0,-18),FVector(130,32000,18));
        AddBox(RoadDetails,FVector(0,O-650,-18),FVector(32000,130,18));
        AddBox(RoadDetails,FVector(0,O+650,-18),FVector(32000,130,18));
        for (int32 Mark=-30; Mark<=30; ++Mark)
        {
            const float Along=Mark*500.0f;
            AddBox(RoadDetails,FVector(O,Along,-23),FVector(35,220,5));
            AddBox(RoadDetails,FVector(Along,O,-23),FVector(220,35,5));
        }
    }
    for (int32 X=-4; X<=4; ++X)
    for (int32 Y=-4; Y<=4; ++Y)
    {
        const float CX=X*Spacing+Spacing*0.5f;
        const float CY=Y*Spacing+Spacing*0.5f;
        const bool bPark=((X*3+Y*5+100)%7)==0;
        if (bPark)
        {
            AddBox(Parks,FVector(CX,CY,-4),FVector(1450,1450,28));
            for (int32 T=0; T<5; ++T)
            {
                const float TX=CX+FMath::FRandRange(-560.0f,560.0f);
                const float TY=CY+FMath::FRandRange(-560.0f,560.0f);
                AddBox(StreetProps,FVector(TX,TY,95),FVector(34,34,190));
                AddBox(TreeCanopies,FVector(TX,TY,260),FVector(230,230,280));
            }
            continue;
        }
        for (int32 N=0; N<4; ++N)
        {
            const int32 Col=N%2, Row=N/2;
            const float H=FMath::FRandRange(520.0f,1450.0f);
            const float BX=CX+(Col==0?-570.0f:570.0f);
            const float BY=CY+(Row==0?-570.0f:570.0f);
            AddBox(Buildings,FVector(BX,BY,H*0.5f-20.0f),FVector(760.0f,760.0f,H));
            const int32 Floors=FMath::Max(2, FMath::FloorToInt(H/260.0f));
            for (int32 Floor=0; Floor<Floors; ++Floor)
            for (int32 Win=0; Win<3; ++Win)
            {
                const float Z=110.0f+Floor*220.0f;
                const float WX=BX-250.0f+Win*250.0f;
                AddBox(Windows,FVector(WX,BY-386.0f,Z),FVector(105,18,95));
                AddBox(Windows,FVector(WX,BY+386.0f,Z),FVector(105,18,95));
            }
        }
    }
    // Named landmark zones are intentional placeholders, not surveyed models.
    AddBox(Plazas,FVector(-1500.0f,1500.0f,8.0f),FVector(1800.0f,1800.0f,32.0f)); // Mevlana target zone
    AddBox(Plazas,FVector(4500.0f,-1500.0f,8.0f),FVector(2200.0f,1700.0f,32.0f)); // Alaaddin target zone
    for (int32 I=-9; I<=9; ++I)
    {
        const float P=I*1700.0f;
        AddBox(StreetProps,FVector(P,760.0f,190.0f),FVector(24.0f,24.0f,380.0f));
        AddBox(StreetProps,FVector(P,-760.0f,190.0f),FVector(24.0f,24.0f,380.0f));
        AddBox(TreeCanopies,FVector(P,760.0f,430.0f),FVector(155.0f,155.0f,190.0f));
        AddBox(TreeCanopies,FVector(P,-760.0f,430.0f),FVector(155.0f,155.0f,190.0f));
    }
}