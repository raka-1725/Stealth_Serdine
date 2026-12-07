// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "AbilitySystemInterface.h"
#include "GameplayTagContainer.h"
#include "GenericTeamAgentInterface.h"
#include "AbilitySystem/CAbilityInputID.h"
#include "CCharacter.generated.h"

class UGameplayAbility;

UCLASS()
class ACCharacter : public ACharacter, public IAbilitySystemInterface, public IGenericTeamAgentInterface
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	ACCharacter();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;
	
	const TMap<ECAbilityInputID, TSubclassOf<UGameplayAbility>>& GetInitialAbilities() const;
	
	
	//-----------------------------------------------------------//
	//                    Gameplay Ability                       //
	//-----------------------------------------------------------//

public:
	virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override;
private:
	void BindGASDelegates();
	
	void DeathTagUpdated(const FGameplayTag Tag, int32 Count);
	void AimTagUpdated(const FGameplayTag Tag, int32 Count);
	void StunTagUpdated(const FGameplayTag Tag, int32 Count);
	void CrouchTagUpdated(const FGameplayTag Tag, int32 Count);
	void SprintTagUpdated(FGameplayTag Tag, int32 Count);
	void CrawlTagUpdated(FGameplayTag Tag, int32 Count);
	
	void SetIsAiming(bool bIsAiming);
	virtual void OnAimStatChanged(bool bIsAiming);
	virtual void OnCrouchStateChanged(bool bIsCrouching);
	virtual void OnSprintStateChanged(bool bIsSprinting);
	virtual void OnCrawlStateChanged(bool bIsCrawling);
	
	bool bGASDelegateBound;
	
	UPROPERTY(VisibleAnywhere, Category = "Ability System", meta = (AllowPrivateAccess = "true"))
	class UCAbilitySystemComponent* AbilitySystemComponent;

	UPROPERTY()
	class UCAttributeSet* CAttributeSet;

	//--------------------------------------------------------//
	//                          Team                         //
	//-------------------------------------------------------//
public:
	virtual void SetGenericTeamId(const FGenericTeamId& NewTeamID) override;
	virtual FGenericTeamId GetGenericTeamId() const override;
private:
	UPROPERTY()
	FGenericTeamId TeamId;
};
