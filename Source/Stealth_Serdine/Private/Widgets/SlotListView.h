// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "Components/ListView.h"
#include "AbilitySystem/CAbilityInputID.h"
#include "SlotListView.generated.h"

class UGameplayAbility;
/**
 * 
 */
UCLASS()
class USlotListView : public UListView
{
	GENERATED_BODY()
public:
	void ConfigureAbilities(const TMap<ECAbilityInputID, TSubclassOf<UGameplayAbility>>& Abilities);
	
	const struct FAbilityWidgetData* FindWidgetDataForAbility(const TSubclassOf<UGameplayAbility>& AbilityClass) const;
	
	void UpdateWeaponSlot(FGameplayTag WeaponTag, bool bIsActive);
	
private:
	UPROPERTY(EditAnywhere, Category = "Data")
	UDataTable* DataTable;
	
};
