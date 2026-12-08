// Fill out your copyright notice in the Description page of Project Settings.


#include "AbilitySystem/PlayerAbilities/GA_ItemThrow.h"

#include "AbilitySystemBlueprintLibrary.h"
#include "AbilitySystemComponent.h"
#include "Abilities/GameplayAbilityTargetActor.h"
#include "AbilitySystem/PlayerAbilities/TA_ItemGroundPick.h"
#include "Abilities/Tasks/AbilityTask_PlayMontageAndWait.h"
#include "Abilities/Tasks/AbilityTask_WaitTargetData.h"
#include "Abilities/Tasks/AbilityTask_WaitConfirm.h"
#include "AbilitySystem/CAbilitySystemComponent.h"
#include "AbilitySystem/CAbilitySystemTags.h"
#include "Items/ThrowableItem.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/GameplayStaticsTypes.h"
#include "Player/CPlayerCharacter.h"

UGA_ItemThrow::UGA_ItemThrow()
{
	ActivationOwnedTags.AddTag(TAG_ABILITY_AIM_THROW);
	ActivationRequiredTags.AddTag(TAG_ABILITY_WEAPONHELDTYPE_MELEE);
	BlockAbilitiesWithTag.AddTag(TAG_ABILITY_SPRINT);
	BlockAbilitiesWithTag.AddTag(TAG_ABILITY_CRAWL);
	BlockAbilitiesWithTag.AddTag(TAG_ABILITY_CROUCH);
}

void UGA_ItemThrow::ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo,
                                    const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData)
{
	UAbilityTask_PlayMontageAndWait* PlayMontageAndWait = 
		UAbilityTask_PlayMontageAndWait::CreatePlayMontageAndWaitProxy(this, NAME_None, ThrowMontage);
	PlayMontageAndWait->OnBlendOut.AddDynamic(this, &UGA_ItemThrow::K2_EndAbility);
	PlayMontageAndWait->OnInterrupted.AddDynamic(this, &UGA_ItemThrow::K2_EndAbility);
	PlayMontageAndWait->OnCancelled.AddDynamic(this, &UGA_ItemThrow::K2_EndAbility);
	PlayMontageAndWait->OnCompleted.AddDynamic(this, &UGA_ItemThrow::K2_EndAbility);
	
	PlayMontageAndWait->ReadyForActivation();
	
	UAbilityTask_WaitTargetData* WaitTargetData = UAbilityTask_WaitTargetData::WaitTargetData(this, NAME_None, EGameplayTargetingConfirmation::UserConfirmed, TargetActorClass);
	WaitTargetData->ValidData.AddDynamic(this, &UGA_ItemThrow::TargetConfirmed);
	WaitTargetData->Cancelled.AddDynamic(this, &UGA_ItemThrow::TargetCancelled);
	WaitTargetData->ReadyForActivation();
	
	WaitTargetData->BeginSpawningActor(this, TargetActorClass, TargetActor);
	// You configure it here
	ATA_ItemGroundPick* GroundPickActor = Cast<ATA_ItemGroundPick>(TargetActor);
	if (GroundPickActor)
	{
		GroundPickActor->SetTargetAreaRadius(TargetAreaRadius);
		GroundPickActor->SetTargetTraceRange((TargetTraceRange));
		GroundPickActor->AddTargetTeamAttitude(ETeamAttitude::Hostile);
		GroundPickActor->SetShouldDrawDebug(bShouldDrawDebug);
		GroundPickActor->SetThrowImpulseSpeed(ThrowSpeed);
	}
	
	WaitTargetData->FinishSpawningActor(this, TargetActor);
}

void UGA_ItemThrow::TargetConfirmed(const FGameplayAbilityTargetDataHandle& TargetDataHandle)
{
	
	if (K2_CommitAbility())
	{
		FGameplayCueParameters BlastingGameplayCueParameters;
		BlastingGameplayCueParameters.EffectContext = MakeEffectContext(GetCurrentAbilitySpecHandle(), GetCurrentActorInfo());
		
		for (const FGameplayTag& GameplayCueTag : ThrowingCueGameplayTags)
		{
			GetAbilitySystemComponentFromActorInfo()->ExecuteGameplayCue(GameplayCueTag, BlastingGameplayCueParameters);
		}
		UE_LOG(LogTemp, Warning, TEXT("TargetConfirmed"));
		
		FActorSpawnParameters SpawnParams;
		ACPlayerCharacter* Owner = GetActorForParameters();
		SpawnParams.Owner = Owner;
		FVector SpawnLocation = FVector(Owner->GetActorLocation().X, Owner->GetActorLocation().Y, Owner->GetActorLocation().Z + 20.0f);
		FRotator SpawnRotation = TargetActor->GetActorRotation();
		
		AThrowableItem* ItemThrown = GetWorld()->SpawnActor<AThrowableItem>(InstantiatedActor, SpawnLocation, SpawnRotation, SpawnParams);
		
		if (ItemThrown)
		{
			//ItemThrown->ApplyThrowImpulse(Owner->GetLookFwdDirection(), Owner->GetRightDirection());
			ATA_ItemGroundPick* SpecificTargetActor = Cast<ATA_ItemGroundPick>(TargetActor);
			
			ItemThrown->MoveThrownItemThroughTrajectory(SpecificTargetActor->GetPredictProjectilePathParams(),
				SpecificTargetActor->GetPredictProjectilePathResults(), TargetActor->GetActorLocation(), bShouldDrawDebug);
			Owner->PlayerDiscardWeapon();
		}
	}
	
	K2_EndAbility();
}

void UGA_ItemThrow::TargetCancelled(const FGameplayAbilityTargetDataHandle& TargetDataHandle)
{
	UE_LOG(LogTemp, Warning, TEXT("TargetCancelled"));
	K2_EndAbility();
}

ACPlayerCharacter* UGA_ItemThrow::GetActorForParameters()
{
	AActor* Owner = GetActorInfo().OwnerActor.Get();
	ACPlayerCharacter* PlayerCharacter = Cast<ACPlayerCharacter>(Owner);
	return PlayerCharacter;
}
