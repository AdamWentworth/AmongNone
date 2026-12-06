#include "UI/MainHUD.h"

#include "Components/HealthComponent.h"
#include "Components/InventoryComponent.h"
#include "Components/ProgressBar.h"
#include "Components/ShieldComponent.h"
#include "GameFramework/Pawn.h"
#include "GameFramework/PlayerController.h"
#include "UI/ItemSlot.h"
#include "Components/TextBlock.h"

namespace
{
    float GetBarPercent(float Current, float Maximum)
    {
        if (Maximum <= 0.0f)
        {
            return 0.0f;
        }

        return FMath::Clamp(Current / Maximum, 0.0f, 1.0f);
    }
}

void UMainHUD::NativeConstruct()
{
    Super::NativeConstruct();

    APlayerController* PlayerController = GetOwningPlayer();
    if (PlayerController)
    {
        PlayerController->OnPossessedPawnChanged.AddUniqueDynamic(
            this, &UMainHUD::BindToPawn);

        // Connect to the pawn the player already controls, if there is one.
        BindToPawn(nullptr, PlayerController->GetPawn());
    }
}

void UMainHUD::BindToPawn(APawn* OldPawn, APawn* NewPawn)
{
    // The HUD already stores the old component references.
    UnbindFromPawn();

    if (IsValid(NewPawn))
    {
        InventoryComponent = NewPawn->FindComponentByClass<UInventoryComponent>();
        HealthComponent = NewPawn->FindComponentByClass<UHealthComponent>();
        ShieldComponent = NewPawn->FindComponentByClass<UShieldComponent>();
    }

    if (IsValid(InventoryComponent))
    {
        InventoryComponent->OnInventoryUpdated.AddUniqueDynamic(
            this, &UMainHUD::RefreshSlotQuantities);
    }

    if (IsValid(HealthComponent))
    {
        HealthComponent->OnHealthChanged.AddUniqueDynamic(
            this, &UMainHUD::HandleHealthChanged);
        
        HealthComponent->OnDeath.AddUniqueDynamic(
            this, &UMainHUD::HandlePlayerDeath);
    }

    if (IsValid(ShieldComponent))
    {
        ShieldComponent->OnShieldChanged.AddUniqueDynamic(
            this, &UMainHUD::RefreshVitals);
    }

    // Draw immediately, before the player takes any damage or picks up an item.
    RefreshVitals();
    RefreshSlotQuantities();
}

void UMainHUD::HandleHealthChanged(
    UHealthComponent* Component, float Health, float HealthDeficit)
{
    // The event supplies these arguments. RefreshVitals reads both components.
    RefreshVitals();
}

void UMainHUD::RefreshVitals()
{
    float HealthPercent = 0.0f;
    if (IsValid(HealthComponent))
    {
        HealthPercent = GetBarPercent(
            HealthComponent->GetHealth(), HealthComponent->GetMaxHealth());
    }

    float ShieldPercent = 0.0f;
    if (IsValid(ShieldComponent))
    {
        ShieldPercent = GetBarPercent(
            ShieldComponent->GetShield(), ShieldComponent->GetMaxShield());
    }

    if (HealthBar)
    {
        HealthBar->SetPercent(HealthPercent);
    }

    if (ShieldBar)
    {
        ShieldBar->SetPercent(ShieldPercent);
    }
    
    if (HealthValue)
    {
        const int32 DisplayHealth = IsValid(HealthComponent) ? FMath::RoundToInt(HealthComponent->GetHealth()) : 0;
        HealthValue->SetText(FText::AsNumber(DisplayHealth));
    }
}

void UMainHUD::HandlePlayerDeath(UHealthComponent* HealthComp)
{
    ShowDeathScreen();
}

void UMainHUD::RefreshSlotQuantities() const
{
    if (Slot0)
    {
        const int32 Count = IsValid(InventoryComponent)
            ? InventoryComponent->GetQuantity(Slot0->Item)
            : 0;
        Slot0->SetupSlot(Slot0->Item, Count);
    }

    if (Slot1)
    {
        const int32 Count = IsValid(InventoryComponent)
            ? InventoryComponent->GetQuantity(Slot1->Item)
            : 0;
        Slot1->SetupSlot(Slot1->Item, Count);
    }
}

void UMainHUD::UnbindFromPawn()
{
    if (IsValid(InventoryComponent))
    {
        InventoryComponent->OnInventoryUpdated.RemoveDynamic(
            this, &UMainHUD::RefreshSlotQuantities);
    }

    if (IsValid(HealthComponent))
    {
        HealthComponent->OnHealthChanged.RemoveDynamic(
            this, &UMainHUD::HandleHealthChanged);
        
        HealthComponent->OnDeath.RemoveDynamic(
            this, &UMainHUD::HandlePlayerDeath);
    }

    if (IsValid(ShieldComponent))
    {
        ShieldComponent->OnShieldChanged.RemoveDynamic(
            this, &UMainHUD::RefreshVitals);
    }

    InventoryComponent = nullptr;
    HealthComponent = nullptr;
    ShieldComponent = nullptr;
}

void UMainHUD::NativeDestruct()
{
    if (APlayerController* PlayerController = GetOwningPlayer())
    {
        PlayerController->OnPossessedPawnChanged.RemoveDynamic(
            this, &UMainHUD::BindToPawn);
    }

    UnbindFromPawn();
    Super::NativeDestruct();
}