// Fill out your copyright notice in the Description page of Project Settings.


#include "Widgets/Menu/PauseMenu.h"

#include "Kismet/GameplayStatics.h"

void UPauseMenu::NativeConstruct()
{
	Super::NativeConstruct();
	
	Resume_Button->OnClicked.AddDynamic(this, &UPauseMenu::OnResumeClicked);
	Quit_Button->OnClicked.AddDynamic(this, &UPauseMenu::OnQuitClicked);
}

void UPauseMenu::OnResumeClicked()
{
	GetOwningPlayer()->SetShowMouseCursor(false);
	UGameplayStatics::SetGamePaused(GetWorld(), false);
	
	this->RemoveFromParent();
	
	UGameplayStatics::SetViewportMouseCaptureMode(GetWorld(), EMouseCaptureMode::CapturePermanently_IncludingInitialMouseDown);
}

void UPauseMenu::OnQuitClicked()
{
	//Loading main menu
	//UGameplayStatics::OpenLevel(GetWorld(), "Level_MainMenu");
}
