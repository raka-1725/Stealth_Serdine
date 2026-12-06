// Fill out your copyright notice in the Description page of Project Settings.


#include "AbilitySystem/EnemyAbilities/GA_Attack.h"

#include "AbilitySystemBlueprintLibrary.h"
#include "AbilitySystemComponent.h"
#include "Abilities/Tasks/AbilityTask_PlayMontageAndWait.h"
#include "AbilitySystem/CAbilitySystemTags.h"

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
	AActor* Avatar = GetAvatarActorFromActorInfo();
	UWorld* World = Avatar ? Avatar->GetWorld() : nullptr;
	if (!Avatar || !World) return;
	
	const FVector Start = Avatar->GetActorLocation();
	const FVector End = Start + Avatar->GetActorForwardVector() * AttackReach;

	TArray<FHitResult> HitResults;
	FCollisionQueryParams Params(SCENE_QUERY_STAT(EnemyAttackSweep), false, Avatar);
	World->SweepMultiByChannel(HitResults, Start, End, FQuat::Identity, ECC_Pawn,
		FCollisionShape::MakeSphere(AttachDetectionSweepRadius), Params);

	if (bShouldDrawDebug)
	{
		DrawDebugCapsule(World, (Start + End) * 0.5f, AttackReach * 0.5f + AttachDetectionSweepRadius,
		   AttachDetectionSweepRadius, FRotationMatrix::MakeFromZ(End - Start).ToQuat(), FColor::Red, false, 1.0f);
	}

	TSet<AActor*> AlreadyHit;
	
	for (const FHitResult& HitResult : HitResults)
	{
		AActor* HitTarget = HitResult.GetActor();
		if (!HitTarget || AlreadyHit.Contains(HitTarget)) continue;
		AlreadyHit.Add(HitTarget);

		//only player
		const APawn* HitPawn = Cast<APawn>(HitTarget);
		if (!HitPawn || !HitPawn->IsPlayerControlled()) continue;

		ApplyHitEffect(HitTarget);
	}
}
void UGA_Attack::ApplyHitEffect(AActor* TargetActor)
{
	
	UAbilitySystemComponent* TargetASC = UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(TargetActor);
	UAbilitySystemComponent* SourceASC = GetAbilitySystemComponentFromActorInfo();
	if (!TargetASC || !SourceASC) return;
	
	if (TargetASC->HasMatchingGameplayTag(TAG_STAT_DEAD)) return;
	
	if (TargetASC->HasMatchingGameplayTag(DeadTag)) return;
	
	const FGameplayEffectSpecHandle SpecHandle = MakeOutgoingGameplayEffectSpec(HitEffect, GetAbilityLevel());
	if (!SpecHandle.IsValid()) {return;}
	SourceASC->ApplyGameplayEffectSpecToTarget(*SpecHandle.Data.Get(),TargetASC);
	
	//UE_LOG(LogTemp,Warning, TEXT("Target : %s"), SpecHandle.Data.Get());
}
