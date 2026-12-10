#include "Components/ShieldComponent.h"

UShieldComponent::UShieldComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
	PrimaryComponentTick.bStartWithTickEnabled = false;
}

void UShieldComponent::BeginPlay()
{
	Super::BeginPlay();
	CurrentShield = FMath::Max(MaxShield, 0.0f);
	
	OnShieldChanged.Broadcast();
}

float UShieldComponent::AbsorbDamage(float Damage)
{
	if (bDisabled || MaxShield <= 0.0f || Damage <= 0.0f)
	{
		return Damage;
	}

	const float AbsorbedDamage = FMath::Min(Damage, CurrentShield);
	CurrentShield -= AbsorbedDamage;
	RechargeDelayRemaining = FMath::Max(RechargeDelay, 0.0f);
	bRecharging = false;
	SetComponentTickEnabled(RechargePerSecond > 0.0f);
	if (AbsorbedDamage > 0.0f)
	{
		OnShieldChanged.Broadcast();
		OnShieldHit.Broadcast(AbsorbedDamage, CurrentShield == 0.0f);
	}
	return Damage - AbsorbedDamage;
}

void UShieldComponent::Disable()
{
	bDisabled = true;
	bRecharging = false;
	CurrentShield = 0.0f;
	SetComponentTickEnabled(false);
	OnShieldChanged.Broadcast();
}

void UShieldComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	const float RechargeTime = DeltaTime - RechargeDelayRemaining;
	RechargeDelayRemaining = FMath::Max(0.0f, -RechargeTime);
	if (RechargeTime <= 0.0f)
	{
		return;
	}

	// Capture old value before applying recharge
	const float PreviousShield = CurrentShield;
	
	CurrentShield = FMath::Min(MaxShield, CurrentShield + RechargeTime * RechargePerSecond);
	const bool bStartedRecharging = !bRecharging;
	bRecharging = CurrentShield < MaxShield;
	SetComponentTickEnabled(bRecharging);
	
	if (CurrentShield != PreviousShield)
	{
		OnShieldChanged.Broadcast();
	}
	
	if (bStartedRecharging)
	{
		OnShieldRechargeStarted.Broadcast();
	}
}
