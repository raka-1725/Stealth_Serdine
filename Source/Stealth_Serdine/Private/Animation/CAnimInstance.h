// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimInstance.h"
#include "CAnimInstance.generated.h"

/**
 * 
 */
UCLASS()
class UCAnimInstance : public UAnimInstance
{
	GENERATED_BODY()
public:
	virtual void NativeInitializeAnimation() override;
	virtual void NativeUpdateAnimation(float DeltaSeconds) override;
	
	UFUNCTION(BlueprintCallable, meta=(BlueprintThreadSafe))
	FORCEINLINE bool IsMoving() const {return Speed > 0; }
	
private:
	UPROPERTY()
	class ACharacter* OwningCharacter;
	
	UPROPERTY()
	class UCharacterMovementComponent* OwningCharacterMovementComponent;
	
	UPROPERTY(BlueprintReadOnly, meta=(AllowPrivateAccess))
	float Speed;
	
	UPROPERTY(BlueprintReadOnly, meta=(AllowPrivateAccess))
	float ForwardSpeed;
	
	UPROPERTY(BlueprintReadOnly, meta=(AllowPrivateAccess))
	float RightSpeed;
	
	UPROPERTY(BlueprintReadOnly, meta=(AllowPrivateAccess))
	bool bIsFalling;
};
