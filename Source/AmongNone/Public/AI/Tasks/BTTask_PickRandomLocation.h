#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/Tasks/BTTask_BlackboardBase.h"
#include "BTTask_PickRandomLocation.generated.h"


UCLASS()
class AMONGNONE_API UBTTask_PickRandomLocation : public UBTTask_BlackboardBase
{
	GENERATED_BODY()

public:
	UBTTask_PickRandomLocation();

	UPROPERTY(EditAnywhere, Category = "Wander", meta = (ClampMin = "0"))
	float Radius = 1500.f;

protected:
	virtual EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) override;
	virtual FString GetStaticDescription() const override;
};
