// Fill out your copyright notice in the Description page of Project Settings.


#include "AbilitySystem/EnemyAbilities/GA_Attack.h"

#include "AbilitySystemBlueprintLibrary.h"
#include "Abilities/Tasks/AbilityTask_PlayMontageAndWait.h"

UGA_Attack::UGA_Attack()
{
	InstancingPolicy = EGameplayAbilityInstancingPolicy::InstancedPerActor;
	NetExecutionPolicy = EGameplayAbilityNetExecutionPolicy::LocalOnly;
}

void UGA_Attack::ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo,
                                 const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData)
{
	Super::ActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);
	
	if (!CommitAbility(Handle, ActorInfo, ActivationInfo))
	{
		EndAbility(Handle, ActorInfo, ActivationInfo, true, false);
		return;
	}
	
	UAbilityTask_PlayMontageAndWait* PlayMontageAndWait = UAbilityTask_PlayMontageAndWait::CreatePlayMontageAndWaitProxy(this, NAME_None, GetMontageToPlay());
	PlayMontageAndWait->OnCompleted.AddDynamic(this, &UGA_Attack::OnMontageCompleted);
	PlayMontageAndWait->ReadyForActivation();
	
	//UE_LOG(LogTemp, Warning, TEXT("PlayMontageAndWait"));
}

UAnimMontage* UGA_Attack::GetMontageToPlay() const
{
	//implement confirm kill here
	UAnimMontage* MontageToPlay = NormalAttackMontage;
	return MontageToPlay;
}

void UGA_Attack::OnMontageCompleted()
{
	EndAbility(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, false, false);
}


void UGA_Attack::DoDamage(FGameplayEventData EventData)
{
	TArray<FHitResult> HitResults = GetHitResultsFromSweepLocationTargetData(EventData.TargetData, AttachDetectionSweepRadius, ETeamAttitude::Hostile, bShouldDrawDebug);
	
	for (const FHitResult& HitResult : HitResults)
	{
		//add gameplay effect later
		
		ApplyGameplayEffectSpecToTarget(GetCurrentAbilitySpecHandle(), GetCurrentActorInfo(), 
			GetCurrentActivationInfo(),nullptr,
			UAbilitySystemBlueprintLibrary::AbilityTargetDataFromActor(HitResult.GetActor()));
		
		//UE_LOG(LogTemp, Warning, TEXT("Do damage"))
	}
}
void UGA_Attack::ApplyHitEffect(AActor* Victim)
{
	
}
