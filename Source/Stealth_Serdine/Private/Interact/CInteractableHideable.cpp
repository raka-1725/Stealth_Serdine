// Fill out your copyright notice in the Description page of Project Settings.


#include "Interact/CInteractableHideable.h"

#include "Camera/PlayerCameraManager.h"
#include "Character/CCharacter.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "CHideableArea.h"
#include "Player/CPlayerController.h"  

ACInteractableHideable::ACInteractableHideable()
{
	HideSpot = CreateDefaultSubobject<USceneComponent>(TEXT("HideSpot"));
	HideSpot->SetupAttachment(RootComponent);

	ExitSpot = CreateDefaultSubobject<USceneComponent>(TEXT("ExitSpot"));
	ExitSpot->SetupAttachment(RootComponent);
}

void ACInteractableHideable::PressedInteract_Implementation(ACCharacter* Character,
	ACPlayerController* PlayerController)
{
	Super::PressedInteract_Implementation(Character, PlayerController);
	
	if (!IsValid(Character)) return;

	if (HiddenCharacter.IsValid())
	{
		ExitHide();
		return;
	}
	
	if (ACHideableArea::IsAnyAIAwareOf(GetWorld(), Character))
	{
		UE_LOG(LogTemp, Log, TEXT("AI sees you!!"));
		return;
	}
	
	EnterHide(Character, PlayerController);
}

void ACInteractableHideable::EnterHide(ACCharacter* Character, ACPlayerController* PlayerController)
{
    HiddenCharacter = Character;
    HiddenController = PlayerController;

    
    Character->SetActorLocation(HideSpot->GetComponentLocation());
    Character->SetActorRotation(HideSpot->GetComponentRotation());
    Character->GetMesh()->SetVisibility(false, true);

    
    Character->GetCharacterMovement()->DisableMovement();
    Character->GetCapsuleComponent()->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
    Character->bUseControllerRotationYaw = false;

    
    if (PlayerController && PlayerController->PlayerCameraManager)
    {
        const FRotator Facing = HideSpot->GetComponentRotation();
        PlayerController->SetControlRotation(Facing);
        PlayerController->PlayerCameraManager->ViewYawMin = Facing.Yaw - MaxLookYaw;
        PlayerController->PlayerCameraManager->ViewYawMax = Facing.Yaw + MaxLookYaw;
        PlayerController->PlayerCameraManager->ViewPitchMin = -MaxLookPitch;
        PlayerController->PlayerCameraManager->ViewPitchMax = MaxLookPitch;
    }

    
    Character->Tags.AddUnique(TEXT("HiddenFromAI"));
    UE_LOG(LogTemp, Log, TEXT("Started hiding"));
}

void ACInteractableHideable::ExitHide()
{
    ACCharacter* Character = HiddenCharacter.Get();
    ACPlayerController* PlayerController = HiddenController.Get();
    if (!Character)
    {
        return;
    }

    Character->SetActorLocation(ExitSpot->GetComponentLocation());
    Character->GetMesh()->SetVisibility(true, true);
    Character->GetCharacterMovement()->SetMovementMode(MOVE_Walking);
    Character->GetCapsuleComponent()->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
    Character->bUseControllerRotationYaw = true;
    Character->Tags.Remove(TEXT("HiddenFromAI"));

    
    if (PlayerController && PlayerController->PlayerCameraManager)
    {
        PlayerController->PlayerCameraManager->ViewYawMin = 0.f;
        PlayerController->PlayerCameraManager->ViewYawMax = 359.999f;
        PlayerController->PlayerCameraManager->ViewPitchMin = -89.9f;
        PlayerController->PlayerCameraManager->ViewPitchMax = 89.9f;
    }

    HiddenCharacter = nullptr;
    HiddenController = nullptr;
    UE_LOG(LogTemp, Log, TEXT("Stopped hiding"));
}
