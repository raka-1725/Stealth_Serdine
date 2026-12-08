// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Interact/CInteractableBase.h"
#include "CInteractableDoor.generated.h"

class USceneComponent;
class UPhysicsConstraintComponent;
class ACCharacter;
class ACPlayerController;

UCLASS()
class ACInteractableDoor : public ACInteractableBase
{
	GENERATED_BODY()

public:
	ACInteractableDoor();

protected:
	virtual void BeginPlay() override;
	virtual void PressedInteract_Implementation(ACCharacter* Character, ACPlayerController* PlayerController) override;

	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Door|Physics")
	TObjectPtr<USceneComponent> DoorPivot;

	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Door|Physics")
	TObjectPtr<UPhysicsConstraintComponent> HingeConstraint;

	UPROPERTY(EditAnywhere, Category = "Door")
	float OpenAngle = 90.f;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Door|Physics")
	float DoorPushStrength = 500.f;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Door|Physics")
	float DoorDamping = 100.f;

	
	UPROPERTY(EditAnywhere, Category = "Door")
	bool bFlipOpenDirection = false;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Door|Physics")
	bool bStartSimulatingPhysics = false;
	
private:
	void OpenDoor(ACCharacter* Character);
	void CloseDoor();
	void SetDoorTarget(float Target);

	bool bIsOpen = false;
};
