// Fill out your copyright notice in the Description page of Project Settings.


#include "Widgets/GameplayWidget.h"
#include "AbilitySystemBlueprintLibrary.h"
#include "AbilitySystemComponent.h"
#include "SlotWidget.h"
#include "AbilitySystem/CAttributeSet.h"
#include "AbilitySystem/CAbilitySystemComponent.h"
#include "Widgets/SlotListView.h"

void UGameplayWidget::NativeConstruct()
{
	Super::NativeConstruct();
	
	UCAbilitySystemComponent* AbilitySystemComponent = Cast<UCAbilitySystemComponent>(UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(GetOwningPlayerPawn()));
	OwnerAbilitySystemComponent = AbilitySystemComponent;
}

void UGameplayWidget::InitializeWidget(UDataTable* AbilityDataTable)
{
	TMap<ECAbilityInputID, TSubclassOf<UGameplayAbility>> Abilities;
	
	for (const FName& RowName : AbilityDataTable->GetRowNames())
	{
		FAbilityWidgetData* Data = AbilityDataTable->FindRow<FAbilityWidgetData>(RowName,TEXT("AbilityWidgetLookup"));
		Abilities.Add(Data->InputID, Data->AbilityClass);
		
		SlotListView->ConfigureAbilities(Abilities);
	}
}
