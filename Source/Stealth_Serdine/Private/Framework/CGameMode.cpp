// Fill out your copyright notice in the Description page of Project Settings.


#include "Framework/CGameMode.h"

#include "Kismet/GameplayStatics.h"

void ACGameMode::CheckIfEndGame()
{
	if (CheckCount >= CheckCountGoal)
	{
		EndGame();
	}
}

void ACGameMode::EndGame()
{
	UGameplayStatics::OpenLevel(GetWorld(), "Level_MainMenu");
}
