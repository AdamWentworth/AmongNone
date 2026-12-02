// Fill out your copyright notice in the Description page of Project Settings.


#include "AI/NPCAIController.h"

#include "AI/NPCBlackboardKeys.h"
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
ANPCAIController::ANPCAIController()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	SetPerceptionComponent(*CreateDefaultSubobject<UAIPerceptionComponent>(TEXT("AIPerception")));
	SightConfig = CreateDefaultSubobject<UAISenseConfig_Sight>(TEXT("SightConfig"));
}

// Called when the game starts or when spawned
void ANPCAIController::BeginPlay()
{
	Super::BeginPlay();

	// Configured here (not in the constructor) so values set on a Blueprint child are respected.
	ConfigureSight();

	if (UAIPerceptionComponent* Perception = GetPerceptionComponent())
	{
		Perception->OnTargetPerceptionUpdated.AddDynamic(this, &ANPCAIController::HandleSightSense);
	}
}

void ANPCAIController::OnPossess(APawn* InPawn)
{
	Super::OnPossess(InPawn);

	// The behavior tree is assigned on the enemy character, so each enemy type can use its own.
	const AEnemyCharacter* Enemy = Cast<AEnemyCharacter>(InPawn);
	if (Enemy && Enemy->GetBehaviorTree())
	{
		RunBehaviorTree(Enemy->GetBehaviorTree());
	}
}

void ANPCAIController::OnUnPossess()
{
	GetWorldTimerManager().ClearTimer(LoseTargetTimer);
	Super::OnUnPossess();
}

void ANPCAIController::ConfigureSight()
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

void ANPCAIController::HandleSightSense(AActor* Actor, FAIStimulus Stimulus)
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
		// Gained sight of player: cancel any pending "lose target" timer and start chasing.
		GetWorldTimerManager().ClearTimer(LoseTargetTimer);

		BB->SetValueAsObject(NPCBBKeys::TargetActor, Player);
		BB->SetValueAsVector(NPCBBKeys::LastKnownLocation, Stimulus.StimulusLocation);

		if (Enemy)
		{
			Enemy->SetChaseSpeed();
		}
	}
	else
	{
		// Lost sight: remember where, but keep chasing until the grace period runs out.
		BB->SetValueAsVector(NPCBBKeys::LastKnownLocation, Stimulus.StimulusLocation);

		GetWorldTimerManager().SetTimer(LoseTargetTimer, this, &ANPCAIController::LoseTarget, LoseTargetDelay, false);
	}
}

void ANPCAIController::LoseTarget()
{
	if (UBlackboardComponent* BB = GetBlackboardComponent())
	{
		BB->ClearValue(NPCBBKeys::TargetActor);
	}

	if (AEnemyCharacter* Enemy = Cast<AEnemyCharacter>(GetPawn()))
	{
		Enemy->SetWanderSpeed();
	}
}

// Called every frame
void ANPCAIController::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}
