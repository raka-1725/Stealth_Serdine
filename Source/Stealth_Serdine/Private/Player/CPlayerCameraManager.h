// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Camera/PlayerCameraManager.h"
#include "CPlayerCameraManager.generated.h"

/**
 * 
 */
UCLASS()
class ACPlayerCameraManager : public APlayerCameraManager
{
	GENERATED_BODY()
	
public:
	void SetViewPitchLimits(float Max, float Min);
};
