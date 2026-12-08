#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "GamePlayerController.generated.h"

class UInputAction;
class UInputMappingContext;
struct FInputActionValue;

UCLASS()
class AMONGNONE_API AGamePlayerController : public APlayerController
{
	GENERATED_BODY()

protected:
	virtual void ReceivedPlayer() override;
	virtual void SetupInputComponent() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputMappingContext> DefaultMappingContext;

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputAction> FireAction;

private:
	void Fire();
	void ToggleDiagnostics(FKey Key, FInputActionValue Value);
	void SetDiagnosticsVisible(bool bVisible);

	TOptional<bool> PreviousScreenMessages;
	bool bPreviousDebugMessages = false;
};
