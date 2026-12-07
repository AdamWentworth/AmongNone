// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "OverlapZone.h"
#include "HeatZone.generated.h"

class ACharacter;

UCLASS()
class AMONGNONE_API AHeatZone : public AOverlapZone
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	AHeatZone();
	
	virtual void OnOverlapBegin_Implementation(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult) override;
	virtual void OnOverlapEnd_Implementation(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex) override;

	// Called by the reactor when the countdown starts
	UFUNCTION(BlueprintCallable, Category = "Heat Zone")
	void StartHeating();

	// Stops the temperature rising and the damage, e.g. when the game is over
	UFUNCTION(BlueprintCallable, Category = "Heat Zone")
	void StopHeating();

	UFUNCTION(BlueprintPure, Category = "Heat Zone")
	float GetTemperature() const { return CurrentTemperature; }

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	
private:
	void RaiseTemperature();
	void ApplyHeatDamage();

	FTimerHandle HeatTimerHandle;
	FTimerHandle DamageTimerHandle;

	TArray<TWeakObjectPtr<ACharacter>> OverlappingCharacters;

	float CurrentTemperature = 0.0f;
	bool bHeatingActive = false;

	// Temperature the room sits at before the reactor is activated
	UPROPERTY(EditAnywhere, Category = "Heat Zone")
	float AmbientTemperature = 20.0f;

	// The temperature stops rising here
	UPROPERTY(EditAnywhere, Category = "Heat Zone")
	float MaxTemperature = 120.0f;

	// Degrees gained per second once heating has started
	UPROPERTY(EditAnywhere, Category = "Heat Zone", meta = (ClampMin = "0"))
	float TemperatureRiseRate = 0.4f;

	// How often the temperature is updated, in seconds
	UPROPERTY(EditAnywhere, Category = "Heat Zone", meta = (ClampMin = "0.01"))
	float HeatInterval = 0.25f;

	// The player starts taking damage at or above this temperature
	UPROPERTY(EditAnywhere, Category = "Heat Damage")
	float DamageStartTemperature = 60.0f;

	// Damage per tick at DamageStartTemperature
	UPROPERTY(EditAnywhere, Category = "Heat Damage", meta = (ClampMin = "0"))
	float MinDamagePerTick = 2.0f;

	// Damage per tick at MaxTemperature; scales linearly in between
	UPROPERTY(EditAnywhere, Category = "Heat Damage", meta = (ClampMin = "0"))
	float MaxDamagePerTick = 10.0f;
	
	// Seconds between damage ticks while the player is inside
	UPROPERTY(EditAnywhere, Category = "Heat Damage", meta = (ClampMin = "0.01"))
	float DamageInterval = 1.0f;

	// Shows the current temperature on screen while the player is inside
	UPROPERTY(EditAnywhere, Category = "Heat Damage")
	bool bShowDebugTemperature = true;

public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;
};
