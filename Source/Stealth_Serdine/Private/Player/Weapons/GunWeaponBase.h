// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Player/Weapons/WeaponTemplate.h"
#include "GunWeaponBase.generated.h"

/**
 * 
 */
UCLASS()
class AGunWeaponBase : public AWeaponTemplate
{
	GENERATED_BODY()
	
private:
	//Muzzle Offset
	UPROPERTY(EditDefaultsOnly, Category = "Gun")
	FVector MuzzleOffset = FVector(100.0f, 0.0f, 10.0f);
	
	//UPROPERTY(EditDefaultsOnly, Category = "VFX")
	//UNiagaraSystem* MuzzleFlash;
	
	UPROPERTY(EditDefaultsOnly, Category = "Gameplay")
	int AmmoSize = 8;
	
	UPROPERTY(EditDefaultsOnly, Category = "Gun Jamming")
	int WeaponJammingTarget;
	
	UPROPERTY(EditDefaultsOnly, Category = "Gun Jamming")
	class USoundBase* WeaponJamSound;
	
	//getters
public:
	FVector GetMuzzleOffset(){return MuzzleOffset;}
	int GetWeaponJamTarget(){return  WeaponJammingTarget;}
	USoundBase* GetWeaponJamSound(){return WeaponJamSound;}
};
