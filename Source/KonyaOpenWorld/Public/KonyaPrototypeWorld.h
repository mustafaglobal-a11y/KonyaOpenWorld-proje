#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "KonyaPrototypeWorld.generated.h"
class UDirectionalLightComponent;
class UInstancedStaticMeshComponent;
class USceneComponent;
class USkyLightComponent;
/** Configurable procedural city blockout. Landmark areas are placeholders until surveyed data is imported. */
UCLASS()
class KONYAOPENWORLD_API AKonyaPrototypeWorld : public AActor
{
    GENERATED_BODY()
public:
    AKonyaPrototypeWorld();
protected:
    virtual void OnConstruction(const FTransform& Transform) override;
private:
    UPROPERTY(VisibleAnywhere, Category="World") TObjectPtr<USceneComponent> SceneRoot;
    UPROPERTY(VisibleAnywhere, Category="World") TObjectPtr<UDirectionalLightComponent> SunLight;
    UPROPERTY(VisibleAnywhere, Category="World") TObjectPtr<USkyLightComponent> SkyLight;
    UPROPERTY(VisibleAnywhere, Category="World") TObjectPtr<UInstancedStaticMeshComponent> Ground;
    UPROPERTY(VisibleAnywhere, Category="World") TObjectPtr<UInstancedStaticMeshComponent> Roads;
    UPROPERTY(VisibleAnywhere, Category="World") TObjectPtr<UInstancedStaticMeshComponent> Buildings;
    UPROPERTY(VisibleAnywhere, Category="World") TObjectPtr<UInstancedStaticMeshComponent> Windows;
    UPROPERTY(VisibleAnywhere, Category="World") TObjectPtr<UInstancedStaticMeshComponent> Parks;
    UPROPERTY(VisibleAnywhere, Category="World") TObjectPtr<UInstancedStaticMeshComponent> Plazas;
    UPROPERTY(VisibleAnywhere, Category="World") TObjectPtr<UInstancedStaticMeshComponent> RoadDetails;
    UPROPERTY(VisibleAnywhere, Category="World") TObjectPtr<UInstancedStaticMeshComponent> TreeCanopies;
    UPROPERTY(VisibleAnywhere, Category="World") TObjectPtr<UInstancedStaticMeshComponent> StreetProps;
    void AddBox(UInstancedStaticMeshComponent* Component, const FVector& Location, const FVector& Size);
    void BuildPrototypeCity();
};