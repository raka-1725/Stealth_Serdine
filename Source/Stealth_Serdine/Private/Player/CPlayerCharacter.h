// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystem/CAbilityInputID.h"
#include "Character/CCharacter.h"
#include "CPlayerCharacter.generated.h"

/**
 * 
 */
UCLASS()
class ACPlayerCharacter : public ACCharacter
{
	GENERATED_BODY()

public:
	ACPlayerCharacter();
	virtual void PawnClientRestart() override;
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;
	
private:
	UPROPERTY(VisibleDefaultsOnly, Category = "Camera")
	class USpringArmComponent* CameraBoom;

	UPROPERTY(VisibleDefaultsOnly, Category = "Camera")
	class UCameraComponent* ViewCam;

	//--------------------------------------------------------------------//
	//                               Input                                //
	//--------------------------------------------------------------------//

private:
	
	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TMap<ECAbilityInputID, class UInputAction*> GameplayAbilityInputActions;
	
	UPROPERTY(EditDefaultsOnly, Category = "Input")
	class UInputMappingContext* GameplayMappingContext;

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	class UInputAction* JumpInputAction;

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	class UInputAction* LookInputAction;
	UPROPERTY(EditDefaultsOnly, Category = "Input")
	class UInputAction* MoveInputAction;
	
	void HandleAbilityInputAction(const struct FInputActionValue& InputActionValue, ECAbilityInputID InputID);

	void HandleLookInput(const struct FInputActionValue& InputActionValue); 
	
	void HandleMoveInput(const struct FInputActionValue& InputActionValue);

	FVector GetRightDirection() const; 
	FVector GetLookFwdDirection() const;
	FVector GetMoveFwdDirection() const;
	
	
	UPROPERTY(EditDefaultsOnly, Category = "Locomotion")
	float SprintMult = 2.0f;
	UPROPERTY(EditDefaultsOnly, Category = "Locomotion")
	float CachedWalkSpeed;
	
	//--------------------------------------------------------------------//
	//                               Camera                                //
	//--------------------------------------------------------------------//
private:
	UPROPERTY(EditDefaultsOnly, Category = "View")
	FVector CameraAimLocationOffset;
	
	UPROPERTY(EditDefaultsOnly, Category = "View")
	FVector CameraCrouchLocationOffset;
	
	UPROPERTY(EditDefaultsOnly, Category = "View")
	FVector CameraCrawlLocationOffset;
	
	UPROPERTY(EditDefaultsOnly, Category = "View")
	float CameraLerpSpeed = 20.0f;
	
	FTimerHandle CameraLerpTimerHandle;
	
	void LerpCameraToLocalOffsetLocation(const FVector& Goal);
	void TickCameraLocationOffsetLerp(FVector Goal);
	
	virtual void OnAimStatChanged(bool bNewIsAiming) override;
	virtual void OnCrawlStateChanged(bool bIsCrawling) override;
	virtual void OnSprintStateChanged(bool bIsSprinting) override;
	virtual void OnCrouchStateChanged(bool bIsCrouching) override;

};