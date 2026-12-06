#include "Character/EnemyCharacter.h"

#include "AIController.h"
#include "Components/EnemyCombatComponent.h"
#include "AI/EnemyAIController.h"
#include "Animation/AnimInstance.h"
#include "BrainComponent.h"
#include "Components/AudioComponent.h"
#include "Components/CapsuleComponent.h"
#include "Components/HealthComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Sound/SoundBase.h"
#include "TimerManager.h"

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

	Voice = CreateDefaultSubobject<UAudioComponent>(TEXT("Voice"));
	Voice->SetupAttachment(GetRootComponent());
	Voice->bAutoActivate = false;
}

void AEnemyCharacter::BeginPlay()
{
	Super::BeginPlay();
	SetWanderSpeed();

	Health->OnDeath.AddDynamic(this, &AEnemyCharacter::HandleDeath);
	Combat->OnAttackStarted.AddUObject(this, &AEnemyCharacter::PlayAttackVoice);
	ScheduleCall(2.0f, 5.0f);
}

void AEnemyCharacter::SetWanderSpeed()
{
	GetCharacterMovement()->MaxWalkSpeed = WanderSpeed;
	SetPursuing(false);
}

void AEnemyCharacter::SetChaseSpeed()
{
	GetCharacterMovement()->MaxWalkSpeed = ChaseSpeed;
	SetPursuing(true);
}

void AEnemyCharacter::SetPursuing(bool bNewPursuing)
{
	if (bPursuing == bNewPursuing || bIsDead)
	{
		return;
	}
	bPursuing = bNewPursuing;
	if (Voice->GetSound() != AttackSound)
	{
		Voice->Stop();
	}
	if (bPursuing)
	{
		ScheduleCall(0.15f, 0.55f);
	}
	else
	{
		ScheduleCall(4.0f, 7.0f);
	}
}

void AEnemyCharacter::ScheduleCall(float MinDelay, float MaxDelay)
{
	GetWorldTimerManager().ClearTimer(CallTimer);
	if ((bPursuing ? PursuitSound : PatrolSound) && GetNetMode() != NM_DedicatedServer)
	{
		GetWorldTimerManager().SetTimer(CallTimer, this, &AEnemyCharacter::PlayCall,
			FMath::FRandRange(MinDelay, MaxDelay), false);
	}
}

void AEnemyCharacter::PlayCall()
{
	if (!Combat->IsAttacking() && !Voice->IsPlaying())
	{
		Voice->SetSound(bPursuing ? PursuitSound : PatrolSound);
		Voice->Play();
	}
	ScheduleCall(bPursuing ? 3.5f : 6.0f, bPursuing ? 6.0f : 10.0f);
}

void AEnemyCharacter::PlayAttackVoice()
{
	const double Now = GetWorld()->GetTimeSeconds();
	if (!AttackSound || bIsDead || Now < NextAttackVoiceTime || GetNetMode() == NM_DedicatedServer)
	{
		return;
	}
	Voice->Stop();
	Voice->SetSound(AttackSound);
	Voice->Play();
	NextAttackVoiceTime = Now + FMath::FRandRange(1.8f, 2.5f);
}

void AEnemyCharacter::HandleDeath(UHealthComponent* HealthComp)
{
	if (bIsDead)
	{
		return;
	}
	bIsDead = true;
	GetWorldTimerManager().ClearTimer(CallTimer);
	Voice->Stop();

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
