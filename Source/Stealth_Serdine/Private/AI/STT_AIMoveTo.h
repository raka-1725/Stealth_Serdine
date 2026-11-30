#pragma once
#include "CoreMinimal.h"
#include "CAIController.h"
#include "StateTreeExecutionContext.h"
#include "StateTreeTaskBase.h"
#include "CAIStateTreeHelper.h"
#include "STT_AIMoveTo.generated.h"


USTRUCT()
struct FCAIMoveToInstanceData
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, Category = "Context")
	TObjectPtr<ACAIController> Controller;

	UPROPERTY(EditAnywhere, Category = "Input")
	TObjectPtr<AActor> TargetActor;

	UPROPERTY(EditAnywhere, Category = "Input")
	FVector TargetLocation = FVector::ZeroVector;

	UPROPERTY(EditAnywhere, Category = "Parameter")
	float AcceptanceRadius = 100.0f;
	
	UPROPERTY(EditAnywhere, Category = "Parameter")
	bool bFollowTarget = false;
	
	UPROPERTY(EditAnywhere, Category = "Parameter")
	float RechaseTolerance = 50.0f;
};

USTRUCT(meta = (DisplayName = "AI Move To"))
struct FSTT_AIMoveTo : public FStateTreeTaskCommonBase
{
	GENERATED_BODY()
	using FInstanceDataType = FCAIMoveToInstanceData;
	virtual const UStruct* GetInstanceDataType() const override { return FInstanceDataType::StaticStruct(); }
	
	virtual EStateTreeRunStatus EnterState(FStateTreeExecutionContext& Context, const FStateTreeTransitionResult& Transition) const override
	{
		FInstanceDataType& Data = Context.GetInstanceData(*this);
		//UE_LOG(LogTemp, Warning, TEXT("MoveTo Enter, target=%s"), *GetNameSafe(Data.TargetActor));
		const EStateTreeRunStatus Result = CAIStateTree::RequestMove(Data.Controller, Data.TargetActor, Data.TargetLocation, Data.AcceptanceRadius);
		
		if (Data.bFollowTarget && Result == EStateTreeRunStatus::Succeeded)
		{
			return EStateTreeRunStatus::Running;
		}
		return Result;
	}
	
	virtual EStateTreeRunStatus Tick(FStateTreeExecutionContext& Context, const float DeltaTime) const override
	{
		FInstanceDataType& Data = Context.GetInstanceData(*this);
		const EStateTreeRunStatus Status = CAIStateTree::CheckReached(Data.Controller, Data.TargetActor, Data.TargetLocation, Data.AcceptanceRadius);

		if (!Data.bFollowTarget)
		{
			return Status;
		}

		if (!Data.Controller || !Data.Controller->GetPawn() || !Data.TargetActor) return EStateTreeRunStatus::Failed;
		if (Status == EStateTreeRunStatus::Running) return EStateTreeRunStatus::Running;
		
		const float Dist = FVector::Dist2D(Data.Controller->GetPawn()->GetActorLocation(), Data.TargetActor->GetActorLocation());
		if (Dist > Data.AcceptanceRadius + Data.RechaseTolerance)
		{
			if (CAIStateTree::RequestMove(Data.Controller, Data.TargetActor, Data.TargetLocation, Data.AcceptanceRadius) == EStateTreeRunStatus::Failed)
			{
				return EStateTreeRunStatus::Failed;
			}
		}
		return EStateTreeRunStatus::Running;
	}
	
	virtual void ExitState(FStateTreeExecutionContext& Context, const FStateTreeTransitionResult& Transition) const override
	{
		FInstanceDataType& Data = Context.GetInstanceData(*this);
	}
};
