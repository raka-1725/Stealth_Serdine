// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystem/CGameplayAbility.h"
#include "GA_Reload.generated.h"

/**
 * 
 */
UCLASS()
class UGA_Reload : public UCGameplayAbility
{
	GENERATED_BODY()
	UGA_Reload();
public:
	virtual void ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData) override;

private:
	UPROPERTY(EditDefaultsOnly, Category = "Anim Montage")
	class UAnimMontage* ReloadMontage;
};
