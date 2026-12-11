// Fill out your copyright notice in the Description page of Project Settings.


#include "Interact/Items/ItemEndGameCheckerInteract.h"

#include "Framework/CGameMode.h"
#include "Player/CPlayerCharacter.h"
#include "Player/CPlayerController.h"

void AItemEndGameCheckerInteract::BeginPlay()
{
	Super::BeginPlay();
	GameMode = Cast<ACGameMode>(GetWorld()->GetAuthGameMode());
}

void AItemEndGameCheckerInteract::PressedInteract_Implementation(ACCharacter* Character,
                                                                 ACPlayerController* PlayerController)
{
	Super::PressedInteract_Implementation(Character, PlayerController);
	
	if (!IsValid(PlayerController))
	{
		return;
	}
	
	ACPlayerCharacter* PlayerCharacter = Cast<ACPlayerCharacter>(Character);
	
	if (PlayerCharacter->RemoveFromInventory(RequiredActor.GetDefaultObject()) != nullptr)
	{
		GameMode->AddToCheckCount(1);
		GameMode->CheckIfEndGame();
		//Spawns the actor so it looks like we're repairing the ship.
		FActorSpawnParameters SpawnParams;
		if (AActor* SpawnedActor = GetWorld()->SpawnActor<AActor>(RequiredActor, GetActorLocation(), FRotator::ZeroRotator, SpawnParams))
		{
			this->Destroy();
			return;
		}
	}
	
	//If possible add a UI widget that says "Item required not in Inventory"
}
