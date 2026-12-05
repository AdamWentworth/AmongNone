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
	
	// The nav link has to be working at the moment the pod is checked
	UFUNCTION(BlueprintPure, Category = "Escape Pod")
	bool IsNavLinkWorking() const;
	
	// 0 to 1
	UFUNCTION(BlueprintPure, Category = "Escape Pod")
	float GetFuelProgress() const;

	UFUNCTION(BlueprintPure, Category = "Escape Pod")
	bool IsReady() const { return IsRepaired() && IsFueled() && IsNavLinkWorking(); }

	ASwitch* GetFuelSwitch() const { return FuelSwitch; }
	AFuelLinkage* GetFuelLinkage() const { return FuelLinkage; }
	AFuelLinkage* GetNavLink() const { return NavLink; }
	UItemDataAsset* GetRepairItem() const { return Wrench; }
	
	// Picks random breakdown times as fractions of the countdown length and starts their timers
	UFUNCTION(BlueprintCallable, Category = "Escape Pod")
	void StartBreakdowns(float TotalDuration);

	// Cancels any breakdowns that have not happened yet
	UFUNCTION(BlueprintCallable, Category = "Escape Pod")
	void StopBreakdowns();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	
	// Puts the pod back to needing repairs
	void BreakDown();

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UStaticMeshComponent> BaseMesh;

	// Item the player needs to repair the pod
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Escape Pod Requirements")
	TObjectPtr<UItemDataAsset> Wrench;
	
	// Remove the wrench from the inventory when it is used for the repair
	UPROPERTY(EditAnywhere, Category = "Escape Pod Requirements")
	bool bConsumeWrench = false;

	// The fuel link switch placed elsewhere in the level; assign it per-instance
	UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category = "Escape Pod Requirements")
	TObjectPtr<ASwitch> FuelSwitch;

	// The fuel linkage; it has to be working for fuel to flow. Assign it per-instance
	UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category = "Escape Pod Requirements")
	TObjectPtr<AFuelLinkage> FuelLinkage;
	
	// The nav link; it has to be working for the pod to be ready. Assign it per-instance
	UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category = "Escape Pod Requirements")
	TObjectPtr<AFuelLinkage> NavLink;

	// Total seconds fuel has to flow before the pod stays fuelled for good
	UPROPERTY(EditAnywhere, Category = "Escape Pod Requirements", meta = (ClampMin = "1"))
	float FuelTimeRequired = 60.0f;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Escape Pod")
	bool bIsRepaired = false;
	
	// How many times the pod breaks down during the countdown
	UPROPERTY(EditAnywhere, Category = "Escape Pod Breakdowns", meta = (ClampMin = "0"))
	int32 NumBreakdowns = 3;

	// Breakdowns happen between these fractions of the countdown (0.2 to 0.8 = 1min to 4min of 5min)
	UPROPERTY(EditAnywhere, Category = "Escape Pod Breakdowns", meta = (ClampMin = "0", ClampMax = "1"))
	float BreakWindowStart = 0.2f;

	UPROPERTY(EditAnywhere, Category = "Escape Pod Breakdowns", meta = (ClampMin = "0", ClampMax = "1"))
	float BreakWindowEnd = 0.8f;
	
private:
	// Seconds of fuel flow so far; it pauses while fuel is not flowing and never resets
	float FuelTime = 0.0f;

	bool bFullyFueled = false;
	
	TArray<FTimerHandle> BreakdownTimers;

public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;
};
