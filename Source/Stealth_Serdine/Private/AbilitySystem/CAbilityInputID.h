// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "CAbilityInputID.generated.h"

UENUM(BlueprintType)
enum class ECAbilityInputID : uint8
{
	None							UMETA(DisplayName = "None"),
	Sneak						    UMETA(DisplayName = "Sneak"),
	Crawl						    UMETA(DisplayName = "Crawl"),
	Sprint					    	UMETA(DisplayName = "Sprint"),
	Range       					UMETA(DisplayName = "Range"),
	Melee				        	UMETA(DisplayName = "Melee"),
	Throw	                        UMETA(DisplayName = "Throw"),
	
	Confirm							UMETA(DisplayName = "Confirm"),
	Cancel							UMETA(DisplayName = "Cancel"),
};