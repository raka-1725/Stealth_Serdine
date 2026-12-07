// Fill out your copyright notice in the Description page of Project Settings.


#include "Player/CPlayerController.h"

#include "AbilitySystemComponent.h"
#include "CPlayerCharacter.h"
#include "Widgets/GameplayWidget.h"
#include "Widgets/SlotWidget.h"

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
		SpawnGameplayWidget();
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

void ACPlayerController::SpawnGameplayWidget()
{
	if (!IsLocalPlayerController()) return;
	if (!GameplayWidgetClass) return;
	
	if (!AbilityDataTable) return;
	
	GameplayWidget = CreateWidget<UGameplayWidget>(this, GameplayWidgetClass);
	GameplayWidget->AddToViewport();
	GameplayWidget->InitializeWidget(AbilityDataTable);
}