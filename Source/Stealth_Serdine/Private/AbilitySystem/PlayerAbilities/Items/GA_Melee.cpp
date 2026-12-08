// Fill out your copyright notice in the Description page of Project Settings.


#include "AbilitySystem/PlayerAbilities/Items/GA_Melee.h"

#include "AbilitySystemBlueprintLibrary.h"
#include "Abilities/Tasks/AbilityTask_PlayMontageAndWait.h"
#include "Abilities/Tasks/AbilityTask_WaitGameplayEvent.h"
#include "AbilitySystem/CAbilitySystemTags.h"
#include "AI/CAIController.h"

UGA_Melee::UGA_Melee()
{
	AbilityTags.AddTag(TAG_ABILITY_BASICATTACK);
	SetAssetTags(FGameplayTagContainer(TAG_ABILITY_BASICATTACK));
	BlockAbilitiesWithTag.AddTag(TAG_ABILITY_BASICATTACK);
	ActivationRequiredTags.AddTag(TAG_ABILITY_WEAPONHELDTYPE_MELEE);
}

void UGA_Melee::ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData)
{
	if (!CommitAbility(Handle, ActorInfo, ActivationInfo))
	{
		EndAbility(Handle, ActorInfo, ActivationInfo, true, false);
		return;
	}
	
	NextComboName = NAME_None;
	
	if (HasAuthorityOrPredictionKey(ActorInfo, &ActivationInfo))
	{
		UAbilityTask_PlayMontageAndWait* PlayMontageAndWait = UAbilityTask_PlayMontageAndWait::CreatePlayMontageAndWaitProxy(this, NAME_None, ComboMontage);
		
		PlayMontageAndWait->OnCompleted.AddDynamic(this, &UGA_Melee::K2_EndAbility);
		PlayMontageAndWait->OnCancelled.AddDynamic(this, &UGA_Melee::K2_EndAbility);
		PlayMontageAndWait->OnInterrupted.AddDynamic(this, &UGA_Melee::K2_EndAbility);
		PlayMontageAndWait->OnBlendOut.AddDynamic(this, &UGA_Melee::K2_EndAbility);
		
		PlayMontageAndWait->ReadyForActivation();
	}
	
	UAbilityTask_WaitGameplayEvent* WaitDamageEvent = UAbilityTask_WaitGameplayEvent::WaitGameplayEvent(this, TAG_STAT_DODAMAGE);
	WaitDamageEvent->EventReceived.AddDynamic(this, &UGA_Melee::DoDamage);
	WaitDamageEvent->ReadyForActivation();
}

void UGA_Melee::DoDamage(FGameplayEventData EventData)
{
	UE_LOG(LogTemp, Warning, TEXT("DoDamage"));
	TArray<FHitResult> HitResults = GetHitResultsFromSweepLocationTargetData(EventData.TargetData, AttachDetectionSweepRadius, ETeamAttitude::Hostile, bShouldDrawDebug);
	for (const FHitResult& HitResult : HitResults)
	{
		if (HitResult.GetActor())
		{
			UE_LOG(LogTemp, Warning, TEXT("Hit Result name is: %s"), *HitResult.GetActor()->GetName());
			//No Team right now, so this doesn't work. Check if it's an enemy character
			if (ACAIController* AIController = Cast<ACAIController>(HitResult.GetActor()->GetInstigatorController()))
			{
				UE_LOG(LogTemp, Warning, TEXT("Has AI Controller, thus is enemy"));
			}
			TSubclassOf<UGameplayEffect> DamageEffect = DefaultDamageEffect;
			FGameplayEffectSpecHandle EffectSpecHandle = MakeOutgoingGameplayEffectSpec(DamageEffect, GetAbilityLevel(GetCurrentAbilitySpecHandle(), GetCurrentActorInfo()));
			FGameplayEffectContextHandle EffectContextHandle = MakeEffectContext(GetCurrentAbilitySpecHandle(), GetCurrentActorInfo());
			EffectContextHandle.AddHitResult(HitResult);
			EffectSpecHandle.Data->SetContext(EffectContextHandle);
		
			ApplyGameplayEffectSpecToTarget(GetCurrentAbilitySpecHandle(), GetCurrentActorInfo(), GetCurrentActivationInfo(), 
				EffectSpecHandle, UAbilitySystemBlueprintLibrary::AbilityTargetDataFromActor(HitResult.GetActor()));
		}
	}
}