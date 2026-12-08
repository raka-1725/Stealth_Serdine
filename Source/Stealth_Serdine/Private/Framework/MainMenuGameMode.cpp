// Fill out your copyright notice in the Description page of Project Settings.


#include "Framework/MainMenuGameMode.h"

void AMainMenuGameMode::BeginPlay()
{
	Super::BeginPlay();
	
	MainMenuWidget = CreateWidget<UMainMenu>(GetWorld(), MainMenuWidgetClass, "MainMenuWidget");
	MainMenuWidget->AddToViewport();
}
