// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GenericTeamAgentInterface.h"
#include "GameFramework/PlayerController.h"
#include "Widgets/Death/GameEndWidget.h"
#include "Widgets/Menu/PauseMenu.h"
#include "CPlayerController.generated.h"

/**
 * 
 */
UCLASS()
class ACPlayerController : public APlayerController, public IGenericTeamAgentInterface
{
	GENERATED_BODY()
	
public:
	virtual void OnPossess(APawn* NewPawn) override;

private:
	UPROPERTY()
	class ACPlayerCharacter* CPlayerCharacter;
	
	//--------------------------------------------------------//
	//                          Team                         //
	//-------------------------------------------------------//
public:
	virtual void SetGenericTeamId(const FGenericTeamId& TeamID) override;
	virtual FGenericTeamId GetGenericTeamId() const override;

private:
	UPROPERTY()
	FGenericTeamId TeamId;
	
	
	//-----------------
	// Widget
	//-----------------

private:
	UPROPERTY(EditDefaultsOnly, Category = "Widget")
	TSubclassOf<class UGameplayWidget> GameplayWidgetClass;
	
	UPROPERTY(EditDefaultsOnly, Category = "Widget")
	TSubclassOf<class UPauseMenu> PauseWidgetClass;
	
	UPROPERTY(EditDefaultsOnly, Category = "Widget")
	TSubclassOf<class UDeathSequence> GameEndWidgetClass;
	
	UPROPERTY(EditDefaultsOnly, Category = "Data")
	UDataTable* AbilityDataTable;
	
	UPROPERTY()
	UGameplayWidget* GameplayWidget;
	
	UPROPERTY()
	UPauseMenu* PauseWidget;
	
	UPROPERTY()
	UDeathSequence* GameEndWidget;
	
	void SpawnGameplayWidget();
public:
	void SpawnPauseWidget();
	void RemovePauseWidget();
	void SpawnGameEndWidget();
	
};