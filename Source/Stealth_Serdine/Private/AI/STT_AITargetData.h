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
	UPROPERTY(EditAnywhere, Category="Context") TObjectPtr<AAIController> Controller;
	UPROPERTY(VisibleAnywhere, Category="Output") TObjectPtr<AActor> Target;
	UPROPERTY(VisibleAnywhere, Category="Output") FVector LastSeenLocation = FVector::ZeroVector;
	UPROPERTY(VisibleAnywhere, Category="Output") bool bCanSeeTarget = false;
	UPROPERTY(VisibleAnywhere, Category="Output") bool bHasTarget = false;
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
		if (const ACAIController* AIC = Cast<ACAIController>(Data.Controller))
		{
			Data.Target = AIC->GetCurrentTarget();
			Data.LastSeenLocation = AIC->LastSeenLocation;
			Data.bCanSeeTarget = AIC->bCanSeeTarget;
			Data.bHasTarget = Data.Target != nullptr;
		}
		return EStateTreeRunStatus::Running;
	}
};
