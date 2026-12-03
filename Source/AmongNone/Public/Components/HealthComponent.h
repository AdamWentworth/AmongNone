// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "HealthComponent.generated.h"

class AController;
class UDamageType;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FOnHealthChangedSignature, UHealthComponent*, HealthComp, float, Health, float, HealthDeficit);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnDeathSignature, UHealthComponent*, HealthComp);

UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class AMONGNONE_API UHealthComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	// Sets default values for this component's properties
	UHealthComponent();
	
	UPROPERTY(BlueprintAssignable, Category = "Events")
	FOnHealthChangedSignature OnHealthChanged;
	
	UPROPERTY(BlueprintAssignable, Category = "Events")
	FOnDeathSignature OnDeath;
		
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Health")
	bool bDestroyOnDeath = true;
	
	UFUNCTION(BlueprintPure, Category = "Health")
	float GetHealth() const { return CurrentHealth; }

	UFUNCTION(BlueprintPure, Category = "Health")
	float GetMaxHealth() const { return MaxHealth; }
	
	UFUNCTION(BlueprintPure, Category = "Health")
	bool IsDead() const { return CurrentHealth <= 0.0f; }

	void SetDestroyOwnerOnDeath(bool bDestroy) { bDestroyOwnerOnDeath = bDestroy; }

protected:
	// Called when the game starts
	virtual void BeginPlay() override;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Health")
	float MaxHealth = 100.0f;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Health")
	float CurrentHealth;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Health")
	float RecoveryHealth = 5.0f;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Health")
	float RegenHealthAfterDamageTime = 3.0f;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Health")
	float RegenHealthInterval = 2.0f;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Health", meta = (ClampMin = "0", ClampMax = "1"))
	float MaxRegenHealthPercent = 0.7f;
	
	UPROPERTY(EditAnywhere, Category = "Health")
	bool bRegenerateHealth = true;
	
	// Shows the owner's health on screen at the start and after every hit
	UPROPERTY(EditAnywhere, Category = "Health|Debug")
	bool bShowDebugHealth = true;

	void ShowDebugHealth() const;
	
	UFUNCTION()
	void HandleTakeAnyDamage(AActor* DamagedActor, float Damage, const UDamageType* DamageType, AController* InstigatedBy, AActor* DamageCauser);
	
	UFUNCTION()
	void RegenerateHealth();

private:
	bool bDestroyOwnerOnDeath = true;
	float RegenHealthPostDamageTimer = 0.0f;
	
	float RegenTimer = 0.0f;

public:
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType,
	                           FActorComponentTickFunction* ThisTickFunction) override;
};
