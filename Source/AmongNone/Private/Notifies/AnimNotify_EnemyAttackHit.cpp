#include "Notifies/AnimNotify_EnemyAttackHit.h"

#include "Components/EnemyCombatComponent.h"
#include "Components/SkeletalMeshComponent.h"

void UAnimNotify_EnemyAttackHit::Notify(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, const FAnimNotifyEventReference& EventReference)
{
	Super::Notify(MeshComp, Animation, EventReference);

	AActor* Owner = MeshComp ? MeshComp->GetOwner() : nullptr;
	if (!Owner || !Owner->HasAuthority())
	{
		return;
	}

	if (UEnemyCombatComponent* Combat = Owner->FindComponentByClass<UEnemyCombatComponent>())
	{
		Combat->ApplyAttackHit();
	}
}
