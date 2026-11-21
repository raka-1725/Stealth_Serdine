// Fill out your copyright notice in the Description page of Project Settings.


#include "AbilitySystem/PlayerAbilities/Items/ThrowableItem.h"

#include "GameFramework/ProjectileMovementComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/GameplayStaticsTypes.h"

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

void AThrowableItem::MoveThrownItemThroughTrajectory(FPredictProjectilePathParams PredictProjectilePathParams,
	FPredictProjectilePathResult PredictProjectilePathResult)
{
	FVector StartPoint = PredictProjectilePathParams.StartLocation;
	FVector EndPoint = PredictProjectilePathResult.HitResult.ImpactPoint;
	float LaunchSpeed =  PredictProjectilePathParams.LaunchVelocity.Length();
	
	FVector OutVelocity{};
	
	UGameplayStatics::SuggestProjectileVelocity(UGameplayStatics::FSuggestProjectileVelocityParameters(this, StartPoint, EndPoint, LaunchSpeed),
		OutVelocity);
	
	UE_LOG(LogTemp, Warning, TEXT("OutVelocity is %s"), *OutVelocity.ToString());
	ItemMeshComponent->AddImpulse(OutVelocity);
}

