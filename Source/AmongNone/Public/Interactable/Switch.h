// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Interactable.h"
#include "GameFramework/Actor.h"
#include "Switch.generated.h"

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

public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;
};
