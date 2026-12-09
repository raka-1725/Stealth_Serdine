// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Kismet/GameplayStatics.h"
#include "ThrowableItem.generated.h"

class AInteractableWeaponBase;
struct FPredictProjectilePathParams;
class UProjectileMovementComponent;

UCLASS()
class AThrowableItem : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AThrowableItem();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;
	
private:
	
	UPROPERTY(EditAnywhere)
	TObjectPtr<class UMeshComponent> ItemMeshComponent;
	
	UPROPERTY(EditAnywhere, Category="Throw Params",meta=(AllowPrivateAccess=true))
	float ThrowImpulseStrength = 8000.0f;
	
	//variance of rotation when throwing Item
	UPROPERTY(EditAnywhere, Category="Throw Params",meta=(AllowPrivateAccess=true))
	float ThrowRotationVariants = 30.0f;
	
	UPROPERTY(EditDefaultsOnly, Category="Throw Params",meta=(AllowPrivateAccess=true))
	float ProjectileSpeed = 100.0f;
	
	UPROPERTY()
	FVector EndPosition;
	UPROPERTY()
	FVector StartPosition;
	
	float GetInitialThrowVelocity(FVector StartPoint, FVector EndPoint);
	
	UFUNCTION()
	float CalculateZLocationInTrajectory();
	
	float DisappearTimer = 5.0f;

	UPROPERTY(EditDefaultsOnly, Category="Throw Params",meta=(AllowPrivateAccess=true))
	TSubclassOf<AInteractableWeaponBase> WeaponPickupToSpawn;
	
public:

	//This should be interpolated and made movement into an Arc.
	UFUNCTION()
	void MoveThrownItemThroughTrajectory(FPredictProjectilePathParams PredictProjectilePathParams, 
		FPredictProjectilePathResult PredictProjectilePathResult, FVector EndPoint, bool bShouldDebug);
};
