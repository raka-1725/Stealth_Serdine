// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystem/CAbilityInputID.h"
#include "Character/CCharacter.h"
#include "CPlayerCharacter.generated.h"


/**
 * 
 */

class AWeaponTemplate;
class UGameplayEffect;
//Each Slot is numbered based on the number keys on the top.
UENUM()
enum class EWeaponSlot : uint8
{
	None					UMETA(DisplayName = "None"),
	Slot1					UMETA(DisplayName = "Slot 1"),
	Slot2					UMETA(DisplayName = "Slot 2"),
	Slot3					UMETA(DisplayName = "Slot 3"),
	Slot4					UMETA(DisplayName = "Slot 4"),
	Slot5					UMETA(DisplayName = "Slot 5"),
	Slot6					UMETA(DisplayName = "Slot 6"),
	Slot7					UMETA(DisplayName = "Slot 7"),
	Slot8					UMETA(DisplayName = "Slot 8"),
	Slot9					UMETA(DisplayName = "Slot 9"),
	Slot0					UMETA(DisplayName = "Slot 0"),
};
UCLASS()
class ACPlayerCharacter : public ACCharacter
{
	GENERATED_BODY()

public:
	ACPlayerCharacter();
	virtual void PawnClientRestart() override;
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;
	virtual void BeginPlay() override;
	
	UFUNCTION(BlueprintCallable)
	USkeletalMeshComponent* GetFirstPersonMesh(){return FirstPersonMeshComponent;}
	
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
	UPROPERTY(EditDefaultsOnly, Category = "Input")
	class UInputAction* ChangeActiveEquipped;
	
	UPROPERTY(EditDefaultsOnly, Category = "Input")
	class UInputAction* PauseInputAction;
	
	UPROPERTY(EditDefaultsOnly, Category = "Input")
	class UInputAction* InteractInputAction;
	
	void HandleAbilityInputAction(const struct FInputActionValue& InputActionValue, ECAbilityInputID InputID);

	void HandleLookInput(const struct FInputActionValue& InputActionValue); 
	
	void HandleMoveInput(const struct FInputActionValue& InputActionValue);
	
	void HandleInteractInput(const struct FInputActionValue& InputActionValue);
	
	///////////////INTERACT
	UPROPERTY(EditDefaultsOnly, Category = "Input")
	class UInputAction* InteractAction;
	UPROPERTY(EditDefaultsOnly, Category = "Input")
	class UInputAction* InspectZoomAction;
	
	void HandleInspectZoom(const struct FInputActionValue& InputActionValue);
	void Interact();
	
	class ACInspectableItem* GetActiveInspectItem();
	
	UPROPERTY()
	TObjectPtr<AActor> CurrentInteractable;


public:
	//Interactable
	void SetCurrentInteractable(AActor* Interactable);
	void ClearCurrentInteractable(AActor* Interactable);
	
public:
	FVector GetRightDirection() const; 
	FVector GetLookFwdDirection() const;
	FVector GetMoveFwdDirection() const;
	
private:	
	UPROPERTY(EditDefaultsOnly, Category = "Locomotion")
	float SprintMult = 1.5f;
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
	
	UPROPERTY(EditDefaultsOnly, Category = "Camera")
	float CameraPitchUpperLimit = 75.0f;
	UPROPERTY(EditDefaultsOnly, Category = "Camera")
	float CameraPitchLowerLimit = -75.0f;
	UPROPERTY()
	class ACPlayerCameraManager* PlayerCameraManager;
	
	void LerpCameraToLocalOffsetLocation(const FVector& Goal);
	void TickCameraLocationOffsetLerp(FVector Goal);
	
	virtual void OnAimStatChanged(bool bNewIsAiming) override;
	virtual void OnCrawlStateChanged(bool bIsCrawling) override;
	virtual void OnSprintStateChanged(bool bIsSprinting) override;
	virtual void OnCrouchStateChanged(bool bIsCrouching) override;
	
	
	//--------------------------------------------------------------------//
	//                               Weapons                              //
	//--------------------------------------------------------------------//
public:
	UFUNCTION()
	FGameplayTagContainer GetWeaponSlotTags() const;
private:
	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TMap<EWeaponSlot, class UInputAction*> WeaponSlotSelectionInputActions;
	UPROPERTY(EditDefaultsOnly, Category = "WeaponSlot")
	TMap<EWeaponSlot, TSubclassOf<UGameplayEffect>> WeaponSlotTagEffects;
	
	UPROPERTY(EditDefaultsOnly, Category = "WeaponSlot")
	FGameplayTagContainer SlotTags;
	
	UPROPERTY(EditDefaultsOnly, Category = "WeaponSlot")
	EWeaponSlot CurrentWeaponSlot;
	
	void HandleWeaponSlotInputAction(const struct FInputActionValue& InputActionValue, EWeaponSlot SlotID);
	
	void ChangeCurrentSlotHeldWithButtons(const struct FInputActionValue& InputActionValue);
	
	UFUNCTION()
	void SetCurrentWeaponSlot(EWeaponSlot SlotID);
	
	UFUNCTION()
	void ShootCooldownTagUpdated(FGameplayTag Tag, int32 Count);
	
	UPROPERTY(EditDefaultsOnly, Category = "Weapon")
	TSubclassOf<UGameplayAbility> ReloadAbility;
	
	//Change this to be an actor held
	UPROPERTY(EditDefaultsOnly, Category = "Weapon")
	TObjectPtr<class AWeaponTemplate> HeldWeaponBase;
	
	UPROPERTY(EditDefaultsOnly, Category = "Weapon")
	TSet<TSubclassOf<AWeaponTemplate>> WeaponsEquipped;
	
	AWeaponTemplate* EquipWeapon(int slot);
	
	UPROPERTY()
	int CapsuleCachedHalfHeight;
public:
	UFUNCTION()
	void PlayerDiscardWeapon();
	UFUNCTION()
	bool GrabWeaponAndAddToSet(TSubclassOf<class AWeaponTemplate> WeaponToAdd);
	UFUNCTION()
	void ApplyTagEffect(class UGameplayEffect* Effect, FGameplayTag Tag);
	UFUNCTION()
	void RemoveTagEffects();
	
private:
	
	//Pause
	bool bPaused;
	
	UFUNCTION()
	void PauseTriggered();
	
	
private:
	void StopPlayerMovement(FGameplayTag Tag,int32 NewCount);
	FTimerHandle DeathUITimerHandle;
	void SpawnDeadUI();
	
	
	//--------------------------------------------------------------------//
	//                             Inventory                              //
	//--------------------------------------------------------------------//
public:
	
	UFUNCTION()
	bool AddToInventory(AActor* InventoryActor); //Temporary just for now
	
	UFUNCTION()
	AActor* RemoveFromInventory(AActor* InventoryActor);
private:
	UPROPERTY()
	TArray<AActor*> InventoryActors;
};