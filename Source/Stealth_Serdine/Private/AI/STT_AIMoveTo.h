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
	float AcceptanceRadius = 150.f;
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
		return CAIStateTree::RequestMove(Data.Controller, Data.TargetActor, Data.TargetLocation, Data.AcceptanceRadius);
	}
	
	virtual EStateTreeRunStatus Tick(FStateTreeExecutionContext& Context, const float DeltaTime) const override
	{
		FInstanceDataType& Data = Context.GetInstanceData(*this);
		return CAIStateTree::CheckReached(Data.Controller, Data.TargetActor, Data.TargetLocation, Data.AcceptanceRadius);
	}
	
	virtual void ExitState(FStateTreeExecutionContext& Context, const FStateTreeTransitionResult& Transition) const override
	{
		FInstanceDataType& Data = Context.GetInstanceData(*this);

		if (Data.Controller)
		{
			Data.Controller->StopMovement();
		}
	}
};
