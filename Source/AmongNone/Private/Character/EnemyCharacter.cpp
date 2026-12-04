#include "Character/EnemyCharacter.h"

#include "AIController.h"
#include "Components/EnemyCombatComponent.h"
#include "AI/EnemyAIController.h"
#include "Animation/AnimInstance.h"
#include "BrainComponent.h"
#include "Components/CapsuleComponent.h"
#include "Components/HealthComponent.h"
#include "GameFramework/CharacterMovementComponent.h"

AEnemyCharacter::AEnemyCharacter()
{
	PrimaryActorTick.bCanEverTick = false;

	AIControllerClass = AEnemyAIController::StaticClass();
	AutoPossessAI = EAutoPossessAI::PlacedInWorldOrSpawned;

	bUseControllerRotationYaw = false;
	GetCharacterMovement()->bOrientRotationToMovement = true;
	GetCharacterMovement()->RotationRate = FRotator(0.0f, 540.0f, 0.0f);

	Combat = CreateDefaultSubobject<UEnemyCombatComponent>(TEXT("Combat"));

	Health = CreateDefaultSubobject<UHealthComponent>(TEXT("Health"));
	Health->SetDestroyOwnerOnDeath(false);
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
	if (bIsDead)
	{
		return;
	}
	bIsDead = true;

	if (Combat)
	{
		Combat->CancelAttack();
	}
	if (AAIController* AIC = Cast<AAIController>(GetController()))
	{
		AIC->StopMovement();
	}
	DetachFromControllerPendingDestroy();

	GetCharacterMovement()->DisableMovement();
	GetCapsuleComponent()->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	GetMesh()->SetCollisionEnabled(ECollisionEnabled::NoCollision);

	const float DeathLength = DeathMontage ? PlayAnimMontage(DeathMontage) : 0.0f;
	SetLifeSpan(DeathLength + CorpseLifetime);
}
