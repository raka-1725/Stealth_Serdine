// Fill out your copyright notice in the Description page of Project Settings.


#include "Interact/CInteractableHideable.h"
#include "AbilitySystemBlueprintLibrary.h"
#include "AbilitySystemComponent.h"
#include "Character/CCharacter.h"

void ACInteractableHideable::PressedInteract_Implementation(ACCharacter* Character,
	ACPlayerController* PlayerController)
{
	Super::PressedInteract_Implementation(Character, PlayerController);
	
	if (!IsValid(Character) || !HidingTag.IsValid())
	{
		UE_LOG(LogTemp, Warning, TEXT("HideActor: no character or HidingTag not set"));
		return;
	}

	UAbilitySystemComponent* AbilitySystemComponent = UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(Character);
	if (!AbilitySystemComponent)
	{
		return;
	}

	if (AbilitySystemComponent->HasMatchingGameplayTag(HidingTag))
	{
		AbilitySystemComponent->RemoveLooseGameplayTag(HidingTag);
		UE_LOG(LogTemp, Log, TEXT("Stopped hiding"));
	}
	else
	{
		AbilitySystemComponent->AddLooseGameplayTag(HidingTag);
		UE_LOG(LogTemp, Log, TEXT("Started hiding"));
	}
}
