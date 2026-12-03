// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystem/CGameplayAbility.h"
#include "GA_Stun.generated.h"

/**
 * 
 */
UCLASS()
class UGA_Stun : public UCGameplayAbility
{
	GENERATED_BODY()
	UGA_Stun();
public:
	virtual void ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData) override;
	
	void NotifyLoopStarted();
	void NotifyFinished();
private:
	UPROPERTY(EditDefaultsOnly, Category = "Anim Montage")
	class UAnimMontage* StunMontage;
	
	UPROPERTY(EditDefaultsOnly, Category = "Effect")
	TSubclassOf<class UGameplayEffect> StunEffect;
	
	UPROPERTY(EditDefaultsOnly, Category = "Effect")
	float StunDuration = 5.0f;
	
	UPROPERTY(EditDefaultsOnly, Category = "Stun")
	bool bStartTimerOnLoopNotify = true;

	bool bTimerStarted = false;

	void StartStunTimer();

	UFUNCTION()
	void OnStunTimeFinished();

	UFUNCTION()
	void OnMontageCompleted();

	UFUNCTION()
	void OnMontageInterrupted();
};
