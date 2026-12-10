// Fill out your copyright notice in the Description page of Project Settings.


#include "Interactable/Reactor.h"

#include "Components/StaticMeshComponent.h"
#include "Engine/Engine.h"
#include "Engine/World.h"
#include "Interactable/EscapePod.h"
#include "Environment/HeatZone.h"
#include "TimerManager.h"
#include "Interactable/FuelLinkage.h"
#include "Interactable/Switch.h"

// Sets default values
AReactor::AReactor()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	
	BaseMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("BaseMesh"));
	RootComponent = BaseMesh;
}

void AReactor::Interact(AActor* Interactor, UPrimitiveComponent* HitComponent)
{
	if (bGameOver)
	{
		return;
	}

	if (!bCountdownStarted)
	{
		StartCountdown();
		return;
	}

	if (GEngine)
	{
		const int32 TotalSeconds = FMath::CeilToInt(GetTimeRemaining());
		GEngine->AddOnScreenDebugMessage(-1, 3.0f, FColor::Red,
			FString::Printf(TEXT("Self-destruct in %d:%02d"), TotalSeconds / 60, TotalSeconds % 60));
	}
}

void AReactor::StartCountdown()
{
	if (bCountdownStarted || bGameOver)
	{
		return;
	}

	bCountdownStarted = true;
	UpdateVisual();
	GetWorldTimerManager().SetTimer(SelfDestructTimer, this, &AReactor::OnSelfDestruct, SelfDestructDuration, false);
	
	if (HeatZone)
	{
		HeatZone->StartHeating();
	}
	
	if (FuelLinkage)
	{
		FuelLinkage->StartBreakdowns(SelfDestructDuration);
	}
	
	if (NavLink)
	{
		NavLink->StartBreakdowns(SelfDestructDuration);
	}

	if (EscapePod)
	{
		EscapePod->StartBreakdowns(SelfDestructDuration);
	}
	
	if (DoorSwitch)
	{
		DoorSwitch->SetActive(true);
	}

	if (GEngine)
	{
		const int32 TotalSeconds = FMath::CeilToInt(SelfDestructDuration);
		GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Red,
			FString::Printf(TEXT("Reactor overloading! Self-destruct in %d:%02d"), TotalSeconds / 60, TotalSeconds % 60));
	}
	
	OnCountdownStarted();
}

void AReactor::NotifyPlayerDied()
{
	if (bGameOver)
	{
		return;
	}

	// Marks the run as over so Interact and GetTimeRemaining stop responding
	bGameOver = true;
	GetWorldTimerManager().ClearTimer(SelfDestructTimer);
	StopHazards();
}

float AReactor::GetTimeRemaining() const
{
	if (!bCountdownStarted || bGameOver)
	{
		return 0.0f;
	}

	return FMath::Max(0.0f, GetWorldTimerManager().GetTimerRemaining(SelfDestructTimer));
}

void AReactor::OnSelfDestruct()
{
	// Player already died, so don't resolve a win or loss
	if (bGameOver)
	{
		return;
	}
	
	bGameOver = true;
	StopHazards();

	if (EscapePod && EscapePod->IsReady())
	{
		if (GEngine)
		{
			GEngine->AddOnScreenDebugMessage(-1, 10.0f, FColor::Green, TEXT("You escaped!"));
		}
		OnPlayerWon();
	}
	else
	{
		if (GEngine)
		{
			GEngine->AddOnScreenDebugMessage(-1, 10.0f, FColor::Red, TEXT("The station was destroyed..."));
		}
		OnPlayerLost();
	}
}

void AReactor::StopHazards()
{
	if (HeatZone)
	{
		HeatZone->StopHeating();
	}

	if (FuelLinkage)
	{
		FuelLinkage->StopBreakdowns();
	}

	if (NavLink)
	{
		NavLink->StopBreakdowns();
	}

	if (EscapePod)
	{
		EscapePod->StopBreakdowns();
	}
}

// Called when the game starts or when spawned
void AReactor::BeginPlay()
{
	Super::BeginPlay();
	
	if (!EscapePod)
	{
		UE_LOG(LogTemp, Warning, TEXT("%s has no EscapePod assigned, the player can never win"), *GetName());
	}
	
	if (!FuelLinkage)
	{
		UE_LOG(LogTemp, Warning, TEXT("%s has no FuelLinkage assigned, it will never break down"), *GetName());
	}
}

void AReactor::OnConstruction(const FTransform& Transform)
{
	Super::OnConstruction(Transform);
	
	UpdateVisual();
}

void AReactor::UpdateVisual()
{
	UMaterialInterface* Material = bCountdownStarted ? OnMaterial : OffMaterial;

	// Leave the mesh's own material alone if none is assigned or the slot does not exist
	if (Material && BaseMesh && EmissiveSlotIndex < BaseMesh->GetNumMaterials())
	{
		BaseMesh->SetMaterial(EmissiveSlotIndex, Material);
	}
}

// Called every frame
void AReactor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

