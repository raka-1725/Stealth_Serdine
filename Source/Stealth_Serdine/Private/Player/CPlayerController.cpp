// Fill out your copyright notice in the Description page of Project Settings.


#include "Player/CPlayerController.h"

#include "CPlayerCharacter.h"

void ACPlayerController::OnPossess(APawn* NewPawn)
{
	Super::OnPossess(NewPawn);
	
	if (IGenericTeamAgentInterface* PawnTeamInterface = Cast<IGenericTeamAgentInterface>(NewPawn))
	{
		PawnTeamInterface->SetGenericTeamId(TeamId);
	}
	CPlayerCharacter = Cast<ACPlayerCharacter>(NewPawn);
	if (CPlayerCharacter) 
	{
		//CPlayerCharacter->ServerSideInit();
		CPlayerCharacter->SetGenericTeamId(GetGenericTeamId());
	}
}

void ACPlayerController::SetGenericTeamId(const FGenericTeamId& TeamID)
{
	TeamId = TeamID;
}

FGenericTeamId ACPlayerController::GetGenericTeamId() const
{
	return TeamId;
}