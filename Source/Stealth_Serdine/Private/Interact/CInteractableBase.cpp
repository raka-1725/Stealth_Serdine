// Fill out your copyright notice in the Description page of Project Settings.


#include "Interact/CInteractableBase.h"
#include "Interact/CInteractWidget.h"

#include "Components/SphereComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Components/WidgetComponent.h"

#include "Player/CPlayerController.h"
#include "Player/CPlayerCharacter.h"

// Sets default values
ACInteractableBase::ACInteractableBase()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	SceneComponent = CreateDefaultSubobject<USceneComponent>(TEXT("SceneComponent"));
	RootComponent = SceneComponent;
	
	CollisionSphere = CreateDefaultSubobject<USphereComponent>(TEXT("SphereCollision"));
	CollisionSphere->SetupAttachment(SceneComponent);
	
	Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
	Mesh->SetupAttachment(SceneComponent);
	
	SpatialWidget = CreateDefaultSubobject<UWidgetComponent>(TEXT("SpatialWidget"));
	SpatialWidget->SetupAttachment(SceneComponent);
}

// Called when the game starts or when spawned
void ACInteractableBase::BeginPlay()
{
	Super::BeginPlay();
	
	if (CollisionSphere)
	{
		CollisionSphere->OnComponentBeginOverlap.AddDynamic(this, &ACInteractableBase::OnInteractBeginOverlap);
		CollisionSphere->OnComponentEndOverlap.AddDynamic(this, &ACInteractableBase::OnInteractEndOverlap);
	}
}


void ACInteractableBase::PressedInteract_Implementation(ACCharacter* Character, ACPlayerController* PlayerController)
{
	UE_LOG(LogTemp, Log, TEXT("Pressing Interact Button"));
	IIInteractInterface::PressedInteract_Implementation(Character, PlayerController);
}

void ACInteractableBase::StartInteract_Implementation(ACCharacter* Character, ACPlayerController* PlayerController)
{

	if (IsValid(SpatialWidget))
	{
		if (UCInteractWidget* InteractWidget = Cast<UCInteractWidget>(SpatialWidget->GetUserWidgetObject()))
		{
			InteractWidget->ShowInteractUI(true);
		}
	}
	IIInteractInterface::StartInteract_Implementation(Character, PlayerController);
}

void ACInteractableBase::EndInteract_Implementation(ACCharacter* Character, ACPlayerController* PlayerController)
{
	if (IsValid(SpatialWidget))
	{
		if (UCInteractWidget* InteractWidget = Cast<UCInteractWidget>(SpatialWidget->GetUserWidgetObject()))
		{
			InteractWidget->ShowInteractUI(false);
		}
		
	}
	IIInteractInterface::EndInteract_Implementation(Character, PlayerController);
}

void ACInteractableBase::OnInteractBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	UE_LOG(LogTemp, Log, TEXT("Touching Interactable"));
	ACCharacter* Character = Cast<ACCharacter>(OtherActor);
	if (!IsValid(Character) || !Character->IsPlayerControlled())
	{
		return;	
	}
	ACPlayerController* PlayerController = Cast<ACPlayerController>(Character->GetController());
	if (IsValid(PlayerController))
	{
		if (ACPlayerCharacter* Player = Cast<ACPlayerCharacter>(Character))
		{
			//Player->SetCurrentInteractable(this);
		}
		Execute_StartInteract(this, Character, PlayerController);
	}
}


void ACInteractableBase::OnInteractEndOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
                                              UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	ACCharacter* Character = Cast<ACCharacter>(OtherActor);
	if (!IsValid(Character) || !Character->IsPlayerControlled())
	{
		return;
	}
	
	ACPlayerController* PlayerController = Cast<ACPlayerController>(Character->GetController());
	if (IsValid(PlayerController))
	{
		if (ACPlayerCharacter* Player = Cast<ACPlayerCharacter>(Character))
		{
			//Player->ClearCurrentInteractable(this);
		}
		Execute_EndInteract(this, Character, PlayerController);
	}
}

