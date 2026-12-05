#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "ShieldComponent.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnShieldHit, float, AbsorbedDamage, bool, bBroken);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnShieldRechargeStarted);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnShieldChanged);

UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class AMONGNONE_API UShieldComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UShieldComponent();

	UPROPERTY(BlueprintAssignable, Category = "Shield")
	FOnShieldHit OnShieldHit;

	UPROPERTY(BlueprintAssignable, Category = "Shield")
	FOnShieldRechargeStarted OnShieldRechargeStarted;

	UFUNCTION(BlueprintPure, Category = "Shield")
	float GetShield() const { return CurrentShield; }

	UFUNCTION(BlueprintPure, Category = "Shield")
	float GetMaxShield() const { return MaxShield; }

	UFUNCTION(BlueprintPure, Category = "Shield")
	bool IsRecharging() const { return bRecharging; }
	
	UPROPERTY(BlueprintAssignable, Category = "Shield")
	FOnShieldChanged OnShieldChanged;

	bool IsActive() const { return !bDisabled && MaxShield > 0.0f; }
	float AbsorbDamage(float Damage);
	void Disable();

protected:
	virtual void BeginPlay() override;
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

private:
	UPROPERTY(EditDefaultsOnly, Category = "Shield", meta = (ClampMin = "0"))
	float MaxShield = 100.0f;

	UPROPERTY(EditDefaultsOnly, Category = "Shield", meta = (ClampMin = "0", Units = "s"))
	float RechargeDelay = 3.0f;

	UPROPERTY(EditDefaultsOnly, Category = "Shield", meta = (ClampMin = "0"))
	float RechargePerSecond = 40.0f;

	float CurrentShield = 0.0f;
	float RechargeDelayRemaining = 0.0f;
	bool bRecharging = false;
	bool bDisabled = false;
};
