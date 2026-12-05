// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Interactable.h"
#include "GameFramework/Actor.h"
#include "FuelLinkage.generated.h"

class UItemDataAsset;
class UMaterialInterface;
class UStaticMeshComponent;

UCLASS()
class AMONGNONE_API AFuelLinkage : public AActor, public IInteractable
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	AFuelLinkage();
	
	// Repairs the linkage if it is broken and the player has the wrench
	virtual void Interact(AActor* Interactor, UPrimitiveComponent* HitComponent) override;

	UFUNCTION(BlueprintPure, Category = "Fuel Linkage")
	bool IsBroken() const { return bIsBroken; }

	UItemDataAsset* GetRepairItem() const { return bRequiresWrench ? Wrench.Get() : nullptr; }

	// Picks random breakdown times as fractions of the countdown length and starts their timers
	UFUNCTION(BlueprintCallable, Category = "Fuel Linkage")
	void StartBreakdowns(float TotalDuration);

	// Cancels any breakdowns that have not happened yet
	UFUNCTION(BlueprintCallable, Category = "Fuel Linkage")
	void StopBreakdowns();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	
	// Keeps the editor preview showing the working material
	virtual void OnConstruction(const FTransform& Transform) override;

	// Swaps the emissive slot to the working or broken material
	void UpdateVisual();

	void BreakDown();
	void Repair();

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UStaticMeshComponent> BaseMesh;
	
	// Name shown in the on-screen messages, e.g. "Fuel linkage" or "Nav link"
	UPROPERTY(EditAnywhere, Category = "Fuel Linkage")
	FString LinkName = TEXT("Fuel linkage");

	// If off, interacting with it repairs it directly and no item is needed
	UPROPERTY(EditAnywhere, Category = "Fuel Linkage")
	bool bRequiresWrench = true;

	// Item the player needs to repair the linkage (use the same asset as the escape pod's wrench)
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Fuel Linkage", meta = (EditCondition = "bRequiresWrench"))
	TObjectPtr<UItemDataAsset> Wrench;

	// Off by default because the linkage can break several times
	UPROPERTY(EditAnywhere, Category = "Fuel Linkage", meta = (EditCondition = "bRequiresWrench"))
	bool bConsumeWrench = false;
	
	// How many times the linkage breaks during the countdown
	UPROPERTY(EditAnywhere, Category = "Fuel Linkage", meta = (ClampMin = "0"))
	int32 NumBreakdowns = 3;

	// Breakdowns happen between these fractions of the countdown (0.1 to 0.6 = 30s to 3min of 5min)
	UPROPERTY(EditAnywhere, Category = "Fuel Linkage", meta = (ClampMin = "0", ClampMax = "1"))
	float BreakWindowStart = 0.1f;

	UPROPERTY(EditAnywhere, Category = "Fuel Linkage", meta = (ClampMin = "0", ClampMax = "1"))
	float BreakWindowEnd = 0.6f;

	// Which material slot (Element N on the mesh) holds the emissive part
	UPROPERTY(EditAnywhere, Category = "Fuel Linkage Visuals", meta = (ClampMin = "0"))
	int32 EmissiveSlotIndex = 0;

	UPROPERTY(EditAnywhere, Category = "Fuel Linkage Visuals")
	TObjectPtr<UMaterialInterface> WorkingMaterial;

	UPROPERTY(EditAnywhere, Category = "Fuel Linkage Visuals")
	TObjectPtr<UMaterialInterface> BrokenMaterial;
	
	// Repaired by default
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Fuel Linkage")
	bool bIsBroken = false;

private:
	TArray<FTimerHandle> BreakdownTimers;

public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;
};
