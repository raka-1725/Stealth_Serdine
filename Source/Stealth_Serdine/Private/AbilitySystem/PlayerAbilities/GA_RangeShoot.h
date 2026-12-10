// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystem/CGameplayAbility.h"
#include "Player/Weapons/GunWeaponBase.h"
#include "GA_RangeShoot.generated.h"

class AGunWeaponBase;
/**
 * 
 */
UCLASS()
class UGA_RangeShoot : public UCGameplayAbility
{
	GENERATED_BODY()
	
	protected:
	UGA_RangeShoot();
	virtual void ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, 
							 const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData) override;
	virtual void OnGiveAbility(const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilitySpec& Spec) override;
	
public:
	UFUNCTION()
	TSubclassOf<AGunWeaponBase> GetRelatedGunClass() const {return AbilityRelatedGun;}
	UFUNCTION()
	void SetRelatedGun(AGunWeaponBase* Gun) {AbilityRelatedGun = Gun->GetClass();}
	UFUNCTION()
	void GetAndSetAttachedWeaponValues();
	UFUNCTION()
	const int GetCurrentAmmo() const;
	
private:
	UPROPERTY(EditDefaultsOnly, Category = "Gun")
	TSubclassOf<AGunWeaponBase> AbilityRelatedGun;
	UPROPERTY(EditDefaultsOnly, Category = "Gameplay")
	int WeaponJammingTarget;
	UPROPERTY(EditDefaultsOnly, Category = "Gameplay")
	int WeaponJammingCurrent;
	UPROPERTY(EditDefaultsOnly, Category = "Gameplay")
	FVector MuzzleOffset;
	
	UPROPERTY(EditDefaultsOnly, Category = "Gameplay")
	float GunRange = 200.0f;
	
	UPROPERTY(EditDefaultsOnly, Category = "Gameplay")
	float ReportRange = 200.0f;
	
	UPROPERTY(EditDefaultsOnly, Category = "Sound")
	class USoundBase* AttackSound;
	UPROPERTY(EditDefaultsOnly, Category = "Sound")
	class USoundBase* GunEmptySound;
	UPROPERTY(EditDefaultsOnly, Category = "Sound")
	TArray<USoundBase*> EnvironmentalSound;
	
	UPROPERTY(EditDefaultsOnly, Category = "Animation")
	UAnimMontage*  ShootMontage;
	UPROPERTY(EditDefaultsOnly, Category = "Animation")
	UAnimMontage*  JammedMontage;
	
	void DoDamage(FHitResult HitResult);
	
	UPROPERTY(EditDefaultsOnly, Category = "Damage")
	TSubclassOf<class UGameplayEffect> DefaultDamageEffect;
	
	class ACPlayerCharacter* GetActorForParameters();
	
};
