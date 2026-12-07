// Fill out your copyright notice in the Description page of Project Settings.


#include "Character/CCharacter.h"
#include "AbilitySystem/CAbilitySystemComponent.h"
#include "AbilitySystem/CAbilitySystemTags.h"
#include "AbilitySystem/CAttributeSet.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Stealth_Serdine/Stealth_Serdine.h"

// Sets default values
ACCharacter::ACCharacter()
{
 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	
	AbilitySystemComponent = CreateDefaultSubobject<UCAbilitySystemComponent>("AbilitySystemComponent");
	CAttributeSet = CreateDefaultSubobject<UCAttributeSet>("CAttributeSet");
	
		GetCapsuleComponent()->SetCollisionResponseToChannel(ECC_CAMERA_BOOM, ECR_Ignore);
    	GetCapsuleComponent()->SetCollisionResponseToChannel(ECC_TARGET, ECR_Ignore);
    	GetMesh()->SetCollisionResponseToChannel(ECC_CAMERA_BOOM, ECR_Ignore);
    	GetMesh()->SetCollisionResponseToChannel(ECC_TARGET, ECR_Ignore);

}

// Called when the game starts or when spawned
void ACCharacter::BeginPlay()
{
	Super::BeginPlay();
	AbilitySystemComponent->InitAbilityActorInfo(this, this);
	AbilitySystemComponent->ApplyInitialEffects();
	AbilitySystemComponent->GiveInitialAbilities();
	BindGASDelegates();
}

// Called every frame
void ACCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

// Called to bind functionality to input
void ACCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

}

const TMap<ECAbilityInputID, TSubclassOf<UGameplayAbility>>& ACCharacter::GetInitialAbilities() const
{
	return AbilitySystemComponent->GetInitialAbilities();
}

UAbilitySystemComponent* ACCharacter::GetAbilitySystemComponent() const
{
	return AbilitySystemComponent;
}

void ACCharacter::BindGASDelegates()
{
	if (bGASDelegateBound || !AbilitySystemComponent){return;}
	
	bGASDelegateBound = true;
	AbilitySystemComponent->RegisterGameplayTagEvent(TAG_STAT_DEAD).AddUObject(this, &ACCharacter::DeathTagUpdated);
	AbilitySystemComponent->RegisterGameplayTagEvent(TAG_ABILITY_AIM_THROW).AddUObject(this, &ACCharacter::AimTagUpdated);
	AbilitySystemComponent->RegisterGameplayTagEvent(TAG_ABILITY_AIM_GUN).AddUObject(this, &ACCharacter::AimTagUpdated);
	AbilitySystemComponent->RegisterGameplayTagEvent(TAG_STAT_STUN).AddUObject(this, &ACCharacter::StunTagUpdated);
	AbilitySystemComponent->RegisterGameplayTagEvent(TAG_ABILITY_CROUCH).AddUObject(this, &ACCharacter::CrouchTagUpdated);
	AbilitySystemComponent->RegisterGameplayTagEvent(TAG_ABILITY_CRAWL).AddUObject(this, &ACCharacter::CrawlTagUpdated);
	AbilitySystemComponent->RegisterGameplayTagEvent(TAG_ABILITY_SPRINT).AddUObject(this, &ACCharacter::SprintTagUpdated);
}

void ACCharacter::DeathTagUpdated(const FGameplayTag Tag, int32 Count)
{
}

void ACCharacter::AimTagUpdated(const FGameplayTag Tag, int32 Count)
{
	SetIsAiming(Count != 0);
}

void ACCharacter::StunTagUpdated(const FGameplayTag Tag, int32 Count)
{
}

void ACCharacter::CrouchTagUpdated(const FGameplayTag Tag, int32 Count)
{
	OnCrouchStateChanged(Count != 0);
}

void ACCharacter::SprintTagUpdated(FGameplayTag Tag, int32 Count)
{
	OnSprintStateChanged(Count != 0);
}

void ACCharacter::CrawlTagUpdated(FGameplayTag Tag, int32 Count)
{
	OnCrawlStateChanged(Count != 0);
}

void ACCharacter::SetIsAiming(bool bIsAiming)
{
	//bUseControllerRotationYaw = bIsAiming;
	//GetCharacterMovement()->bOrientRotationToMovement = !bIsAiming;
	OnAimStatChanged(bIsAiming);
}

void ACCharacter::OnAimStatChanged(bool bIsAiming)
{
	//Override in child class
}

void ACCharacter::OnCrouchStateChanged(bool bIsCrouching)
{
	//Override in child class
}

void ACCharacter::OnSprintStateChanged(bool bIsSprinting)
{
	//Override in child class
}

void ACCharacter::OnCrawlStateChanged(bool bIsCrawling)
{
	//Override in child class
}

void ACCharacter::SetGenericTeamId(const FGenericTeamId& NewTeamID)
{
	TeamId = NewTeamID;
}

FGenericTeamId ACCharacter::GetGenericTeamId() const
{
	return TeamId;
}
