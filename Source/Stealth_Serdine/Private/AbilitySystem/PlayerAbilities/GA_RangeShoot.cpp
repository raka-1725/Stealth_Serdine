// Fill out your copyright notice in the Description page of Project Settings.


#include "AbilitySystem/PlayerAbilities/GA_RangeShoot.h"

#include "AbilitySystemBlueprintLibrary.h"
#include "Abilities/Tasks/AbilityTask_PlayMontageAndWait.h"
#include "AbilitySystem/CAbilitySystemTags.h"
#include "AI/CAIController.h"
#include "Perception/AISense_Hearing.h"
#include "Player/CPlayerCharacter.h"

UGA_RangeShoot::UGA_RangeShoot()
{
	ActivationOwnedTags.AddTag(TAG_ABILITY_AIM_GUN);
	ActivationRequiredTags.AddTag(TAG_ABILITY_WEAPONHELDTYPE_RANGE);
	BlockAbilitiesWithTag.AddTag(TAG_ABILITY_SPRINT);
	BlockAbilitiesWithTag.AddTag(TAG_ABILITY_CRAWL);
	BlockAbilitiesWithTag.AddTag(TAG_ABILITY_CROUCH);
	ActivationBlockedTags.AddTag(TAG_ABILITY_SHOOTCOOLDOWN);
}

void UGA_RangeShoot::ActivateAbility(const FGameplayAbilitySpecHandle Handle,
	const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo,
	const FGameplayEventData* TriggerEventData)
{
	if (!CommitAbility(Handle, ActorInfo, ActivationInfo))
	{
		EndAbility(Handle, ActorInfo, ActivationInfo, true, false);
		return;
	}
	
	ACPlayerCharacter* OwningActor = GetActorForParameters();
	
	if (bool bIsJammed = (FMath::RandRange(0, WeaponJammingTarget + 3) == WeaponJammingTarget))
	{
		UE_LOG(LogTemp, Warning, TEXT("Gun Jammed! with Target of %d"), WeaponJammingTarget);
		if (HasAuthorityOrPredictionKey(ActorInfo, &ActivationInfo))
		{
			UAbilityTask_PlayMontageAndWait* PlayMontageAndWait = UAbilityTask_PlayMontageAndWait::CreatePlayMontageAndWaitProxy(this, NAME_None, JammedMontage);
		
			PlayMontageAndWait->OnCompleted.AddDynamic(this, &UGA_RangeShoot::K2_EndAbility);
			PlayMontageAndWait->OnCancelled.AddDynamic(this, &UGA_RangeShoot::K2_EndAbility);
			PlayMontageAndWait->OnInterrupted.AddDynamic(this, &UGA_RangeShoot::K2_EndAbility);
			PlayMontageAndWait->OnBlendOut.AddDynamic(this, &UGA_RangeShoot::K2_EndAbility);
		
			PlayMontageAndWait->ReadyForActivation();
			
			OwningActor->PlayerDiscardWeapon();
		}
		return;
	}
	
	FCollisionQueryParams QueryParams;
	QueryParams.AddIgnoredActor(OwningActor);
	FHitResult OutHit;
	GetWorld()->LineTraceSingleByChannel(OutHit, OwningActor->GetActorLocation(), OwningActor->GetActorLocation() + (OwningActor->GetActorRotation().Vector() * 3000
		), ECollisionChannel::ECC_Pawn, QueryParams);
	
	if (bShouldDrawDebug)
	{
		DrawDebugLine(GetWorld(), OwningActor->GetActorLocation(), OwningActor->GetActorLocation() + (OwningActor->GetLookFwdDirection() * GunRange), FColor::Red,
		false, 5.0f, 5, 5.0f);
	}
	if (HasAuthorityOrPredictionKey(ActorInfo, &ActivationInfo))
	{
		UAbilityTask_PlayMontageAndWait* PlayMontageAndWait = UAbilityTask_PlayMontageAndWait::CreatePlayMontageAndWaitProxy(this, NAME_None, ShootMontage);
		
		PlayMontageAndWait->OnCompleted.AddDynamic(this, &UGA_RangeShoot::K2_EndAbility);
		PlayMontageAndWait->OnCancelled.AddDynamic(this, &UGA_RangeShoot::K2_EndAbility);
		PlayMontageAndWait->OnInterrupted.AddDynamic(this, &UGA_RangeShoot::K2_EndAbility);
		PlayMontageAndWait->OnBlendOut.AddDynamic(this, &UGA_RangeShoot::K2_EndAbility);
		
		PlayMontageAndWait->ReadyForActivation();
	}
	DoDamage(OutHit);
	
	//reporting gun shot
	UAISense_Hearing::ReportNoiseEvent(GetWorld(), OwningActor->GetActorLocation(),1, nullptr,ReportRange,NAME_None);
}

void UGA_RangeShoot::OnGiveAbility(const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilitySpec& Spec)
{	
	if (AbilityRelatedGun)
	{
		GetAndSetAttachedWeaponValues();
	}
}

void UGA_RangeShoot::GetAndSetAttachedWeaponValues()
{
	AGunWeaponBase* GunWeaponTemplate = AbilityRelatedGun.GetDefaultObject();
	if (GunWeaponTemplate)
	{
		WeaponJammingTarget = GunWeaponTemplate->GetWeaponJamTarget();
		AttackSound = GunWeaponTemplate->GetAttackSound();
		GunEmptySound = GunWeaponTemplate->GetEmptySound();
		EnvironmentalSound = GunWeaponTemplate->GetEnvironmentalSounds();
	
		GunWeaponTemplate->DestroyConstructedComponents();
	}
}

const int UGA_RangeShoot::GetCurrentAmmo() const
{
	return WeaponJammingCurrent;
}

void UGA_RangeShoot::DoDamage(FHitResult HitResult)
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

class ACPlayerCharacter* UGA_RangeShoot::GetActorForParameters()
{
	AActor* Owner = GetActorInfo().OwnerActor.Get();
	ACPlayerCharacter* PlayerCharacter = Cast<ACPlayerCharacter>(Owner);
	return PlayerCharacter;
}
