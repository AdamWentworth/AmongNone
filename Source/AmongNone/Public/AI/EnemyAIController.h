// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BaseAIController.h"
#include "EnemyAIController.generated.h"

struct FAIStimulus;
class UAISenseConfig_Sight;

UCLASS()
class AMONGNONE_API AEnemyAIController : public ABaseAIController
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	AEnemyAIController();

	// Called every frame
	virtual void Tick(float DeltaTime) override;

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	virtual void OnPossess(APawn* InPawn) override;
	virtual void OnUnPossess() override;

	UFUNCTION(BlueprintCallable, Category = "AI")
	void HandleSightSense(AActor* Actor, FAIStimulus Stimulus);

	UPROPERTY(EditDefaultsOnly, Category = "AI|Perception")
	float SightRadius = 1500.f;

	UPROPERTY(EditDefaultsOnly, Category = "AI|Perception")
	float LoseSightRadius = 1800.f;

	UPROPERTY(EditDefaultsOnly, Category = "AI|Perception")
	float PeripheralVisionHalfAngle = 90.f;

	UPROPERTY(EditDefaultsOnly, Category = "AI|Perception")
	float LoseTargetDelay = 2.0f;

private:
	void ConfigureSight();
	void LoseTarget();

	UPROPERTY()
	TObjectPtr<UAISenseConfig_Sight> SightConfig;

	FTimerHandle LoseTargetTimer;
};
