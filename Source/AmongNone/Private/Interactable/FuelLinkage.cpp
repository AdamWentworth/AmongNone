// Fill out your copyright notice in the Description page of Project Settings.


#include "Interactable/FuelLinkage.h"

#include "Components/InventoryComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Data/ItemDataAsset.h"
#include "Engine/Engine.h"
#include "Engine/World.h"
#include "Materials/MaterialInterface.h"
#include "TimerManager.h"

// Sets default values
AFuelLinkage::AFuelLinkage()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	BaseMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("BaseMesh"));
	RootComponent = BaseMesh;
}

void AFuelLinkage::Interact(AActor* Interactor, UPrimitiveComponent* HitComponent)
{
	if (!bIsBroken)
	{
		if (GEngine)
		{
			GEngine->AddOnScreenDebugMessage(-1, 2.0f, FColor::Green, FString::Printf(TEXT("%s is working"), *LinkName));
		}
		return;
	}
	
	// No item needed, just interact
	if (!bRequiresWrench)
	{
		Repair();
		return;
	}

	UInventoryComponent* InvComp = Interactor ? Interactor->FindComponentByClass<UInventoryComponent>() : nullptr;

	if (Wrench && InvComp && InvComp->GetItems().Contains(Wrench))
	{
		if (bConsumeWrench)
		{
			InvComp->RemoveItem(Wrench);
		}
		Repair();
	}
	else if (GEngine)
	{
		GEngine->AddOnScreenDebugMessage(-1, 3.0f, FColor::Red,
			FString::Printf(TEXT("%s is broken and needs a wrench"), *LinkName));
	}
}

void AFuelLinkage::StartBreakdowns(float TotalDuration)
{
	StopBreakdowns();

	const float EarliestTime = TotalDuration * FMath::Min(BreakWindowStart, BreakWindowEnd);
	const float LatestTime = TotalDuration * FMath::Max(BreakWindowStart, BreakWindowEnd);

	for (int32 i = 0; i < NumBreakdowns; ++i)
	{
		const float Delay = FMath::FRandRange(EarliestTime, LatestTime);

		FTimerHandle& Handle = BreakdownTimers.AddDefaulted_GetRef();
		GetWorldTimerManager().SetTimer(Handle, this, &AFuelLinkage::BreakDown, Delay, false);

		UE_LOG(LogTemp, Log, TEXT("%s will break down %.0f seconds into the countdown"), *LinkName, Delay);
	}
}

void AFuelLinkage::StopBreakdowns()
{
	for (FTimerHandle& Handle : BreakdownTimers)
	{
		GetWorldTimerManager().ClearTimer(Handle);
	}
	BreakdownTimers.Empty();
}

void AFuelLinkage::OnConstruction(const FTransform& Transform)
{
	Super::OnConstruction(Transform);
	
	UpdateVisual();
}

void AFuelLinkage::UpdateVisual()
{
	UMaterialInterface* Material = bIsBroken ? BrokenMaterial : WorkingMaterial;

	// Leave the mesh's own material alone if none is assigned or the slot does not exist
	if (Material && BaseMesh && EmissiveSlotIndex < BaseMesh->GetNumMaterials())
	{
		BaseMesh->SetMaterial(EmissiveSlotIndex, Material);
	}
}

void AFuelLinkage::BreakDown()
{
	// Already broken, nothing changes
	if (bIsBroken)
	{
		return;
	}

	bIsBroken = true;
	UpdateVisual();

	if (GEngine)
	{
		GEngine->AddOnScreenDebugMessage(-1, 4.0f, FColor::Red, FString::Printf(TEXT("%s broke down!"), *LinkName));
	}
}

void AFuelLinkage::Repair()
{
	bIsBroken = false;
	UpdateVisual();

	if (GEngine)
	{
		GEngine->AddOnScreenDebugMessage(-1, 3.0f, FColor::Green, FString::Printf(TEXT("%s repaired"), *LinkName));
	}
}

// Called when the game starts or when spawned
void AFuelLinkage::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void AFuelLinkage::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

