// Fill out your copyright notice in the Description page of Project Settings.


#include "AbilitySystem/CAttributeSet.h"
#include "AbilitySystemComponent.h"
#include "GameplayEffectExtension.h"

void UCAttributeSet::PreAttributeChange(const FGameplayAttribute& Attribute, float& NewValue)
{
	if (Attribute == GetHealthAttribute())
	{
		NewValue = FMath::Clamp(NewValue, 0.0f, GetMaxHealth());
	}
	
	if (Attribute == GetAmmoAttribute())
	{
		NewValue = FMath::Clamp(NewValue, 0.0f, GetMaxAmmo());
	}
	if (Attribute == GetPipesHeldAttribute())
	{
		NewValue = FMath::Clamp(NewValue, 0.0f, GetMaxPipes());
	}
	if (Attribute == GetCurrentSpeedAttribute())
	{
		NewValue = FMath::Clamp(NewValue, 0.0f, GetMaxSpeed());
	}
}

void UCAttributeSet::PostGameplayEffectExecute(const FGameplayEffectModCallbackData& Data)
{
	if (Data.EvaluatedData.Attribute == GetHealthAttribute())
	{
		SetHealth(FMath::Clamp(GetHealth(), 0, GetMaxHealth()));
	}
	if (Data.EvaluatedData.Attribute == GetAmmoAttribute())
	{
		SetAmmo(FMath::Clamp(GetAmmo(), 0, GetMaxAmmo()));
	}
	if (Data.EvaluatedData.Attribute == GetPipesHeldAttribute())
	{
		SetPipesHeld(FMath::Clamp(GetPipesHeld(), 0, GetMaxPipes()));
	}
	if (Data.EvaluatedData.Attribute == GetCurrentSpeedAttribute())
	{
		SetCurrentSpeed(FMath::Clamp(GetCurrentSpeed(), 0, GetMaxSpeed()));
	}
}