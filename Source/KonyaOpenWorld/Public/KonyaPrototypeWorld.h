#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "KonyaPrototypeWorld.generated.h"

class UInstancedStaticMeshComponent;
class USceneComponent;

/**
 * Runtime-generated greybox city used to make the project immediately testable.
 * Geometry is a gameplay prototype, not surveyed Konya building/road data.
 */
UCLASS()
class KONYAOPENWORLD_API AKonyaPrototypeWorld : public AActor
{
    GENERATED_BODY()

public:
    AKonyaPrototypeWorld();

protected:
    virtual void OnConstruction(const FTransform& Transform) override;

private:
    UPROPERTY(VisibleAnywhere, Category="World")
    TObjectPtr<USceneComponent> SceneRoot;

    UPROPERTY(VisibleAnywhere, Category="World")
    TObjectPtr<UInstancedStaticMeshComponent> Ground;

    UPROPERTY(VisibleAnywhere, Category="World")
    TObjectPtr<UInstancedStaticMeshComponent> Roads;

    UPROPERTY(VisibleAnywhere, Category="World")
    TObjectPtr<UInstancedStaticMeshComponent> Buildings;

    UPROPERTY(VisibleAnywhere, Category="World")
    TObjectPtr<UInstancedStaticMeshComponent> Parks;

    UPROPERTY(VisibleAnywhere, Category="World")
    TObjectPtr<UInstancedStaticMeshComponent> Plazas;

    void AddBox(UInstancedStaticMeshComponent* Component, const FVector& Location, const FVector& Size);
    void BuildPrototypeCity();
};
