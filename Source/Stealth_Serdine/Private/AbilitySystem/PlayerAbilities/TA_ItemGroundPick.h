// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Abilities/GameplayAbilityTargetActor.h"
#include "GenericTeamAgentInterface.h"
#include "TA_ItemGroundPick.generated.h"


struct FPredictProjectilePathResult;
/**
 * 
 */
UCLASS()
class ATA_ItemGroundPick : public AGameplayAbilityTargetActor
{
	GENERATED_BODY()
public:
	ATA_ItemGroundPick();
	virtual void ConfirmTargetingAndContinue() override;
	void SetTargetAreaRadius(float NewTargetAreaRadius);
	void SetTargetTraceRange(float NewTargetTraceRange) {TargetTraceRange = NewTargetTraceRange; };
	void SetShouldDrawDebug(bool bNewShouldDrawDebug) { bShouldDrawDebug = bNewShouldDrawDebug; };
	void AddTargetTeamAttitude(ETeamAttitude::Type NewTeamAttitude) {TargetTeamAttitutes.Add(NewTeamAttitude); };
	void SetThrowImpulseSpeed(float NewImpulseSpeed){ThrowImpulseSpeed = NewImpulseSpeed; };
	
	UFUNCTION()
	struct FPredictProjectilePathParams GetPredictProjectilePathParams() const;
	UFUNCTION()
	FPredictProjectilePathResult GetPredictProjectilePathResults() const;
	
protected:
	virtual void Tick(float DeltaSeconds) override;
	
private:
	
	UPROPERTY(VisibleAnywhere, Category="Visual")
	class UDecalComponent* DecalComponent;
	
	FVector GetTargetPoint() const;
	
	UPROPERTY(EditDefaultsOnly, Category="Targeting")
	float TargetTraceRange = 2000.0f;
	
	UPROPERTY(EditDefaultsOnly, Category="Targeting")
	float TargetAreaRadius = 200.0f;
	
	UPROPERTY(EditDefaultsOnly, Category="Debug")
	bool bShouldDrawDebug = true;
	
	UPROPERTY(EditDefaultsOnly, Category="Targeting")
	TSet<TEnumAsByte<ETeamAttitude::Type>> TargetTeamAttitutes;
	
	UPROPERTY(EditDefaultsOnly, Category="Throwing")
	float ThrowImpulseSpeed = 1000.0f;
	
};
