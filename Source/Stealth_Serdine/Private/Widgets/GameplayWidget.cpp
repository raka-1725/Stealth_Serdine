// Fill out your copyright notice in the Description page of Project Settings.


#include "Widgets/GameplayWidget.h"
#include "AbilitySystemBlueprintLibrary.h"
#include "AbilitySystemComponent.h"
#include "AmmoCountWidget.h"
#include "SlotWidget.h"
#include "AbilitySystem/CAttributeSet.h"
#include "AbilitySystem/CAbilitySystemComponent.h"
#include "AbilitySystem/PlayerAbilities/GA_RangeShoot.h"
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
		
		if (Data->InputID == ECAbilityInputID::Range)
		{
			//UGA_RangeShoot* RangeAbility = Cast<UGA_RangeShoot>(Data->AbilityClass);
			//UE_LOG(LogTemp, Warning, TEXT("Range Ability Class: %p"), RangeAbility = Cast<UGA_RangeShoot>(Data->AbilityClass));
			//implement maxcount
			int max = 8;
			//int Max = RangeAbility->GetRelatedGunClass()->AmmoSize;
			
			
			//maybe only show max count?
			//if we gonna show current,then make delegate on ga gun
			//if (!RangeAbility) return;
			UpdateAmmoWidget(0,max);
			
		}
	}
}

void UGameplayWidget::UpdateAmmoWidget(int CurrentCount, int MaxCount)
{
	AmmoCountWidget->SetInitialCount(CurrentCount, MaxCount);
	AmmoCountWidget->UpdateCount(CurrentCount, MaxCount);
}
