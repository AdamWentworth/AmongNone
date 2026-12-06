#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "EnemyCharacter.generated.h"

class UAnimMontage;
class UAudioComponent;
class UBehaviorTree;
class UEnemyCombatComponent;
class UHealthComponent;
class USoundBase;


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
	UBehaviorTree* GetBehaviorTree() const { return BehaviorTree; }
	bool IsDead() const { return bIsDead; }

protected:
	virtual void BeginPlay() override;

	UFUNCTION()
	void HandleDeath(UHealthComponent* HealthComp);

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Enemy|AI")
	TObjectPtr<UBehaviorTree> BehaviorTree;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UEnemyCombatComponent> Combat;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UHealthComponent> Health;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Enemy|Movement")
	float WanderSpeed = 200.0f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Enemy|Movement")
	float ChaseSpeed = 600.0f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Enemy|Death")
	TObjectPtr<UAnimMontage> DeathMontage;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Enemy|Death")
	float CorpseLifetime = 5.0f;

	UPROPERTY(EditDefaultsOnly, Category = "Enemy|Audio")
	TObjectPtr<USoundBase> PatrolSound;

	UPROPERTY(EditDefaultsOnly, Category = "Enemy|Audio")
	TObjectPtr<USoundBase> PursuitSound;

	UPROPERTY(EditDefaultsOnly, Category = "Enemy|Audio")
	TObjectPtr<USoundBase> AttackSound;

private:
	void SetPursuing(bool bNewPursuing);
	void ScheduleCall(float MinDelay, float MaxDelay);
	void PlayCall();
	void PlayAttackVoice();

	UPROPERTY()
	TObjectPtr<UAudioComponent> Voice;

	FTimerHandle CallTimer;
	double NextAttackVoiceTime = 0.0;
	bool bPursuing = false;
	bool bIsDead = false;
};
