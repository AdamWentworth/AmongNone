// Fill out your copyright notice in the Description page of Project Settings.


#include "Enemy/EnemySpawner.h"
#include "Character/EnemyCharacter.h"
#include "Components/CapsuleComponent.h"
#include "Engine/World.h"
#include "NavigationSystem.h"
#include "Kismet/GameplayStatics.h"
#include "DrawDebugHelpers.h"
#include "GameFramework/PlayerStart.h"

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
	
	if (bDrawSpawnRadii && (!GetWorld()->IsGameWorld() || GAreScreenMessagesEnabled))
	{
		DrawSpawnRadii();
	}
}

void AEnemySpawner::DrawSpawnRadii() const
{
	UWorld* World = GetWorld();
	if (!World)
	{
		return;
	}

	// Player while playing, PlayerStart while editing.
	const AActor* CenterActor = World->IsGameWorld()
		? static_cast<const AActor*>(UGameplayStatics::GetPlayerPawn(this, 0))
		: UGameplayStatics::GetActorOfClass(this, APlayerStart::StaticClass());

	if (!CenterActor)
	{
		CenterActor = this;
	}

	// Draw near the floor.
	FVector Center = CenterActor->GetActorLocation();
	Center.Z -= CenterActor->GetSimpleCollisionHalfHeight() - 5.f;

	DrawDebugCircle(World, Center, SpawnRadius, 64, FColor::Green, false, -1.0f, 0, 5.0f,
		FVector::ForwardVector, FVector::RightVector, false);
	DrawDebugCircle(World, Center, MinSpawnDistance, 64, FColor::Red, false, -10.f, 0, 5.0f,
		FVector::ForwardVector, FVector::RightVector, false);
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
		const bool bOutsideViewCone = FVector::DotProduct(CamFwd, Dir) < ViewDotThreshold;

		FCollisionQueryParams TraceParams(SCENE_QUERY_STAT(SpawnVisibility), false, Pawn);
		const bool bBehindCover = GetWorld()->LineTraceTestByChannel(
			CamLoc, Result.Location + FVector(0.f, 0.f, 100.f), ECC_Visibility, TraceParams);

		const bool bOutOfView = bOutsideViewCone || bBehindCover;
		const bool bFarEnough = FVector::DistSquared(Result.Location, Origin) > FMath::Square(MinDistance);

		if (bOutOfView && bFarEnough)
		{
			OutLocation = Result.Location;
			return true;
		}
	}
	return false;
}

bool AEnemySpawner::TrySpawnEnemy()
{
	// Allow enemies to continue spawning once an enemy is dead, since enemies persist for a few seconds after death.
	AliveEnemies.RemoveAll([](const TWeakObjectPtr<AEnemyCharacter>& Enemy)
	{
		return !Enemy.IsValid() || Enemy->IsDead();
	});

	if (AliveEnemies.Num() >= MaxAliveEnemies)
	{
		return false;
	}

	const TSubclassOf<AEnemyCharacter> EnemyClass = PickVariant();
	FVector Location;
	if (!EnemyClass || !FindSpawnPointOutOfView(SpawnRadius, MinSpawnDistance, MaxSpawnAttempts, Location))
	{
		return false;
	}

	// Raise spawn by capsule's half height since NavMesh points are at floor level.
	const UCapsuleComponent* Capsule = EnemyClass->GetDefaultObject<AEnemyCharacter>()->GetCapsuleComponent();
	Location.Z += Capsule->GetUnscaledCapsuleHalfHeight() * Capsule->GetRelativeScale3D().Z + 2.f;

	FActorSpawnParameters Params;
	Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButDontSpawnIfColliding;

	AEnemyCharacter* Enemy = GetWorld()->SpawnActor<AEnemyCharacter>(EnemyClass, Location, FRotator::ZeroRotator, Params);
	if (!Enemy)
	{
		return false;
	}

	AliveEnemies.Add(Enemy);
	return true;
}

TSubclassOf<AEnemyCharacter> AEnemySpawner::PickVariant() const
{
	TArray<const FEnemyVariant*> Available;
	float TotalWeight = 0.f;

	for (const FEnemyVariant& Variant : Variants)
	{
		if (!Variant.EnemyClass || Variant.SpawnWeight <= 0.f)
		{
			continue;
		}

		int32 Count = 0;
		for (const TWeakObjectPtr<AEnemyCharacter>& Enemy : AliveEnemies)
		{
			if (Enemy.IsValid() && Enemy->GetClass() == Variant.EnemyClass.Get())
			{
				++Count;
			}
		}

		if (Count < Variant.MaxAlive)
		{
			Available.Add(&Variant);
			TotalWeight += Variant.SpawnWeight;
		}
	}

	float Roll = FMath::FRandRange(0.f, TotalWeight);
	for (const FEnemyVariant* Variant : Available)
	{
		Roll -= Variant->SpawnWeight;
		if (Roll <= 0.f)
		{
			return Variant->EnemyClass;
		}
	}
	return nullptr;
}
