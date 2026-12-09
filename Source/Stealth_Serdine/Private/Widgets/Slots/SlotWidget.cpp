// Fill out your copyright notice in the Description page of Project Settings.


#include "Widgets/Slots/SlotWidget.h"
#include "AbilitySystem/CAbilitySystemComponent.h"
#include "AbilitySystemBlueprintLibrary.h"
#include "Components/Border.h"
#include "Components/Image.h"
#include "Widgets/Slots/SlotListView.h"

void USlotWidget::NativeConstruct()
{
	Super::NativeConstruct();
	
	UAbilitySystemComponent* OwnerASC = UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(GetOwningPlayerPawn());
	if (OwnerASC)
	{
		CachedASC = OwnerASC;
	}
	Icon->SetBrushTintColor(WeaponSelectedColor);
	ApplyActiveVisuals(false);
}

void USlotWidget::NativeOnListItemObjectSet(UObject* ListItemObject)
{
	IUserObjectListEntry::NativeOnListItemObjectSet(ListItemObject);

	CachedAbilityCDO = Cast<UGameplayAbility>(ListItemObject);
	if (!CachedAbilityCDO)
	{
		return;
	}
	
	const USlotListView* ListView = Cast<USlotListView>(GetOwningListView());

	ConfigureWithWidgetData(ListView->FindWidgetDataForAbility(CachedAbilityCDO->GetClass()));
}
void USlotWidget::ConfigureWithWidgetData(const FAbilityWidgetData* Data)
{
	CachedWeaponTag = Data->WeaponTag;
	UTexture2D* IconTexture = Data->Icon.LoadSynchronous();
	UMaterialInstanceDynamic* IconMaterial = Icon->GetDynamicMaterial();
	if (!IconMaterial)
	{
		return;
	}

	IconMaterial->SetTextureParameterValue(IconTextureParamName, IconTexture);
	if (!CachedASC.IsValid())
	{
		CachedASC = UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(GetOwningPlayerPawn());
	}
	const UAbilitySystemComponent* ASC = CachedASC.Get();
	ApplyActiveVisuals(ASC && CachedWeaponTag.IsValid() && ASC->HasMatchingGameplayTag(CachedWeaponTag));
}

void USlotWidget::ApplyActiveVisuals(bool bActive)
{
	if (Icon)
	{
		Icon->SetBrushTintColor(bActive ? WeaponSelectedColor : WeaponSlotNormalColor);
	}
	float Up = 1.1f;
	float Normal = 1.0f;
	float NewScale = bActive ? Up : Normal;
	SetRenderScale(FVector2D(NewScale,NewScale));
	UE_LOG(LogTemp, Warning, TEXT("Slot Widget: ApplyActiveVisuals : %hhd"), bActive);
}

FGameplayTag USlotWidget::GetWeaponTag() const
{
	return CachedWeaponTag;
}

