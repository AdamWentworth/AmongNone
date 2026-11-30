// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Interactable.h"
#include "GameFramework/Actor.h"
#include "EscapePod.generated.h"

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

	// Fuel counts as available while the linked switch is on
	UFUNCTION(BlueprintPure, Category = "Escape Pod")
	bool IsFueled() const;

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

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Escape Pod")
	bool bIsRepaired = false;

public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;
};
