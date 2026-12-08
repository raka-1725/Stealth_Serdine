// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Abilities/GameplayAbility.h"
#include "Blueprint/UserWidget.h"
#include "AbilitySystem/CAbilityInputID.h"
#include "GameplayWidget.generated.h"

/**
 * 
 */
UCLASS()
class UGameplayWidget : public UUserWidget
{
	GENERATED_BODY()
public:
	virtual void NativeConstruct() override;
	void InitializeWidget(UDataTable* AbilityDataTable);
	void UpdateAmmoWidget(int CurrentCount, int MaxCount);
	void OnWeaponTagChanged(const FGameplayTag Tag, int32 NewCount);
private:
	UPROPERTY(meta=(BindWidget)) 
	class USlotListView* SlotListView;
	
	UPROPERTY(meta=(BindWidget))
	class UAmmoCountWidget* AmmoCountWidget;
	
	UPROPERTY()
	class UAbilitySystemComponent* OwnerAbilitySystemComponent;
	
	UPROPERTY(meta=(BindWidget))
	class UUserWidget* CrossHairWidget;

};
