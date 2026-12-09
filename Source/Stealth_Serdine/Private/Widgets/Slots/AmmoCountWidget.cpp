// Fill out your copyright notice in the Description page of Project Settings.


#include "Widgets/Slots/AmmoCountWidget.h"

void UAmmoCountWidget::SetInitialCount(int CurrentCount, int MaxCount)
{
	CurrentAmmoCount = CurrentCount;
	MaxAmmoCount = MaxCount;
	
	UpdateCountText();
}

void UAmmoCountWidget::UpdateCount(int CurrentCount, int MaxCount)
{
	CurrentAmmoCount = CurrentCount;
	MaxAmmoCount = MaxCount;
	UpdateCountText();
}

void UAmmoCountWidget::UpdateCountText()
{
	FString Text = FString::Printf(TEXT("%d / %d"), CurrentAmmoCount,MaxAmmoCount);
	AmmoCountText->SetText(FText::FromString(Text));
}
