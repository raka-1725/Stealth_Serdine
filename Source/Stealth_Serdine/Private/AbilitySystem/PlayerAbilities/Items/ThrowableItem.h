// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "ThrowableItem.generated.h"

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
	
	FTimerHandle ThrowTimerHandle;
	
	UPROPERTY()
	FVector EndPosition;
	UPROPERTY()
	FVector StartPosition;
	UPROPERTY()
	float ViewRotationPitch;
	
	UFUNCTION()
	void MoveItemToEndLocation();
	
	float GetInitialThrowVelocity(FVector StartPoint, FVector EndPoint);
	
	UFUNCTION()
	float CalculateZLocationInTrajectory();

	
public:
	//The CharacterRightVector is the Forward Vector of the character.
	UFUNCTION()
	void ApplyThrowImpulse(FVector CharacterForward, FVector CharacterRightVector);
	
	//This should be interpolated and made movement into an Arc.
	UFUNCTION()
	void MoveThrownItemThroughTrajectory(FVector StartPoint, FVector EndPoint, FRotator ViewRotation);

};
