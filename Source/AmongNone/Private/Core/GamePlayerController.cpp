#include "Core/GamePlayerController.h"

#include "Character/PlayerCharacter.h"
#include "Components/HealthComponent.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "Engine/Engine.h"
#include "Engine/LocalPlayer.h"
#include "EngineUtils.h"

void AGamePlayerController::ReceivedPlayer()
{
	Super::ReceivedPlayer();

	const ULocalPlayer* LocalPlayer = GetLocalPlayer();
	if (GEngine && LocalPlayer && LocalPlayer->IsPrimaryPlayer() && !PreviousScreenMessages.IsSet())
	{
		// These flags are shared with the editor, so restore their previous values when play ends.
		PreviousScreenMessages = GAreScreenMessagesEnabled;
		bPreviousDebugMessages = GEngine->bEnableOnScreenDebugMessages;
		SetDiagnosticsVisible(false);
	}
}

void AGamePlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();

	if (UEnhancedInputComponent* Input = Cast<UEnhancedInputComponent>(InputComponent))
	{
		Input->BindDebugKey(FInputChord(EKeys::K), IE_Released, this, &AGamePlayerController::ToggleDiagnostics);
		if (FireAction)
		{
			Input->BindAction(FireAction, ETriggerEvent::Started, this, &AGamePlayerController::Fire);
		}
	}

	if (IsLocalPlayerController() && DefaultMappingContext)
	{
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer()))
		{
			Subsystem->AddMappingContext(DefaultMappingContext, 0);
		}
	}
}

void AGamePlayerController::ToggleDiagnostics(FKey Key, FInputActionValue Value)
{
	if (!PreviousScreenMessages.IsSet())
	{
		return;
	}

	SetDiagnosticsVisible(!GAreScreenMessagesEnabled);
	if (GAreScreenMessagesEnabled)
	{
		for (TActorIterator<ACharacter> It(GetWorld()); It; ++It)
		{
			if (const UHealthComponent* Health = It->FindComponentByClass<UHealthComponent>())
			{
				Health->ShowDebugHealth();
			}
		}
	}
}

void AGamePlayerController::SetDiagnosticsVisible(bool bVisible)
{
	GAreScreenMessagesEnabled = bVisible;
	GEngine->bEnableOnScreenDebugMessages = bVisible;
	GEngine->ClearOnScreenDebugMessages();
}

void AGamePlayerController::Fire()
{
	if (APlayerCharacter* ControlledCharacter = Cast<APlayerCharacter>(GetPawn()))
	{
		FVector ViewLocation;
		FRotator ViewRotation;
		GetPlayerViewPoint(ViewLocation, ViewRotation);
		ControlledCharacter->FireCannon(ViewLocation, ViewRotation.Vector());
	}
}

void AGamePlayerController::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	if (PreviousScreenMessages.IsSet() && GEngine)
	{
		GEngine->ClearOnScreenDebugMessages();
		GAreScreenMessagesEnabled = PreviousScreenMessages.GetValue();
		GEngine->bEnableOnScreenDebugMessages = bPreviousDebugMessages;
		PreviousScreenMessages.Reset();
	}

	if (IsLocalPlayerController() && DefaultMappingContext)
	{
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer()))
		{
			Subsystem->RemoveMappingContext(DefaultMappingContext);
		}
	}

	Super::EndPlay(EndPlayReason);
}
