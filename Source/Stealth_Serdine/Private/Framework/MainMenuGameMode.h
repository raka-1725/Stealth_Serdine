// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Framework/CGameMode.h"
#include "Widgets/Menu/MainMenu.h"
#include "MainMenuGameMode.generated.h"

/**
 * 
 */
UCLASS()
class AMainMenuGameMode : public ACGameMode
{
	GENERATED_BODY()
	
	virtual void BeginPlay() override; 
	
	UPROPERTY(EditDefaultsOnly, Category="Widget")
	TSubclassOf<class UMainMenu> MainMenuWidgetClass;
	
	UPROPERTY()
	UMainMenu* MainMenuWidget;
	
};
