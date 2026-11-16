// Fill out your copyright notice in the Description page of Project Settings.


#include "AbilitySystem/PlayerAbilities/Items/ThrowableItem.h"

// Sets default values
AThrowableItem::AThrowableItem()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	ItemMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>("StaticMeshComponent");
	ItemMeshComponent->SetSimulatePhysics(true);
}

// Called when the game starts or when spawned
void AThrowableItem::BeginPlay()
{
	Super::BeginPlay();
	UE_LOG(LogTemp, Warning, TEXT("Instantiated"));
}

// Called every frame
void AThrowableItem::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

//Change this to be an Interpolation of Movement Based on the Player's position and the End Location
void AThrowableItem::ApplyThrowImpulse(FVector CharacterForward, FVector CharacterRightVector)
{
	FVector ImpulseDirection = CharacterRightVector.RotateAngleAxis(20.0f, CharacterForward);
	
	float RandomRotation = FMath::RandRange(-ThrowRotationVariants, ThrowRotationVariants);
	
	ImpulseDirection = ImpulseDirection.RotateAngleAxis(RandomRotation, FVector::UpVector);
	
	ItemMeshComponent->AddImpulse(ImpulseDirection * (ThrowImpulseStrength * 2));
	
	UE_LOG(LogTemp, Warning, TEXT("ItemThrown"));
}

void AThrowableItem::MoveThrownItemThroughTrajectory(FVector StartPoint, FVector EndPoint)
{
	this->SetActorLocation(EndPoint);
}

