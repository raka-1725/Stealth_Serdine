// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameplayCueNotifyTypes.h"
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
	UPROPERTY(EditDefaultsOnly, Category = "Gameplay")
	int AmmoSize = 8;
	
	UPROPERTY(EditDefaultsOnly, Category = "Gun Jamming")
	int WeaponJammingTarget;
	
	//getters
public:
	int GetWeaponJamTarget(){return  WeaponJammingTarget;}
};
