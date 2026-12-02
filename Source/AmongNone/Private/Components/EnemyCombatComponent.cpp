#include "Components/EnemyCombatComponent.h"

#include "Animation/AnimInstance.h"
#include "Character/PlayerCharacter.h"
#include "Components/CapsuleComponent.h"
#include "Engine/OverlapResult.h"
#include "Engine/World.h"
#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Kismet/GameplayStatics.h"

UEnemyCombatComponent::UEnemyCombatComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
}

static float GetCapsuleRadius(const AActor* Actor)
{
	const ACharacter* Char = Cast<ACharacter>(Actor);
	return Char ? Char->GetCapsuleComponent()->GetScaledCapsuleRadius() : 0.f;
}

float UEnemyCombatComponent::GetSurfaceDistanceTo(const AActor* Target) const
{
	if (!GetOwner() || !Target)
	{
		return TNumericLimits<float>::Max();
	}

	const float CenterDist = FVector::Dist2D(GetOwner()->GetActorLocation(), Target->GetActorLocation());
	return FMath::Max(0.f, CenterDist - GetCapsuleRadius(GetOwner()) - GetCapsuleRadius(Target));
}

bool UEnemyCombatComponent::IsTargetOnTop(const AActor* Target) const
{
	if (!GetOwner() || !Target)
	{
		return false;
	}

	const float HeightDiff = FMath::Abs(GetOwner()->GetActorLocation().Z - Target->GetActorLocation().Z);
	return GetSurfaceDistanceTo(Target) <= OnTopRange && HeightDiff <= OnTopMaxHeightDifference;
}

bool UEnemyCombatComponent::IsTargetInLungeRange(const AActor* Target) const
{
	return Target && GetSurfaceDistanceTo(Target) <= LungeRange;
}

bool UEnemyCombatComponent::StartBite(AActor* Target)
{
	FaceTarget(Target);
	return PlayAttackMontage(BiteMontage, BiteDamage);
}

bool UEnemyCombatComponent::StartLungeBite(AActor* Target)
{
	FaceTarget(Target);
	if (!PlayAttackMontage(LungeBiteMontage, LungeDamage))
	{
		return false;
	}

	if (bLaunchInsteadOfRootMotion)
	{
		if (ACharacter* Char = Cast<ACharacter>(GetOwner()))
		{
			Char->LaunchCharacter(Char->GetActorForwardVector() * LungeLaunchSpeed + FVector(0.f, 0.f, LungeLaunchUpSpeed), true, true);
		}
	}
	return true;
}

void UEnemyCombatComponent::CancelAttack()
{
	if (!bAttacking)
	{
		return;
	}

	// Clear state first so the blend-out callback is ignored and a new attack can start immediately.
	UAnimMontage* Montage = ActiveMontage;
	ActiveMontage = nullptr;
	bAttacking = false;

	if (const ACharacter* Char = Cast<ACharacter>(GetOwner()))
	{
		if (UAnimInstance* Anim = Char->GetMesh() ? Char->GetMesh()->GetAnimInstance() : nullptr)
		{
			Anim->Montage_Stop(0.15f, Montage);
		}
	}
}

bool UEnemyCombatComponent::PlayAttackMontage(UAnimMontage* Montage, float Damage)
{
	ACharacter* Char = Cast<ACharacter>(GetOwner());
	if (!Char || !Montage || bAttacking)
	{
		return false;
	}

	UAnimInstance* Anim = Char->GetMesh() ? Char->GetMesh()->GetAnimInstance() : nullptr;
	if (!Anim)
	{
		return false;
	}

	// Kill sprint momentum so the bite doesn't slide.
	Char->GetCharacterMovement()->StopMovementImmediately();

	if (Anim->Montage_Play(Montage) <= 0.f)
	{
		return false;
	}

	ActiveMontage = Montage;
	CurrentDamage = Damage;
	bHitApplied = false;
	bAttacking = true;

	FOnMontageBlendingOutStarted BlendOutDelegate;
	BlendOutDelegate.BindUObject(this, &UEnemyCombatComponent::HandleMontageBlendingOut);
	Anim->Montage_SetBlendingOutDelegate(BlendOutDelegate, Montage);
	return true;
}

void UEnemyCombatComponent::FaceTarget(const AActor* Target) const
{
	if (!GetOwner() || !Target)
	{
		return;
	}

	FVector ToTarget = Target->GetActorLocation() - GetOwner()->GetActorLocation();
	ToTarget.Z = 0.f;
	if (!ToTarget.IsNearlyZero())
	{
		GetOwner()->SetActorRotation(ToTarget.Rotation());
	}
}

void UEnemyCombatComponent::HandleMontageBlendingOut(UAnimMontage* Montage, bool bInterrupted)
{
	if (Montage != ActiveMontage)
	{
		return;
	}

	ActiveMontage = nullptr;
	bAttacking = false;
	OnAttackFinished.Broadcast(!bInterrupted);
}

void UEnemyCombatComponent::ApplyAttackHit()
{
	APawn* OwnerPawn = Cast<APawn>(GetOwner());
	if (!OwnerPawn || !bAttacking || bHitApplied || !GetWorld())
	{
		return;
	}

	const FVector Origin = OwnerPawn->GetActorLocation() + OwnerPawn->GetActorForwardVector() * HitForwardOffset;

	TArray<FOverlapResult> Overlaps;
	const FCollisionObjectQueryParams ObjectParams(ECC_Pawn);
	const FCollisionQueryParams QueryParams(SCENE_QUERY_STAT(EnemyAttackHit), false, OwnerPawn);

	GetWorld()->OverlapMultiByObjectType(Overlaps, Origin, FQuat::Identity, ObjectParams,
		FCollisionShape::MakeSphere(HitRadius), QueryParams);

	for (const FOverlapResult& Overlap : Overlaps)
	{
		if (APlayerCharacter* Player = Cast<APlayerCharacter>(Overlap.GetActor()))
		{
			bHitApplied = true;
			UGameplayStatics::ApplyDamage(Player, CurrentDamage, OwnerPawn->GetController(), OwnerPawn, nullptr);
			break;
		}
	}
}
