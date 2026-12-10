// Fill out your copyright notice in the Description page of Project Settings.


#include "Widgets/Slots/AmmoCountWidget.h"

#include "AbilitySystemComponent.h"
#include "PropertyPathHelpers.h"

void UAmmoCountWidget::NativePreConstruct()
{
	Super::NativePreConstruct();
}

void UAmmoCountWidget::SetAndBindWithAbilitySystemComponent(class UAbilitySystemComponent* AbilitySystemComponent,
	const struct FGameplayAttribute& Attribute, const struct FGameplayAttribute& MaxAttribute)
{
	if (AbilitySystemComponent)
	{
		bool bIsFound = false;
		float Value = AbilitySystemComponent->GetGameplayAttributeValue(Attribute, bIsFound);
		if (!bIsFound)
		{
			UE_LOG(LogTemp, Warning, TEXT("Can't find the attribute: %s"), *(Attribute.GetName()));
		}

		float MaxValue = AbilitySystemComponent->GetGameplayAttributeValue(MaxAttribute, bIsFound);
		if(!bIsFound)
		{
			UE_LOG(LogTemp, Warning, TEXT("can't find the attribute: %s"), *(MaxAttribute.GetName()));
		}

		UpdateCount(Value, MaxValue);
		AbilitySystemComponent->GetGameplayAttributeValueChangeDelegate(Attribute).AddUObject(this, &UAmmoCountWidget::ValueChanged);
		AbilitySystemComponent->GetGameplayAttributeValueChangeDelegate(MaxAttribute).AddUObject(this, &UAmmoCountWidget::MaxValueChanged);
	}
}

void UAmmoCountWidget::SetInitialCount(int CurrentCount, int MaxCount)
{
	CurrentAmmoCount = CurrentCount;
	MaxAmmoCount = MaxCount;
	
	UpdateCountText();
}

void UAmmoCountWidget::UpdateCount(int CurrentCount, int MaxCount)
{
	CurrentAmmoCount = CurrentCount;
	MaxAmmoCount = MaxCount;
	UpdateCountText();
}

void UAmmoCountWidget::ValueChanged(const struct FOnAttributeChangeData& ChangedData)
{
	UpdateCount(ChangedData.NewValue, MaxAmmoCount);
}

void UAmmoCountWidget::MaxValueChanged(const struct FOnAttributeChangeData& ChangedData)
{
	UpdateCount(CurrentAmmoCount, ChangedData.NewValue);
}

void UAmmoCountWidget::UpdateCountText()
{
	FString Text = FString::Printf(TEXT("%d / %d"), CurrentAmmoCount,MaxAmmoCount);
	AmmoCountText->SetText(FText::FromString(Text));
}
