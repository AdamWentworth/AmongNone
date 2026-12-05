#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "PlayerCharacter.generated.h"

class UCameraComponent;
class UInputAction;
class USpringArmComponent;
class UHealthComponent;
class UInventoryComponent;
class UShieldComponent;
class USoundBase;
struct FInputActionValue;

UCLASS()
class AMONGNONE_API APlayerCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	APlayerCharacter();

	virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;
	virtual void Tick(float DeltaSeconds) override;

	void FireCannon(const FVector& ViewLocation, const FVector& ViewDirection);
	
	// // Access gameplay components
	// UFUNCTION(BlueprintPure, Category = "Components")
	// UHealthComponent* GetHealthComponent() const
	// {
	// 	return HealthComponent;
	// }
	//
	// UFUNCTION(BlueprintPure, Category = "Components")
	// UInventoryComponent* GetInventoryComponent() const
	// {
	// 	return InventoryComponent;
	// }

protected:
	virtual void BeginPlay() override;
	virtual void OnJumped_Implementation() override;
	virtual void OnMovementModeChanged(EMovementMode PreviousMovementMode, uint8 PreviousCustomMode) override;
	virtual void Landed(const FHitResult& Hit) override;
	virtual void UnPossessed() override;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera")
	TObjectPtr<USpringArmComponent> CameraBoom;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera")
	TObjectPtr<UCameraComponent> FollowCamera;
	
	// // Gameplay components
	// UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	// TObjectPtr<UHealthComponent> HealthComponent;
	//
	// UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	// TObjectPtr<UInventoryComponent> InventoryComponent;

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputAction> MoveAction;

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputAction> LookAction;

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputAction> LookGamepadAction;

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputAction> AimAction;

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputAction> InteractAction;

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputAction> JumpAction;

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputAction> SprintAction;

	UPROPERTY(EditDefaultsOnly, Category = "Movement", meta = (ClampMin = "1"))
	float SprintSpeedMultiplier = 1.44f;

	UPROPERTY(EditDefaultsOnly, Category = "Movement", meta = (ClampMin = "0.1", ClampMax = "1"))
	float JumpGravityMultiplier = 0.70f;

	UPROPERTY(EditDefaultsOnly, Category = "Input", meta = (ClampMin = "0"))
	float MouseLookSensitivity = 0.69f;

	UPROPERTY(EditDefaultsOnly, Category = "Input", meta = (ClampMin = "0"))
	float GamepadLookRate = 90.0f;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UInventoryComponent> InventoryComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UHealthComponent> HealthComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UShieldComponent> ShieldComponent;

	// How far in front of the eyes the interact sweep reaches
	UPROPERTY(EditDefaultsOnly, Category = "Interaction", meta = (ClampMin = "0"))
	float InteractDistance = 200.0f;

	// Radius of the sphere swept along that distance
	UPROPERTY(EditDefaultsOnly, Category = "Interaction", meta = (ClampMin = "0"))
	float InteractRadius = 50.0f;

	UPROPERTY(EditDefaultsOnly, Category = "Interaction")
	bool bDrawInteractDebug = false;

	UPROPERTY(EditDefaultsOnly, Category = "Cannon|Aim", meta = (ClampMin = "0", ClampMax = "1"))
	float AimMovementMultiplier = 0.45f;

	UPROPERTY(EditDefaultsOnly, Category = "Cannon|Aim", meta = (ClampMin = "0", ClampMax = "1"))
	float AimLookMultiplier = 0.60f;

	UPROPERTY(EditDefaultsOnly, Category = "Cannon|Aim", meta = (ClampMin = "0.1", ClampMax = "1"))
	float AimCameraDistanceMultiplier = 0.70f;

	UPROPERTY(EditDefaultsOnly, Category = "Cannon|Aim", meta = (ClampMin = "5", ClampMax = "170", Units = "deg"))
	float AimFieldOfView = 65.0f;

	UPROPERTY(EditDefaultsOnly, Category = "Cannon", meta = (ClampMin = "1", Units = "cm"))
	float CannonRange = 12000.0f;

	UPROPERTY(EditDefaultsOnly, Category = "Cannon", meta = (ClampMin = "0"))
	float CannonDamage = 20.0f;

	UPROPERTY(EditDefaultsOnly, Category = "Cannon", meta = (ClampMin = "0", Units = "s"))
	float CannonShotInterval = 0.16f;

	UPROPERTY(EditDefaultsOnly, Category = "Cannon|Audio")
	TObjectPtr<USoundBase> CannonFireSound;

	UPROPERTY(EditDefaultsOnly, Category = "Cannon|Audio")
	TObjectPtr<USoundBase> EmbermawHitSound;

private:
	void Move(const FInputActionValue& Value);
	void StopMoving();
	void StartJumping();
	void StartSprinting();
	void StopSprinting();
	void UpdateMovementSpeed();
	void Look(const FInputActionValue& Value);
	void LookGamepad(const FInputActionValue& Value);
	void Interact();
	void StartAiming();
	void StopAiming();

	UFUNCTION()
	void OnHealthChanged(UHealthComponent* Component, float Health, float Damage);

	bool bIsAiming = false;
	bool bWantsToSprint = false;
	bool bMovingForward = false;
	bool bIsDead = false;
	bool bUsingJumpGravity = false;
	float AimBlend = 0.0f;
	float GravityScaleBeforeJump = 1.0f;
	float NormalWalkSpeed = 0.0f;
	float NormalCameraDistance = 0.0f;
	float NormalFieldOfView = 0.0f;
	double NextCannonShotTime = 0.0;
};
