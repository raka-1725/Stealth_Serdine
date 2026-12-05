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
	ActivationBlockedTags.AddTag(TAG_STAT_STUN);
	BlockAbilitiesWithTag.AddTag(TAG_STAT_DEAD);
}

void UGA_Stun::ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo,
	const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData)
{
	Super::ActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);
	bTimerStarted = false;
	if (!CommitAbility(Handle, ActorInfo, ActivationInfo))
	{
		EndAbility(Handle, ActorInfo, ActivationInfo, true, false);
		return;
	}
	
	UAbilityTask_PlayMontageAndWait* PlayMontageAndWaitTask = 
		UAbilityTask_PlayMontageAndWait::CreatePlayMontageAndWaitProxy(this, NAME_None,StunMontage, 1, NAME_None);
	PlayMontageAndWaitTask->OnCompleted.AddDynamic(this, &UGA_Stun::OnMontageCompleted);
	PlayMontageAndWaitTask->OnInterrupted.AddDynamic(this, &UGA_Stun::OnMontageInterrupted);
	PlayMontageAndWaitTask->OnCancelled.AddDynamic(this, &UGA_Stun::OnMontageInterrupted);
	PlayMontageAndWaitTask->ReadyForActivation();
	
	if (!bStartTimerOnLoopNotify)
	{
		StartStunTimer();
	}
}

void UGA_Stun::NotifyLoopStarted()
{
	if (bStartTimerOnLoopNotify)
	{
		StartStunTimer();
	}
}

void UGA_Stun::NotifyFinished()
{
	EndAbility(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, false, false);
}

void UGA_Stun::StartStunTimer()
{
	if (bTimerStarted) return;
	bTimerStarted = true;

	UAbilityTask_WaitDelay* DelayTask = UAbilityTask_WaitDelay::WaitDelay(this, StunDuration);
	DelayTask->OnFinish.AddDynamic(this, &UGA_Stun::OnStunTimeFinished);
	DelayTask->ReadyForActivation();
}

void UGA_Stun::OnStunTimeFinished()
{
	if (UAbilitySystemComponent* ASC = GetAbilitySystemComponentFromActorInfo())
	{
		ASC->CurrentMontageSetNextSectionName("Stun_loop", "Stun_exit");
	}
}

void UGA_Stun::OnMontageCompleted()
{
	EndAbility(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, false, false);
}

void UGA_Stun::OnMontageInterrupted()
{
	EndAbility(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, false, true);
}



