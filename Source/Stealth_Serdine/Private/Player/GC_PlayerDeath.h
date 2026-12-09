// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameplayCueNotify_Static.h"
#include "GC_PlayerDeath.generated.h"

/**
 * 
 */
UCLASS()
class UGC_PlayerDeath : public UGameplayCueNotify_Static
{
	GENERATED_BODY()
	
public:
	virtual bool OnActive_Implementation(AActor* MyTarget, const FGameplayCueParameters& Parameters) const override;
	
	virtual bool OnExecute_Implementation(AActor* MyTarget, const FGameplayCueParameters& Parameters) const override;
	
private:
	UPROPERTY(EditDefaultsOnly, Category="Animaiton")
	class UAnimMontage* DeathMontage;

	void PlayDeathMontage(AActor* Target) const;
};
