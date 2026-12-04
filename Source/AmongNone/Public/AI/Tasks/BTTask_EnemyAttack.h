#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/Tasks/BTTask_BlackboardBase.h"
#include "BTTask_EnemyAttack.generated.h"

class UEnemyCombatComponent;

UENUM(BlueprintType)
enum class EEnemyAttackType : uint8
{
	Bite,
	LungeBite
};


UCLASS()
class AMONGNONE_API UBTTask_EnemyAttack : public UBTTask_BlackboardBase
{
	GENERATED_BODY()

public:
	UBTTask_EnemyAttack();

	UPROPERTY(EditAnywhere, Category = "Attack")
	EEnemyAttackType AttackType = EEnemyAttackType::LungeBite;

protected:
	virtual EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) override;
	virtual EBTNodeResult::Type AbortTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) override;
	virtual FString GetStaticDescription() const override;

private:
	void HandleAttackFinished(bool bCompleted);

	// bCreateNodeInstance = true, so per-AI state can live on the node.
	TWeakObjectPtr<UBehaviorTreeComponent> CachedOwnerComp;
	TWeakObjectPtr<UEnemyCombatComponent> CachedCombat;
	FDelegateHandle FinishedHandle;
};
