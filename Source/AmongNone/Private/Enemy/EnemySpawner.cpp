// Fill out your copyright notice in the Description page of Project Settings.


#include "Enemy/EnemySpawner.h"

#include "NavigationSystem.h"
#include "Kismet/GameplayStatics.h"


// Sets default values
AEnemySpawner::AEnemySpawner()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
}

// Called when the game starts or when spawned
void AEnemySpawner::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void AEnemySpawner::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

bool AEnemySpawner::FindSpawnPointOutOfView(float Radius, float MinDistance, int32 MaxAttempts, FVector& OutLocation)
{
	UNavigationSystemV1* NavSys = FNavigationSystem::GetCurrent<UNavigationSystemV1>(GetWorld());
	APlayerCameraManager* Cam = UGameplayStatics::GetPlayerCameraManager(this, 0);
	APawn* Pawn = UGameplayStatics::GetPlayerPawn(this, 0);
	if (!NavSys || !Cam || !Pawn) return false;

	const FVector CamLoc = Cam->GetCameraLocation();
	const FVector CamFwd = Cam->GetCameraRotation().Vector();
	const FVector Origin = Pawn->GetActorLocation();

	for (int32 i = 0; i < MaxAttempts; ++i)
	{
		FNavLocation Result;
		if (!NavSys->GetRandomReachablePointInRadius(Origin, Radius, Result))
			continue;

		const FVector Dir = (Result.Location - CamLoc).GetSafeNormal();
		const bool bOutOfView = FVector::DotProduct(CamFwd, Dir) < ViewDotThreshold;
		const bool bFarEnough = FVector::DistSquared(Result.Location, Origin) > FMath::Square(MinDistance);

		if (bOutOfView && bFarEnough)
		{
			OutLocation = Result.Location;
			return true;
		}
	}
	return false;
}
