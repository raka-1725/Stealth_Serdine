// Fill out your copyrc ight notice in the Description page of Project Settings.


#include "Interact/CInspectWidget.h"
#include "Components/TextBlock.h"

void UCInspectWidget::SetItemInfo(const FText& Name, const FText& Description)
{
	if (ItemName) ItemName->SetText(Name);
	if (ItemDesc) ItemDesc->SetText(Description);
}