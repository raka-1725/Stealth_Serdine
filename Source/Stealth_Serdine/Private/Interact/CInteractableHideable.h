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
	ACInteractableHideable();
	virtual void PressedInteract_Implementation(ACCharacter* Character, ACPlayerController* PlayerController) override;

private:
	UPROPERTY(EditDefaultsOnly, Category = "Hide")
	FGameplayTag HidingTag;
	
	UPROPERTY(VisibleAnywhere, Category = "Hide")
	TObjectPtr<USceneComponent> HideSpot;
	
	UPROPERTY(VisibleAnywhere, Category = "Hide")
	TObjectPtr<USceneComponent> ExitSpot;
	
	UPROPERTY(EditAnywhere, Category = "Hide")
	float MaxLookYaw = 60.f;

	UPROPERTY(EditAnywhere, Category = "Hide")
	float MaxLookPitch = 40.f;
	
private:
	void EnterHide(ACCharacter* Character, ACPlayerController* PlayerController);
	void ExitHide();
	
	TWeakObjectPtr<ACCharacter> HiddenCharacter;
	TWeakObjectPtr<ACPlayerController> HiddenController;

};
