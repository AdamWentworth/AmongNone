// Fill out your copyright notice in the Description page of Project Settings.


#include "Interactable/EscapePod.h"
#include "Components/InventoryComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/Engine.h"
#include "Interactable/Switch.h"

// Sets default values
AEscapePod::AEscapePod()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;
	
	BaseMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("BaseMesh"));
	RootComponent = BaseMesh;
}

bool AEscapePod::IsFueled() const
{
	return FuelSwitch && FuelSwitch->IsActive();
}

void AEscapePod::Interact(AActor* Interactor, UPrimitiveComponent* HitComponent)
{
	// Try the repair first if it still needs one and the player is carrying the wrench
	if (!bIsRepaired && Interactor && Wrench)
	{
		UInventoryComponent* InvComp = Interactor->FindComponentByClass<UInventoryComponent>();
		if (InvComp && InvComp->GetItems().Contains(Wrench))
		{
			if (bConsumeWrench)
			{
				InvComp->RemoveItem(Wrench);
			}
			bIsRepaired = true;

			if (GEngine)
			{
				GEngine->AddOnScreenDebugMessage(-1, 2.0f, FColor::Green, TEXT("Escape pod repaired"));
			}
		}
	}

	if (!GEngine)
	{
		return;
	}

	const bool bFueled = IsFueled();

	if (bIsRepaired && bFueled)
	{
		GEngine->AddOnScreenDebugMessage(-1, 3.0f, FColor::Green, TEXT("Escape pod ready"));
	}
	else if (!bIsRepaired && !bFueled)
	{
		GEngine->AddOnScreenDebugMessage(-1, 3.0f, FColor::Red, TEXT("Escape pod needs repairs and fuel"));
	}
	else if (!bIsRepaired)
	{
		GEngine->AddOnScreenDebugMessage(-1, 3.0f, FColor::Red, TEXT("Escape pod needs repairs"));
	}
	else
	{
		GEngine->AddOnScreenDebugMessage(-1, 3.0f, FColor::Red, TEXT("Escape pod needs fuel"));
	}
}

// Called when the game starts or when spawned
void AEscapePod::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void AEscapePod::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

