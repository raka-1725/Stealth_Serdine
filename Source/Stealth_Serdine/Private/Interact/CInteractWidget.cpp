// Fill out your copyright notice in the Description page of Project Settings.


#include "Interact/CInteractWidget.h"

#include "Components/Border.h"
#include "Components/TextBlock.h"

void UCInteractWidget::NativeConstruct()
{
	Super::NativeConstruct();
	
	InteractText->SetText(FText::FromString("Press 'E' to Interact"));
	InteractBorder->SetVisibility(ESlateVisibility::Hidden);
}

void UCInteractWidget::ShowInteractUI(bool bShow)
{
	InteractBorder->SetVisibility(bShow ? ESlateVisibility::Visible : ESlateVisibility::Hidden);
}
