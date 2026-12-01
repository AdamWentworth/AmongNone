// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Interactable.h"
#include "GameFramework/Actor.h"
#include "EscapePod.generated.h"

class AFuelLinkage;
class ASwitch;
class UItemDataAsset;
class UStaticMeshComponent;

UCLASS()
class AMONGNONE_API AEscapePod : public AActor, public IInteractable
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	AEscapePod();
	
	virtual void Interact(AActor* Interactor, UPrimitiveComponent* HitComponent) override;
	
	UFUNCTION(BlueprintPure, Category = "Escape Pod")
	bool IsRepaired() const { return bIsRepaired; }

	// Fuel only flows while the fuel switch is on and the linkage is not broken
	UFUNCTION(BlueprintPure, Category = "Escape Pod")
	bool IsFuelFlowing() const;
	
	// True once fuel has flowed for FuelTimeRequired in total; stays true for good after that
	UFUNCTION(BlueprintPure, Category = "Escape Pod")
	bool IsFueled() const;
	
	// 0 to 1
	UFUNCTION(BlueprintPure, Category = "Escape Pod")
	float GetFuelProgress() const;

	UFUNCTION(BlueprintPure, Category = "Escape Pod")
	bool IsReady() const { return IsRepaired() && IsFueled(); }

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UStaticMeshComponent> BaseMesh;

	// Item the player needs to repair the pod
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Escape Pod Requirements")
	TObjectPtr<UItemDataAsset> Wrench;
	
	// Remove the wrench from the inventory when it is used for the repair
	UPROPERTY(EditAnywhere, Category = "Escape Pod Requirements")
	bool bConsumeWrench = true;

	// The fuel link switch placed elsewhere in the level; assign it per-instance
	UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category = "Escape Pod Requirements")
	TObjectPtr<ASwitch> FuelSwitch;

	// The fuel linkage; it has to be working for fuel to flow. Assign it per-instance
	UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category = "Escape Pod Requirements")
	TObjectPtr<AFuelLinkage> FuelLinkage;

	// Total seconds fuel has to flow before the pod stays fuelled for good
	UPROPERTY(EditAnywhere, Category = "Escape Pod Requirements", meta = (ClampMin = "1"))
	float FuelTimeRequired = 60.0f;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Escape Pod")
	bool bIsRepaired = false;
	
private:
	// Seconds of fuel flow so far; it pauses while fuel is not flowing and never resets
	float FuelTime = 0.0f;

	bool bFullyFueled = false;

public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;
};
