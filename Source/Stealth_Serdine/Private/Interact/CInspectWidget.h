// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Components/TextBlock.h"
#include "CInspectWidget.generated.h"

/**
 * 
 */
UCLASS()
class UCInspectWidget : public UUserWidget
{
	GENERATED_BODY()
	
public:
	void SetItemInfo(const FText& Name, const FText& Description);	
	
protected:
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> ItemName;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> ItemDesc;
};
