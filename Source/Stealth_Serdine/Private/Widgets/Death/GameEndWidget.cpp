// Fill out your copyright notice in the Description page of Project Settings.


#include "Widgets/Death/GameEndWidget.h"

#include "Components/Button.h"
#include "Kismet/GameplayStatics.h"

void UGameEndWidget::NativeConstruct()
{
	Super::NativeConstruct();
	
	ReStart_Button->OnClicked.AddDynamic(this, &UGameEndWidget::OnReStartClicked);
	Quit_Button->OnClicked.AddDynamic(this, &UGameEndWidget::OnQuitClicked);
}

void UGameEndWidget::OnReStartClicked()
{
	GetOwningPlayer()->SetShowMouseCursor(false);
	UGameplayStatics::SetGamePaused(GetWorld(), false);
	
	this->RemoveFromParent();
	
	UGameplayStatics::SetViewportMouseCaptureMode(GetWorld(), EMouseCaptureMode::CapturePermanently_IncludingInitialMouseDown);
}

void UGameEndWidget::OnQuitClicked()
{
	//Loading main menu
	//UGameplayStatics::OpenLevel(GetWorld(), "MainMenu");
}