// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Interactable.h"
#include "GameFramework/Actor.h"
#include "Switch.generated.h"

class UMaterialInterface;

UCLASS()
class AMONGNONE_API ASwitch : public AActor, public IInteractable
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	ASwitch();
	
	virtual void Interact(AActor* Interactor, UPrimitiveComponent* HitComponent) override;
	
	UFUNCTION(BlueprintPure, Category = "Switch")
	bool IsActive() const { return bIsActive; }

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

public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;
};
