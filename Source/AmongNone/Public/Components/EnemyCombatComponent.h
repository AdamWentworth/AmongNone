#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "EnemyCombatComponent.generated.h"

class UAnimMontage;

DECLARE_MULTICAST_DELEGATE_OneParam(FOnEnemyAttackFinished, bool);

UCLASS(ClassGroup = (AI), meta = (BlueprintSpawnableComponent))
class AMONGNONE_API UEnemyCombatComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UEnemyCombatComponent();

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Combat|Montages")
	TObjectPtr<UAnimMontage> BiteMontage;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Combat|Montages")
	TObjectPtr<UAnimMontage> LungeBiteMontage;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Combat|Ranges", meta = (ClampMin = "0"))
	float OnTopRange = 80.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Combat|Ranges", meta = (ClampMin = "0"))
	float OnTopMaxHeightDifference = 150.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Combat|Ranges", meta = (ClampMin = "0"))
	float LungeRange = 500.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Combat|Damage")
	float BiteDamage = 10.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Combat|Damage")
	float LungeDamage = 20.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Combat|Damage")
	float HitRadius = 100.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Combat|Damage")
	float HitForwardOffset = 100.0f;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Combat|Damage", meta = (ClampMin = "0"))
	float MaxHitHeightDifference = 50.0f;

	bool IsWithinHitHeight(const AActor* Target) const;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat|Debug")
	bool bDrawDebug = false;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Combat|Lunge")
	bool bLaunchInsteadOfRootMotion = false;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Combat|Lunge", meta = (EditCondition = "bLaunchInsteadOfRootMotion"))
	float LungeLaunchSpeed = 1200.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Combat|Lunge", meta = (EditCondition = "bLaunchInsteadOfRootMotion"))
	float LungeLaunchUpSpeed = 150.0f;

	float GetSurfaceDistanceTo(const AActor* Target) const;
	bool IsTargetOnTop(const AActor* Target) const;
	bool IsTargetInLungeRange(const AActor* Target) const;
	
	void DrawDebugRanges(const AActor* Target) const;

	bool StartBite(AActor* Target);
	bool StartLungeBite(AActor* Target);
	void CancelAttack();
	bool IsAttacking() const { return bAttacking; }

	UFUNCTION(BlueprintCallable, Category = "Combat")
	void ApplyAttackHit();

	FSimpleMulticastDelegate OnAttackStarted;
	FOnEnemyAttackFinished OnAttackFinished;

private:
	bool PlayAttackMontage(UAnimMontage* Montage, float Damage);
	void FaceTarget(const AActor* Target) const;
	void HandleMontageBlendingOut(UAnimMontage* Montage, bool bInterrupted);

	UPROPERTY()
	TObjectPtr<UAnimMontage> ActiveMontage;

	bool bAttacking = false;
	bool bHitApplied = false;
	float CurrentDamage = 0.0f;
};
