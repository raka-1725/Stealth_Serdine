#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "AbilitySystemComponent.h"
#include "StateTreeExecutionContext.h"
#include "StateTreeTaskBase.h"
#include "CAIController.h"
#include "CAIStateTreeHelper.h"
#include "Character/CCharacter.h"
#include "STT_AIAttack.generated.h"

USTRUCT()
struct FAIAttackInstanceData
{
	GENERATED_BODY()
	
	UPROPERTY(EditAnywhere, Category = "Context")
	TObjectPtr<ACAIController> Controller;

	UPROPERTY(EditAnywhere, Category = "Input")
	TObjectPtr<AActor> Target;

	UPROPERTY(EditAnywhere, Category = "Parameter")
	FGameplayTag AbilityTag;

	UPROPERTY(EditAnywhere, Category = "Parameter")
	float AttackRange = 200.f;

	UPROPERTY(EditAnywhere, Category = "Parameter")
	float RangeTolerance = 1.25f;

	UPROPERTY(EditAnywhere, Category = "Parameter")
	float AttackInterval = 1.5f;
	
	UPROPERTY(EditAnywhere, Category = "Parameter")
	bool bStopMovement = true;

	// Fail when the target leaves range.. false to just keep waiting until it is back in range.
	UPROPERTY(EditAnywhere, Category = "Parameter")
	bool bFailWhenOutOfRange = true;

	UPROPERTY(EditAnywhere, Category = "Parameter")
	bool bFaceTarget = true;

	// runtime
	float TimeSinceAttack = 0.f;
};

USTRUCT(meta = (DisplayName = "AI Attack"))
struct FSTT_AIAttack : public FStateTreeTaskCommonBase
{
	GENERATED_BODY()
	using FInstanceDataType = FAIAttackInstanceData;
	virtual const UStruct* GetInstanceDataType() const override { return FInstanceDataType::StaticStruct(); }
	
	
	virtual EStateTreeRunStatus EnterState(FStateTreeExecutionContext& Context, const FStateTreeTransitionResult& Transition) const override
	{
		FInstanceDataType& Data = Context.GetInstanceData(*this);
		if (!Data.Controller || !Data.Target) return EStateTreeRunStatus::Failed;

		Data.TimeSinceAttack = Data.AttackInterval;
		if (Data.bStopMovement) { Data.Controller->StopMovement(); }
		if (Data.bFaceTarget)   { Data.Controller->SetFocus(Data.Target); }
		return EStateTreeRunStatus::Running;
	}
	
	virtual EStateTreeRunStatus Tick(FStateTreeExecutionContext& Context, const float DeltaTime) const override
	{
		FInstanceDataType& Data = Context.GetInstanceData(*this);
		APawn* Pawn = Data.Controller ? Data.Controller->GetPawn() : nullptr;
		if (!Pawn || !Data.Target) return EStateTreeRunStatus::Failed;
		
		Data.TimeSinceAttack += DeltaTime;
		
		const float Dist = FVector::Dist(Pawn->GetActorLocation(), Data.Target->GetActorLocation());
		if (Dist > Data.AttackRange * Data.RangeTolerance)
		{
			return Data.bFailWhenOutOfRange ? EStateTreeRunStatus::Failed : EStateTreeRunStatus::Running;
		}

		if (Data.TimeSinceAttack >= Data.AttackInterval && Data.AbilityTag.IsValid())
		{
			if (UAbilitySystemComponent* ASC = Cast<ACCharacter>(Data.Target)->GetAbilitySystemComponent())
			{
				//UE_LOG(LogTemp, Warning, TEXT("Enemy Attack"));
				if (Data.Controller->ActivateAttack())
				{
					//UE_LOG(LogTemp, Warning, TEXT("Enemy Attack try activate with tag"));
					Data.TimeSinceAttack = 0.0f;
				}
			}
		}
		return EStateTreeRunStatus::Running;
	}
	
	virtual void ExitState(FStateTreeExecutionContext& Context, const FStateTreeTransitionResult& Transition) const override
	{
		FInstanceDataType& Data = Context.GetInstanceData(*this);
		if (Data.Controller)
		{
			Data.Controller->ClearFocus(EAIFocusPriority::Gameplay);
		}
	}
};
