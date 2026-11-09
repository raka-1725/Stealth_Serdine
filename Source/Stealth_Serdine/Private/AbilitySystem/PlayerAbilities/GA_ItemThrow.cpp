// Fill out your copyright notice in the Description page of Project Settings.


#include "AbilitySystem/PlayerAbilities/GA_ItemThrow.h"

#include "AbilitySystemBlueprintLibrary.h"
#include "AbilitySystemComponent.h"
#include "Abilities/GameplayAbilityTargetActor.h"
#include "AbilitySystem/PlayerAbilities/TA_ItemGroundPick.h"
#include "Abilities/Tasks/AbilityTask_PlayMontageAndWait.h"
#include "Abilities/Tasks/AbilityTask_WaitTargetData.h"
#include "AbilitySystem/CAbilitySystemTags.h"

UGA_ItemThrow::UGA_ItemThrow()
{
	ActivationOwnedTags.AddTag(TAG_ABILITY_AIM);
	BlockAbilitiesWithTag.AddTag(TAG_ABILITY_SPRINT);
	BlockAbilitiesWithTag.AddTag(TAG_ABILITY_CRAWL);
	BlockAbilitiesWithTag.AddTag(TAG_ABILITY_CROUCH);
}

void UGA_ItemThrow::ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo,
                                    const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData)
{
	UAbilityTask_PlayMontageAndWait* PlayMontageAndWait = UAbilityTask_PlayMontageAndWait::CreatePlayMontageAndWaitProxy(this, NAME_None, ThrowMontage);
	PlayMontageAndWait->OnBlendOut.AddDynamic(this, &UGA_ItemThrow::K2_EndAbility);
	PlayMontageAndWait->OnInterrupted.AddDynamic(this, &UGA_ItemThrow::K2_EndAbility);
	PlayMontageAndWait->OnCancelled.AddDynamic(this, &UGA_ItemThrow::K2_EndAbility);
	PlayMontageAndWait->OnCompleted.AddDynamic(this, &UGA_ItemThrow::K2_EndAbility);
	
	PlayMontageAndWait->ReadyForActivation();
	
	UAbilityTask_WaitTargetData* WaitTargetData = UAbilityTask_WaitTargetData::WaitTargetData(this, NAME_None, EGameplayTargetingConfirmation::UserConfirmed, TargetActorClass);
	
	WaitTargetData->ValidData.AddDynamic(this, &UGA_ItemThrow::TargetConfirmed);
	WaitTargetData->Cancelled.AddDynamic(this, &UGA_ItemThrow::TargetCancelled);
	WaitTargetData->ReadyForActivation();
	
	AGameplayAbilityTargetActor* TargetActor = nullptr;
	WaitTargetData->BeginSpawningActor(this, TargetActorClass, TargetActor);
	// You configure it here
	ATA_ItemGroundPick* GroundPickActor = Cast<ATA_ItemGroundPick>(TargetActor);
	if (GroundPickActor)
	{
		GroundPickActor->SetTargetAreaRadius(TargetAreaRadius);
		GroundPickActor->SetTargetTraceRange((TargetTraceRange));
		GroundPickActor->AddTargetTeamAttitude(ETeamAttitude::Hostile);
		GroundPickActor->SetShouldDrawDebug(bShouldDrawDebug);
	}
	
	WaitTargetData->FinishSpawningActor(this, TargetActor);
}

void UGA_ItemThrow::TargetConfirmed(const FGameplayAbilityTargetDataHandle& TargetDataHandle)
{
	UE_LOG(LogTemp, Warning, TEXT("TargetConfirmed"));
	for (AActor* TargetActor : UAbilitySystemBlueprintLibrary::GetAllActorsFromTargetData(TargetDataHandle))
	{
		UE_LOG(LogTemp, Warning, TEXT("Found Target: %s"), *(TargetActor->GetName()));
	}
	
	if (K2_CommitAbility())
	{
		FGameplayCueParameters BlastingGameplayCueParameters;
		BlastingGameplayCueParameters.EffectContext = MakeEffectContext(GetCurrentAbilitySpecHandle(), GetCurrentActorInfo());
		BlastingGameplayCueParameters.EffectContext.AddHitResult(UAbilitySystemBlueprintLibrary::GetHitResultFromTargetData(TargetDataHandle,1));
		
		for (const FGameplayTag& GameplayCueTag : ThrowingCueGameplayTags)
		{
			GetAbilitySystemComponentFromActorInfo()->ExecuteGameplayCue(GameplayCueTag, BlastingGameplayCueParameters);
		}
		
	}
	
	K2_EndAbility();
}

void UGA_ItemThrow::TargetCancelled(const FGameplayAbilityTargetDataHandle& TargetDataHandle)
{
	UE_LOG(LogTemp, Warning, TEXT("TargetCancelled"));
	K2_EndAbility();
}
