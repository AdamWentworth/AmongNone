#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "EnemyCharacter.generated.h"

class UAnimMontage;
class UBehaviorTree;
class UEnemyCombatComponent;
class UHealthComponent;


UCLASS()
class AMONGNONE_API AEnemyCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	AEnemyCharacter();

	UFUNCTION(BlueprintCallable, Category = "Enemy|Movement")
	void SetWanderSpeed();

	UFUNCTION(BlueprintCallable, Category = "Enemy|Movement")
	void SetChaseSpeed();

	UEnemyCombatComponent* GetCombat() const { return Combat; }
	UHealthComponent* GetHealth() const { return Health; }
	UBehaviorTree* GetBehaviorTree() const { return BehaviorTree; }

protected:
	virtual void BeginPlay() override;

	UFUNCTION()
	void HandleDeath(UHealthComponent* HealthComp);

	/** Run by ANPCAIController when it possesses this enemy. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Enemy|AI")
	TObjectPtr<UBehaviorTree> BehaviorTree;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UEnemyCombatComponent> Combat;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UHealthComponent> Health;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Enemy|Movement")
	float WanderSpeed = 200.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Enemy|Movement")
	float ChaseSpeed = 600.f;

	/** Create from Anim_Embermaw_Death. Untick "Enable Auto Blend Out" on the montage so it holds its last pose. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Enemy|Death")
	TObjectPtr<UAnimMontage> DeathMontage;

	/** Seconds the corpse stays before the actor is destroyed. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Enemy|Death")
	float CorpseLifetime = 5.f;
};
