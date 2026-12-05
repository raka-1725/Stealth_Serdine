// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystem/CGameplayAbility.h"
#include "GA_Melee.generated.h"

/**
 * 
 */
UCLASS()
class UGA_Melee : public UCGameplayAbility
{
	GENERATED_BODY()
	
public:
	UGA_Melee();
	
	virtual void ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, 
								 const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData) override;
	
private:
	UPROPERTY(EditDefaultsOnly, Category = "Animation")
	UAnimMontage*  ComboMontage;
	
	UPROPERTY(EditDefaultsOnly, Category = "Animation")
	float AttachDetectionSweepRadius = 60.0f;
	
	FName NextComboName;
	
	UFUNCTION()
	void DoDamage(FGameplayEventData EventData);
	
	UPROPERTY(EditDefaultsOnly, Category = "Damage")
	TSubclassOf<class UGameplayEffect> DefaultDamageEffect;
};
