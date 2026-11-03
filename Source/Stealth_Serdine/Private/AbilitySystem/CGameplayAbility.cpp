// Fill out your copyright notice in the Description page of Project Settings.

#include "AbilitySystem/CGameplayAbility.h"

#include "GenericTeamAgentInterface.h"

UCGameplayAbility::UCGameplayAbility()
{
	InstancingPolicy = EGameplayAbilityInstancingPolicy::InstancedPerActor;
}
