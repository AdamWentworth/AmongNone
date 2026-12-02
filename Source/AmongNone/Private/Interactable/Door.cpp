// Fill out your copyright notice in the Description page of Project Settings.


#include "Interactable/Door.h"

#include "Components/StaticMeshComponent.h"
#include "Interactable/Switch.h"


// Sets default values
ADoor::ADoor()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	PrimaryActorTick.bStartWithTickEnabled = false;

	BaseMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("BaseMesh"));
	RootComponent = BaseMesh;
}

// Called when the game starts or when spawned
void ADoor::BeginPlay()
{
	Super::BeginPlay();
	
	ClosedLocation = GetActorLocation();
	OpenLocation = ClosedLocation + FVector::UpVector * OpenHeight;

	if (!ControlSwitch)
	{
		UE_LOG(LogTemp, Warning, TEXT("%s has no ControlSwitch assigned, it will never open"), *GetName());
		return;
	}

	ControlSwitch->OnToggled.AddDynamic(this, &ADoor::OnSwitchToggled);

	// Match the switch's current state in case it is already on
	SetOpen(ControlSwitch->IsActive());
}

void ADoor::OnSwitchToggled(ASwitch* Switch, bool bIsActive)
{
	SetOpen(bIsActive);
}

void ADoor::SetOpen(bool bOpen)
{
	bIsOpen = bOpen;
	SetActorTickEnabled(true);
}

// Called every frame
void ADoor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	
	const FVector Target = bIsOpen ? OpenLocation : ClosedLocation;
	const FVector NewLocation = FMath::VInterpConstantTo(GetActorLocation(), Target, DeltaTime, MoveSpeed);

	SetActorLocation(NewLocation);

	if (NewLocation.Equals(Target))
	{
		SetActorTickEnabled(false);
	}
}

