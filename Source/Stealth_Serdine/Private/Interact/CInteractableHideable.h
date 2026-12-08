// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Interact/CInteractableBase.h"
#include "GameplayTagContainer.h"
#include "CInteractableHideable.generated.h"

/**
 * 
 */
UCLASS()
class ACInteractableHideable : public ACInteractableBase
{
	GENERATED_BODY()

protected:
	virtual void PressedInteract_Implementation(ACCharacter* Character, ACPlayerController* PlayerController) override;

private:
	UPROPERTY(EditDefaultsOnly, Category = "Hide")
	FGameplayTag HidingTag;
};
