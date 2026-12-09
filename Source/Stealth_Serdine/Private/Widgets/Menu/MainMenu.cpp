// Fill out your copyright notice in the Description page of Project Settings.


#include "Widgets/Menu/MainMenu.h"

#include "LoadingWidget.h"
#include "Kismet/GameplayStatics.h"

void UMainMenu::NativeConstruct()
{
	Super::NativeConstruct();
	
	UGameplayStatics::SetViewportMouseCaptureMode(GetWorld(), EMouseCaptureMode::NoCapture);
	
	GetOwningPlayer()->SetShowMouseCursor(true);
	
	Start_Button->OnClicked.AddDynamic(this, &UMainMenu::OnStartButtonClicked);
	Quit_Button->OnClicked.AddDynamic(this, &UMainMenu::OnQuitButtonClicked);
}

void UMainMenu::OnStartButtonClicked()
{
	LoadWiget = CreateWidget<ULoadingWidget>(GetWorld(), LoadingWidgetClass);
	LoadWiget->AddToViewport();
	
	UGameplayStatics::OpenLevel(GetWorld(), MainLevelName);
	GetOwningPlayer()->SetShowMouseCursor(false);
	UGameplayStatics::SetViewportMouseCaptureMode(GetWorld(), EMouseCaptureMode::CapturePermanently_IncludingInitialMouseDown);
	
	RemoveFromParent();
}

void UMainMenu::OnQuitButtonClicked()
{
	UKismetSystemLibrary::QuitGame(GetWorld(), nullptr, EQuitPreference::Quit,false);
}



