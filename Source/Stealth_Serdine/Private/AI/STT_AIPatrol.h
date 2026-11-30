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
	
	UPROPERTY(EditAnywhere, Category = "Parameter")
	float TurnSpeed = 90.0f;

	
	ECAIPatrolPhase Phase = ECAIPatrolPhase::Moving;
	int32 LooksRemaining = 0;
	float HoldRemaining = 0.f;
	bool bTurning = false;
	float TargetYaw = 0.f;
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
			Data.HoldRemaining = 0.0f;
			return EStateTreeRunStatus::Running;
		}

		if (Data.bTurning)
		{
			if (TickTurn(Data, DeltaTime))
			{
				Data.bTurning = false;
				Data.HoldRemaining = Data.LookHoldTime;
			}
			return EStateTreeRunStatus::Running;
		}

		// Looking hold
		Data.HoldRemaining -= DeltaTime;
		if (Data.HoldRemaining > 0.f)
		{
			return EStateTreeRunStatus::Running;
		}

		if (Data.LooksRemaining > 0)
		{
			BeginTurn(Data);
			--Data.LooksRemaining;
			return EStateTreeRunStatus::Running;
		}

		// next random point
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
		Data.bTurning = false;
		if (Data.Controller)
		{
			Data.Controller->StopMovement();
		}
	}
	
private:
	static void BeginTurn(FInstanceDataType& Data)
	{
		UE_LOG(LogTemp, Warning, TEXT("Turn init"))
		APawn* Pawn = Data.Controller ? Data.Controller->GetPawn() : nullptr;
		if (!Pawn) return;

		const float Sign = FMath::RandBool() ? 1.0f : -1.0f;
		const float Turn = Sign * FMath::FRandRange(Data.MinTurnAngle, FMath::Max(Data.MinTurnAngle, Data.MaxTurnAngle));
	
		Data.TargetYaw = FRotator::NormalizeAxis(Pawn->GetActorRotation().Yaw + Turn);
		Data.bTurning = true;
		UE_LOG(LogTemp, Warning, TEXT("Turn begin end"))
	}

	//rotate to target
	static bool TickTurn(FInstanceDataType& Data, float DeltaTime)
	{
		ACAIController* AIC = Data.Controller;
		APawn* Pawn = AIC ? AIC->GetPawn() : nullptr;
		if (!Pawn) return true;
		UE_LOG(LogTemp, Warning, TEXT("Turning"))
		const FRotator Current = Pawn->GetActorRotation();
		const FRotator Target(0.f, Data.TargetYaw, 0.f);
		
		const FRotator NewRot = FMath::RInterpConstantTo(Current, Target, DeltaTime, Data.TurnSpeed);
		Pawn->SetActorRotation(NewRot);
		AIC->SetControlRotation(NewRot);
		
		//UE_LOG(LogTemp, Warning, TEXT("New Rotation : %f, %f, %f"), NewRot.Pitch, NewRot.Roll, NewRot.Yaw);
		
		return FMath::Abs(FMath::FindDeltaAngleDegrees(NewRot.Yaw, Data.TargetYaw)) < 1.0f;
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
		Data.bTurning = false;
		return true;
	}
};
