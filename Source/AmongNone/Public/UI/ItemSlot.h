// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Components/Image.h"
#include "Components/TextBlock.h"
#include "ItemSlot.generated.h"

class UItemDataAsset;
/**
 * 
 */
UCLASS()
class AMONGNONE_API UItemSlot : public UUserWidget
{
	GENERATED_BODY()
	
public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Item Slot")
	TObjectPtr<UItemDataAsset> Item;
	
	UFUNCTION(BlueprintCallable, Category = "UI")
	void SetupSlot (UItemDataAsset* InItemDataAsset, int32 Quantity) const;
	
protected:
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UImage> Thumbnail;
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> QuantityText;
};
