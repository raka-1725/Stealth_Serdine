// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "CInteractWidget.generated.h"

class UBorder;

class UTextBlock;
/**
 * 
 */
UCLASS()
class UCInteractWidget : public UUserWidget
{
	GENERATED_BODY()
public:
	virtual void NativeConstruct() override;
	
	UFUNCTION()
	void ShowInteractUI(bool bShow);
	
private:
	UPROPERTY(EditAnywhere, meta = (BindWidget))
	TObjectPtr<UTextBlock> InteractText;
	
	UPROPERTY(EditAnywhere, meta = (BindWidget))\
	TObjectPtr<UBorder> InteractBorder;
};
