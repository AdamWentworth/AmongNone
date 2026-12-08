// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Interactable.h"
#include "GameFramework/Actor.h"
#include "Crate.generated.h"

class UItemDataAsset;
class UStaticMeshComponent;
class USkeletalMeshComponent;

UCLASS()
class AMONGNONE_API ACrate : public AActor, public IInteractable
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	ACrate();
	
	void Open();

	virtual void Interact(AActor* Interactor, UPrimitiveComponent* HitComponent) override;

	bool HasItem(const UItemDataAsset* Item) const { return !bOpened && Item && PotionItem.Get() == Item; }

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UStaticMeshComponent> BaseMesh;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<USkeletalMeshComponent> Lid;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Crate", meta = (DisplayName = "Item"))
	TObjectPtr<UItemDataAsset> PotionItem;
	
	// The crate gives its item once, then stays empty
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Crate")
	bool bOpened = false;

public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;
};
