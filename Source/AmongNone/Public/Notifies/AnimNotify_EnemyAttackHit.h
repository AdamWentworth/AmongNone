#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimNotifies/AnimNotify.h"
#include "AnimNotify_EnemyAttackHit.generated.h"

/** Place on the frame the jaws connect in the bite / lunge-bite animations. */
UCLASS(meta = (DisplayName = "Enemy Attack Hit"))
class UAnimNotify_EnemyAttackHit : public UAnimNotify
{
	GENERATED_BODY()

public:
	virtual void Notify(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, const FAnimNotifyEventReference& EventReference) override;
	virtual FString GetNotifyName_Implementation() const override { return TEXT("Enemy Attack Hit"); }
};
