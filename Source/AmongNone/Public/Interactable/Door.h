// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Door.generated.h"

class ASwitch;
class UStaticMeshComponent;

UCLASS()
class AMONGNONE_API ADoor : public AActor
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	ADoor();
	
	// True while the door is open or opening
	UFUNCTION(BlueprintPure, Category = "Door")
	bool IsOpen() const { return bIsOpen; }

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	
	UFUNCTION()
	void OnSwitchToggled(ASwitch* Switch, bool bIsActive);

	void SetOpen(bool bOpen);

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UStaticMeshComponent> BaseMesh;

	// The switch that controls this door: on = open, off = closed. Assign it per-instance.
	UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category = "Door")
	TObjectPtr<ASwitch> ControlSwitch;

	// How far the door slides up when open
	UPROPERTY(EditAnywhere, Category = "Door", meta = (ClampMin = "0"))
	float OpenHeight = 300.0f;

	// Movement speed in units per second
	UPROPERTY(EditAnywhere, Category = "Door", meta = (ClampMin = "1"))
	float MoveSpeed = 150.0f;
	
private:
	FVector ClosedLocation = FVector::ZeroVector;
	FVector OpenLocation = FVector::ZeroVector;
	bool bIsOpen = false;

public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;
};
