// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "EnemySpawner.generated.h"

UCLASS()
class AMONGNONE_API AEnemySpawner : public AActor
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	AEnemySpawner();
	
	UFUNCTION(BlueprintCallable, Category="Spawning")
	bool FindSpawnPointOutOfView(float Radius, float MinDistance, int32 MaxAttempts, FVector& OutLocation);

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Spawning")
	float ViewDotThreshold = 0.5f;

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;
};
