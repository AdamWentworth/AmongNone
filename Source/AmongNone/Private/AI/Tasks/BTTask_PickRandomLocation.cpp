#include "AI/Tasks/BTTask_PickRandomLocation.h"

#include "AIController.h"
#include "BehaviorTree/BehaviorTreeComponent.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "NavigationSystem.h"

UBTTask_PickRandomLocation::UBTTask_PickRandomLocation()
{
	NodeName = TEXT("Pick Random Location");

	BlackboardKey.AddVectorFilter(this, GET_MEMBER_NAME_CHECKED(UBTTask_PickRandomLocation, BlackboardKey));
	BlackboardKey.SelectedKeyName = FName(TEXT("WanderLocation"));
}

EBTNodeResult::Type UBTTask_PickRandomLocation::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	const AAIController* AIC = OwnerComp.GetAIOwner();
	const APawn* Pawn = AIC ? AIC->GetPawn() : nullptr;
	UBlackboardComponent* BB = OwnerComp.GetBlackboardComponent();
	if (!Pawn || !BB)
	{
		return EBTNodeResult::Failed;
	}

	UNavigationSystemV1* NavSys = UNavigationSystemV1::GetCurrent(Pawn->GetWorld());
	FNavLocation Result;
	if (!NavSys || !NavSys->GetRandomReachablePointInRadius(Pawn->GetActorLocation(), Radius, Result))
	{
		return EBTNodeResult::Failed;
	}

	BB->SetValueAsVector(BlackboardKey.SelectedKeyName, Result.Location);
	return EBTNodeResult::Succeeded;
}

FString UBTTask_PickRandomLocation::GetStaticDescription() const
{
	return FString::Printf(TEXT("Radius: %.0f\n%s"), Radius, *Super::GetStaticDescription());
}
