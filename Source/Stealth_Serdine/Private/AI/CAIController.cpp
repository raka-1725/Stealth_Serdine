// Fill out your copyright notice in the Description page of Project Settings.


#include "AI/CAIController.h"

#include "AbilitySystemComponent.h"
#include "AbilitySystem/CAbilitySystemTags.h"
#include "Character/CCharacter.h"
#include "Components/StateTreeAIComponent.h"
#include "Perception/AISenseConfig.h"
#include "Perception/AISenseConfig_Hearing.h"
#include "Perception/AISenseConfig_Sight.h"
#include "Perception/AISenseConfig_Team.h"

ACAIController::ACAIController()
{
	AIPerceptionComponent = CreateDefaultSubobject<UAIPerceptionComponent>("AI Perception Component");
	SightConfig = CreateDefaultSubobject<UAISenseConfig_Sight>("SightConfig");
	
	SightConfig->DetectionByAffiliation.bDetectEnemies = true;
	SightConfig->DetectionByAffiliation.bDetectFriendlies = false;
	SightConfig->DetectionByAffiliation.bDetectEnemies = false;
	
	SightConfig->SightRadius = SightRadius;
	SightConfig->LoseSightRadius = LoseSightRadius;
	SightConfig->SetMaxAge(SightAge);
	SightConfig->PeripheralVisionAngleDegrees = VisionAngle;
	
	HearingConfig = CreateDefaultSubobject<UAISenseConfig_Hearing>("HearingConfig");
	
	HearingConfig->DetectionByAffiliation.bDetectEnemies = true;
	HearingConfig->DetectionByAffiliation.bDetectFriendlies = false;
	HearingConfig->DetectionByAffiliation.bDetectEnemies = false;
	HearingConfig->HearingRange = HearingRange;
	
	TeamConfig = CreateDefaultSubobject<UAISenseConfig_Team>("TeamConfig");
	
	AIPerceptionComponent->ConfigureSense(*SightConfig);
	AIPerceptionComponent->ConfigureSense(*HearingConfig);
	AIPerceptionComponent->ConfigureSense(*TeamConfig);
	AIPerceptionComponent->SetDominantSense(*SightConfig->GetSenseImplementation());
	
	StateTreeComponent = CreateDefaultSubobject<UStateTreeAIComponent>("State Tree Component");
}

void ACAIController::OnPossess(APawn* NewPawn)
{
	Super::OnPossess(NewPawn);
	//SetGenericTeamId(FGenericTeamId(0));
	PerceptionComponent->RequestStimuliListenerUpdate();
	
}

void ACAIController::BeginPlay()
{
	Super::BeginPlay();
	
	AIPerceptionComponent->OnTargetPerceptionUpdated.AddDynamic(this, &ACAIController::TargetPerceptionUpdated);
	AIPerceptionComponent->OnTargetPerceptionForgotten.AddDynamic(this, &ACAIController::TargetForgotten);
	PerceptionComponent->RequestStimuliListenerUpdate();
}


void ACAIController::BroadcastTargetToTeam(AActor* Target)
{
	FAITeamStimulusEvent TeamStimulusEvent( this, Target, Target->GetActorLocation(), EventRange, 0,1 );
}

void ACAIController::ReceiveTeamInformation(AActor* Actor, const FAIStimulus& Stimulus)
{
	TargetActor = Actor;
	LastSeenLocation = Stimulus.StimulusLocation;
	bHasSharedTarget = true;
	bCanSeeTarget = false;
	LastSightingTime = GetWorld()->GetTimeSeconds();
	UE_LOG(LogTemp,Warning,TEXT("%s received squad target: %s"),*GetName(),*GetNameSafe(Actor));
}

void ACAIController::TargetPerceptionUpdated(AActor* Actor, FAIStimulus Stimulus)
{
	const FAISenseID TeamSenseID = UAISense::GetSenseID(UAISense_Team::StaticClass());
	const FAISenseID SightSenseID = UAISense::GetSenseID(UAISense_Sight::StaticClass());
	const FAISenseID HearingSenseID = UAISense::GetSenseID(UAISense_Hearing::StaticClass());
		
	if (Stimulus.Type == TeamSenseID)
	{
		ReceiveTeamInformation(Actor, Stimulus);
		return;
	}
	
	if (Stimulus.Type == SightSenseID || Stimulus.Type == HearingSenseID)
	{
		if (Stimulus.WasSuccessfullySensed())
		{
			if (!GetCurrentTarget())
			{
				SetCurrentTarget(TargetActor);
			}
		}
		else
		{
			bCanSeeTarget = false;
			LastSeenLocation = Stimulus.StimulusLocation;
			bHasSharedTarget = true;
			LastSightingTime = GetWorld()->GetTimeSeconds();
			ForgetActorIfDead(TargetActor);
		}
		
	}

}

void ACAIController::TargetForgotten(AActor* ForgottenActor)
{
	if (!ForgottenActor)
	{
		return;
	}
	
	if (GetCurrentTarget() == ForgottenActor)
	{
		SetCurrentTarget(GetNextPerceivedActor());
			
	}
}

const UObject* ACAIController::GetCurrentTarget() const
{
	return TargetActor;
}

void ACAIController::SetCurrentTarget(AActor* NewTarget)
{
	const bool bChanged = NewTarget != TargetActor;
	TargetActor = NewTarget;
	bHasSharedTarget = NewTarget != nullptr;
	bCanSeeTarget = NewTarget != nullptr;
	if (NewTarget)
	{
		LastSightingTime = GetWorld()->GetTimeSeconds();
		LastSeenLocation = NewTarget->GetActorLocation();
		BroadcastTargetToTeam(NewTarget);
	}
	if (bChanged)
	{
		StateTreeComponent->SendStateTreeEvent(FStateTreeEvent(TAG_PERCEPTION_TARGET_CHANGE));
	}
}

AActor* ACAIController::GetNextPerceivedActor() const
{
	if (PerceptionComponent)
	{
		TArray<AActor*> Actors;
		AIPerceptionComponent->GetPerceivedHostileActors(Actors);
		if (Actors.Num() != 0)
		{
			return Actors[0];
		}
	}
	return nullptr;
}

void ACAIController::ForgetActorIfDead(AActor* ActorToForget)
{
	const UAbilitySystemComponent* ActorASC = Cast<ACCharacter>(ActorToForget)->GetAbilitySystemComponent();
	if (!ActorASC) return;
	if(ActorASC->HasMatchingGameplayTag(TAG_STAT_DEAD))
	{
		for (UAIPerceptionComponent::TActorPerceptionContainer::TIterator Iter = AIPerceptionComponent->GetPerceptualDataIterator(); Iter; ++Iter)
		{
			if (Iter->Key == ActorToForget)
			{
				continue;
			}
			
			for (FAIStimulus& Stimulus : Iter->Value.LastSensedStimuli)
			{
				Stimulus.SetStimulusAge(TNumericLimits<float>::Max());
			}
		}
	}
}

void ACAIController::ClearAndDisableAllSenses()
{
	AIPerceptionComponent->AgeStimuli(TNumericLimits<float>::Max());

	for (auto SenseConfigIt = AIPerceptionComponent->GetSensesConfigIterator(); SenseConfigIt; ++SenseConfigIt)
	{
		AIPerceptionComponent->SetSenseEnabled((*SenseConfigIt)->GetSenseImplementation(), false);
	}

	SetCurrentTarget(nullptr);
}


void ACAIController::EnableAllSenses()
{
	for (auto SenseConfigIt = AIPerceptionComponent->GetSensesConfigIterator(); SenseConfigIt; ++SenseConfigIt)
	{
		AIPerceptionComponent->SetSenseEnabled((*SenseConfigIt)->GetSenseImplementation(),true);
	}
}


