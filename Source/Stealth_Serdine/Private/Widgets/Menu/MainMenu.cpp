// Fill out your copyright notice in the Description page of Project Settings.


#include "Widgets/Menu/MainMenu.h"

#include "LoadingWidget.h"
#include "Framework/MainMenuGameMode.h"
#include "Kismet/GameplayStatics.h"

void UMainMenu::NativeConstruct()
{
	Super::NativeConstruct();
	
	UGameplayStatics::SetViewportMouseCaptureMode(GetWorld(), EMouseCaptureMode::NoCapture);
	
	GetOwningPlayer()->SetShowMouseCursor(true);
	
	Start_Button->OnClicked.AddDynamic(this, &UMainMenu::OnStartButtonClicked);
	Quit_Button->OnClicked.AddDynamic(this, &UMainMenu::OnQuitButtonClicked);
}

void UMainMenu::CreateLoadingWidget()
{
	LoadWiget = CreateWidget<ULoadingWidget>(GetWorld(), LoadingWidgetClass);
	LoadWiget->AddToViewport();
	GetOwningPlayer()->SetShowMouseCursor(false);
	UGameplayStatics::SetViewportMouseCaptureMode(GetWorld(), EMouseCaptureMode::CapturePermanently_IncludingInitialMouseDown);
	
	AMainMenuGameMode* GM = Cast<AMainMenuGameMode>(UGameplayStatics::GetGameMode(GetWorld()));
	GM->LoadMainLevel();

	RemoveFromParent();
}

void UMainMenu::OnStartButtonClicked()
{
	CreateLoadingWidget();
}

void UMainMenu::OnQuitButtonClicked()
{
	UKismetSystemLibrary::QuitGame(GetWorld(), nullptr, EQuitPreference::Quit,false);
}



