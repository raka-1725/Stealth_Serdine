// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "IInteractInterface.generated.h"


UINTERFACE(MinimalAPI)
class UIInteractInterface : public UInterface
{
	GENERATED_BODY()
};

class IIInteractInterface
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "Interactable")
	void PressedInteract(ACCharacter* Character, ACPlayerController* PlayerController);
	
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "Interactable")
	void StartInteract(ACCharacter* Character, ACPlayerController* PlayerController);
	
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "Interactable")
	void EndInteract(ACCharacter* Character, ACPlayerController* PlayerController);
	
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "Interact")
	void Inspect(ACCharacter* Character, UStaticMesh* InspectedItem, const FText& ItemName, const FText& ItemDesc);
	
};
