// Fill out your copyright notice in the Description page of Project Settings.


#include "Player/CPlayerCameraManager.h"

void ACPlayerCameraManager::SetViewPitchLimits(float Max, float Min)
{
	ViewPitchMax = Max;
	ViewPitchMin = Min;
}
