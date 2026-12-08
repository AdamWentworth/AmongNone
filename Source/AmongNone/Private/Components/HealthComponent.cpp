// Fill out your copyright notice in the Description page of Project Settings.


#include "Components/HealthComponent.h"
#include "Components/ShieldComponent.h"
#include "Engine/Engine.h"
#include "GameFramework/Actor.h"

// Sets default values for this component's properties
UHealthComponent::UHealthComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
}


// Called when the game starts
void UHealthComponent::BeginPlay()
{
	Super::BeginPlay();
	
	CurrentHealth = MaxHealth;
	ShowDebugHealth();
	
	AActor* MyOwner = GetOwner();
	if (MyOwner)
	{
		MyOwner->OnTakeAnyDamage.AddDynamic(this, &UHealthComponent::HandleTakeAnyDamage);
	}

	// ...
	OnHealthChanged.Broadcast(this, CurrentHealth, 0.0f);
}


void UHealthComponent::ShowDebugHealth() const
{
	if (!GAreScreenMessagesEnabled || !GEngine)
	{
		return;
	}

	const float Ratio = MaxHealth > 0.0f ? CurrentHealth / MaxHealth : 0.0f;
	const FColor Color = Ratio > 0.5f ? FColor::Green : (Ratio > 0.25f ? FColor::Orange : FColor::Red);

	// The key makes each update replace the previous message instead of stacking
	GEngine->AddOnScreenDebugMessage(static_cast<uint64>(GetUniqueID()), 5.0f, Color,
		FString::Printf(TEXT("%s health: %.0f / %.0f"), *GetNameSafe(GetOwner()), CurrentHealth, MaxHealth));
}

void UHealthComponent::HandleTakeAnyDamage(AActor* DamagedActor, float Damage, const UDamageType* DamageType,
                                           AController* InstigatedBy, AActor* DamageCauser)
{
	if (Damage <= 0.0f || CurrentHealth <= 0.0f) return;
	
	RegenHealthPostDamageTimer = RegenHealthAfterDamageTime;
	UShieldComponent* Shield = DamagedActor->FindComponentByClass<UShieldComponent>();
	const float HealthDamage = Shield ? Shield->AbsorbDamage(Damage) : Damage;
	if (HealthDamage <= 0.0f)
	{
		return;
	}

	CurrentHealth = FMath::Clamp(CurrentHealth - HealthDamage, 0.0f, MaxHealth);
	
	OnHealthChanged.Broadcast(this, CurrentHealth, HealthDamage);
	ShowDebugHealth();
	
	if (CurrentHealth <= 0.0f)
	{
		SetComponentTickEnabled(false);
		OnDeath.Broadcast(this);
		if (Shield)
		{
			Shield->Disable();
		}
		if (bDestroyOwnerOnDeath)
		{
			DamagedActor->Destroy();
		}
	}
}

void UHealthComponent::RegenerateHealth()
{
	RegenTimer = RegenHealthInterval;
	
	const float PreviousHealth = CurrentHealth;
	CurrentHealth = FMath::Clamp(CurrentHealth + RecoveryHealth, 0.0f, MaxHealth * MaxRegenHealthPercent);
	
	if (CurrentHealth != PreviousHealth)
	{
		OnHealthChanged.Broadcast(this, CurrentHealth, 0.0f);
	}
	
	ShowDebugHealth();
}

// Called every frame
void UHealthComponent::TickComponent(float DeltaTime, ELevelTick TickType,
                                     FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
	
	if (CurrentHealth >= MaxHealth * MaxRegenHealthPercent)
	{
		return;
	}
	
	RegenHealthPostDamageTimer = FMath::Max(0.0f, RegenHealthPostDamageTimer - DeltaTime);
	
	if (RegenHealthPostDamageTimer > 0.0f)
	{
		return;
	}
	
	RegenTimer -= DeltaTime;
	
	if (RegenTimer <= 0.0f)
	{
		RegenerateHealth();
	}

	// ...
}

