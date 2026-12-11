// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Interact/CInteractableBase.h"
#include "ItemEndGameCheckerInteract.generated.h"

class ACGameMode;
/**
 * 
 */
UCLASS()
class AItemEndGameCheckerInteract : public ACInteractableBase
{
	GENERATED_BODY()
protected:
	virtual void BeginPlay() override;
	virtual void PressedInteract_Implementation(ACCharacter* Character, ACPlayerController* PlayerController) override;
	
private:
	UPROPERTY(EditDefaultsOnly, Category = "Data")
	ACGameMode* GameMode;
	UPROPERTY(EditDefaultsOnly, Category = "Data")
	TSubclassOf<AActor> RequiredActor;
};
