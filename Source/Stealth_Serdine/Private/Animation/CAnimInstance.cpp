// Fill out your copyright notice in the Description page of Project Settings.


#include "Animation/CAnimInstance.h"

#include "AbilitySystemBlueprintLibrary.h"
#include "AbilitySystemComponent.h"
#include "GameplayTagContainer.h"
#include "AbilitySystem/CAbilitySystemTags.h"
#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Kismet/KismetMathLibrary.h"

void UCAnimInstance::NativeInitializeAnimation()
{
	Super::NativeInitializeAnimation();
	
	OwningCharacter = Cast<ACharacter>(TryGetPawnOwner());
	if (OwningCharacter)
	{
		OwningCharacterMovementComponent = OwningCharacter->GetCharacterMovement();
	}
	
	if (UAbilitySystemComponent* OwnerASC = UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(TryGetPawnOwner()))
	{
		OwnerASC->RegisterGameplayTagEvent(TAG_ABILITY_AIM_THROW).AddUObject(this, &UCAnimInstance::AimTagUpdated);
		OwnerASC->RegisterGameplayTagEvent(TAG_ABILITY_CRAWL).AddUObject(this, &UCAnimInstance::CrawlTagUpdated);
		OwnerASC->RegisterGameplayTagEvent(TAG_ABILITY_CROUCH).AddUObject(this, &UCAnimInstance::CrouchTagUpdated);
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
		
		FRotator BodyRotation = OwningCharacter->GetActorRotation();
		FRotator BodyRotationDelta = UKismetMathLibrary::NormalizedDeltaRotator(BodyRotation, BodyPrevRotation);

		YawSpeed = BodyRotationDelta.Yaw / DeltaSeconds;
		SmoothedYawSpeed = UKismetMathLibrary::FInterpTo(SmoothedYawSpeed, YawSpeed, DeltaSeconds, YawSpeedSmoothLerpRate);
		BodyPrevRotation = BodyRotation;
		
		LookRotationOffset = UKismetMathLibrary::NormalizedDeltaRotator(ControlRotation, BodyRotation);
	}
	
	if (OwningCharacterMovementComponent)
	{
		bIsFalling = OwningCharacterMovementComponent->IsFalling();
	}
}

FRotator UCAnimInstance::GetLookRotationForIK() const
{
	const FRotator NewLookRotation = FRotator(GetLookYawOffset()/2, -GetLookPitchOffset()/2, 0.0f);
	return NewLookRotation;
}

FRotator UCAnimInstance::GetLookRotationForGunIK() const
{
	float Pitch = FMath::Clamp((GetLookPitchOffset()/-2), -60,20); //Use in Yaw
	float Yaw = FMath::Clamp((GetLookYawOffset()/-2),-60,60); //Use in pitch
	float Roll = FMath::Clamp((LookRotationOffset.Roll/-2), -60, 60);
	const FRotator NewLookRotation = FRotator(Yaw, Pitch, Roll);
	return NewLookRotation;
}

void UCAnimInstance::AimTagUpdated(const FGameplayTag Tag, int32 NewCount)
{
	bIsAiming = NewCount > 0;
}

void UCAnimInstance::CrouchTagUpdated(const FGameplayTag Tag, int32 NewCount)
{
	bIsCrouching = NewCount > 0;
}

void UCAnimInstance::CrawlTagUpdated(const FGameplayTag Tag, int32 NewCount)
{
	bIsCrawling = NewCount > 0;
}
