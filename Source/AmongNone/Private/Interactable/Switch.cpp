// Fill out your copyright notice in the Description page of Project Settings.


#include "Interactable/Switch.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/Engine.h"
#include "Materials/MaterialInterface.h"
#include "Engine/World.h"
#include "TimerManager.h"


// Sets default values
ASwitch::ASwitch()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	
	BaseMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("BaseMesh"));
	RootComponent = BaseMesh;
}

void ASwitch::Interact(AActor* Interactor, UPrimitiveComponent* HitComponent)
{
	if (bTimed)
	{
		// Only flip when resting; while already flipped, pressing just restarts the countdown
		if (!GetWorldTimerManager().IsTimerActive(AutoOffTimer))
		{
			bRestState = bIsActive;
			ApplyActive(!bIsActive);
		}

		GetWorldTimerManager().SetTimer(AutoOffTimer, this, &ASwitch::ReturnToRestState, AutoOffDelay, false);
	}
	else
	{
		ApplyActive(!bIsActive);
	}
}

// Called when the game starts or when spawned
void ASwitch::BeginPlay()
{
	Super::BeginPlay();
	
}

void ASwitch::OnConstruction(const FTransform& Transform)
{
	Super::OnConstruction(Transform);
	
	UpdateVisual();
}

void ASwitch::UpdateVisual()
{
	UMaterialInterface* Material = bIsActive ? OnMaterial : OffMaterial;

	// Leave the mesh's own material alone if none is assigned or the slot does not exist
	if (Material && BaseMesh && EmissiveSlotIndex < BaseMesh->GetNumMaterials())
	{
		BaseMesh->SetMaterial(EmissiveSlotIndex, Material);
	}
}

void ASwitch::SetActive(bool bNewActive)
{
	// A change from outside becomes the new resting state, so cancel any pending return
	GetWorldTimerManager().ClearTimer(AutoOffTimer);
	ApplyActive(bNewActive);
}

void ASwitch::TurnOff()
{
	SetActive(false);
}

void ASwitch::ApplyActive(bool bNewActive)
{
	if (bIsActive == bNewActive)
	{
		return;
	}

	bIsActive = bNewActive;
	UpdateVisual();

	if (GEngine)
	{
		GEngine->AddOnScreenDebugMessage(-1, 2.0f, bIsActive ? FColor::Green : FColor::Yellow,
			bIsActive ? TEXT("Switch on") : TEXT("Switch off"));
	}

	OnToggled.Broadcast(this, bIsActive);
}

void ASwitch::ReturnToRestState()
{
	ApplyActive(bRestState);
}

// Called every frame
void ASwitch::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

