// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameMode.h"
#include "CGameMode.generated.h"

/**
 * 
 */
UCLASS()
class ACGameMode : public AGameMode
{
	GENERATED_BODY()
	
	//Feel Free to override this, just needed it for the player pawn spawning
	
	//End Game logic
private:
	UPROPERTY()
	int CheckCount = 0; //Each time a condition needed to win the game happens, one is added to the count.
	UPROPERTY(EditDefaultsOnly, Category = "Game Logic")
	int CheckCountGoal = 3; //How many checks we want the game to have. For now let's do three
	
public:
	UFUNCTION()
	void AddToCheckCount(int add){CheckCount+=add;}
	UFUNCTION()
	void CheckIfEndGame(); //Self Explanatory. Will check if the amount of checks has been reached and end the game.
	UFUNCTION()
	void EndGame(); //Calls the end of the game. For now I'll have it so it sends back to main Menu but if possible add UI.
};
