#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "CannonShotEffect.generated.h"

class UMaterialInterface;
class UMaterialInstanceDynamic;
class UPointLightComponent;
class UStaticMesh;
class UStaticMeshComponent;

UCLASS(NotBlueprintable, NotPlaceable)
class AMONGNONE_API ACannonShotEffect : public AActor
{
	GENERATED_BODY()

public:
	ACannonShotEffect();
	void PlayShot(const FVector& EndPoint, const FVector& SurfaceNormal);
	virtual void Tick(float DeltaSeconds) override;

private:
	UStaticMeshComponent* CreateGlowMesh(FName Name, UStaticMesh* Mesh, UMaterialInterface* Material);
	void UpdateEffects();

	UPROPERTY()
	TObjectPtr<UStaticMeshComponent> MuzzleFlash;

	UPROPERTY()
	TObjectPtr<UPointLightComponent> MuzzleLight;

	UPROPERTY()
	TObjectPtr<UStaticMeshComponent> BoltCore;

	UPROPERTY()
	TObjectPtr<UStaticMeshComponent> BoltHalo;

	UPROPERTY()
	TObjectPtr<UStaticMeshComponent> ImpactFlash;

	UPROPERTY()
	TArray<TObjectPtr<UStaticMeshComponent>> ImpactSparks;

	// Each component retains its dynamic material for the effect's lifetime.
	UMaterialInstanceDynamic* MuzzleGlow = nullptr;
	UMaterialInstanceDynamic* CoreGlow = nullptr;
	UMaterialInstanceDynamic* HaloGlow = nullptr;
	UMaterialInstanceDynamic* ImpactGlow = nullptr;
	UMaterialInstanceDynamic* SparkGlow = nullptr;

	FVector ImpactNormal = FVector::ZeroVector;
	FVector SparkDirections[4];
	double Distance = 0.0;
	float TravelTime = 0.0f;
	float Age = 0.0f;
};
