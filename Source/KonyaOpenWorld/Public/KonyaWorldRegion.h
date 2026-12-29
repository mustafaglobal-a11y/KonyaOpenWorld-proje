#pragma once

#include "CoreMinimal.h"
#include "Engine/DeveloperSettings.h"
#include "KonyaWorldRegion.generated.h"

/**
 * Lightweight metadata for a streamed geographic region.
 * Coordinates are intentionally stored as doubles in source units;
 * conversion to Unreal centimetres belongs in a dedicated adapter.
 */
USTRUCT(BlueprintType)
struct FKonyaWorldRegion
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Region")
    FName RegionId = NAME_None;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Region")
    FString DisplayName;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Region")
    double MinEast = 0.0;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Region")
    double MinNorth = 0.0;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Region")
    double MaxEast = 0.0;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Region")
    double MaxNorth = 0.0;
};
