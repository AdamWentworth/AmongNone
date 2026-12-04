// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "EnemySpawner.generated.h"

class AEnemyCharacter;

USTRUCT(BlueprintType)
struct FEnemyVariant
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Spawning")
	TSubclassOf<AEnemyCharacter> EnemyClass;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Spawning", meta = (ClampMin = "0"))
	float SpawnWeight = 1.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Spawning", meta = (ClampMin = "0"))
	int32 MaxAlive = 5;
};

UCLASS()
class AMONGNONE_API AEnemySpawner : public AActor
{
	GENERATED_BODY()

public:
	AEnemySpawner();
	
	UFUNCTION(BlueprintCallable, Category = "Spawning")
	bool TrySpawnEnemy();
	
	UFUNCTION(BlueprintCallable, Category="Spawning")
	bool FindSpawnPointOutOfView(float Radius, float MinDistance, int32 MaxAttempts, FVector& OutLocation);
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Spawning")
	float ViewDotThreshold = 0.5f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Spawning")
	TArray<FEnemyVariant> Variants;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Spawning", meta = (ClampMin = "0"))
	int32 MaxAliveEnemies = 10;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Spawning")
	float SpawnRadius = 3000.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Spawning")
	float MinSpawnDistance = 1500.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Spawning")
	int32 MaxSpawnAttempts = 10;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Spawning|Debug")
	bool bDrawSpawnRadii = true;
	
	virtual bool ShouldTickIfViewportsOnly() const override { return bDrawSpawnRadii; }

protected:
	virtual void BeginPlay() override;

public:
	virtual void Tick(float DeltaTime) override;
	
private:
	TSubclassOf<AEnemyCharacter> PickVariant() const;

	TArray<TWeakObjectPtr<AEnemyCharacter>> AliveEnemies;
	
	void DrawSpawnRadii() const;
};
