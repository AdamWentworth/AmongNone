#include "UI/StationObjectiveWidget.h"

#include "Blueprint/WidgetLayoutLibrary.h"
#include "Components/Border.h"
#include "Components/CanvasPanelSlot.h"
#include "Components/InventoryComponent.h"
#include "Components/TextBlock.h"
#include "EngineUtils.h"
#include "GameFramework/Pawn.h"
#include "GameFramework/PlayerController.h"
#include "Interactable/Crate.h"
#include "Interactable/EscapePod.h"
#include "Interactable/FuelLinkage.h"
#include "Interactable/Reactor.h"
#include "Interactable/Switch.h"

#define LOCTEXT_NAMESPACE "StationObjective"

namespace
{
	struct FStationObjective
	{
		FText Instruction;
		AActor* Target = nullptr;
	};

	ACrate* FindItemCrate(const APawn& Player, const UItemDataAsset* Item)
	{
		const FVector PlayerLocation = Player.GetActorLocation();
		ACrate* ClosestCrate = nullptr;
		double ClosestDistance = TNumericLimits<double>::Max();
		for (TActorIterator<ACrate> Crate(Player.GetWorld()); Crate; ++Crate)
		{
			const double Distance = FVector::DistSquared(PlayerLocation, Crate->GetActorLocation());
			if (Distance < ClosestDistance && Crate->HasItem(Item))
			{
				ClosestDistance = Distance;
				ClosestCrate = *Crate;
			}
		}
		return ClosestCrate;
	}

	FStationObjective RepairObjective(const APawn& Player, AActor* Target, UItemDataAsset* Item,
		const FText& Instruction)
	{
		const auto* Inventory = Player.FindComponentByClass<UInventoryComponent>();
		if (!Item || (Inventory && Inventory->GetQuantity(Item) > 0))
		{
			return {Instruction, Target};
		}
		if (ACrate* Crate = FindItemCrate(Player, Item))
		{
			return {LOCTEXT("OpenWrenchCrate", "Open the crate to get a wrench"), Crate};
		}
		return {LOCTEXT("LocateWrench", "Find a wrench to make repairs")};
	}

	FStationObjective GetStationObjective(AReactor& Reactor, const APawn* Player)
	{
		if (!Reactor.HasCountdownStarted())
		{
			return {LOCTEXT("Initial", "Activate the reactor"), &Reactor};
		}

		const AEscapePod* Pod = Reactor.GetEscapePod();
		if (!Pod || !Player)
		{
			return {LOCTEXT("Active", "Prepare the escape pod"), Reactor.GetEscapePod()};
		}

		if (!Pod->IsFueled())
		{
			if (ASwitch* FuelSwitch = Pod->GetFuelSwitch(); FuelSwitch && !FuelSwitch->IsActive())
			{
				return {LOCTEXT("StartFuel", "Turn on the fuel switch"), FuelSwitch};
			}
			if (AFuelLinkage* Link = Pod->GetFuelLinkage(); Link && Link->IsBroken())
			{
				return RepairObjective(*Player, Link, Link->GetRepairItem(),
					LOCTEXT("RepairFuel", "Repair the fuel linkage"));
			}
		}

		if (!Pod->IsRepaired())
		{
			return RepairObjective(*Player, Reactor.GetEscapePod(), Pod->GetRepairItem(),
				LOCTEXT("RepairPod", "Repair the escape pod"));
		}
		if (AFuelLinkage* Nav = Pod->GetNavLink(); Nav && Nav->IsBroken())
		{
			return RepairObjective(*Player, Nav, Nav->GetRepairItem(),
				LOCTEXT("RestoreNav", "Restore the nav link"));
		}
		if (Pod->IsReady())
		{
			return {LOCTEXT("PodReady", "Pod ready. Hold out until launch")};
		}
		if (Pod->IsFuelFlowing())
		{
			FNumberFormattingOptions PercentFormat;
			PercentFormat.SetMaximumFractionalDigits(0);
			const FText Progress = FText::AsPercent(Pod->GetFuelProgress(), &PercentFormat);
			return {FText::Format(LOCTEXT("FuelProgress", "Fueling the pod ({0})"), Progress)};
		}
		return {LOCTEXT("CheckPod", "Check the escape pod"), Reactor.GetEscapePod()};
	}
}

void UStationObjectiveWidget::NativeConstruct()
{
	Super::NativeConstruct();

	if (IsValid(Reactor) && !Reactor->IsSelfDestructComplete())
	{
		GetWorld()->GetTimerManager().SetTimer(RefreshTimer, this, &UStationObjectiveWidget::RefreshObjective, 0.2f, true);
	}
	RefreshObjective();
}

void UStationObjectiveWidget::NativeDestruct()
{
	if (UWorld* World = GetWorld())
	{
		World->GetTimerManager().ClearTimer(RefreshTimer);
	}
	Super::NativeDestruct();
}

void UStationObjectiveWidget::RefreshObjective()
{
	if (!IsValid(Reactor) || Reactor->IsSelfDestructComplete())
	{
		GetWorld()->GetTimerManager().ClearTimer(RefreshTimer);
		ObjectiveTarget.Reset();
		SetVisibility(ESlateVisibility::Collapsed);
		return;
	}

	const FStationObjective Objective = GetStationObjective(*Reactor, GetOwningPlayerPawn());
	ObjectiveText->SetText(Objective.Instruction);
	ObjectiveTarget = Objective.Target;

	const int32 Time = FMath::CeilToInt(Reactor->GetTimeRemaining());
	CountdownText->SetVisibility(Time > 0 ? ESlateVisibility::HitTestInvisible : ESlateVisibility::Collapsed);
	if (Time > 0)
	{
		FNumberFormattingOptions SecondsFormat;
		SecondsFormat.SetMinimumIntegralDigits(2);
		CountdownText->SetText(FText::Format(LOCTEXT("Countdown", "Self-destruct in {0}:{1}"),
			FText::AsNumber(Time / 60), FText::AsNumber(Time % 60, &SecondsFormat)));
	}
}

void UStationObjectiveWidget::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);

	const AActor* Target = ObjectiveTarget.Get();
	APlayerController* Player = GetOwningPlayer();
	const APawn* Pawn = GetOwningPlayerPawn();
	UCanvasPanelSlot* WaypointSlot = UWidgetLayoutLibrary::SlotAsCanvasSlot(Waypoint);
	const FVector2D ViewSize = MyGeometry.GetLocalSize();
	if (!Target || !Player || !Pawn || !WaypointSlot || ViewSize.IsNearlyZero())
	{
		Waypoint->SetVisibility(ESlateVisibility::Collapsed);
		return;
	}

	FVector Center, Extent;
	Target->GetActorBounds(false, Center, Extent);
	const FVector MarkerLocation = Center + FVector(0.0, 0.0, Extent.Z + 22.0);
	const FVector2D ViewCenter = ViewSize * 0.5;
	FVector2D MarkerPosition;
	if (!UWidgetLayoutLibrary::ProjectWorldLocationToWidgetPosition(Player, MarkerLocation, MarkerPosition, true))
	{
		FVector ViewLocation;
		FRotator ViewRotation;
		Player->GetPlayerViewPoint(ViewLocation, ViewRotation);
		const FVector ToTarget = MarkerLocation - ViewLocation;
		const FRotationMatrix ViewAxes(ViewRotation);
		FVector2D Direction(ToTarget.Dot(ViewAxes.GetUnitAxis(EAxis::Y)), -ToTarget.Dot(ViewAxes.GetUnitAxis(EAxis::Z)));
		if (Direction.IsNearlyZero())
		{
			Direction = FVector2D(0.0, 1.0);
		}
		MarkerPosition = ViewCenter + Direction.GetSafeNormal() * ViewSize.Size();
	}

	// Keep the marker visible when the target is off-screen.
	const FVector2D Offset = MarkerPosition - ViewCenter;
	const FVector2D SafeExtent(FMath::Max(1.0, ViewCenter.X - 55.0), FMath::Max(1.0, ViewCenter.Y - 40.0));
	const double Scale = FMath::Max3(1.0, FMath::Abs(Offset.X) / SafeExtent.X, FMath::Abs(Offset.Y) / SafeExtent.Y);
	WaypointSlot->SetPosition(ViewCenter + Offset / Scale);
	Waypoint->SetVisibility(ESlateVisibility::HitTestInvisible);

	const int32 Distance = FMath::Max(1, FMath::RoundToInt(FVector::Dist(Pawn->GetActorLocation(), Center) / 100.0));
	if (Distance != DisplayedDistance)
	{
		DisplayedDistance = Distance;
		WaypointDistance->SetText(FText::Format(LOCTEXT("WaypointDistance", "{0} m"), FText::AsNumber(Distance)));
	}
}

#undef LOCTEXT_NAMESPACE
