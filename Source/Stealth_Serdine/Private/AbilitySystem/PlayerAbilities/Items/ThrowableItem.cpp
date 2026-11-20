// Fill out your copyright notice in the Description page of Project Settings.


#include "AbilitySystem/PlayerAbilities/Items/ThrowableItem.h"

#include "GameFramework/ProjectileMovementComponent.h"
#include "Kismet/GameplayStatics.h"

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

void AThrowableItem::MoveItemToEndLocation()
{
}

float AThrowableItem::GetInitialThrowVelocity(FVector StartPoint, FVector EndPoint)
{
	/*float DeltaX = (EndPoint.X - StartPoint.X);
	float DeltaZ = (EndPoint.Z - StartPoint.Z);
	float InitialThrowVelocity = FMath::Sqrt((GetWorld()->GetGravityZ()*(DeltaX))/
		(2*FMath::Square(FMath::Cos(ViewRotationPitch))*(DeltaX)*FMath::Tan(ViewRotationPitch)-DeltaZ));
	
	return InitialThrowVelocity;*/
	return 0;
}

float AThrowableItem::CalculateZLocationInTrajectory()
{
	/*float CurrentDeltaX = (GetActorLocation().X - StartPosition.X);
	float CurrentZPosition = StartPosition.Z + (CurrentDeltaX*FMath::Tan(ViewRotationPitch))-
		((GetWorld()->GetGravityZ()*FMath::Square(CurrentDeltaX))/
			2*FMath::Square(GetInitialThrowVelocity(StartPosition, EndPosition))*FMath::Square(FMath::Cos(ViewRotationPitch)));
	return CurrentZPosition;*/
	return 0;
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

void AThrowableItem::MoveThrownItemThroughTrajectory(FVector StartPoint, FVector EndPoint, float ThrowSpeed, TArray<AActor*> ActorsToIgnore)
{
	//this->SetActorLocation(EndPoint);
	EndPosition = EndPoint;
	StartPosition = StartPoint;
	FVector TossVelocity{};
	UGameplayStatics::SuggestProjectileVelocity(this, TossVelocity, StartPoint, EndPoint, ThrowSpeed,
		false, 10, false, ESuggestProjVelocityTraceOption::TraceFullPath, FCollisionResponseParams::DefaultResponseParam, ActorsToIgnore, true, false );
	UE_LOG(LogTemp, Warning, TEXT("The Toss Velocity is: %s"), *TossVelocity.ToString());
	ItemMeshComponent->AddImpulse(TossVelocity);
}

