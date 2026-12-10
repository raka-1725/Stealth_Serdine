// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Components/Button.h"
#include "MainMenu.generated.h"

/**
 * 
 */
UCLASS()
class UMainMenu : public UUserWidget
{
	GENERATED_BODY()
	void NativeConstruct() override;

private:
	UPROPERTY(EditAnywhere)
	TSubclassOf<class ULoadingWidget> LoadingWidgetClass;
	
	UPROPERTY()
	ULoadingWidget* LoadWiget;
	
	UPROPERTY(EditAnywhere)
	FName MainLevelName;
	
	UPROPERTY(meta=(BindWidget))
	UButton* Start_Button;
	
	UPROPERTY(meta=(BindWidget))
	UButton* Quit_Button;
	
public:
	UFUNCTION()
	void CreateLoadingWidget();

private:
	UFUNCTION()
	void OnStartButtonClicked();
	
	UFUNCTION()	
	void OnQuitButtonClicked();
	
};
