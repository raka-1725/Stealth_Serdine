// Fill out your copyright notice in the Description page of Project Settings.


#include "AbilitySystem/EnemyAbilities/GA_Stun.h"

#include "AbilitySystemComponent.h"
#include "Abilities/Tasks/AbilityTask_PlayMontageAndWait.h"
#include "Abilities/Tasks/AbilityTask_WaitDelay.h"
#include "Abilities/Tasks/AbilityTask_WaitGameplayEvent.h"
#include "AbilitySystem/CAbilitySystemTags.h"

UGA_Stun::UGA_Stun()
{
	ActivationOwnedTags.AddTag(TAG_STAT_STUN);
	BlockAbilitiesWithTag.AddTag(TAG_STAT_DEAD);
}

void UGA_Stun::ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo,
	const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData)
{
	Super::ActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);
	
	if (!CommitAbility(Handle, ActorInfo, ActivationInfo))
	{
		EndAbility(Handle, ActorInfo, ActivationInfo, true, false);
		return;
	}
	
	if (HasAuthorityOrPredictionKey(ActorInfo, &ActivationInfo))
	{
		UAbilityTask_PlayMontageAndWait* PlayMontageAndWaitTask = 
			UAbilityTask_PlayMontageAndWait::CreatePlayMontageAndWaitProxy(this, NAME_None,StunMontage);
		PlayMontageAndWaitTask-> OnCompleted.AddDynamic(this,&UGA_Stun::K2_EndAbility);
		PlayMontageAndWaitTask-> OnCancelled.AddDynamic(this,&UGA_Stun::K2_EndAbility);
		PlayMontageAndWaitTask-> OnInterrupted.AddDynamic(this,&UGA_Stun::K2_EndAbility);
		PlayMontageAndWaitTask-> OnBlendOut.AddDynamic(this,&UGA_Stun::K2_EndAbility);
		PlayMontageAndWaitTask->ReadyForActivation();
		
		UAbilityTask_WaitDelay* WaitDelayTask = UAbilityTask_WaitDelay::WaitDelay(this, StunDuration);
		WaitDelayTask->OnFinish.AddDynamic(this, &UGA_Stun::OnStunTimeFinished);
		WaitDelayTask->ReadyForActivation();
	}
}

void UGA_Stun::OnStunTimeFinished()
{
	if (UAbilitySystemComponent* ASC = GetAbilitySystemComponentFromActorInfo())
	{
		ASC->CurrentMontageSetNextSectionName("Stun_loop", "Stun_exit");
	}
}

void UGA_Stun::OnMontageFinished(FGameplayTag EventTag, FGameplayEventData EventData)
{
    EndAbility(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, true, false);
}

