// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystem/CGameplayAbility.h"
#include "GA_LocomotionTemplate.generated.h"

/**
 * 
 */
UCLASS()
class UGA_LocomotionTemplate : public UCGameplayAbility
{
	GENERATED_BODY()

public:
	virtual void ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, 
		const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData) override;
private:
	UPROPERTY(EditDefaultsOnly, Category="GameplayCue", meta=(Category="GameplayCue"), meta=(AllowPrivateAccess="true"))
	FGameplayTag LocomotionGameplayTag;
	UPROPERTY(EditDefaultsOnly, Category="GameplayCue", meta=(Category="GameplayCue"), meta=(AllowPrivateAccess="true"))
	FGameplayTagContainer LocomotionGameplayTagContainer;
	
	UPROPERTY(EditDefaultsOnly, Category = "Effect", meta=(AllowPrivateAccess="true"))
	TSubclassOf<UGameplayEffect> LocomotionEffect;
};
