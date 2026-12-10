#pragma once

#include "Components/AudioComponent.h"
#include "StationAnnouncementComponent.generated.h"

UENUM()
enum class EStationAnnouncement : uint8
{
	ContainmentBreach,
	SelfDestructInitiated,
	FuelTransferInterrupted,
	NavigationOffline,
	EscapePodMalfunction,
	EscapePodReady
};

UCLASS(ClassGroup = (Audio), meta = (BlueprintSpawnableComponent))
class AMONGNONE_API UStationAnnouncementComponent : public UAudioComponent
{
	GENERATED_BODY()

public:
	UStationAnnouncementComponent();

protected:
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

	UPROPERTY(EditDefaultsOnly, Category = "Station Announcements")
	TMap<EStationAnnouncement, TObjectPtr<USoundBase>> Announcements;

private:
	void UpdateAnnouncements();
	void TryAnnounce(EStationAnnouncement Line, bool bApplies);

	FTimerHandle UpdateTimer;
	TSet<EStationAnnouncement> Announced;
};
