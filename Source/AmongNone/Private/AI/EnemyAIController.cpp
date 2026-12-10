// Fill out your copyright notice in the Description page of Project Settings.


#include "AI/EnemyAIController.h"

#include "AI/EnemyBlackboardKeys.h"
#include "BehaviorTree/BehaviorTree.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "Character/EnemyCharacter.h"
#include "Character/PlayerCharacter.h"
#include "Perception/AIPerceptionComponent.h"
#include "Perception/AIPerceptionTypes.h"
#include "Perception/AISense.h"
#include "Perception/AISenseConfig_Sight.h"
#include "Perception/AISense_Sight.h"
#include "TimerManager.h"


// Sets default values
AEnemyAIController::AEnemyAIController()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	SetPerceptionComponent(*CreateDefaultSubobject<UAIPerceptionComponent>(TEXT("AIPerception")));
	SightConfig = CreateDefaultSubobject<UAISenseConfig_Sight>(TEXT("SightConfig"));


	ConfigureSight();
}

// Called when the game starts or when spawned
void AEnemyAIController::BeginPlay()
{
	Super::BeginPlay();

	ConfigureSight();

	if (UAIPerceptionComponent* Perception = GetPerceptionComponent())
	{
		Perception->RequestStimuliListenerUpdate();
		Perception->OnTargetPerceptionUpdated.AddDynamic(this, &AEnemyAIController::HandleSightSense);
	}
}

void AEnemyAIController::OnPossess(APawn* InPawn)
{
	Super::OnPossess(InPawn);

	const AEnemyCharacter* Enemy = Cast<AEnemyCharacter>(InPawn);
	if (Enemy && Enemy->GetBehaviorTree())
	{
		RunBehaviorTree(Enemy->GetBehaviorTree());
	}
}

void AEnemyAIController::OnUnPossess()
{
	GetWorldTimerManager().ClearTimer(LoseTargetTimer);
	Super::OnUnPossess();
}

void AEnemyAIController::ConfigureSight()
{
	UAIPerceptionComponent* Perception = GetPerceptionComponent();
	if (!Perception || !SightConfig)
	{
		return;
	}

	SightConfig->SightRadius = SightRadius;
	SightConfig->LoseSightRadius = LoseSightRadius;
	SightConfig->PeripheralVisionAngleDegrees = PeripheralVisionHalfAngle;
	SightConfig->DetectionByAffiliation.bDetectEnemies = true;
	SightConfig->DetectionByAffiliation.bDetectNeutrals = true;
	SightConfig->DetectionByAffiliation.bDetectFriendlies = true;

	Perception->ConfigureSense(*SightConfig);
	Perception->SetDominantSense(SightConfig->GetSenseImplementation());
}

void AEnemyAIController::HandleSightSense(AActor* Actor, FAIStimulus Stimulus)
{
	FAISenseID SightSenseID = UAISense::GetSenseID<UAISense_Sight>();
	if (Stimulus.Type != SightSenseID)
	{
		return;
	}

	APlayerCharacter* Player = Cast<APlayerCharacter>(Actor);
	if (!Player)
	{
		return;
	}

	UBlackboardComponent* BB = GetBlackboardComponent();
	if (!BB)
	{
		return;
	}

	AEnemyCharacter* Enemy = Cast<AEnemyCharacter>(GetPawn());

	if (Stimulus.WasSuccessfullySensed())
	{
		GetWorldTimerManager().ClearTimer(LoseTargetTimer);

		BB->SetValueAsObject(EnemyBlackboardKeys::TargetActor, Player);
		BB->SetValueAsVector(EnemyBlackboardKeys::LastKnownLocation, Stimulus.StimulusLocation);

		if (Enemy)
		{
			Enemy->SetChaseSpeed();
		}
	}
	else
	{
		BB->SetValueAsVector(EnemyBlackboardKeys::LastKnownLocation, Stimulus.StimulusLocation);

		GetWorldTimerManager().SetTimer(LoseTargetTimer, this, &AEnemyAIController::LoseTarget, LoseTargetDelay, false);
	}
}

void AEnemyAIController::LoseTarget()
{
	if (UBlackboardComponent* BB = GetBlackboardComponent())
	{
		if (const AActor* Target = Cast<AActor>(BB->GetValueAsObject(EnemyBlackboardKeys::TargetActor)))
		{
			BB->SetValueAsVector(EnemyBlackboardKeys::LastKnownLocation, Target->GetActorLocation());
		}
		BB->ClearValue(EnemyBlackboardKeys::TargetActor);
	}

	if (AEnemyCharacter* Enemy = Cast<AEnemyCharacter>(GetPawn()))
	{
		Enemy->SetWanderSpeed();
	}
}

// Called every frame
void AEnemyAIController::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}