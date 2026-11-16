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
	
	//Player First Person Mesh
	UPROPERTY(VisibleDefaultsOnly, Category = "Camera")
	TObjectPtr<class USkeletalMeshComponent> FirstPersonMeshComponent;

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
	
public:
	FVector GetRightDirection() const; 
	FVector GetLookFwdDirection() const;
	FVector GetMoveFwdDirection() const;
	
private:	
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
	FVector CameraCrawlLocationOffset;
	
	UPROPERTY(EditDefaultsOnly, Category = "View")
	float CameraLerpSpeed = 20.0f;
	
	FTimerHandle CameraLerpTimerHandle;
	
	// Offset for the first-person camera
	UPROPERTY(EditAnywhere, Category = Camera)
	FVector FirstPersonCameraOffset = FVector(2.8f, 5.9f, 0.0f);
 
	// First-person primitives field of view
	UPROPERTY(EditAnywhere, Category = Camera)
	float FirstPersonFieldOfView = 70.0f;
 
	// First-person primitives view scale
	UPROPERTY(EditAnywhere, Category = Camera)
	float FirstPersonScale = 0.6f;
	
	void LerpCameraToLocalOffsetLocation(const FVector& Goal);
	void TickCameraLocationOffsetLerp(FVector Goal);
	
	virtual void OnAimStatChanged(bool bNewIsAiming) override;
	virtual void OnCrawlStateChanged(bool bIsCrawling) override;
	virtual void OnSprintStateChanged(bool bIsSprinting) override;
	virtual void OnCrouchStateChanged(bool bIsCrouching) override;

};