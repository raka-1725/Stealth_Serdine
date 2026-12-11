// Fill out your copyright notice in the Description page of Project Settings.


#include "Player/CPlayerCharacter.h"

#include "AbilitySystemComponent.h"
#include "CPlayerCameraManager.h"
#include "CPlayerController.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "EnhancedInputSubsystems.h"
#include "EnhancedInputComponent.h"
#include "AbilitySystem/CAbilitySystemComponent.h"
#include "AbilitySystem/CAbilitySystemTags.h"
#include "AbilitySystem/CAttributeSet.h"
#include "Components/CapsuleComponent.h"
#include "DSP/AudioDebuggingUtilities.h"
#include "Kismet/GameplayStatics.h"
#include "Stealth_Serdine/Stealth_Serdine.h"
#include "Weapons/WeaponTemplate.h"

#include "Interact/CInspectableItem.h"
#include "Interact/IInteractInterface.h"
#include "Player/CPlayerController.h"
#include "Weapons/GunWeaponBase.h"


ACPlayerCharacter::ACPlayerCharacter()
{
	// Create a first person mesh component for the owning player.
	FirstPersonMeshComponent = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("FirstPersonMesh"));
	check(FirstPersonMeshComponent != nullptr);
 
	// Attach the FirstPerson mesh to the Skeletal Mesh
	FirstPersonMeshComponent->SetupAttachment(GetMesh());
	FirstPersonMeshComponent->FirstPersonPrimitiveType = EFirstPersonPrimitiveType::FirstPerson;
	FirstPersonMeshComponent->SetCollisionProfileName(FName("NoCollision"));
	
	GetMesh()->FirstPersonPrimitiveType = EFirstPersonPrimitiveType::WorldSpaceRepresentation;

	GetCharacterMovement()->bOrientRotationToMovement = false;
	GetCharacterMovement()->RotationRate = FRotator(720.f);
	
	ViewCam = CreateDefaultSubobject<UCameraComponent>("View Cam");
	CameraBoom = CreateDefaultSubobject<USpringArmComponent>("Camera Boom");
	CameraBoom->ProbeChannel = ECC_CAMERA_BOOM;
	CameraBoom->SetupAttachment(FirstPersonMeshComponent, FName("head"));
	
	CameraBoom->bUsePawnControlRotation = true;
	bUseControllerRotationYaw = true;
	ViewCam->SetupAttachment(CameraBoom);
	CameraBoom->SetRelativeLocationAndRotation(FirstPersonCameraOffset, FRotator(0.0f, 90.0f, -90.0f));
	ViewCam->bEnableFirstPersonFieldOfView = true;
	ViewCam->bEnableFirstPersonScale = true;
	ViewCam->FirstPersonFieldOfView = FirstPersonFieldOfView;
	ViewCam->FirstPersonScale = FirstPersonScale;
}

void ACPlayerCharacter::PawnClientRestart()
{
	Super::PawnClientRestart();
	UEnhancedInputLocalPlayerSubsystem* EnhancedInputLocalPlayerSubsystem = GetController<APlayerController>()->GetLocalPlayer()->GetSubsystem<UEnhancedInputLocalPlayerSubsystem>();
	if (EnhancedInputLocalPlayerSubsystem) 
	{
		EnhancedInputLocalPlayerSubsystem->ClearAllMappings();
		EnhancedInputLocalPlayerSubsystem->AddMappingContext(GameplayMappingContext, 0);
	}
	
	CachedWalkSpeed = GetCharacterMovement()->MaxWalkSpeed;
	FirstPersonMeshComponent->SetOnlyOwnerSee(true);
	GetMesh()->SetOwnerNoSee(true);
	// Make the 3rd-person mesh cast a shadow
	GetMesh()->CastShadow = true;
	GetMesh()->bCastHiddenShadow = true;
	
	GetFirstPersonMesh()->SetLeaderPoseComponent(GetMesh());
}

void ACPlayerCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) 
{
	if (UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(PlayerInputComponent))
	{
		EnhancedInputComponent->BindAction(JumpInputAction, ETriggerEvent::Triggered, this, &ACPlayerCharacter::Jump);
		EnhancedInputComponent->BindAction(LookInputAction, ETriggerEvent::Triggered, this, &ACPlayerCharacter::HandleLookInput);
		EnhancedInputComponent->BindAction(MoveInputAction, ETriggerEvent::Triggered, this, &ACPlayerCharacter::HandleMoveInput);
		EnhancedInputComponent->BindAction(ChangeActiveEquipped, ETriggerEvent::Started, this, &ACPlayerCharacter::ChangeCurrentSlotHeldWithButtons);
		EnhancedInputComponent->BindAction(InteractInputAction, ETriggerEvent::Completed, this, &ACPlayerCharacter::HandleInteractInput);
		EnhancedInputComponent->BindAction(PauseInputAction, ETriggerEvent::Started, this, &ACPlayerCharacter::PauseTriggered);
		EnhancedInputComponent->BindAction(InteractAction, ETriggerEvent::Started,this, &ACPlayerCharacter::Interact);
		EnhancedInputComponent->BindAction(InspectZoomAction, ETriggerEvent::Triggered, this, &ACPlayerCharacter::HandleInspectZoom);

		
		for (const TPair<ECAbilityInputID, UInputAction*>& InputActionPair : GameplayAbilityInputActions)
		{
			EnhancedInputComponent->BindAction(InputActionPair.Value, ETriggerEvent::Started, this, &ACPlayerCharacter::HandleAbilityInputAction, InputActionPair.Key);
		}
		
		for (const TPair<EWeaponSlot, UInputAction*>& InputActionPair : WeaponSlotSelectionInputActions)
		{
			EnhancedInputComponent->BindAction(InputActionPair.Value, ETriggerEvent::Started, this, &ACPlayerCharacter::HandleWeaponSlotInputAction, InputActionPair.Key);
		}
	}
}

void ACPlayerCharacter::BeginPlay()
{
	Super::BeginPlay();
	PlayerCameraManager = Cast<ACPlayerCameraManager>(UGameplayStatics::GetPlayerCameraManager(this,0));
	PlayerCameraManager->SetViewPitchLimits(CameraPitchUpperLimit, CameraPitchLowerLimit);
	CapsuleCachedHalfHeight = GetCapsuleComponent()->GetScaledCapsuleHalfHeight();
	if (GetAbilitySystemComponent())
	{
		GetAbilitySystemComponent()->RegisterGameplayTagEvent(TAG_ABILITY_SHOOTCOOLDOWN).AddUObject(this, &ACPlayerCharacter::ShootCooldownTagUpdated);
		GetAbilitySystemComponent()->GiveAbility(ReloadAbility);
	}
	
	UAbilitySystemComponent* ASC = Cast<UAbilitySystemComponent>(GetAbilitySystemComponent());
	
	ASC->RegisterGameplayTagEvent((TAG_STAT_DEAD), EGameplayTagEventType::NewOrRemoved).AddUObject(this, &ACPlayerCharacter::StopPlayerMovement);
}

void ACPlayerCharacter::HandleAbilityInputAction(const struct FInputActionValue& InputActionValue,
                                                 ECAbilityInputID InputID)
{
	bool bPressed = InputActionValue.Get<bool>();
	
	if (bPressed)
	{
		GetAbilitySystemComponent()->AbilityLocalInputPressed((int32)InputID);
	}
	else
	{
		GetAbilitySystemComponent()->AbilityLocalInputReleased((int32)InputID);
	}
}

void ACPlayerCharacter::HandleLookInput(const FInputActionValue& InputActionValue)
{
	FVector2D InputAction = InputActionValue.Get<FVector2D>();
	
	if (ACInspectableItem* Item = Cast<ACInspectableItem>(CurrentInteractable))
	{
		if (Item->IsInspecting())
		{
			Item->RotateInspect(InputAction);
			return;
		}
	}
	
	AddControllerYawInput(InputAction.X);
	AddControllerPitchInput(InputAction.Y);
}

void ACPlayerCharacter::HandleMoveInput(const FInputActionValue& InputActionValue)
{
	FVector2D InputAction = InputActionValue.Get<FVector2D>();
	InputAction.Normalize();

	AddMovementInput(GetMoveFwdDirection() * InputAction.Y + GetRightDirection() * InputAction.X);
}

void ACPlayerCharacter::HandleInteractInput(const struct FInputActionValue& InputActionValue)
{
	//Implement Interact here
}

FVector ACPlayerCharacter::GetRightDirection() const
{
	return ViewCam->GetRightVector();
}

FVector ACPlayerCharacter::GetLookFwdDirection() const
{
	return ViewCam->GetForwardVector();
}

FVector ACPlayerCharacter::GetMoveFwdDirection() const
{
	return FVector::CrossProduct(GetRightDirection(), FVector::UpVector);
}

void ACPlayerCharacter::LerpCameraToLocalOffsetLocation(const FVector& Goal)
{
	GetWorldTimerManager().ClearTimer(CameraLerpTimerHandle);
	CameraLerpTimerHandle = GetWorldTimerManager().SetTimerForNextTick(FTimerDelegate::CreateUObject(this, &ACPlayerCharacter::TickCameraLocationOffsetLerp, Goal));
}

void ACPlayerCharacter::TickCameraLocationOffsetLerp(FVector Goal)
{
	FVector CurrentLocalOffset = ViewCam->GetRelativeLocation();
	if (FVector::Distance(CurrentLocalOffset, Goal) < 1.0f)
	{
		ViewCam->SetRelativeLocation(Goal);
		return;
	}
	
	float LerpAlpha = FMath::Clamp(GetWorld()->GetDeltaSeconds() * CameraLerpSpeed, 0.0f, 1.0f);
	FVector NewLocalOffset =  FMath::Lerp(CurrentLocalOffset, Goal, LerpAlpha);
	ViewCam->SetRelativeLocation(NewLocalOffset);
	CameraLerpTimerHandle = GetWorldTimerManager().SetTimerForNextTick(FTimerDelegate::CreateUObject(this, &ACPlayerCharacter::TickCameraLocationOffsetLerp, Goal));
}

void ACPlayerCharacter::OnAimStatChanged(bool bNewIsAiming)
{
	LerpCameraToLocalOffsetLocation(bNewIsAiming ? CameraAimLocationOffset : FVector::ZeroVector);
}

void ACPlayerCharacter::OnCrawlStateChanged(bool bIsCrawling)
{
	GetCharacterMovement()->bWantsToCrouch = bIsCrawling;
	GetCharacterMovement()->Crouch();
	if (bIsCrawling)
	{
		//LerpCameraToLocalOffsetLocation(CameraCrawlLocationOffset);
		GetCapsuleComponent()->SetCapsuleHalfHeight(CapsuleCachedHalfHeight/4);
		PlayerCameraManager->SetViewPitchLimits(CameraPitchUpperLimit, -10);
	}
	else
	{
		//LerpCameraToLocalOffsetLocation(FVector::ZeroVector);
		GetCapsuleComponent()->SetCapsuleHalfHeight(CapsuleCachedHalfHeight);
		PlayerCameraManager->SetViewPitchLimits(CameraPitchUpperLimit, CameraPitchLowerLimit);
	}

}

void ACPlayerCharacter::OnSprintStateChanged(bool bIsSprinting)
{
	if (bIsSprinting)
	{
		CachedWalkSpeed = GetCharacterMovement()->MaxWalkSpeed;
		GetCharacterMovement()->MaxWalkSpeed = CachedWalkSpeed * SprintMult;
	}
	else
	{
		GetCharacterMovement()->MaxWalkSpeed = CachedWalkSpeed;
	}
}

void ACPlayerCharacter::OnCrouchStateChanged(bool bIsCrouching)
{
	GetCharacterMovement()->bWantsToCrouch = bIsCrouching;
	GetCharacterMovement()->Crouch();
}

FGameplayTagContainer ACPlayerCharacter::GetWeaponSlotTags() const
{
	return SlotTags;
}

void ACPlayerCharacter::HandleWeaponSlotInputAction(const struct FInputActionValue& InputActionValue,
                                                    EWeaponSlot SlotID)
{
	CurrentWeaponSlot = SlotID;
	SetCurrentWeaponSlot(CurrentWeaponSlot);
}

void ACPlayerCharacter::ChangeCurrentSlotHeldWithButtons(const struct FInputActionValue& InputActionValue)
{
	int32 MoveDirection = InputActionValue.GetMagnitude();
	const UEnum* EnumPtr = StaticEnum<EWeaponSlot>();
	const int32 Count = EnumPtr->NumEnums() - 1;
	UE_LOG(LogTemp, Warning, TEXT("Move Direction value is: %d"), MoveDirection);
	
	uint8 Next = FMath::Clamp((static_cast<uint8>(CurrentWeaponSlot) + MoveDirection) % Count, 0, Count);
	if (Next <= 0){Next = Count;}
	
	CurrentWeaponSlot = static_cast<EWeaponSlot>(Next);
	UE_LOG(LogTemp, Warning, TEXT("Current Weapon Slot is: %hhd"), CurrentWeaponSlot)
	SetCurrentWeaponSlot(CurrentWeaponSlot);
}

void ACPlayerCharacter::SetCurrentWeaponSlot(EWeaponSlot SlotID)
{
	if (HeldWeaponBase)
	{
		HeldWeaponBase->OnUnEquipped(this);
		HeldWeaponBase->Destroy();
	}
	
	FAttachmentTransformRules AttachmentTransformRules = FAttachmentTransformRules(EAttachmentRule::SnapToTarget, true);
	CurrentWeaponSlot = SlotID;
	
	switch (SlotID)
	{
	case EWeaponSlot::None:
		HeldWeaponBase = EquipWeapon(10);
		break;
	case EWeaponSlot::Slot1:
		HeldWeaponBase = EquipWeapon(0);
		break;
	case EWeaponSlot::Slot2:
		HeldWeaponBase = EquipWeapon(1);
		break;
	case  EWeaponSlot::Slot3:
		HeldWeaponBase = EquipWeapon(2);
		break;
	case EWeaponSlot::Slot4:
		HeldWeaponBase = EquipWeapon(3);
		break;
	case EWeaponSlot::Slot5:
		HeldWeaponBase = EquipWeapon(4);
		break;
	case EWeaponSlot::Slot6:
		HeldWeaponBase = EquipWeapon(5);
		break;
	case EWeaponSlot::Slot7:
		HeldWeaponBase = EquipWeapon(6);
		break;
	case EWeaponSlot::Slot8:
		HeldWeaponBase = EquipWeapon(7);
		break;
	case EWeaponSlot::Slot9:
		HeldWeaponBase = EquipWeapon(8);
		break;
	case EWeaponSlot::Slot0:
		HeldWeaponBase = EquipWeapon(9);
		break;
	default:
		HeldWeaponBase = nullptr;
		break;
	}
	
	if (HeldWeaponBase != nullptr)
	{
		HeldWeaponBase->AttachToComponent(GetMesh(), AttachmentTransformRules, FName("Gun_Socket"));
	}
}

void ACPlayerCharacter::ApplyTagEffect(class UGameplayEffect* Effect, FGameplayTag Tag)
{
	GetAbilitySystemComponent()->RemoveActiveEffectsWithGrantedTags(SlotTags);
	const FGameplayEffectContextHandle TagEffectContextHandle = GetAbilitySystemComponent()->MakeEffectContext();
	if (TagEffectContextHandle.IsValid())
	{
		if (Effect)
		{
			GetAbilitySystemComponent()->ApplyGameplayEffectToSelf(Effect,1,TagEffectContextHandle);
		}
	}
	SlotTags.Reset();
	SlotTags.AddTag(Tag);
}

void ACPlayerCharacter::RemoveTagEffects()
{
	GetAbilitySystemComponent()->RemoveActiveEffectsWithGrantedTags(SlotTags);
	SlotTags.RemoveTags(SlotTags);
}

void ACPlayerCharacter::ShootCooldownTagUpdated(FGameplayTag Tag, int32 Count)
{
	if (Count <= 0){return;}
	UE_LOG(LogTemp, Warning, TEXT("Shoot Cooldown activated"));
	UAbilitySystemComponent* ASC = GetAbilitySystemComponent();
	
	if (!ASC) return;
	
	if (!ASC->FindAbilitySpecFromClass(ReloadAbility))
	{
		ASC->GiveAbility(FGameplayAbilitySpec(ReloadAbility, 1));
	}
	if (const FGameplayAbilitySpec* Spec = ASC->FindAbilitySpecFromClass(ReloadAbility))
	{
		if (Spec->IsActive()) return;
	}
	ASC->TryActivateAbilityByClass(ReloadAbility);
	
}

AWeaponTemplate* ACPlayerCharacter::EquipWeapon(int slot)
{
	if ((WeaponsEquipped.Num() - 1) < slot) {return nullptr;}
	
	FActorSpawnParameters SpawnParameters;
	SpawnParameters.Owner = this;
	TArray<TSubclassOf<AWeaponTemplate>> WeaponArray = WeaponsEquipped.Array();
	
	AWeaponTemplate* NewWeapon = GetWorld()->SpawnActor<AWeaponTemplate>(WeaponArray[slot], SpawnParameters);
	if (NewWeapon)
		{
			NewWeapon->OnEquipped(this);
			return NewWeapon;
		}
	
	return nullptr;
}

void ACPlayerCharacter::PlayerDiscardWeapon()
{
	if (HeldWeaponBase)
	{
		WeaponsEquipped.Remove(HeldWeaponBase->GetClass());
		SetCurrentWeaponSlot(EWeaponSlot::None);
	}
	
	CurrentWeaponSlot = EWeaponSlot::None;
}

bool ACPlayerCharacter::GrabWeaponAndAddToSet(TSubclassOf<class AWeaponTemplate> WeaponToAdd)
{
	UE_LOG(LogTemp, Warning, TEXT("Trying to grab Weapon"))
	if (WeaponsEquipped.Find(WeaponToAdd))
	{
		return false;
	}
	WeaponsEquipped.Add(WeaponToAdd);
	SetCurrentWeaponSlot(EWeaponSlot::Slot0);
	return true;
}

void ACPlayerCharacter::PauseTriggered()
{
	UE_LOG(LogTemp, Warning, TEXT("Pause Triggered"));
	PauseInputAction->bTriggerWhenPaused = true;
	if (!bPaused)
	{
		bPaused = true;
		
		ACPlayerController* PlayerController = Cast<ACPlayerController>(GetController());
		
		PlayerController->SpawnPauseWidget();
		PlayerController->SetShowMouseCursor(true);
	}
	else
	{
		bPaused = false;
		
		ACPlayerController* PlayerController = Cast<ACPlayerController>(GetController());
		
		PlayerController->RemovePauseWidget();
		PlayerController->SetShowMouseCursor(false);
	}
}

void ACPlayerCharacter::StopPlayerMovement(FGameplayTag Tag,int32 NewCount)
{	
	
	if (NewCount > 2){return;}
	GetCharacterMovement()->SetMovementMode(MOVE_None);
	
	SpawnDeadUI();
	//GetWorldTimerManager().SetTimer(DeathUITimerHandle,this,&ACPlayerCharacter::SpawnDeadUI,2.0f,false);
}

void ACPlayerCharacter::SpawnDeadUI()
{
	ACPlayerController* PlayerController = Cast<ACPlayerController>(GetController());
	PlayerController->SetShowMouseCursor(true);
	PlayerController->SpawnGameEndWidget();
}

bool ACPlayerCharacter::AddToInventory(AActor* InventoryActor)
{
	if (InventoryActor)
	{
		InventoryActors.Add(InventoryActor);
		return true;
	}
	return false;
}

AActor* ACPlayerCharacter::RemoveFromInventory(AActor* InventoryActor)
{
	bool CanRemove = false;
	for (AActor* Actor : InventoryActors)
	{
		if (Actor == InventoryActor)
		{
			CanRemove = true;
			break;
		}
	}
	if (CanRemove)
	{
		InventoryActors.Remove(InventoryActor);
		return InventoryActor;
	}
	return nullptr;
}

////INTERACT
void ACPlayerCharacter::Interact()
{
	UE_LOG(LogTemp, Log, TEXT("Pressed Interact"));

	if (!IsValid(CurrentInteractable))
	{
		UE_LOG(LogTemp, Warning, TEXT("No Interactable"));
		return;
	}
	
	ACPlayerController* PC = GetController<ACPlayerController>();
	IIInteractInterface::Execute_PressedInteract(CurrentInteractable, this, PC);
}

ACInspectableItem* ACPlayerCharacter::GetActiveInspectItem()
{
	ACInspectableItem* Item = Cast<ACInspectableItem>(CurrentInteractable);

	if (Item && Item->IsInspecting())
	{
		return Item;
	}

	return nullptr;
}
void ACPlayerCharacter::SetCurrentInteractable(AActor* Interactable)
{
	CurrentInteractable = Interactable;
}

void ACPlayerCharacter::ClearCurrentInteractable(AActor* Interactable)
{
	if (CurrentInteractable == Interactable)
	{
		CurrentInteractable = nullptr;
	}
}

void ACPlayerCharacter::HandleInspectZoom(const struct FInputActionValue& InputActionValue)
{
	if (ACInspectableItem* Item = GetActiveInspectItem())
	{
		Item->ZoomInspect(InputActionValue.Get<float>());
	}
}

