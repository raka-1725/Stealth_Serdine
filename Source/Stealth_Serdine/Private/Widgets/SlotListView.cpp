// Fill out your copyright notice in the Description page of Project Settings.


#include "Widgets/SlotListView.h"
#include "Abilities/GameplayAbility.h"
#include "SlotWidget.h"

void USlotListView::ConfigureAbilities(const TMap<ECAbilityInputID, TSubclassOf<UGameplayAbility>>& Abilities)
{
	for (const TPair<ECAbilityInputID, TSubclassOf<UGameplayAbility>>& Pair : Abilities)
	{
		AddItem(Pair.Value->GetDefaultObject());
	}
}

const struct FAbilityWidgetData* USlotListView::FindWidgetDataForAbility(
	const TSubclassOf<UGameplayAbility>& AbilityClass) const
{
	if (!DataTable) return nullptr;
	
	TArray<FAbilityWidgetData*> Rows; 
	DataTable->GetAllRows<FAbilityWidgetData>(TEXT("FindWidgetDataForAbility"),Rows);
	
	for (const FAbilityWidgetData* WidgetData : Rows)
	{
		if (!WidgetData)
		{
			continue;
		}

		if (WidgetData->AbilityClass == AbilityClass)
		{
			return WidgetData;
		}
	}
	
	UE_LOG(LogTemp,Warning,TEXT("No widget data found for ability class: %s"),*GetNameSafe(AbilityClass.Get()));
	
	return nullptr;
}