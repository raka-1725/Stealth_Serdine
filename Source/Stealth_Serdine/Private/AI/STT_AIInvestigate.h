#pragma once

#include "CoreMinimal.h"
#include "StateTreeExecutionContext.h"
#include "StateTreeTaskBase.h"
#include "CAIController.h"
#include "CAIStateTreeHelper.h"
#include "STT_AIInvestigate.generated.h"

USTRUCT()
struct FAIInvestigateInstanceData
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, Category = "Context")
	TObjectPtr<ACAIController> Controller;

	UPROPERTY(EditAnywhere, Category = "Input")
	FVector LastSeenLocation = FVector::ZeroVector;

	UPROPERTY(EditAnywhere, Category = "Parameter")
	float AcceptanceRadius = 100.f;

	UPROPERTY(EditAnywhere, Category = "Parameter")
	float SearchTime = 3.f;

	bool bSearching = false;
	float SearchRemaining = 0.f;
};

USTRUCT(meta = (DisplayName = "AI Investigate"))
struct FSTT_AIInvestigate : public FStateTreeTaskCommonBase
{
	GENERATED_BODY()
	using FInstanceDataType = FAIInvestigateInstanceData;
	virtual const UStruct* GetInstanceDataType() const override { return FInstanceDataType::StaticStruct(); }

	virtual EStateTreeRunStatus EnterState(FStateTreeExecutionContext& Context, const FStateTreeTransitionResult& Transition) const override
	{
		FInstanceDataType& Data = Context.GetInstanceData(*this);
		Data.bSearching = false;

		const EStateTreeRunStatus Move = CAIStateTree::RequestMove(Data.Controller, nullptr, Data.LastSeenLocation, Data.AcceptanceRadius);
		if (Move != EStateTreeRunStatus::Running) { BeginSearch(Data); }
		return EStateTreeRunStatus::Running;
	}

	virtual EStateTreeRunStatus Tick(FStateTreeExecutionContext& Context, const float DeltaTime) const override
	{
		FInstanceDataType& Data = Context.GetInstanceData(*this);
		if (!Data.Controller) return EStateTreeRunStatus::Failed;

		if (!Data.bSearching)
		{
			if (CAIStateTree::CheckReached(Data.Controller, nullptr, Data.LastSeenLocation, Data.AcceptanceRadius) != EStateTreeRunStatus::Running)
			{
				BeginSearch(Data); // arrived or blocked, search from here
			}
			return EStateTreeRunStatus::Running;
		}

		Data.SearchRemaining -= DeltaTime;
		if (Data.SearchRemaining <= 0.f)
		{
			if (ACAIController* CAI = Cast<ACAIController>(Data.Controller))
			{
				if (!CAI->IsTargetCurrentlySeen()) { CAI->ClearCurrentTarget(); }
			}
			return EStateTreeRunStatus::Succeeded;
		}
		return EStateTreeRunStatus::Running;
	}

	virtual void ExitState(FStateTreeExecutionContext& Context, const FStateTreeTransitionResult& Transition) const override
	{
		FInstanceDataType& Data = Context.GetInstanceData(*this);
		if (Data.Controller) { Data.Controller->StopMovement(); }
	}

private:
	static void BeginSearch(FInstanceDataType& Data)
	{
		Data.bSearching = true;
		Data.SearchRemaining = Data.SearchTime;
	}
};
