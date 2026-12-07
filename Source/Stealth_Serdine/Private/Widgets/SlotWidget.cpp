// Fill out your copyright notice in the Description page of Project Settings.


#include "Widgets/SlotWidget.h"
#include "AbilitySystem/CAbilitySystemComponent.h"
#include "AbilitySystemBlueprintLibrary.h"
#include "Components/Image.h"
#include "Widgets/SlotListView.h"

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
	IUserObjectListEntry::NativeOnListItemObjectSet(ListItemObject);

	CachedAbilityCDO = Cast<UGameplayAbility>(ListItemObject);
	if (!CachedAbilityCDO)
	{
		UE_LOG(LogTemp, Warning, TEXT("SlotWidget: list item is not a GameplayAbility"));
		return;
	}

	// Ask the owning list view for this ability's row, so the icon is set as soon as the item is assigned
	const USlotListView* ListView = Cast<USlotListView>(GetOwningListView());
	if (!ListView)
	{
		UE_LOG(LogTemp, Warning, TEXT("SlotWidget: owning list view is not a SlotListView"));
		return;
	}

	ConfigureWithWidgetData(ListView->FindWidgetDataForAbility(CachedAbilityCDO->GetClass()));
}
void USlotWidget::ConfigureWithWidgetData(const FAbilityWidgetData* SlotWidgetData)
{
	if (!Icon)
	{
		UE_LOG(LogTemp, Warning, TEXT("SlotWidget: Icon image is not bound (widget must be named 'Icon')"));
		return;
	}
	if (!SlotWidgetData)
	{
		UE_LOG(LogTemp, Warning, TEXT("SlotWidget: no data table row for ability %s"), *GetNameSafe(CachedAbilityCDO ? CachedAbilityCDO->GetClass() : nullptr));
		return;
	}

	UTexture2D* IconTexture = SlotWidgetData->Icon.LoadSynchronous();
	if (!IconTexture)
	{
		UE_LOG(LogTemp, Warning, TEXT("SlotWidget: row for %s has no Icon texture"), *SlotWidgetData->AbilityName.ToString());
		return;
	}

	// Creates (or returns) a per-widget dynamic instance. Null if the image's brush is a texture, not a material.
	UMaterialInstanceDynamic* IconMaterial = Icon->GetDynamicMaterial();
	if (!IconMaterial)
	{
		UE_LOG(LogTemp, Warning, TEXT("SlotWidget: Icon brush image is not a material"));
		return;
	}

	IconMaterial->SetTextureParameterValue(IconTextureParamName, IconTexture);
}

void USlotWidget::AbilityCommitted(UGameplayAbility* Ability)
{
	if (Ability->GetClass()->GetDefaultObject() == CachedAbilityCDO)
	{
		
	}
}

