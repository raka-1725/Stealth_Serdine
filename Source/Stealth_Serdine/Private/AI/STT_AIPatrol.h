#pragma once

#include "CoreMinimal.h"
#include "NavigationSystem.h"
#include "StateTreeExecutionContext.h"
#include "StateTreeTaskBase.h"
#include "CAIController.h"
#include "CAIStateTreeHelper.h"
#include "STT_AIPatrol.generated.h"

enum class ECAIPatrolPhase : uint8
{
	Moving,
	Looking
};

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

	
	ECAIPatrolPhase Phase = ECAIPatrolPhase::Moving;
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
			Data.Phase = ECAIPatrolPhase::Looking;
			Data.LooksRemaining = 1;
			Data.HoldRemaining = 0.f;
		}
		return EStateTreeRunStatus::Running;
    }
    
	virtual EStateTreeRunStatus Tick(FStateTreeExecutionContext& Context, const float DeltaTime) const override
	{
		FInstanceDataType& Data = Context.GetInstanceData(*this);
		ACAIController* AIC = Data.Controller;
		if (!AIC || !AIC->GetPawn()) return EStateTreeRunStatus::Failed;

		if (Data.Phase == ECAIPatrolPhase::Moving)
		{
			if (CAIStateTree::CheckReached(AIC, nullptr, Data.CurrentDestination, Data.AcceptanceRadius) == EStateTreeRunStatus::Running)
			{
				return EStateTreeRunStatus::Running;
			}
			
			//start looking around 
			Data.Phase = ECAIPatrolPhase::Looking;
			Data.LooksRemaining = Data.LookAroundCount;
			Data.HoldRemaining = 0.f;
			return EStateTreeRunStatus::Running;
		}

		// Looking
		Data.HoldRemaining -= DeltaTime;
		if (Data.HoldRemaining > 0.f)
		{
			return EStateTreeRunStatus::Running;
		}

		if (Data.LooksRemaining > 0)
		{
			TurnToRandomDirection(Data);
			--Data.LooksRemaining;
			Data.HoldRemaining = Data.LookHoldTime;
			return EStateTreeRunStatus::Running;
		}

		// go to next random
		AIC->ClearFocus(EAIFocusPriority::Gameplay);
		if (!StartNextLeg(Data))
		{
			Data.LooksRemaining = 1;
			Data.HoldRemaining = Data.LookHoldTime;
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
	static void TurnToRandomDirection(FInstanceDataType& Data)
	{
		ACAIController* AIC = Data.Controller;
		APawn* Pawn = AIC ? AIC->GetPawn() : nullptr;
		if (!Pawn) return;

		const float Sign = FMath::RandBool() ? 1.f : -1.f;
		const float Turn = Sign * FMath::FRandRange(Data.MinTurnAngle, FMath::Max(Data.MinTurnAngle, Data.MaxTurnAngle));
		const FVector Dir = FRotator(0.f, Pawn->GetActorRotation().Yaw + Turn, 0.f).Vector();

		AIC->SetFocalPoint(Pawn->GetActorLocation() + Dir * 1000.f, EAIFocusPriority::Gameplay);
	}

	static bool StartNextLeg(FInstanceDataType& Data)
	{
		ACAIController* AIC = Data.Controller;
		if (!AIC || !AIC->GetPawn()) return false;
		
		const FVector Origin = AIC->GetPawn()->GetActorLocation();

		UNavigationSystemV1* NavSys = UNavigationSystemV1::GetCurrent(AIC->GetWorld());
		FNavLocation Point;
		if (!NavSys || !NavSys->GetRandomReachablePointInRadius(Origin, Data.PatrolRadius, Point)) return false;

		Data.CurrentDestination = Point.Location;
		if (CAIStateTree::RequestMove(AIC, nullptr, Data.CurrentDestination, Data.AcceptanceRadius) != EStateTreeRunStatus::Running)
		{
			return false;
		}

		Data.Phase = ECAIPatrolPhase::Moving;
		return true;
	}
};
