#include "Character/EnemyCharacter.h"

#include "AIController.h"
#include "Components/EnemyCombatComponent.h"
#include "AI/NPCAIController.h"
#include "Animation/AnimInstance.h"
#include "BrainComponent.h"
#include "Components/CapsuleComponent.h"
#include "Components/HealthComponent.h"
#include "GameFramework/CharacterMovementComponent.h"

AEnemyCharacter::AEnemyCharacter()
{
	PrimaryActorTick.bCanEverTick = false;

	AIControllerClass = ANPCAIController::StaticClass();
	AutoPossessAI = EAutoPossessAI::PlacedInWorldOrSpawned;

	bUseControllerRotationYaw = false;
	GetCharacterMovement()->bOrientRotationToMovement = true;
	GetCharacterMovement()->RotationRate = FRotator(0.f, 540.f, 0.f);

	Combat = CreateDefaultSubobject<UEnemyCombatComponent>(TEXT("Combat"));

	Health = CreateDefaultSubobject<UHealthComponent>(TEXT("Health"));
	Health->bDestroyOnDeath = false; // HandleDeath plays the death montage, then the lifespan removes the actor.
}

void AEnemyCharacter::BeginPlay()
{
	Super::BeginPlay();
	SetWanderSpeed();

	Health->OnDeath.AddDynamic(this, &AEnemyCharacter::HandleDeath);
}

void AEnemyCharacter::SetWanderSpeed()
{
	GetCharacterMovement()->MaxWalkSpeed = WanderSpeed;
}

void AEnemyCharacter::SetChaseSpeed()
{
	GetCharacterMovement()->MaxWalkSpeed = ChaseSpeed;
}

void AEnemyCharacter::HandleDeath(UHealthComponent* HealthComp)
{
	Combat->CancelAttack();

	// Shut the AI down so nothing keeps driving a dead pawn.
	if (AAIController* AIC = Cast<AAIController>(GetController()))
	{
		AIC->StopMovement();
		if (UBrainComponent* Brain = AIC->GetBrainComponent())
		{
			Brain->StopLogic(TEXT("Dead"));
		}
		AIC->UnPossess();
		AIC->Destroy();
	}

	GetCharacterMovement()->DisableMovement();
	GetCapsuleComponent()->SetCollisionEnabled(ECollisionEnabled::NoCollision);

	if (DeathMontage && GetMesh() && GetMesh()->GetAnimInstance())
	{
		GetMesh()->GetAnimInstance()->Montage_Play(DeathMontage);
	}

	SetLifeSpan(CorpseLifetime);
}
