// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "NativegameplayTags.h"

UE_DECLARE_GAMEPLAY_TAG_EXTERN(TAG_STAT_DEAD)
UE_DECLARE_GAMEPLAY_TAG_EXTERN(TAG_STAT_STUN)

//Tags for things like sprinting and crouching
UE_DECLARE_GAMEPLAY_TAG_EXTERN(TAG_ABILITY_CROUCH)
UE_DECLARE_GAMEPLAY_TAG_EXTERN(TAG_ABILITY_SPRINT)
UE_DECLARE_GAMEPLAY_TAG_EXTERN(TAG_ABILITY_CRAWL)


class CAbilitySystemTags
{
public:
	CAbilitySystemTags();
	~CAbilitySystemTags();
};
