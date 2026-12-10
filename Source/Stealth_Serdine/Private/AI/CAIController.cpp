// Fill out your copyright notice in the Description page of Project Settings.


#include "AI/CAIController.h"

#include "AbilitySystemBlueprintLibrary.h"
#include "AbilitySystemComponent.h"
#include "AbilitySystem/CAbilitySystemTags.h"
#include "GameplayTagContainer.h"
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
#include "AbilitySystem/CAbilitySystemComponent.h"

ACAIController::ACAIController()
{
	SetPerceptionComponent(*CreateDefaultSubobject<UAIPerceptionComponent>("AI Perception Component"));
	SightConfig = CreateDefaultSubobject<UAISenseConfig_Sight>("SightConfig");
	
	SightConfig->DetectionByAffiliation.bDetectEnemies = true;
	SightConfig->DetectionByAffiliation.bDetectFriendlies = false;
	SightConfig->DetectionByAffiliation.bDetectNeutrals = true;
	
	SightConfig->SightRadius = SightRadius;
	SightConfig->LoseSightRadius = LoseSightRadius;
	SightConfig->SetMaxAge(SightAge);
	SightConfig->PeripheralVisionAngleDegrees = VisionAngle;
	
	HearingConfig = CreateDefaultSubobject<UAISenseConfig_Hearing>("HearingConfig");
	
	HearingConfig->DetectionByAffiliation.bDetectEnemies = true;
	HearingConfig->DetectionByAffiliation.bDetectFriendlies = false;
	HearingConfig->DetectionByAffiliation.bDetectNeutrals = true;
	HearingConfig->HearingRange = HearingRange;
	
	TeamConfig = CreateDefaultSubobject<UAISenseConfig_Team>("TeamConfig");
	
	PerceptionComponent->ConfigureSense(*SightConfig);
	PerceptionComponent->ConfigureSense(*HearingConfig);
	//PerceptionComponent->ConfigureSense(*TeamConfig);
	PerceptionComponent->SetDominantSense(SightConfig->GetSenseImplementation());
	
	TeamConfig->SetMaxAge(5.0f);
	
	StateTreeComponent = CreateDefaultSubobject<UStateTreeAIComponent>("State Tree Component");
}

void ACAIController::OnPossess(APawn* NewPawn)
{
	Super::OnPossess(NewPawn);
	SetGenericTeamId(FGenericTeamId(TeamID));
	PerceptionComponent->RequestStimuliListenerUpdate();
	if (UAbilitySystemComponent* ASC = UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(NewPawn))
	{
		FOnGameplayEffectTagCountChanged& StunEvent = ASC->RegisterGameplayTagEvent(TAG_STAT_STUN);
		StunEvent.RemoveAll(this);
		StunEvent.AddUObject(this, &ACAIController::PawnStunTagUpdated);

		FOnGameplayEffectTagCountChanged& DeadEvent = ASC->RegisterGameplayTagEvent(TAG_STAT_DEAD);
		DeadEvent.RemoveAll(this);
		DeadEvent.AddUObject(this, &ACAIController::PawnDeadTagUpdated);
	}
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

void ACAIController::ClearCurrentTarget()
{
	if (TargetActor && PerceptionComponent)
	{
		SetCurrentTarget(nullptr);
	}
	SetCurrentTarget(nullptr);
}

bool ACAIController::IsTargetCurrentlySeen() const
{
	if (!TargetActor || IsActorIgnored(TargetActor)) return false;

	const FActorPerceptionInfo* Info = PerceptionComponent->GetActorInfo(*TargetActor);
	if (!Info)
	{
		return false;
	}

	const FAISenseID SightID = UAISense::GetSenseID<UAISense_Sight>();
	if (!Info->LastSensedStimuli.IsValidIndex(SightID.Index))
	{
		return false;
	}

	const FAIStimulus& Stimulus = Info->LastSensedStimuli[SightID.Index];
	return Stimulus.WasSuccessfullySensed() && !Stimulus.IsExpired();
}

void ACAIController::TargetPerceptionUpdated(AActor* Actor, FAIStimulus Stimulus)
{
	if (!IsValid(Actor)) return;
	if (!IsValidTarget(Actor)) return;
	
	//const FAISenseID TeamSenseID = UAISense::GetSenseID(UAISense_Team::StaticClass());
	const FAISenseID SightSenseID = UAISense::GetSenseID(UAISense_Sight::StaticClass());
	const FAISenseID HearingSenseID = UAISense::GetSenseID(UAISense_Hearing::StaticClass());
	
	//UE_LOG(LogTemp, Warning, TEXT("Perception: %s sensed=%d type=%s"), *GetNameSafe(Actor), Stimulus.WasSuccessfullySensed(), *Stimulus.Type.Name.ToString());
	/*	
	if (Stimulus.Type == TeamSenseID)
	{
		//For now no team sense
		//ReceiveTeamInformation(Actor, Stimulus);
		return;
	}
	*/
	
	//UE_LOG(LogTemp, Warning, TEXT("DIst to player: %f"), FVector::Dist(GetOwner()->GetActorLocation(), Stimulus.StimulusLocation)); 
	if (IsActorIgnored(Actor))
	{
		const bool bInAbsoluteRange = GetPawn() &&FVector::Dist(GetPawn()->GetActorLocation(), Actor->GetActorLocation()) <= AbsoluteSightRadius;
		if (!bInAbsoluteRange)
		{
			if (Actor == TargetActor)
			{
				SetCurrentTarget(nullptr);
			}
			return;
		}

	}
	//SIght
	if (Stimulus.Type == SightSenseID)
	{
		if (Stimulus.WasSuccessfullySensed())
		{
			SetCurrentTarget(Actor);

			bCanSeeTarget = true;
			LastSeenLocation = Actor->GetActorLocation();
			LastSightingTime = GetWorld()->GetTimeSeconds();
		}
		else if (Actor == TargetActor)
		{
			bCanSeeTarget = false;
			ForgetActorIfDead(Actor);
		}
	}
	// HEARING
	else if (Stimulus.Type == HearingSenseID)
	{
		if (Stimulus.WasSuccessfullySensed())
		{
			if (!TargetActor)
			{
				SetCurrentTarget(Actor);
			}

			if (Actor == TargetActor)
			{
				LastSeenLocation = Stimulus.StimulusLocation;
			}
			
			UE_LOG(LogTemp,Warning, TEXT("Sound percept sensed"));
		}
	}
	
	//UE_LOG(LogTemp, Warning, TEXT("Target detected : %s"),*GetNameSafe(Actor));
	//UE_LOG(LogTemp, Warning, TEXT("bCanseeTarget : %hhd"),bCanSeeTarget);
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

bool ACAIController::IsActorIgnored(AActor* ActorToIgnore) const
{
	UAbilitySystemComponent* ASC = Cast<ACCharacter>(ActorToIgnore)->GetAbilitySystemComponent();
	return ASC && ASC->HasAnyMatchingGameplayTags(IgnoreTargetTags);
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
	if (bChanged && NewTarget)
	{
		LastSightingTime = GetWorld()->GetTimeSeconds();
		LastSeenLocation = NewTarget->GetActorLocation();
		BroadcastTargetToTeam(NewTarget);
	}
	
	if (!NewTarget)
	{
		bCanSeeTarget = false;
		bHasSharedTarget = false;
	}
	
	if (bChanged)
	{
		//Add tag in gas
		//StateTreeComponent->SendStateTreeEvent(FStateTreeEvent(TAG_PERCEPTION_TARGET_CHANGE));
	}
	
	//UE_LOG(LogTemp, Warning, TEXT("bCanseeTarget : %hhd"),bCanSeeTarget);
}

AActor* ACAIController::GetNextPerceivedActor() const
{
	if (!PerceptionComponent) return nullptr;

	TArray<AActor*> PrecievedActors;
	PerceptionComponent->GetCurrentlyPerceivedActors(nullptr, PrecievedActors);
	for (AActor* Actor : PrecievedActors)
	{
		if (!IsValid(Actor) || IsActorIgnored(Actor))
			continue;
		const APawn* PlayerPawn = Cast<APawn>(Actor);
		if (PlayerPawn && PlayerPawn->IsPlayerControlled()) return Actor;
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

void ACAIController::PawnDeadTagUpdated(const FGameplayTag Tag, int32 NewCount)
{
	if (NewCount > 0)
	{
		ClearAndDisableAllSenses();
		StopMovement();
		StateTreeComponent->StopLogic(TEXT("Dead"));
	}
		
}

void ACAIController::PawnStunTagUpdated(const FGameplayTag Tag, int32 NewCount)
{
	if (NewCount > 0)
	{
		ClearAndDisableAllSenses();
		StopMovement();
		StateTreeComponent->StopLogic(TEXT("Stunned"));
	}
	else
	{
		EnableAllSenses();
		PerceptionComponent->RequestStimuliListenerUpdate();
		StateTreeComponent->StartLogic();
	}
}

bool ACAIController::HasGameplayTag(AActor* ActorToCheck, FGameplayTag TagToIgnore)
{
	if (!IsValid(ActorToCheck) || !TagToIgnore.IsValid()) return false;
	const UAbilitySystemComponent* ASC = UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(ActorToCheck);
	return ASC && ASC->HasMatchingGameplayTag(TagToIgnore);
}

bool ACAIController::IsValidTarget(AActor* ActorToCheck)
{
	if (!IsValid(ActorToCheck) || ActorToCheck == GetPawn()) return false;
	if (ActorToCheck->ActorHasTag(TEXT("Enemy"))) return false;

	const APawn* PlayerPawn = Cast<APawn>(ActorToCheck);
	if (!PlayerPawn || !PlayerPawn->IsPlayerControlled()) return false;
	if (HasGameplayTag(ActorToCheck, TAG_STAT_DEAD))
	{
		SetCurrentTarget(nullptr);
		return false;
	}

	return true;
}

bool ACAIController::ActivateStun()
{
	
	if (!StunAbilityClass) return false;

	UAbilitySystemComponent* ASC = UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(GetPawn());
	if (!ASC) return false;
	
	if (!ASC->FindAbilitySpecFromClass(StunAbilityClass))
	{
		ASC->GiveAbility(FGameplayAbilitySpec(StunAbilityClass, 1));
	}
	if (const FGameplayAbilitySpec* Spec = ASC->FindAbilitySpecFromClass(StunAbilityClass))
	{
		if (Spec->IsActive()) return false;
	}
	const bool bActivated = ASC->TryActivateAbilityByClass(StunAbilityClass);
	//UE_LOG(LogTemp, Warning, TEXT("Stun activated: %d"), bActivated);
	return bActivated;
}

bool ACAIController::ActivateAttack()
{
	if (!AttackAbilityClass) return false;
	
	UAbilitySystemComponent* ASC = UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(GetPawn());
	if (!ASC) return false;
	
	if (!ASC->FindAbilitySpecFromClass(AttackAbilityClass))
	{
		ASC->GiveAbility(FGameplayAbilitySpec(AttackAbilityClass, 1));
	}
	if (const FGameplayAbilitySpec* Spec = ASC->FindAbilitySpecFromClass(AttackAbilityClass))
	{
		if (Spec->IsActive()) return false;
	}
	const bool bActivated = ASC->TryActivateAbilityByClass(AttackAbilityClass);
	//UE_LOG(LogTemp, Warning, TEXT("Attck activated: %d"), bActivated);
	return bActivated;
}
