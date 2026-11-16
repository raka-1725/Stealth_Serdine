// Fill out your copyright notice in the Description page of Project Settings.


#include "Animation/CAnimInstance.h"

#include "GameplayTagContainer.h"
#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"

void UCAnimInstance::NativeInitializeAnimation()
{
	Super::NativeInitializeAnimation();
	
	OwningCharacter = Cast<ACharacter>(TryGetPawnOwner());
	if (OwningCharacter)
	{
		OwningCharacterMovementComponent = OwningCharacter->GetCharacterMovement();
	}
}

void UCAnimInstance::NativeUpdateAnimation(float DeltaSeconds)
{
	Super::NativeUpdateAnimation(DeltaSeconds);
	
	if(OwningCharacter)
	{
		FVector Velocity = OwningCharacter->GetVelocity();
		Speed = Velocity.Length();
		
		FRotator ControlRotation = OwningCharacter->GetBaseAimRotation();
		ForwardSpeed = Velocity.Dot(ControlRotation.Vector());
		RightSpeed = -Velocity.Dot(ControlRotation.Vector().Cross(FVector::UpVector));
	}
	
	if (OwningCharacterMovementComponent)
	{
		bIsFalling = OwningCharacterMovementComponent->IsFalling();
	}
}

void UCAnimInstance::AimTagUpdated(const FGameplayTag Tag, int32 NewCount)
{
}
