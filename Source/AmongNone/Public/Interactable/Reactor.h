// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Interactable.h"
#include "GameFramework/Actor.h"
#include "Reactor.generated.h"

class AEscapePod;
class UStaticMeshComponent;
class AHeatZone;
class UMaterialInterface;
class AFuelLinkage;
class ASwitch;

UCLASS()
class AMONGNONE_API AReactor : public AActor, public IInteractable
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	AReactor();
	
	// First interaction starts the countdown; after that it reports the time left
	virtual void Interact(AActor* Interactor, UPrimitiveComponent* HitComponent) override;
	
	UFUNCTION(BlueprintCallable, Category = "Self Destruct")
	void StartCountdown();
	
	// Call when the player dies so the countdown can't resolve into a win afterwards
	UFUNCTION(BlueprintCallable, Category = "Self Destruct")
	void NotifyPlayerDied();

	UFUNCTION(BlueprintPure, Category = "Self Destruct")
	float GetTimeRemaining() const;

	AEscapePod* GetEscapePod() const { return EscapePod; }
	bool HasCountdownStarted() const { return bCountdownStarted; }
	bool IsSelfDestructComplete() const { return bGameOver; }

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	
	// Keeps the editor preview showing the off material
	virtual void OnConstruction(const FTransform& Transform) override;
	
	// Called when the countdown hits zero: win if the pod is ready, otherwise lose
	void OnSelfDestruct();
	
	// Shared by OnSelfDestruct and NotifyPlayerDied; shuts down heat, breakdowns, and the pod
	void StopHazards();
	
	// Swaps the emissive slot to the on or off material
	void UpdateVisual();

	// Hook these up in the Blueprint to show a win/lose screen
	UFUNCTION(BlueprintImplementableEvent, Category = "Self Destruct")
	void OnPlayerWon();

	UFUNCTION(BlueprintImplementableEvent, Category = "Self Destruct")
	void OnPlayerLost();
	
	UFUNCTION(BlueprintImplementableEvent, Category = "Self Destruct")
	void OnCountdownStarted();

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UStaticMeshComponent> BaseMesh;
	
	// Which material slot (Element N on the mesh) holds the emissive part
	UPROPERTY(EditAnywhere, Category = "Reactor Visuals", meta = (ClampMin = "0"))
	int32 EmissiveSlotIndex = 2;

	// Shown once the countdown has started
	UPROPERTY(EditAnywhere, Category = "Reactor Visuals")
	TObjectPtr<UMaterialInterface> OnMaterial;

	// Shown before the countdown starts
	UPROPERTY(EditAnywhere, Category = "Reactor Visuals")
	TObjectPtr<UMaterialInterface> OffMaterial;

	// Seconds from the start of the countdown until the station blows up
	UPROPERTY(EditAnywhere, Category = "Self Destruct", meta = (ClampMin = "1"))
	float SelfDestructDuration = 300.0f;

	// The pod that has to be ready when the timer runs out; assign it per-instance
	UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category = "Self Destruct")
	TObjectPtr<AEscapePod> EscapePod;
	
	// The reactor room's heat zone; it starts heating when the countdown starts
	UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category = "Self Destruct")
	TObjectPtr<AHeatZone> HeatZone;
	
	// The fuel linkage; it starts breaking down at random times once the countdown starts
	UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category = "Self Destruct")
	TObjectPtr<AFuelLinkage> FuelLinkage;
	
	// The nav link; it also starts breaking down at random times once the countdown starts
	UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category = "Self Destruct")
	TObjectPtr<AFuelLinkage> NavLink;
	
	// Switched on when the countdown starts, opening whatever door it controls. Assign it per-instance.
	UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category = "Self Destruct")
	TObjectPtr<ASwitch> DoorSwitch;

private:
	FTimerHandle SelfDestructTimer;

	bool bCountdownStarted = false;
	bool bGameOver = false;
	
public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;
};
