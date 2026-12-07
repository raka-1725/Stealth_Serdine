// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Components/TextBlock.h"
#include "AmmoCountWidget.generated.h"

/**
 * 
 */
UCLASS()
class UAmmoCountWidget : public UUserWidget
{
	GENERATED_BODY()
private:
	UPROPERTY(meta=(BindWidget))
	UTextBlock* AmmoCountText;
	
	UPROPERTY()
	int MaxAmmoCount;
	
	UPROPERTY()
	int CurrentAmmoCount;
	
public:
	UFUNCTION()
	void SetInitialCount(int CurrentCount, int MaxCount);
	
	UFUNCTION()
	void UpdateCount(int CurrentCount, int MaxCount);
	
private:
	void UpdateCountText();
};
