#include "Components/StationAnnouncementComponent.h"

#include "Engine/World.h"
#include "Interactable/EscapePod.h"
#include "Interactable/FuelLinkage.h"
#include "Interactable/Reactor.h"
#include "Interactable/Switch.h"
#include "Sound/SoundBase.h"
#include "TimerManager.h"

UStationAnnouncementComponent::UStationAnnouncementComponent()
{
	bAutoActivate = false;
	bAllowSpatialization = false;
}

void UStationAnnouncementComponent::BeginPlay()
{
	Super::BeginPlay();
	if (GetNetMode() != NM_DedicatedServer && GetOwner()->IsA<AReactor>())
	{
		GetWorld()->GetTimerManager().SetTimer(UpdateTimer, this,
			&UStationAnnouncementComponent::UpdateAnnouncements, 0.2f, true);
	}
}

void UStationAnnouncementComponent::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	GetWorld()->GetTimerManager().ClearTimer(UpdateTimer);
	Super::EndPlay(EndPlayReason);
}

void UStationAnnouncementComponent::UpdateAnnouncements()
{
	const AReactor* Reactor = CastChecked<AReactor>(GetOwner());
	if (Reactor->IsSelfDestructComplete())
	{
		Stop();
		GetWorld()->GetTimerManager().ClearTimer(UpdateTimer);
		return;
	}

	const bool bCountingDown = Reactor->HasCountdownStarted();
	TryAnnounce(EStationAnnouncement::ContainmentBreach, !bCountingDown);
	if (!bCountingDown)
	{
		return;
	}

	TryAnnounce(EStationAnnouncement::SelfDestructInitiated, true);
	const AEscapePod* Pod = Reactor->GetEscapePod();
	if (!Pod)
	{
		return;
	}

	const ASwitch* FuelSwitch = Pod->GetFuelSwitch();
	const AFuelLinkage* FuelLink = Pod->GetFuelLinkage();
	const bool bFuelInterrupted = !Pod->IsFueled() && FuelSwitch && FuelSwitch->IsActive()
		&& FuelLink && FuelLink->IsBroken();
	TryAnnounce(EStationAnnouncement::FuelTransferInterrupted, bFuelInterrupted);
	TryAnnounce(EStationAnnouncement::EscapePodMalfunction, !Pod->IsRepaired());
	TryAnnounce(EStationAnnouncement::NavigationOffline, Pod->GetNavLink() && !Pod->IsNavLinkWorking());
	TryAnnounce(EStationAnnouncement::EscapePodReady, Pod->IsReady());
}

void UStationAnnouncementComponent::TryAnnounce(EStationAnnouncement Line, bool bApplies)
{
	USoundBase* Clip = Announcements.FindRef(Line);
	if (!bApplies)
	{
		if (Announced.Remove(Line) && IsPlaying() && GetSound() == Clip)
		{
			Stop();
		}
		return;
	}

	// A busy PA retries on the next update, when the instruction may have changed.
	if (Clip && !IsPlaying() && !Announced.Contains(Line))
	{
		Announced.Add(Line);
		SetSound(Clip);
		Play();
	}
}
