// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Interact/CInteractableBase.h"
#include "InteractableWeaponBase.generated.h"

class AWeaponTemplate;
/**
 * 
 */
UCLASS()
class AInteractableWeaponBase : public ACInteractableBase
{
	GENERATED_BODY()
protected:
	virtual void BeginPlay() override;
	virtual void PressedInteract_Implementation(ACCharacter* Character, ACPlayerController* PlayerController) override;
	
private:
	UPROPERTY(EditDefaultsOnly, Category = "Data")
	TSubclassOf<AWeaponTemplate> WeaponData;
	UPROPERTY(EditDefaultsOnly, Category = "Data")
	TSubclassOf<class UGameplayEffect> LootEffectData;
};
