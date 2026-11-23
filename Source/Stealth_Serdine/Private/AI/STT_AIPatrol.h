#pragma once

#include "CoreMinimal.h"
#include "NavigationSystem.h"
#include "StateTreeExecutionContext.h"
#include "StateTreeTaskBase.h"
#include "CAIController.h"
#include "CAIStateTreeHelper.h"
#include "STT_AIPatrol.generated.h"


USTRUCT()
struct FAIPatrolInstanceData
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, Category = "Context")
	TObjectPtr<ACAIController> Controller;

	UPROPERTY(EditAnywhere, Category = "Parameter")
	float PatrolRadius = 1500.0f;

	UPROPERTY(EditAnywhere, Category = "Parameter")
	float AcceptanceRadius = 100.0f;
	
	UPROPERTY(EditAnywhere, Category = "Parameter")
	int32 LookAroundCount = 2;
	
	UPROPERTY(EditAnywhere, Category = "Parameter")
	float MinTurnAngle = 60.0f;

	UPROPERTY(EditAnywhere, Category = "Parameter")
	float MaxTurnAngle = 180.0f;
	
	UPROPERTY(EditAnywhere, Category = "Parameter")
	float MinWaitTime = 1.0f;

	UPROPERTY(EditAnywhere, Category = "Parameter")
	float MaxWaitTime = 5.0f;
	
	UPROPERTY(EditAnywhere, Category = "Parameter")
	float LookHoldTime = 1.5f;

	
	int32 LooksRemaining = 0;
	float HoldRemaining = 0.f;
	FVector CurrentDestination = FVector::ZeroVector;
};

USTRUCT(meta = (DisplayName = "AI Patrol"))
struct FSTT_AIPatrol : public FStateTreeTaskCommonBase
{
    GENERATED_BODY()
	using FInstanceDataType = FAIPatrolInstanceData;
	virtual const UStruct* GetInstanceDataType() const override { return FInstanceDataType::StaticStruct(); }
	
    virtual EStateTreeRunStatus EnterState(FStateTreeExecutionContext& Context, const FStateTreeTransitionResult& Transition) const override
    {
		FInstanceDataType& Data = Context.GetInstanceData(*this);
		if (!StartNextLeg(Data))
		{
			Data.LooksRemaining = 1;
			Data.HoldRemaining = 0.f;
		}
		return EStateTreeRunStatus::Running;
    }
	
	virtual void ExitState(FStateTreeExecutionContext& Context, const FStateTreeTransitionResult& Transition) const override
	{
		FInstanceDataType& Data = Context.GetInstanceData(*this);
		if (Data.Controller)
		{
			Data.Controller->StopMovement();
			Data.Controller->ClearFocus(EAIFocusPriority::Gameplay);
		}
	}
	
private:
	static EStateTreeRunStatus BeginWait(FInstanceDataType& Data)
	{
		Data.bIsWaiting = true;
		Data.WaitRemaining = FMath::FRandRange(Data.MinWaitTime, FMath::Max(Data.MinWaitTime, Data.MaxWaitTime));
		return EStateTreeRunStatus::Running;
	}

	static bool StartNextLeg(FInstanceDataType& Data)
	{
		ACAIController* AIC = Data.Controller;
		if (!AIC || !AIC->GetPawn()) return false;

		FVector Origin = AIC->GetPawn()->GetActorLocation();

		UNavigationSystemV1* NavSys = UNavigationSystemV1::GetCurrent(AIC->GetWorld());
		FNavLocation Point;
		
		UE_LOG(LogTemp, Log, TEXT("Starting Nav Location"));
		
		//random point in radius -> change it to waypoint system?
		if (!NavSys || !NavSys->GetRandomReachablePointInRadius(Origin, Data.PatrolRadius, Point)) return false;

		Data.CurrentDestination = Point.Location;
		return CAIStateTree::RequestMove(AIC, nullptr, Data.CurrentDestination, Data.AcceptanceRadius) == EStateTreeRunStatus::Running;
		
	}
	
};