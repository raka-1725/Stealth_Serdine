// Fill out your copyright notice in the Description page of Project Settings.


#include "Widgets/GameplayWidget.h"
#include "AbilitySystemBlueprintLibrary.h"
#include "AbilitySystemComponent.h"
#include "Slots/AmmoCountWidget.h"
#include "Slots/SlotWidget.h"
#include "AbilitySystem/CAttributeSet.h"
#include "AbilitySystem/CAbilitySystemComponent.h"
#include "AbilitySystem/CAbilitySystemTags.h"
#include "Widgets/Slots/SlotListView.h"

void UGameplayWidget::NativeConstruct()
{
	Super::NativeConstruct();
	
	UCAbilitySystemComponent* AbilitySystemComponent = Cast<UCAbilitySystemComponent>(UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(GetOwningPlayerPawn()));
	OwnerAbilitySystemComponent = AbilitySystemComponent;
	AmmoCountWidget->SetAndBindWithAbilitySystemComponent(AbilitySystemComponent, UCAttributeSet::GetAmmoAttribute(), UCAttributeSet::GetMaxAmmoAttribute());
}

void UGameplayWidget::InitializeWidget(UDataTable* AbilityDataTable)
{
	TMap<ECAbilityInputID, TSubclassOf<UGameplayAbility>> Abilities;
	TSet<FGameplayTag> BoundTags;
	
	for (const FName& RowName : AbilityDataTable->GetRowNames())
	{
		FAbilityWidgetData* Data = AbilityDataTable->FindRow<FAbilityWidgetData>(RowName,TEXT("AbilityWidgetLookup"));
		Abilities.Add(Data->InputID, Data->AbilityClass);
		
		if (OwnerAbilitySystemComponent && Data->WeaponTag.IsValid() && !BoundTags.Contains(Data->WeaponTag))
		{
			BoundTags.Add(Data->WeaponTag);
			OwnerAbilitySystemComponent->RegisterGameplayTagEvent(Data->WeaponTag, EGameplayTagEventType::NewOrRemoved)
			   .AddUObject(this, &UGameplayWidget::OnWeaponTagChanged);
			
		}

		if (Data->InputID == ECAbilityInputID::Range)
		{
			//UpdateAmmoWidget(0, 8);
		}
	}

	SlotListView->ConfigureAbilities(Abilities);
	CrossHairWidget->SetVisibility(ESlateVisibility::Hidden);
}

void UGameplayWidget::UpdateAmmoWidget(int CurrentCount, int MaxCount)
{
	AmmoCountWidget->SetInitialCount(CurrentCount, MaxCount);
	AmmoCountWidget->UpdateCount(CurrentCount, MaxCount);
}

void UGameplayWidget::OnWeaponTagChanged(const FGameplayTag Tag, int32 NewCount)
{
	if (SlotListView) SlotListView->UpdateWeaponSlot(Tag, NewCount > 0);
	
	if (NewCount > 0 && OwnerAbilitySystemComponent->HasMatchingGameplayTag(TAG_ABILITY_WEAPONHELDTYPE_RANGE))
	{
		CrossHairWidget->SetVisibility(ESlateVisibility::Visible);
	}
	else
	{
		if (CrossHairWidget)
		{
			CrossHairWidget->SetVisibility(ESlateVisibility::Hidden);
		}
	}
}

