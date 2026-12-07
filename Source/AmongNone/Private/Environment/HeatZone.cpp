// Fill out your copyright notice in the Description page of Project Settings.


#include "Environment/HeatZone.h"

#include "Character/PlayerCharacter.h"
#include "Components/CapsuleComponent.h"
#include "Components/HealthComponent.h"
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
	
	// Only react to a character's capsule so its other components don't count as extra overlaps,
	// and only to characters that can actually take damage (the player and enemies)
	ACharacter* Character = Cast<ACharacter>(OtherActor);
	if (!Character || OtherComp != Character->GetCapsuleComponent()
		|| !Character->FindComponentByClass<UHealthComponent>())
	{
		return;
	}

	OverlappingCharacters.AddUnique(Character);

	// One shared damage timer for everyone inside
	if (!GetWorldTimerManager().IsTimerActive(DamageTimerHandle))
	{
		GetWorldTimerManager().SetTimer(DamageTimerHandle, this, &AHeatZone::ApplyHeatDamage, DamageInterval, true);
	}
}

void AHeatZone::OnOverlapEnd_Implementation(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	Super::OnOverlapEnd_Implementation(OverlappedComp, OtherActor, OtherComp, OtherBodyIndex);
	
	ACharacter* Character = Cast<ACharacter>(OtherActor);
	if (!Character || OtherComp != Character->GetCapsuleComponent())
	{
		return;
	}

	OverlappingCharacters.RemoveAll([Character](const TWeakObjectPtr<ACharacter>& Entry)
	{
	   return Entry.Get() == Character;
	});

	// Nobody left inside, so no need to keep the timer running
	if (OverlappingCharacters.IsEmpty())
	{
		GetWorldTimerManager().ClearTimer(DamageTimerHandle);
	}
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
	// Drop anyone who was destroyed while inside
	OverlappingCharacters.RemoveAll([](const TWeakObjectPtr<ACharacter>& Entry)
	{
	   return !Entry.IsValid();
	});

	if (OverlappingCharacters.IsEmpty())
	{
		GetWorldTimerManager().ClearTimer(DamageTimerHandle);
		return;
	}

	// The temperature readout is for the player, not for enemies standing in the room
	const bool bPlayerInside = OverlappingCharacters.ContainsByPredicate(
	   [](const TWeakObjectPtr<ACharacter>& Entry)
	   {
		  const ACharacter* Character = Entry.Get();
		  return Character && Character->IsPlayerControlled();
	   });

	if (bPlayerInside && bShowDebugTemperature && GEngine)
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

	// Work from a copy: a character dying here can end its overlap straight away and change the list
	const TArray<TWeakObjectPtr<ACharacter>> Targets = OverlappingCharacters;
	for (const TWeakObjectPtr<ACharacter>& Entry : Targets)
	{
		if (ACharacter* Character = Entry.Get())
		{
			UGameplayStatics::ApplyDamage(Character, Damage, nullptr, this, UDamageType::StaticClass());
		}
	}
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

