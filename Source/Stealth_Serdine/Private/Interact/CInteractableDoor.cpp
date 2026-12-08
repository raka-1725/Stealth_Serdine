// Fill out your copyright notice in the Description page of Project Settings.


#include "Interact/CInteractableDoor.h"

#include "Components/SceneComponent.h"
#include "Components/StaticMeshComponent.h"
#include "PhysicsEngine/PhysicsConstraintComponent.h"
#include "Components/SphereComponent.h"
#include "Components/WidgetComponent.h"
#include "Character/CCharacter.h"

ACInteractableDoor::ACInteractableDoor()
{
	PrimaryActorTick.bCanEverTick = false;

	DoorPivot = CreateDefaultSubobject<USceneComponent>(TEXT("DoorPivot"));
	DoorPivot->SetupAttachment(SceneComponent);

	HingeConstraint = CreateDefaultSubobject<UPhysicsConstraintComponent>(TEXT("HingeConstraint"));
	HingeConstraint->SetupAttachment(DoorPivot);

	if (Mesh)
	{
		Mesh->SetupAttachment(DoorPivot);
		
		CollisionSphere->SetupAttachment(Mesh);
		SpatialWidget->SetupAttachment(Mesh);
	}
}

void ACInteractableDoor::BeginPlay()
{
	Super::BeginPlay();

	if (HingeConstraint && Mesh)
	{
		const float BlueprintDamping = HingeConstraint->ConstraintInstance.ProfileInstance.AngularDrive.SwingDrive.Damping;
		HingeConstraint->SetConstrainedComponents(nullptr, NAME_None, Mesh, NAME_None);
		HingeConstraint->SetAngularDriveParams(DoorPushStrength, DoorDamping, 0.f);
	}

	
	if (Mesh && bStartSimulatingPhysics)
	{
		Mesh->SetSimulatePhysics(true);
	}
	
	if (Mesh)
	{
		if (CollisionSphere)
		{
			CollisionSphere->AttachToComponent(Mesh, FAttachmentTransformRules::KeepWorldTransform);
		}
		if (SpatialWidget)
		{
			SpatialWidget->AttachToComponent(Mesh, FAttachmentTransformRules::KeepWorldTransform);
		}
	}
}

void ACInteractableDoor::PressedInteract_Implementation(ACCharacter* Character, ACPlayerController* PlayerController)
{
	Super::PressedInteract_Implementation(Character, PlayerController);
	if (bIsOpen)
	{
		CloseDoor();
	}
	else if (IsValid(Character))
	{
		OpenDoor(Character);
	}
	
}

void ACInteractableDoor::OpenDoor(ACCharacter* Character)
{
	// Which side of door on
	const FVector ToPlayer = Character->GetActorLocation() - DoorPivot->GetComponentLocation();
	const bool bPlayerInFront = FVector::DotProduct(DoorPivot->GetRightVector(), ToPlayer) >= 0.f;
	
	
	//swing
	float Target = bPlayerInFront ? -OpenAngle : OpenAngle;
	if (bFlipOpenDirection)
	{
		Target = -Target;
	}

	bIsOpen = true;
	SetDoorTarget(Target);
}

void ACInteractableDoor::CloseDoor()
{
	bIsOpen = false;
	SetDoorTarget(0.f);
	UE_LOG(LogTemp, Log, TEXT("Door closing"));
}

void ACInteractableDoor::SetDoorTarget(float Target)
{
	if (!Mesh || !HingeConstraint)
	{
		return;
	}

	if (!Mesh->IsSimulatingPhysics())
	{
		Mesh->SetSimulatePhysics(true);
	}

	Mesh->WakeAllRigidBodies();
	HingeConstraint->SetAngularOrientationTarget(FRotator(0.f, Target, 0.f));
}

