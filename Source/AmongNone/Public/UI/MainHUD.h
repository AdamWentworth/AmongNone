// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "MainHUD.generated.h"

/**
 * 
 */
class UInventoryComponent;
class UItemSlot;
class APawn;
class UHealthComponent;
class UShieldComponent;
class UProgressBar;
class UTextBlock;

UCLASS()
class AMONGNONE_API UMainHUD : public UUserWidget
{
	GENERATED_BODY()
	
protected:
	virtual void NativeConstruct() override;
	virtual void NativeDestruct() override;
	
	UFUNCTION(BlueprintCallable, Category = "UI")
	void RefreshSlotQuantities() const;
	
	UFUNCTION(BlueprintImplementableEvent, Category = "HUD")
	void ShowDeathScreen();
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UProgressBar> HealthBar;
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UProgressBar> ShieldBar;
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> HealthValue;
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UItemSlot> Slot0;
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UItemSlot> Slot1;
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UItemSlot> Slot2;
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UItemSlot> Slot3;
	
private:
	UPROPERTY()
	TObjectPtr<UHealthComponent> HealthComponent;
	
	UPROPERTY()
	TObjectPtr<UShieldComponent> ShieldComponent;
	
	UPROPERTY()
	TObjectPtr<UInventoryComponent> InventoryComponent;
	
	UFUNCTION()
	void BindToPawn(APawn* OldPawn, APawn* NewPawn);
	
	UFUNCTION()
	void HandleHealthChanged(UHealthComponent* HealthComp, float Health, float HealthDeficit);
	
	UFUNCTION()
	void RefreshVitals();
	
	UFUNCTION()
	void HandlePlayerDeath(UHealthComponent* HealthComp);
	
	void UnbindFromPawn();
};
