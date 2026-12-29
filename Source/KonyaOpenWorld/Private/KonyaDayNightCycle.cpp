#include "KonyaDayNightCycle.h"
#include "Components/DirectionalLightComponent.h"
#include "Components/SkyLightComponent.h"

AKonyaDayNightCycle::AKonyaDayNightCycle()
{
    PrimaryActorTick.bCanEverTick = true;
    Sun = CreateDefaultSubobject<UDirectionalLightComponent>(TEXT("Sun"));
    SetRootComponent(Sun);
    Sun->SetMobility(EComponentMobility::Movable);
    Sun->SetIntensity(100000.0f);
    Sky = CreateDefaultSubobject<USkyLightComponent>(TEXT("Sky"));
    Sky->SetupAttachment(RootComponent);
    Sky->SetMobility(EComponentMobility::Movable);
    Sky->SetIntensity(1.0f);
}
void AKonyaDayNightCycle::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    Elapsed = FMath::Fmod(Elapsed + DeltaSeconds, FullDayDuration);
    const float Phase = Elapsed / FullDayDuration;
    const float SunPitch = Phase * 360.0f - 90.0f;
    Sun->SetWorldRotation(FRotator(SunPitch, -35.0f, 0.0f));
    const float Daylight = FMath::Clamp(FMath::Sin(FMath::DegreesToRadians(SunPitch)), 0.0f, 1.0f);
    Sun->SetIntensity(FMath::Lerp(100.0f, 100000.0f, Daylight));
    Sky->SetIntensity(FMath::Lerp(0.12f, 1.15f, Daylight));
}