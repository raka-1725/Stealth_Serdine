// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Components/Button.h"
#include "Components/Image.h"
#include "PauseMenu.generated.h"

/**
 * 
 */
UCLASS()
class UPauseMenu : public UUserWidget
{
	GENERATED_BODY()
	
	UPROPERTY(meta=(BindWidget))
	UButton* Resume_Button;
	
	UPROPERTY(meta=(BindWidget))
	UButton* Quit_Button;
	
	
	private:
	virtual void NativeConstruct() override;
	
	UFUNCTION()
	void OnResumeClicked();
	
	UFUNCTION()
	void OnQuitClicked();
};
