// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Interact/CInteractableBase.h"
#include "CInteractableItemPickup.generated.h"

/**
 * 
 */
UCLASS()
class ACInteractableItemPickup : public ACInteractableBase
{
	GENERATED_BODY()
protected:
	virtual void PressedInteract_Implementation(ACCharacter* Character, ACPlayerController* PlayerController) override;
	
private:
	UPROPERTY(EditDefaultsOnly, Category = "Data")
	TSubclassOf<AActor> Data;
};
