// Fill out your copyright notice in the Description page of Project Settings.


#include "Interactable/Switch.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/Engine.h"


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
	bIsActive = !bIsActive;

	if (GEngine)
	{
		GEngine->AddOnScreenDebugMessage(-1, 2.0f, bIsActive ? FColor::Green : FColor::Yellow,
			bIsActive ? TEXT("Switch on") : TEXT("Switch off"));
	}
}

// Called when the game starts or when spawned
void ASwitch::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void ASwitch::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

