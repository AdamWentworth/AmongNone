#pragma once

#include "Blueprint/UserWidget.h"
#include "TimerManager.h"
#include "StationObjectiveWidget.generated.h"

class AReactor;
class UBorder;
class UTextBlock;

UCLASS(Abstract)
class AMONGNONE_API UStationObjectiveWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Station Objective", meta = (ExposeOnSpawn = "true"))
	TObjectPtr<AReactor> Reactor;

protected:
	virtual void NativeConstruct() override;
	virtual void NativeDestruct() override;
	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> ObjectiveText;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> CountdownText;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UBorder> Waypoint;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> WaypointDistance;

private:
	void RefreshObjective();

	FTimerHandle RefreshTimer;
	TWeakObjectPtr<AActor> ObjectiveTarget;
	int32 DisplayedDistance = INDEX_NONE;
};
