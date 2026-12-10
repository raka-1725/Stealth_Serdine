// Fill out your copyright notice in the Description page of Project Settings.


#include "AbilitySystem/PlayerAbilities/GA_LocomotionTemplate.h"

#include "AbilitySystem/CAbilitySystemComponent.h"
#include "AbilitySystem/CAbilitySystemTags.h"
#include "AbilitySystemBlueprintLibrary.h"


void UGA_LocomotionTemplate::ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo,
	const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData)
{
	if (!CommitAbility(Handle, ActorInfo, ActivationInfo))
	{
		EndAbility(Handle, ActorInfo, ActivationInfo, true, false);
		return;
	}
	
	UE_LOG(LogTemp, Warning, TEXT("Ability Triggered"));
	
	if (HasAuthorityOrPredictionKey(CurrentActorInfo, &CurrentActivationInfo))
	{
		UCAbilitySystemComponent* OwnerASC = Cast<UCAbilitySystemComponent>(ActorInfo->AbilitySystemComponent.Get());
		
		if (OwnerASC->HasMatchingGameplayTag(LocomotionGameplayTag))
		{
			OwnerASC->RemoveLooseGameplayTag(LocomotionGameplayTag);
			OwnerASC->RemoveActiveEffectsWithGrantedTags(LocomotionGameplayTagContainer);
			UE_LOG(LogTemp, Warning, TEXT("RemovedTag"));
		}
		else
		{
			FGameplayEffectSpecHandle EffectSpecHandle = MakeOutgoingGameplayEffectSpec(LocomotionEffect, 
				GetAbilityLevel(GetCurrentAbilitySpecHandle(), GetCurrentActorInfo()));
			FGameplayEffectContextHandle EffectContextHandle = MakeEffectContext(GetCurrentAbilitySpecHandle(), 
				GetCurrentActorInfo());
			EffectSpecHandle.Data->SetContext(EffectContextHandle);
			ApplyGameplayEffectSpecToOwner(GetCurrentAbilitySpecHandle(), GetCurrentActorInfo(), 
				GetCurrentActivationInfo(), EffectSpecHandle);
		}
		
		K2_EndAbility();
		return;
	}
	
	
}
