// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "NativegameplayTags.h"

UE_DECLARE_GAMEPLAY_TAG_EXTERN(TAG_STAT_DEAD)
UE_DECLARE_GAMEPLAY_TAG_EXTERN(TAG_STAT_STUN)
UE_DECLARE_GAMEPLAY_TAG_EXTERN(TAG_STAT_GUNJAMMED)

//Tags for things like sprinting and crouching
UE_DECLARE_GAMEPLAY_TAG_EXTERN(TAG_ABILITY_CROUCH)
UE_DECLARE_GAMEPLAY_TAG_EXTERN(TAG_ABILITY_SPRINT)
UE_DECLARE_GAMEPLAY_TAG_EXTERN(TAG_ABILITY_CRAWL)
UE_DECLARE_GAMEPLAY_TAG_EXTERN(TAG_ABILITY_AIM)


class CAbilitySystemTags
{
public:
	CAbilitySystemTags();
	~CAbilitySystemTags();
};
