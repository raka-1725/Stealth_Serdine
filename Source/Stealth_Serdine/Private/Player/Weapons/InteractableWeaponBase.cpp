// Fill out your copyright notice in the Description page of Project Settings.


#include "Player/Weapons/InteractableWeaponBase.h"

#include "AbilitySystemComponent.h"
#include "WeaponTemplate.h"
#include "Interact/CInteractableBase.h"
#include "Player/CPlayerCharacter.h"
#include "Player/CPlayerController.h"

void AInteractableWeaponBase::BeginPlay()
{
	Super::BeginPlay();
	
}

void AInteractableWeaponBase::PressedInteract_Implementation(ACCharacter* Character,
                                                             ACPlayerController* PlayerController)
{
	
	if (!IsValid(PlayerController))
	{
		return;
	}
	
	ACPlayerCharacter* PlayerCharacter = Cast<ACPlayerCharacter>(Character);
	
	if (PlayerCharacter)
	{
		if (WeaponData)
		{
			if (PlayerCharacter->GrabWeaponAndAddToSet(WeaponData))
			{
				if (LootEffectData)
				{
					FGameplayEffectContextHandle NewHandle;
					UGameplayEffect* NewEffect = NewObject<UGameplayEffect>(GetTransientPackage(), LootEffectData);
					PlayerCharacter->GetAbilitySystemComponent()
					->ApplyGameplayEffectToTarget(NewEffect, PlayerCharacter->GetAbilitySystemComponent(),1, NewHandle);
					this->Destroy();
				}
			}
		}
		else
		{
			if (LootEffectData)
			{
				FGameplayEffectContextHandle NewHandle;
				UGameplayEffect* NewEffect = NewObject<UGameplayEffect>(GetTransientPackage(), LootEffectData);
				PlayerCharacter->GetAbilitySystemComponent()
				->ApplyGameplayEffectToTarget(NewEffect, PlayerCharacter->GetAbilitySystemComponent(),1, NewHandle);
				this->Destroy();
			}
		}
	}
	
}
