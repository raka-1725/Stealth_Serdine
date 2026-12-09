// Fill out your copyright notice in the Description page of Project Settings.


#include "AbilitySystem/PlayerAbilities/Items/ThrowableItem.h"

#include "GameFramework/ProjectileMovementComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/GameplayStaticsTypes.h"
#include "Player/Weapons/InteractableWeaponBase.h"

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
	
	DisappearTimer -= DeltaTime;
	
	if (DisappearTimer <= 0.0f)
	{
		FActorSpawnParameters SpawnParams;
		AInteractableWeaponBase* SpawnedWeapon = GetWorld()->SpawnActor<AInteractableWeaponBase>(WeaponPickupToSpawn, GetActorLocation(), FRotator::ZeroRotator, SpawnParams);
		if (SpawnedWeapon)
		{
			this->Destroy();
		}

	}

}

float AThrowableItem::GetInitialThrowVelocity(FVector StartPoint, FVector EndPoint)
{
	/*float ViewRotationPitch = LookRotation.Pitch;
	float DeltaX = (EndPoint.X - StartPoint.X);
	float DeltaZ = (EndPoint.Z - StartPoint.Z);
	float InitialThrowVelocity = FMath::Sqrt((GetWorld()->GetGravityZ()*(DeltaX))/
		(2*FMath::Square(FMath::Cos(ViewRotationPitch))*(DeltaX)*FMath::Tan(ViewRotationPitch)-DeltaZ));
	
	return InitialThrowVelocity;*/
	
	return 0;
}

float AThrowableItem::CalculateZLocationInTrajectory()
{
	/*float ViewRotationPitch = LookRotation.Pitch;
	float CurrentDeltaX = (GetActorLocation().X - StartPosition.X);
	float CurrentZPosition = StartPosition.Z + (CurrentDeltaX*FMath::Tan(ViewRotationPitch))-
		((GetWorld()->GetGravityZ()*FMath::Square(CurrentDeltaX))/
			2*FMath::Square(GetInitialThrowVelocity(StartPosition, EndPosition))*FMath::Square(FMath::Cos(ViewRotationPitch)));
	return CurrentZPosition;*/
	return 0;
}

void AThrowableItem::MoveThrownItemThroughTrajectory(FPredictProjectilePathParams PredictProjectilePathParams,
	FPredictProjectilePathResult PredictProjectilePathResult, FVector EndPoint, bool bShouldDebug)
{
	FVector StartPoint = PredictProjectilePathParams.StartLocation;
	float LaunchSpeed =  PredictProjectilePathParams.LaunchVelocity.Length();
	
	
	const UObject* WorldContextObject = this;
	FVector Start = StartPoint;
	FVector End = FVector(EndPoint.X, EndPoint.Y, EndPoint.Z + 20.0f);
	float TossSpeed = LaunchSpeed;
	bool bFavorHighArc = false;
	float CollisionRadius = 0.f;
	float OverrideGravityZ = 0;
	ESuggestProjVelocityTraceOption::Type TraceOption = ESuggestProjVelocityTraceOption::TraceFullPath;
	FCollisionResponseParams ResponseParam = FCollisionResponseParams::DefaultResponseParam;
	bool bDrawDebug = bShouldDebug;
	bool bAcceptClosestOnNoSolutions = false;
	
	FVector OutVelocity{};
	
	UGameplayStatics::SuggestProjectileVelocity(this, OutVelocity, Start, End, TossSpeed, bFavorHighArc,
		CollisionRadius, OverrideGravityZ, TraceOption, ResponseParam, PredictProjectilePathParams.ActorsToIgnore, bDrawDebug, bAcceptClosestOnNoSolutions);
	
	/*UE_LOG(LogTemp, Warning, TEXT("Launch Speed is %f"), LaunchSpeed);
	UE_LOG(LogTemp, Warning, TEXT("The suggested Projectile trajectory was %s"), bSucess ? TEXT("true") : TEXT("false") );
	UE_LOG(LogTemp, Warning, TEXT("Start is %s"), *StartPoint.ToString());
	UE_LOG(LogTemp, Warning, TEXT("End is %s"), *EndPoint.ToString());
	UE_LOG(LogTemp, Warning, TEXT("OutVelocity is %s"), *OutVelocity.ToString());*/
	ItemMeshComponent->AddImpulse(OutVelocity, NAME_None, true);
}

