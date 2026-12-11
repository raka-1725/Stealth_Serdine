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
public:
	virtual void NativePreConstruct() override;
	void SetAndBindWithAbilitySystemComponent(class UAbilitySystemComponent* AbilitySystemComponent, const struct FGameplayAttribute& Attribute, const struct FGameplayAttribute& MaxAttribute);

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
	
	void ValueChanged(const struct FOnAttributeChangeData& ChangedData);
	void MaxValueChanged(const struct FOnAttributeChangeData& ChangedData);
	
private:
	void UpdateCountText();
};
