// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystemComponent.h"
#include "AttributeSet.h"
#include "CAttributeSet.generated.h"

/**
 * 
 */
UCLASS()
class UCAttributeSet : public UAttributeSet
{
	GENERATED_BODY()
	
public:
	
	ATTRIBUTE_ACCESSORS_BASIC(UCAttributeSet, MaxHealth);
	ATTRIBUTE_ACCESSORS_BASIC(UCAttributeSet, Health);
	ATTRIBUTE_ACCESSORS_BASIC(UCAttributeSet, MaxAmmo);
	ATTRIBUTE_ACCESSORS_BASIC(UCAttributeSet, Ammo);
	ATTRIBUTE_ACCESSORS_BASIC(UCAttributeSet, PipesHeld);
	ATTRIBUTE_ACCESSORS_BASIC(UCAttributeSet, MaxPipes);
	ATTRIBUTE_ACCESSORS_BASIC(UCAttributeSet, CurrentSpeed);
	ATTRIBUTE_ACCESSORS_BASIC(UCAttributeSet, MaxSpeed);
	
	virtual void PreAttributeChange(const FGameplayAttribute& Attribute, float& NewValue) override;
	virtual void PostGameplayEffectExecute(const FGameplayEffectModCallbackData& Data) override;
	
private:
	UPROPERTY()
	FGameplayAttributeData Health;
	UPROPERTY()
	FGameplayAttributeData MaxHealth;

	UPROPERTY()
	FGameplayAttributeData Ammo;
	UPROPERTY()
	FGameplayAttributeData MaxAmmo;
	
	UPROPERTY()
	FGameplayAttributeData PipesHeld;
	UPROPERTY()
	FGameplayAttributeData MaxPipes;
	
	UPROPERTY()
	FGameplayAttributeData CurrentSpeed;
	UPROPERTY()
	FGameplayAttributeData MaxSpeed;
};
