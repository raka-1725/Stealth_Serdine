// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Abilities/GameplayAbility.h"
#include "GA_Attack.generated.h"

/**
 * 
 */
UCLASS()
class UGA_Attack : public UGameplayAbility
{
	GENERATED_BODY()
public:
	virtual void ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData) override;
	
private:
	UPROPERTY(EditDefaultsOnly, Category = "Anim Montage")
	class UAnimMontage* NormalAttackMontage;
	
	UPROPERTY(EditDefaultsOnly, Category = "Anim Montage")
	class UAnimMontage* ConfirmKillAttackMontage;
	
	UAnimMontage* GetMontageToPlay() const;
	
	UFUNCTION()
	void OnMontageCompleted();
};
