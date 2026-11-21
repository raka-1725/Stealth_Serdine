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
#include "Perception/AISense_Sight.h"
#include "Perception/AISense_Hearing.h"
#include "Perception/AIPerceptionSystem.h"
#include "StateTreeEvents.h"

ACAIController::ACAIController()
{
	SetPerceptionComponent(*CreateDefaultSubobject<UAIPerceptionComponent>("AI Perception Component"));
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
	
	PerceptionComponent->ConfigureSense(*SightConfig);
	PerceptionComponent->ConfigureSense(*HearingConfig);
	PerceptionComponent->ConfigureSense(*TeamConfig);
	PerceptionComponent->SetDominantSense(SightConfig->GetSenseImplementation());
	
	StateTreeComponent = CreateDefaultSubobject<UStateTreeAIComponent>("State Tree Component");
}

void ACAIController::OnPossess(APawn* NewPawn)
{
	Super::OnPossess(NewPawn);
	SetGenericTeamId(FGenericTeamId(TeamID));
	PerceptionComponent->RequestStimuliListenerUpdate();
	
	StateTreeComponent->StartLogic();
}

void ACAIController::BeginPlay()
{
	Super::BeginPlay();
	
	PerceptionComponent->OnTargetPerceptionUpdated.AddDynamic(this, &ACAIController::TargetPerceptionUpdated);
	PerceptionComponent->OnTargetPerceptionForgotten.AddDynamic(this, &ACAIController::TargetForgotten);
	PerceptionComponent->RequestStimuliListenerUpdate();
	
}


void ACAIController::BroadcastTargetToTeam(AActor* Target)
{
	FAITeamStimulusEvent TeamStimulusEvent( this, Target, Target->GetActorLocation(), EventRange, 0,1 );
	
	if (UAIPerceptionSystem* System = UAIPerceptionSystem::GetCurrent(GetWorld()))
	{
		System->OnEvent(TeamStimulusEvent);
	}
	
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
			if (!TargetActor) 
				SetCurrentTarget(Actor);
			else if (Actor == TargetActor)
			{
				bCanSeeTarget = true; LastSeenLocation = Actor->GetActorLocation();
			}
		}
		else if (Actor == TargetActor)
		{
			bCanSeeTarget = false;
			LastSeenLocation = Stimulus.StimulusLocation;
			bHasSharedTarget = true;
			LastSightingTime = GetWorld()->GetTimeSeconds();
			ForgetActorIfDead(Actor);
		}
		
	}
	
	UE_LOG(LogTemp, Warning, TEXT("Target detected : %s"),*GetNameSafe(Actor));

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

AActor* ACAIController::GetCurrentTarget() const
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
		//Add tag in gas
		//StateTreeComponent->SendStateTreeEvent(FStateTreeEvent(TAG_PERCEPTION_TARGET_CHANGE));
	}
}

AActor* ACAIController::GetNextPerceivedActor() const
{
	if (PerceptionComponent)
	{
		TArray<AActor*> Actors;
		PerceptionComponent->GetPerceivedHostileActors(Actors);
		if (Actors.Num() != 0)
		{
			return Actors[0];
		}
	}
	return nullptr;
}

void ACAIController::ForgetActorIfDead(AActor* ActorToForget)
{
	const ACCharacter* Char = Cast<ACCharacter>(ActorToForget);
	const UAbilitySystemComponent* ASC = Char ? Char->GetAbilitySystemComponent() : nullptr;
	if (ASC && ASC->HasMatchingGameplayTag(TAG_STAT_DEAD))
	{
		PerceptionComponent->ForgetActor(ActorToForget);
		if (TargetActor == ActorToForget) SetCurrentTarget(GetNextPerceivedActor());
	}
}

void ACAIController::ClearAndDisableAllSenses()
{
	PerceptionComponent->AgeStimuli(TNumericLimits<float>::Max());

	for (auto SenseConfigIt = PerceptionComponent->GetSensesConfigIterator(); SenseConfigIt; ++SenseConfigIt)
	{
		PerceptionComponent->SetSenseEnabled((*SenseConfigIt)->GetSenseImplementation(), false);
	}

	SetCurrentTarget(nullptr);
}


void ACAIController::EnableAllSenses()
{
	for (auto SenseConfigIt = PerceptionComponent->GetSensesConfigIterator(); SenseConfigIt; ++SenseConfigIt)
	{
		PerceptionComponent->SetSenseEnabled((*SenseConfigIt)->GetSenseImplementation(),true);
	}
}


