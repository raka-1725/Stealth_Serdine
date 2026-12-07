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
void USlotListView::NativeOnEntryGenerated(UUserWidget* EntryWidget)
{
	Super::NativeOnEntryGenerated(EntryWidget);
	
	USlotWidget* SlotWidget = Cast<USlotWidget>(EntryWidget);
	if (SlotWidget)
	{
		SlotWidget->ConfigureWithWidgetData(FindWidgetDataForAbility(SlotWidget->GetListItem()->GetClass()));
	}
}

const struct FAbilityWidgetData* USlotListView::FindWidgetDataForAbility(
	const TSubclassOf<UGameplayAbility>& AbilityClass) const
{
	if (!DataTable) return nullptr;
	
	for (auto& AbilityWidgetDataPair : DataTable->GetRowMap())
	{
		const FAbilityWidgetData* WidgetData = DataTable->FindRow<struct FAbilityWidgetData>(AbilityWidgetDataPair.Key, "" );
		if (WidgetData->AbilityClass == AbilityClass) return WidgetData;
	}
	
	return nullptr;
}