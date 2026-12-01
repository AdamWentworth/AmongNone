// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Interactable.h"
#include "GameFramework/Actor.h"
#include "Switch.generated.h"

class UStaticMeshComponent;
class UMaterialInterface;
class ASwitch;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnSwitchToggledSignature, ASwitch*, Switch, bool, bIsActive);

UCLASS()
class AMONGNONE_API ASwitch : public AActor, public IInteractable
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	ASwitch();
	
	virtual void Interact(AActor* Interactor, UPrimitiveComponent* HitComponent) override;
	
	// Fires whenever the switch turns on or off, including when a timed switch turns itself off
	UPROPERTY(BlueprintAssignable, Category = "Switch")
	FOnSwitchToggledSignature OnToggled;
	
	UFUNCTION(BlueprintPure, Category = "Switch")
	bool IsActive() const { return bIsActive; }
	
	// Sets the state directly, e.g. from the reactor. For a timed switch this becomes the state
	// it returns to after being pressed, and any pending return is cancelled.
	UFUNCTION(BlueprintCallable, Category = "Switch")
	void SetActive(bool bNewActive);

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UStaticMeshComponent> BaseMesh;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Switch")
	bool bIsActive = false;
	
	// Keeps the editor preview showing the current on/off material
	virtual void OnConstruction(const FTransform& Transform) override;

	// Swaps the emissive slot to the on or off material
	void UpdateVisual();

	// Which material slot (Element N on the mesh) holds the emissive part
	UPROPERTY(EditAnywhere, Category = "Switch Visuals", meta = (ClampMin = "0"))
	int32 EmissiveSlotIndex = 0;

	UPROPERTY(EditAnywhere, Category = "Switch Visuals")
	TObjectPtr<UMaterialInterface> OnMaterial;

	UPROPERTY(EditAnywhere, Category = "Switch Visuals")
	TObjectPtr<UMaterialInterface> OffMaterial;

	// Timer callback for timed switches
	void TurnOff();

	// Changes the state, updates the visuals and notifies listeners
	void ApplyActive(bool bNewActive);          // was SetActive

	// Timer callback for timed switches: goes back to the state it had before being pressed
	void ReturnToRestState();                   // was TurnOff

	// A timed switch flips when pressed and returns to the state it had before after AutoOffDelay.
	// Pressing it again while it is flipped restarts the countdown.
	UPROPERTY(EditAnywhere, Category = "Switch")
	bool bTimed = false;

	// Seconds a timed switch stays flipped before returning
	UPROPERTY(EditAnywhere, Category = "Switch", meta = (EditCondition = "bTimed", ClampMin = "0.1"))
	float AutoOffDelay = 5.0f;
	
private:
	FTimerHandle AutoOffTimer;
	
	// The state a timed switch goes back to
	bool bRestState = false;

public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;
};
