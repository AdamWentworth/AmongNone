#include "Character/PlayerCharacter.h"

#include "Camera/CameraComponent.h"
#include "Character/EnemyCharacter.h"
#include "Components/CapsuleComponent.h"
#include "Components/HealthComponent.h"
#include "Components/InventoryComponent.h"
#include "Components/ShieldComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "DrawDebugHelpers.h"
#include "EnhancedInputComponent.h"
#include "Engine/Engine.h"
#include "Engine/World.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/PlayerController.h"
#include "GameFramework/SpringArmComponent.h"
#include "InputActionValue.h"
#include "Interactable/Interactable.h"
#include "Interactable/Reactor.h"
#include "Kismet/GameplayStatics.h"
#include "Sound/SoundBase.h"
#include "Weapon/CannonShotEffect.h"

APlayerCharacter::APlayerCharacter()
{
	GetCapsuleComponent()->InitCapsuleSize(34.0f, 92.5f);

	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = true;
	bUseControllerRotationRoll = false;

	GetCharacterMovement()->bOrientRotationToMovement = false;
	GetCharacterMovement()->MaxWalkSpeed = 500.0f;
	GetCharacterMovement()->JumpZVelocity = 550.0f;
	GetCharacterMovement()->AirControl = 0.30f;

	CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
	CameraBoom->SetupAttachment(GetRootComponent());
	CameraBoom->TargetArmLength = 300.0f;
	CameraBoom->SetRelativeLocation(FVector(0.0f, 0.0f, 65.0f));
	CameraBoom->SocketOffset = FVector(0.0f, 72.0f, 0.0f);
	CameraBoom->bUsePawnControlRotation = true;

	FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
	FollowCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);
	FollowCamera->bUsePawnControlRotation = false;

	InventoryComponent = CreateDefaultSubobject<UInventoryComponent>(TEXT("InventoryComponent"));
	HealthComponent = CreateDefaultSubobject<UHealthComponent>(TEXT("HealthComponent"));
	HealthComponent->SetDestroyOwnerOnDeath(false);
	ShieldComponent = CreateDefaultSubobject<UShieldComponent>(TEXT("ShieldComponent"));
}

void APlayerCharacter::BeginPlay()
{
	Super::BeginPlay();

	NormalWalkSpeed = GetCharacterMovement()->MaxWalkSpeed;
	HealthComponent->OnDeath.AddDynamic(this, &APlayerCharacter::HandleDeath);
}

void APlayerCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	if (UEnhancedInputComponent* Input = Cast<UEnhancedInputComponent>(PlayerInputComponent))
	{
		if (MoveAction)
		{
			Input->BindAction(MoveAction, ETriggerEvent::Triggered, this, &APlayerCharacter::Move);
			Input->BindAction(MoveAction, ETriggerEvent::Completed, this, &APlayerCharacter::StopMoving);
			Input->BindAction(MoveAction, ETriggerEvent::Canceled, this, &APlayerCharacter::StopMoving);
		}
		if (LookAction)
		{
			Input->BindAction(LookAction, ETriggerEvent::Triggered, this, &APlayerCharacter::Look);
		}
		if (LookGamepadAction)
		{
			Input->BindAction(LookGamepadAction, ETriggerEvent::Triggered, this, &APlayerCharacter::LookGamepad);
		}
		if (InteractAction)
		{
			Input->BindAction(InteractAction, ETriggerEvent::Completed, this, &APlayerCharacter::Interact);
		}
		if (AimAction)
		{
			Input->BindAction(AimAction, ETriggerEvent::Started, this, &APlayerCharacter::StartAiming);
			Input->BindAction(AimAction, ETriggerEvent::Completed, this, &APlayerCharacter::StopAiming);
			Input->BindAction(AimAction, ETriggerEvent::Canceled, this, &APlayerCharacter::StopAiming);
		}
		if (JumpAction)
		{
			Input->BindAction(JumpAction, ETriggerEvent::Started, this, &APlayerCharacter::StartJumping);
		}
		if (SprintAction)
		{
			Input->BindAction(SprintAction, ETriggerEvent::Started, this, &APlayerCharacter::StartSprinting);
			Input->BindAction(SprintAction, ETriggerEvent::Completed, this, &APlayerCharacter::StopSprinting);
			Input->BindAction(SprintAction, ETriggerEvent::Canceled, this, &APlayerCharacter::StopSprinting);
		}
	}
}

void APlayerCharacter::StartAiming()
{
	if (bIsAiming || bIsDead)
	{
		return;
	}

	if (AimBlend == 0.0f)
	{
		NormalCameraDistance = CameraBoom->TargetArmLength;
		NormalFieldOfView = FollowCamera->FieldOfView;
	}
	bIsAiming = true;
	UpdateMovementSpeed();
}

void APlayerCharacter::StopAiming()
{
	if (bIsAiming)
	{
		bIsAiming = false;
		UpdateMovementSpeed();
	}
}

void APlayerCharacter::UnPossessed()
{
	StopMoving();
	StopSprinting();
	StopAiming();
	Super::UnPossessed();
}

void APlayerCharacter::OnJumped_Implementation()
{
	Super::OnJumped_Implementation();

	UCharacterMovementComponent* Movement = GetCharacterMovement();
	if (Movement->IsFalling() && !bUsingJumpGravity)
	{
		GravityScaleBeforeJump = Movement->GravityScale;
		Movement->GravityScale *= JumpGravityMultiplier;
		bUsingJumpGravity = true;
	}
}

void APlayerCharacter::OnMovementModeChanged(EMovementMode PreviousMovementMode, uint8 PreviousCustomMode)
{
	UCharacterMovementComponent* Movement = GetCharacterMovement();
	if (bUsingJumpGravity && !Movement->IsFalling())
	{
		Movement->GravityScale = GravityScaleBeforeJump;
		bUsingJumpGravity = false;
	}

	Super::OnMovementModeChanged(PreviousMovementMode, PreviousCustomMode);
}

void APlayerCharacter::Landed(const FHitResult& Hit)
{
	Super::Landed(Hit);

	if (bIsDead)
	{
		GetCharacterMovement()->DisableMovement();
	}
}

void APlayerCharacter::HandleDeath(UHealthComponent* Component)
{
	bIsDead = true;
	StopJumping();
	StopMoving();
	StopSprinting();
	StopAiming();
	ConsumeMovementInputVector();

	UCharacterMovementComponent* Movement = GetCharacterMovement();
	if (Movement->IsFalling())
	{
		Movement->Velocity.X = 0.0f;
		Movement->Velocity.Y = 0.0f;
	}
	else
	{
		Movement->DisableMovement();
	}
	if (APlayerController* PlayerController = Cast<APlayerController>(GetController()))
	{
		DisableInput(PlayerController);
	}
	
	// Stop the reactor countdown so it can't resolve into a win after death
	if (AReactor* Reactor = Cast<AReactor>(UGameplayStatics::GetActorOfClass(this, AReactor::StaticClass())))
	{
		Reactor->NotifyPlayerDied();
	}
}

void APlayerCharacter::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	const float TargetBlend = bIsAiming ? 1.0f : 0.0f;
	if (AimBlend == TargetBlend)
	{
		return;
	}

	constexpr float AimTransitionSeconds = 0.18f;
	AimBlend = FMath::FInterpConstantTo(AimBlend, TargetBlend, DeltaSeconds, 1.0f / AimTransitionSeconds);
	const float CameraBlend = FMath::SmoothStep(0.0f, 1.0f, AimBlend);
	CameraBoom->TargetArmLength = NormalCameraDistance * FMath::Lerp(1.0f, AimCameraDistanceMultiplier, CameraBlend);
	FollowCamera->SetFieldOfView(FMath::Lerp(NormalFieldOfView, FMath::Min(NormalFieldOfView, AimFieldOfView), CameraBlend));
}

void APlayerCharacter::Move(const FInputActionValue& Value)
{
	if (!Controller || bIsDead)
	{
		return;
	}

	const FVector2D Axis = Value.Get<FVector2D>().GetClampedToMaxSize(1.0f);
	const bool bForward = Axis.Y > KINDA_SMALL_NUMBER && Axis.Y >= FMath::Abs(Axis.X);
	if (bMovingForward != bForward)
	{
		bMovingForward = bForward;
		UpdateMovementSpeed();
	}
	const FRotator ViewYaw(0.0f, Controller->GetControlRotation().Yaw, 0.0f);
	AddMovementInput(ViewYaw.Vector(), Axis.Y);
	AddMovementInput(FRotationMatrix(ViewYaw).GetUnitAxis(EAxis::Y), Axis.X);
}

void APlayerCharacter::StopMoving()
{
	bMovingForward = false;
	UpdateMovementSpeed();
}

void APlayerCharacter::StartJumping()
{
	if (!bIsDead)
	{
		Jump();
	}
}

void APlayerCharacter::StartSprinting()
{
	if (!bIsDead)
	{
		bWantsToSprint = true;
		UpdateMovementSpeed();
	}
}

void APlayerCharacter::StopSprinting()
{
	bWantsToSprint = false;
	UpdateMovementSpeed();
}

void APlayerCharacter::UpdateMovementSpeed()
{
	const float Multiplier = bIsAiming ? AimMovementMultiplier
		: (bWantsToSprint && bMovingForward ? SprintSpeedMultiplier : 1.0f);
	GetCharacterMovement()->MaxWalkSpeed = NormalWalkSpeed * Multiplier;
}

void APlayerCharacter::Look(const FInputActionValue& Value)
{
	const FVector2D Axis = Value.Get<FVector2D>();
	const float Scale = MouseLookSensitivity * FMath::Lerp(1.0f, AimLookMultiplier, AimBlend);
	AddControllerYawInput(Axis.X * Scale);
	AddControllerPitchInput(Axis.Y * Scale);
}

void APlayerCharacter::LookGamepad(const FInputActionValue& Value)
{
	const FVector2D Axis = Value.Get<FVector2D>();
	const float Scale = GamepadLookRate * GetWorld()->GetDeltaSeconds() * FMath::Lerp(1.0f, AimLookMultiplier, AimBlend);
	AddControllerYawInput(Axis.X * Scale);
	AddControllerPitchInput(-Axis.Y * Scale);
}

void APlayerCharacter::FireCannon(const FVector& ViewLocation, const FVector& ViewDirection)
{
	if (bIsDead)
	{
		return;
	}

	static const FName MuzzleBone(TEXT("cannon_muzzle"));
	UWorld* World = GetWorld();
	const double ShotTime = World->GetTimeSeconds();
	if (ShotTime < NextCannonShotTime || !GetMesh()->DoesSocketExist(MuzzleBone))
	{
		return;
	}
	NextCannonShotTime = ShotTime + CannonShotInterval;

	const FCollisionQueryParams TraceParams(SCENE_QUERY_STAT(PlayerCannon), true, this);
	const FCollisionQueryParams TargetTraceParams(SCENE_QUERY_STAT(PlayerCannonTargets), false, this);
	const FCollisionObjectQueryParams PawnObjects(ECC_Pawn);
	const auto TraceCannon = [&](const FVector& Start, const FVector& End, FHitResult& Hit)
	{
		World->LineTraceSingleByChannel(Hit, Start, End, ECC_Visibility, TraceParams);

		// Keep the existing wall checks and test enemy capsules up to the first obstruction.
		const FVector TargetEnd = Hit.bBlockingHit ? Hit.ImpactPoint : End;
		TArray<FHitResult> PawnHits;
		World->LineTraceMultiByObjectType(PawnHits, Start, TargetEnd, PawnObjects, TargetTraceParams);
		for (const FHitResult& PawnHit : PawnHits)
		{
			if (Cast<AEnemyCharacter>(PawnHit.GetActor()))
			{
				Hit = PawnHit;
				Hit.bBlockingHit = true;
				break;
			}
		}
		return Hit.bBlockingHit;
	};

	const double CameraToPlayer = FVector::DotProduct(GetActorLocation() - ViewLocation, ViewDirection);
	const FVector AimStart = ViewLocation + ViewDirection * FMath::Max(CameraToPlayer, 0.0);
	const FVector AimEnd = AimStart + ViewDirection * CannonRange;
	FHitResult AimHit;
	TraceCannon(AimStart, AimEnd, AimHit);
	const FVector AimPoint = AimHit.bBlockingHit ? AimHit.ImpactPoint : AimEnd;

	FVector Muzzle = GetMesh()->GetSocketLocation(MuzzleBone);
	FVector ShotEnd = Muzzle;
	FVector ShotDirection = ViewDirection;
	FHitResult Hit;
	// The animated barrel can reach through a wall before the player capsule reaches it.
	if (World->LineTraceSingleByChannel(Hit, GetActorLocation(), Muzzle, ECC_Visibility, TraceParams))
	{
		ShotEnd = Hit.ImpactPoint;
		Muzzle = ShotEnd + Hit.ImpactNormal * 2.0;
	}
	else
	{
		const FVector ToAim = AimPoint - Muzzle;
		if (FVector::DotProduct(ToAim, ViewDirection) > 0.0)
		{
			ShotDirection = ToAim.GetSafeNormal();
			ShotEnd = Muzzle + ShotDirection * FMath::Min(ToAim.Size() + 1.0, static_cast<double>(CannonRange));
			if (TraceCannon(Muzzle, ShotEnd, Hit))
			{
				ShotEnd = Hit.ImpactPoint;
			}
		}
	}

	FActorSpawnParameters SpawnParams;
	SpawnParams.Owner = this;
	SpawnParams.Instigator = this;
	if (ACannonShotEffect* Effect = World->SpawnActor<ACannonShotEffect>(Muzzle, ShotDirection.Rotation(), SpawnParams))
	{
		Effect->PlayShot(ShotEnd, Hit.bBlockingHit ? Hit.ImpactNormal : FVector::ZeroVector);
	}

	const bool bPlayLocalAudio = IsLocallyControlled();
	if (bPlayLocalAudio && CannonFireSound)
	{
		UGameplayStatics::PlaySound2D(this, CannonFireSound, 1.0f, 1.0f, 0.0f, nullptr, this, false);
	}

	AActor* HitActor = Hit.GetActor();
	if (HasAuthority() && Hit.bBlockingHit && HitActor)
	{
		const UHealthComponent* EnemyHealth = nullptr;
		if (bPlayLocalAudio && EmbermawHitSound && HitActor->IsA<AEnemyCharacter>())
		{
			EnemyHealth = HitActor->FindComponentByClass<UHealthComponent>();
		}

		const float HealthBeforeHit = EnemyHealth ? EnemyHealth->GetHealth() : 0.0f;
		UGameplayStatics::ApplyPointDamage(HitActor, CannonDamage, ShotDirection, Hit, GetController(), this, nullptr);
		if (IsValid(EnemyHealth) && EnemyHealth->GetHealth() < HealthBeforeHit)
		{
			UGameplayStatics::PlaySound2D(this, EmbermawHitSound, 1.0f, 1.0f, 0.0f, nullptr, this, false);
		}
	}
}

void APlayerCharacter::Interact()
{
	FVector StartLocation;
	FRotator ViewRotation;
	GetActorEyesViewPoint(StartLocation, ViewRotation);

	const FVector EndLocation = StartLocation + ViewRotation.Vector() * InteractDistance;

	FHitResult HitResult;
	FCollisionQueryParams TraceParams;
	TraceParams.AddIgnoredActor(this);

	static const FName IgnoreInteractTag(TEXT("IgnoreInteract"));
	constexpr int32 MaxInteractSweeps = 5;
	
	bool bHit = false;
	for (int32 Attempt = 0; Attempt < MaxInteractSweeps; ++Attempt)
	{
		bHit = GetWorld()->SweepSingleByChannel(
			HitResult,
			StartLocation,
			EndLocation,
			FQuat::Identity,
			ECC_Visibility,
			FCollisionShape::MakeSphere(InteractRadius),
			TraceParams);

		AActor* SweepActor = bHit ? HitResult.GetActor() : nullptr;
		if (!SweepActor || !SweepActor->ActorHasTag(IgnoreInteractTag))
		{
			break;
		}

		// Skip this actor and sweep again from the same start
		TraceParams.AddIgnoredActor(SweepActor);
	}

	// If we ran out of attempts while still hitting a tagged actor, treat it as a miss
	if (bHit && HitResult.GetActor() && HitResult.GetActor()->ActorHasTag(IgnoreInteractTag))
	{
		bHit = false;
	}

	if (bDrawInteractDebug)
	{
		DrawDebugSphere(GetWorld(), bHit ? HitResult.Location : EndLocation, InteractRadius, 12,
			bHit ? FColor::Green : FColor::Red, false, 2.0f);
	}

	if (bDrawInteractDebug && GEngine)
	{
		AActor* DebugHitActor = bHit ? HitResult.GetActor() : nullptr;
		GEngine->AddOnScreenDebugMessage(-1, 2.0f, FColor::Cyan,
			FString::Printf(TEXT("Interact hit: %s"), DebugHitActor ? *DebugHitActor->GetName() : TEXT("nothing")));
	}

	if (!bHit) return;

	AActor* HitActor = HitResult.GetActor();
	if (!HitActor) return;

	if (IInteractable* Interactable = Cast<IInteractable>(HitActor))
	{
		Interactable->Interact(this, HitResult.GetComponent());
	}
}
