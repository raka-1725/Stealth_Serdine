#pragma once

#include "CoreMinimal.h"
#include "CAIController.h"
#include "AITypes.h"
#include "Navigation/PathFollowingComponent.h"
#include "StateTreeExecutionContext.h"

namespace CAIStateTree
{
	EStateTreeRunStatus RequestMove(ACAIController* AIC, AActor* Goal, const FVector& Location, float AcceptanceRadius)
	{
		if (!AIC) return EStateTreeRunStatus::Failed;
		
		FAIMoveRequest Request;
		if (Goal)
		{
			Request.SetGoalActor(Goal);
		}
		else
		{
			Request.SetGoalLocation(Location);
		}
		
		Request.SetAcceptanceRadius(AcceptanceRadius);
		Request.SetUsePathfinding(true);
		Request.SetAllowPartialPath(true);
		
		
		const FPathFollowingRequestResult Result = AIC->MoveTo(Request);
		if (Result.Code == EPathFollowingRequestResult::AlreadyAtGoal)
		{
			return EStateTreeRunStatus::Succeeded;
		}
		else if (Result.Code == EPathFollowingRequestResult::RequestSuccessful)
		{
			return EStateTreeRunStatus::Running;
		}
		else
		{
			return EStateTreeRunStatus::Failed;
		}
	}
	
	EStateTreeRunStatus CheckReached(ACAIController* AIC, AActor* Goal, const FVector& Location, float AcceptanceRadius)
	{
		if (!AIC) return EStateTreeRunStatus::Failed;
		if (AIC->GetMoveStatus() != EPathFollowingStatus::Idle) return EStateTreeRunStatus::Running;
		
		const FVector GoalLocation = Goal ? Goal->GetActorLocation() : Location;
		const float Buffer = 150.0f;
		float Distance = FVector::Dist2D(AIC->GetPawn()->GetActorLocation(), GoalLocation);
		if (Distance <= AcceptanceRadius + Buffer)
		{
			return EStateTreeRunStatus::Succeeded;
		}
		return EStateTreeRunStatus::Failed;
	}
	
}
