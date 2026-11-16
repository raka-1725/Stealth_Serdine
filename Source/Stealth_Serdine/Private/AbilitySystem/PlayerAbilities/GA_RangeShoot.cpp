// Fill out your copyright notice in the Description page of Project Settings.


#include "AbilitySystem/PlayerAbilities/GA_RangeShoot.h"

#include "AbilitySystem/CAbilitySystemTags.h"

UGA_RangeShoot::UGA_RangeShoot()
{
	ActivationOwnedTags.AddTag(TAG_ABILITY_AIM_GUN);
	ActivationRequiredTags.AddTag(TAG_ABILITY_WEAPONHELDTYPE_RANGE);
	BlockAbilitiesWithTag.AddTag(TAG_ABILITY_SPRINT);
	BlockAbilitiesWithTag.AddTag(TAG_ABILITY_CRAWL);
	BlockAbilitiesWithTag.AddTag(TAG_ABILITY_CROUCH);
}
