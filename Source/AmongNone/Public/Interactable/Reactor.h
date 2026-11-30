// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Interactable.h"
#include "GameFramework/Actor.h"
#include "Reactor.generated.h"

class AEscapePod;
class UStaticMeshComponent;
class AHeatZone;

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

	UFUNCTION(BlueprintPure, Category = "Self Destruct")
	float GetTimeRemaining() const;

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	
	// Called when the countdown hits zero: win if the pod is ready, otherwise lose
	void OnSelfDestruct();

	// Hook these up in the Blueprint to show a win/lose screen
	UFUNCTION(BlueprintImplementableEvent, Category = "Self Destruct")
	void OnPlayerWon();

	UFUNCTION(BlueprintImplementableEvent, Category = "Self Destruct")
	void OnPlayerLost();

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UStaticMeshComponent> BaseMesh;

	// Seconds from the start of the countdown until the station blows up
	UPROPERTY(EditAnywhere, Category = "Self Destruct", meta = (ClampMin = "1"))
	float SelfDestructDuration = 300.0f;

	// The pod that has to be ready when the timer runs out; assign it per-instance
	UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category = "Self Destruct")
	TObjectPtr<AEscapePod> EscapePod;
	
	// The reactor room's heat zone; it starts heating when the countdown starts
	UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category = "Self Destruct")
	TObjectPtr<AHeatZone> HeatZone;

private:
	FTimerHandle SelfDestructTimer;

	bool bCountdownStarted = false;
	bool bGameOver = false;
	
public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;
};
