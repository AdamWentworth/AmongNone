// Fill out your copyright notice in the Description page of Project Settings.


#include "Interactable/EscapePod.h"
#include "Components/InventoryComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Data/ItemDataAsset.h"
#include "Engine/Engine.h"
#include "Interactable/FuelLinkage.h"
#include "Interactable/Switch.h"

// Sets default values
AEscapePod::AEscapePod()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	
	BaseMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("BaseMesh"));
	RootComponent = BaseMesh;
}

bool AEscapePod::IsFuelFlowing() const
{
	return FuelSwitch && FuelSwitch->IsActive() && FuelLinkage && !FuelLinkage->IsBroken();
}

float AEscapePod::GetFuelProgress() const
{
	return FMath::Clamp(FuelTime / FuelTimeRequired, 0.0f, 1.0f);
}

bool AEscapePod::IsFueled() const
{
	return bFullyFueled;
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

	if (IsReady())
	{
		GEngine->AddOnScreenDebugMessage(-1, 3.0f, FColor::Green, TEXT("Escape pod ready"));
		return;
	}

	TArray<FString> Status;

	if (!bIsRepaired)
	{
		Status.Add(TEXT("needs repairs"));
	}

	if (!bFullyFueled)
	{
		const int32 Percent = FMath::FloorToInt(GetFuelProgress() * 100.0f);

		if (IsFuelFlowing())
		{
			Status.Add(FString::Printf(TEXT("fuelling (%d%%)"), Percent));
		}
		else
		{
			const bool bSwitchOn = FuelSwitch && FuelSwitch->IsActive();
			Status.Add(FString::Printf(TEXT("fuel stalled at %d%% (%s)"), Percent,
				bSwitchOn ? TEXT("linkage broken") : TEXT("switch off")));
		}
	}

	GEngine->AddOnScreenDebugMessage(-1, 3.0f, FColor::Red,
		FString::Printf(TEXT("Escape pod: %s"), *FString::Join(Status, TEXT(", "))));
}

// Called when the game starts or when spawned
void AEscapePod::BeginPlay()
{
	Super::BeginPlay();
	
	if (!FuelSwitch)
	{
		UE_LOG(LogTemp, Warning, TEXT("%s has no FuelSwitch assigned, it can never be fuelled"), *GetName());
	}
	if (!FuelLinkage)
	{
		UE_LOG(LogTemp, Warning, TEXT("%s has no FuelLinkage assigned, it can never be fuelled"), *GetName());
	}
}

// Called every frame
void AEscapePod::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	
	if (GEngine)
	{
		GEngine->AddOnScreenDebugMessage(
			(int32)GetUniqueID(), 0.0f, FColor::Cyan,
			FString::Printf(TEXT("Pod fuel: time=%.1f/%.0f switch=%s linkage=%s flowing=%s"),
				FuelTime, FuelTimeRequired,
				FuelSwitch ? (FuelSwitch->IsActive() ? TEXT("ON") : TEXT("off")) : TEXT("NULL"),
				FuelLinkage ? (FuelLinkage->IsBroken() ? TEXT("BROKEN") : TEXT("ok")) : TEXT("NULL"),
				IsFuelFlowing() ? TEXT("yes") : TEXT("no")));
	}
	
	if (bFullyFueled)
	{
		SetActorTickEnabled(false);
		return;
	}

	if (!IsFuelFlowing())
	{
		return;
	}

	FuelTime += DeltaTime;
	
	if (FuelTime >= FuelTimeRequired)
	{
		FuelTime = FuelTimeRequired;
		bFullyFueled = true;
		SetActorTickEnabled(false);

		// The linkage no longer matters, so stop it from breaking any further
		if (FuelLinkage)
		{
			FuelLinkage->StopBreakdowns();
		}

		if (GEngine)
		{
			GEngine->AddOnScreenDebugMessage(-1, 4.0f, FColor::Green, TEXT("Escape pod fully fuelled"));
		}
	}
}

