// Fill out your copyright notice in the Description page of Project Settings.


#include "Framework/MainMenuGameMode.h"
#include "Kismet/GameplayStatics.h"

void AMainMenuGameMode::BeginPlay()
{
	Super::BeginPlay();
	
	MainMenuWidget = CreateWidget<UMainMenu>(GetWorld(), MainMenuWidgetClass, "MainMenuWidget");
	MainMenuWidget->AddToViewport();
}

void AMainMenuGameMode::OpenMainLevel()
{
	UGameplayStatics::OpenLevelBySoftObjectPtr(GetWorld(), MainLevel);
}

void AMainMenuGameMode::LoadMainLevel()
{
	Loader.RequestAsyncLoad(MainLevel.ToSoftObjectPath(), FStreamableDelegate::CreateUObject(this, &AMainMenuGameMode::OpenMainLevel));
}
