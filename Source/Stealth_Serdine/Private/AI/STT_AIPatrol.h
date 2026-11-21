#pragma once

#include "CoreMinimal.h"
#include "NavigationSystem.h"
#include "StateTreeExecutionContext.h"
#include "StateTreeTaskBase.h"
#include "CAIController.h"
#include "CAIStateTreeHelper.h"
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
	float MinWaitTime = 1.0f;

	UPROPERTY(EditAnywhere, Category = "Parameter")
	float MaxWaitTime = 5.0f;


	bool bIsWaiting = false;
	float WaitRemaining = 0.f;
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
        Data.bIsWaiting = false;
        return StartNextLeg(Data) ? EStateTreeRunStatus::Running : BeginWait(Data);
    }
	virtual void ExitState(FStateTreeExecutionContext& Context, const FStateTreeTransitionResult& Transition) const override
	{
		FInstanceDataType& Data = Context.GetInstanceData(*this);
		if (Data.Controller) { Data.Controller->StopMovement(); }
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