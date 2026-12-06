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
}

