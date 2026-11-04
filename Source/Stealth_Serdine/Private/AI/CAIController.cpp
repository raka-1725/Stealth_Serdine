// Fill out your copyright notice in the Description page of Project Settings.


#include "AI/CAIController.h"

#include "Perception/AISenseConfig.h"

ACAIController::ACAIController()
{
}

void ACAIController::OnPossess(APawn* NewPawn)
{
	Super::OnPossess(NewPawn);
}

void ACAIController::BeginPlay()
{
	Super::BeginPlay();
}


void ACAIController::EnableAllSenses()
{
	for (auto SenseConfigIt = AIPerceptionComponent->GetSensesConfigIterator(); SenseConfigIt; ++SenseConfigIt)
	{
		AIPerceptionComponent->SetSenseEnabled((*SenseConfigIt)->GetSenseImplementation(),true);
	}
}
