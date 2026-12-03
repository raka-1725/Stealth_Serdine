// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "CAIController.h"
#include "StateTreeExecutionContext.h"
#include "StateTreeTaskBase.h"
#include "STT_AITargetData.generated.h"

/**
 * 
 */


USTRUCT()
struct FCAITargetInstanceData
{
	GENERATED_BODY()
	UPROPERTY(EditAnywhere, Category="Context") TObjectPtr<ACAIController> Controller;
	UPROPERTY(VisibleAnywhere, Category="Input") TObjectPtr<AActor> Target;
	UPROPERTY(VisibleAnywhere, Category="Input") FVector LastSeenLocation = FVector::ZeroVector;
	UPROPERTY(VisibleAnywhere, Category="Status") bool bCanSeeTarget = false;
	UPROPERTY(VisibleAnywhere, Category="Status") bool bHasTarget = false;
};


USTRUCT(meta=(DisplayName ="AI Target Data"))
struct  FSTT_AITargetData : public FStateTreeTaskCommonBase
{
	GENERATED_BODY()
	using FInstanceDataType = FCAITargetInstanceData;
	virtual const UStruct* GetInstanceDataType() const override { return FInstanceDataType::StaticStruct(); }
	virtual EStateTreeRunStatus Tick(FStateTreeExecutionContext& Context, const float DeltaTime) const override
	{
		FInstanceDataType& Data = Context.GetInstanceData(*this);
		if (ACAIController* AIC = Cast<ACAIController>(Data.Controller))
		{
			Data.Target = AIC->GetCurrentTarget();
			Data.bCanSeeTarget = AIC->IsTargetCurrentlySeen();
			if (Data.bCanSeeTarget && Data.Target)
			{
				AIC->LastSeenLocation = Data.Target->GetActorLocation();
			}
			Data.LastSeenLocation = AIC->LastSeenLocation;
			Data.bHasTarget = Data.Target != nullptr;
		}
		return EStateTreeRunStatus::Running;
	}
};
