#include "AI/Services/BTService_UpdateCombatState.h"

#include "AIController.h"
#include "Components/EnemyCombatComponent.h"
#include "BehaviorTree/BehaviorTreeComponent.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "BehaviorTree/BlackboardData.h"

UBTService_UpdateCombatState::UBTService_UpdateCombatState()
{
	NodeName = TEXT("Update Combat State");
	Interval = 0.1f;
	RandomDeviation = 0.02f;

	TargetKey.AddObjectFilter(this, GET_MEMBER_NAME_CHECKED(UBTService_UpdateCombatState, TargetKey), AActor::StaticClass());
	InRangeKey.AddBoolFilter(this, GET_MEMBER_NAME_CHECKED(UBTService_UpdateCombatState, InRangeKey));
	OnTopKey.AddBoolFilter(this, GET_MEMBER_NAME_CHECKED(UBTService_UpdateCombatState, OnTopKey));

	TargetKey.SelectedKeyName = FName(TEXT("TargetActor"));
	InRangeKey.SelectedKeyName = FName(TEXT("bInAttackRange"));
	OnTopKey.SelectedKeyName = FName(TEXT("bOnTopOfPlayer"));
}

void UBTService_UpdateCombatState::InitializeFromAsset(UBehaviorTree& Asset)
{
	Super::InitializeFromAsset(Asset);

	if (const UBlackboardData* BBAsset = GetBlackboardAsset())
	{
		TargetKey.ResolveSelectedKey(*BBAsset);
		InRangeKey.ResolveSelectedKey(*BBAsset);
		OnTopKey.ResolveSelectedKey(*BBAsset);
	}
}

void UBTService_UpdateCombatState::TickNode(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds)
{
	Super::TickNode(OwnerComp, NodeMemory, DeltaSeconds);

	UBlackboardComponent* BB = OwnerComp.GetBlackboardComponent();
	const AAIController* AIC = OwnerComp.GetAIOwner();
	const APawn* Pawn = AIC ? AIC->GetPawn() : nullptr;
	const UEnemyCombatComponent* Combat = Pawn ? Pawn->FindComponentByClass<UEnemyCombatComponent>() : nullptr;
	if (!BB || !Combat)
	{
		return;
	}

	const AActor* Target = Cast<AActor>(BB->GetValueAsObject(TargetKey.SelectedKeyName));

	BB->SetValueAsBool(InRangeKey.SelectedKeyName, Target && Combat->IsTargetInLungeRange(Target));
	BB->SetValueAsBool(OnTopKey.SelectedKeyName, Target && Combat->IsTargetOnTop(Target));
}
