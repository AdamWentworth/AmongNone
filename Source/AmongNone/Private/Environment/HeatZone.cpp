// Fill out your copyright notice in the Description page of Project Settings.


#include "Environment/HeatZone.h"

#include "Character/PlayerCharacter.h"
#include "Components/CapsuleComponent.h"
#include "Engine/Engine.h"
#include "Engine/World.h"
#include "GameFramework/DamageType.h"
#include "Kismet/GameplayStatics.h"
#include "TimerManager.h"

// Sets default values
AHeatZone::AHeatZone()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
}

void AHeatZone::OnOverlapBegin_Implementation(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	Super::OnOverlapBegin_Implementation(OverlappedComp, OtherActor, OtherComp, OtherBodyIndex, bFromSweep,
	                                     SweepResult);
	
	// Only react to the capsule so the player's other components don't start or stop the timer
	APlayerCharacter* Player = Cast<APlayerCharacter>(OtherActor);
	if (!Player || OtherComp != Player->GetCapsuleComponent())
	{
		return;
	}

	OverlappingPlayer = Player;
	GetWorldTimerManager().SetTimer(DamageTimerHandle, this, &AHeatZone::ApplyHeatDamage, DamageInterval, true);
}

void AHeatZone::OnOverlapEnd_Implementation(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	Super::OnOverlapEnd_Implementation(OverlappedComp, OtherActor, OtherComp, OtherBodyIndex);
	
	APlayerCharacter* Player = Cast<APlayerCharacter>(OtherActor);
	if (!Player || OtherComp != Player->GetCapsuleComponent())
	{
		return;
	}

	OverlappingPlayer.Reset();
	GetWorldTimerManager().ClearTimer(DamageTimerHandle);
}

void AHeatZone::StartHeating()
{
	if (bHeatingActive)
	{
		return;
	}

	bHeatingActive = true;
	GetWorldTimerManager().SetTimer(HeatTimerHandle, this, &AHeatZone::RaiseTemperature, HeatInterval, true);
}

void AHeatZone::StopHeating()
{
	bHeatingActive = false;
	GetWorldTimerManager().ClearTimer(HeatTimerHandle);
	GetWorldTimerManager().ClearTimer(DamageTimerHandle);
}

void AHeatZone::RaiseTemperature()
{
	CurrentTemperature = FMath::Min(CurrentTemperature + TemperatureRiseRate * HeatInterval, MaxTemperature);

	// No need to keep ticking once it has capped out
	if (CurrentTemperature >= MaxTemperature)
	{
		GetWorldTimerManager().ClearTimer(HeatTimerHandle);
	}
}

void AHeatZone::ApplyHeatDamage()
{
	// The player may have been destroyed while inside
	if (!OverlappingPlayer.IsValid())
	{
		GetWorldTimerManager().ClearTimer(DamageTimerHandle);
		return;
	}

	if (bShowDebugTemperature && GEngine)
	{
		GEngine->AddOnScreenDebugMessage(static_cast<uint64>(GetUniqueID()), DamageInterval + 0.1f, FColor::Orange,
			FString::Printf(TEXT("Temperature: %.0f C"), CurrentTemperature));
	}

	if (!bHeatingActive || CurrentTemperature < DamageStartTemperature)
	{
		return;
	}

	// More damage the hotter it gets
	const float Damage = FMath::GetMappedRangeValueClamped(
		FVector2D(DamageStartTemperature, MaxTemperature),
		FVector2D(MinDamagePerTick, MaxDamagePerTick),
		CurrentTemperature);

	UGameplayStatics::ApplyDamage(OverlappingPlayer.Get(), Damage, nullptr, this, UDamageType::StaticClass());
}

// Called when the game starts or when spawned
void AHeatZone::BeginPlay()
{
	Super::BeginPlay();
	
	CurrentTemperature = AmbientTemperature;
}

// Called every frame
void AHeatZone::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

