#include "AI/Tasks/BTTask_EnemyAttack.h"

#include "AIController.h"
#include "Components/EnemyCombatComponent.h"
#include "BehaviorTree/BehaviorTreeComponent.h"
#include "BehaviorTree/BlackboardComponent.h"

UBTTask_EnemyAttack::UBTTask_EnemyAttack()
{
	NodeName = TEXT("Enemy Attack");
	bCreateNodeInstance = true;

	BlackboardKey.AddObjectFilter(this, GET_MEMBER_NAME_CHECKED(UBTTask_EnemyAttack, BlackboardKey), AActor::StaticClass());
	BlackboardKey.SelectedKeyName = FName(TEXT("TargetActor"));
}

EBTNodeResult::Type UBTTask_EnemyAttack::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	const AAIController* AIC = OwnerComp.GetAIOwner();
	const APawn* Pawn = AIC ? AIC->GetPawn() : nullptr;
	UEnemyCombatComponent* Combat = Pawn ? Pawn->FindComponentByClass<UEnemyCombatComponent>() : nullptr;
	const UBlackboardComponent* BB = OwnerComp.GetBlackboardComponent();
	if (!Combat || !BB)
	{
		return EBTNodeResult::Failed;
	}

	AActor* Target = Cast<AActor>(BB->GetValueAsObject(BlackboardKey.SelectedKeyName));
	if (!Target)
	{
		return EBTNodeResult::Failed;
	}

	CachedOwnerComp = &OwnerComp;
	CachedCombat = Combat;
	FinishedHandle = Combat->OnAttackFinished.AddUObject(this, &UBTTask_EnemyAttack::HandleAttackFinished);

	const bool bStarted = (AttackType == EEnemyAttackType::Bite) ? Combat->StartBite(Target) : Combat->StartLungeBite(Target);
	if (!bStarted)
	{
		Combat->OnAttackFinished.Remove(FinishedHandle);
		return EBTNodeResult::Failed;
	}

	return EBTNodeResult::InProgress;
}

EBTNodeResult::Type UBTTask_EnemyAttack::AbortTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	if (UEnemyCombatComponent* Combat = CachedCombat.Get())
	{
		Combat->OnAttackFinished.Remove(FinishedHandle);
		Combat->CancelAttack();
	}
	return EBTNodeResult::Aborted;
}

void UBTTask_EnemyAttack::HandleAttackFinished(bool bCompleted)
{
	if (UEnemyCombatComponent* Combat = CachedCombat.Get())
	{
		Combat->OnAttackFinished.Remove(FinishedHandle);
	}

	if (UBehaviorTreeComponent* OwnerComp = CachedOwnerComp.Get())
	{
		FinishLatentTask(*OwnerComp, bCompleted ? EBTNodeResult::Succeeded : EBTNodeResult::Failed);
	}
}

FString UBTTask_EnemyAttack::GetStaticDescription() const
{
	const TCHAR* Type = (AttackType == EEnemyAttackType::Bite) ? TEXT("Bite (in place)") : TEXT("Lunge Bite");
	return FString::Printf(TEXT("%s\n%s"), Type, *Super::GetStaticDescription());
}
