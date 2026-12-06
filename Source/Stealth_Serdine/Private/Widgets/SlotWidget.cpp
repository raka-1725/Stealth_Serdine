// Fill out your copyright notice in the Description page of Project Settings.


#include "Widgets/SlotWidget.h"
#include "AbilitySystem/CAbilitySystemComponent.h"
#include "AbilitySystemBlueprintLibrary.h"
#include "Components/Image.h"

void USlotWidget::NativeConstruct()
{
	Super::NativeConstruct();
	
	UAbilitySystemComponent* OwnerASC = UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(GetOwningPlayerPawn());
	if (OwnerASC)
	{
		OwnerASC->AbilityCommittedCallbacks.AddUObject(this, &USlotWidget::AbilityCommitted);
	}
}

void USlotWidget::NativeOnListItemObjectSet(UObject* ListItemObject)
{
	//IUserObjectListEntry::NativeOnListItemObjectSet(ListItemObject);
	UE_LOG(LogTemp, Warning, TEXT("AbilityGuage created for ability : %s"), *(ListItemObject->GetName()));
	CachedAbilityCDO = Cast<UGameplayAbility>(ListItemObject);
}

void USlotWidget::ConfigureWithWidgetData(const FAbilityWidgetData* SlotWidgetData
	)
{
	if(Icon && SlotWidgetData)
	{
		Icon->GetDynamicMaterial()->SetTextureParameterValue(IconTextureParamName, SlotWidgetData->Icon.LoadSynchronous());
	}
}

void USlotWidget::AbilityCommitted(UGameplayAbility* Ability)
{
	if (Ability->GetClass()->GetDefaultObject() == CachedAbilityCDO)
	{
		
	}
}

