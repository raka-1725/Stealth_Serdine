// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystem/CGameplayAbility.h"
#include "GA_ItemThrow.generated.h"

/**
 * 
 */
UCLASS()
class UGA_ItemThrow : public UCGameplayAbility
{
	GENERATED_BODY()
	
protected:
	UGA_ItemThrow();
public:
	virtual void ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, 
		const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData) override;
	
private:
	UPROPERTY(EditDefaultsOnly, Category="GameplayCue", meta=(Category="GameplayCue"))
	FGameplayTagContainer ThrowingCueGameplayTags;
	
	UPROPERTY(EditDefaultsOnly, Category = "Animation")
	UAnimMontage* ThrowMontage;
	
	UPROPERTY(EditDefaultsOnly, Category = "Targeting")
	TSubclassOf<class ATA_ItemGroundPick> TargetActorClass;
	
	UPROPERTY(EditDefaultsOnly, Category="Targeting")
	float TargetTraceRange = 2000.0f;
	
	UPROPERTY(EditDefaultsOnly, Category="Targeting")
	float TargetAreaRadius = 400.0f;
	
	UPROPERTY(EditDefaultsOnly, Category="Targeting")
	float StunDuration = 3.0f;
	
	UFUNCTION()
	void TargetConfirmed(const FGameplayAbilityTargetDataHandle& TargetDataHandle);
	UFUNCTION()
	void TargetCancelled(const FGameplayAbilityTargetDataHandle& TargetDataHandle);
};