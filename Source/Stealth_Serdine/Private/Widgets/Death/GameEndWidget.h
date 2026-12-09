// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Components/Button.h"
#include "GameEndWidget.generated.h"

/**
 * 
 */
UCLASS()
class UGameEndWidget : public UUserWidget
{
	GENERATED_BODY()
	
	UPROPERTY(meta=(BindWidget))
	UButton* ReStart_Button;
	
	UPROPERTY(meta=(BindWidget))
	UButton* Quit_Button;
	
	
private:
	virtual void NativeConstruct() override;
	
	UFUNCTION()
	void OnReStartClicked();
	
	UFUNCTION()
	void OnQuitClicked();
};
