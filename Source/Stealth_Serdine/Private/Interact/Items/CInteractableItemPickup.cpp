// Fill out your copyright notice in the Description page of Project Settings.


#include "Interact/Items/CInteractableItemPickup.h"

#include "Player/CPlayerCharacter.h"
#include "Player/CPlayerController.h"

void ACInteractableItemPickup::PressedInteract_Implementation(ACCharacter* Character,
                                                              ACPlayerController* PlayerController)
{
	Super::PressedInteract_Implementation(Character, PlayerController);
	if (!IsValid(PlayerController))
	{
		return;
	}
	
	ACPlayerCharacter* PlayerCharacter = Cast<ACPlayerCharacter>(Character);
	
	if (Data)
	{
		if (PlayerCharacter->AddToInventory(Data.GetDefaultObject()))
		{
			this->Destroy();
		}
	}
}
