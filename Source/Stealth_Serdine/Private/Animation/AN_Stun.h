// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimNotifies/AnimNotify.h"
#include "AN_Stun.generated.h"
UENUM(BlueprintType)
enum class EStunNotifyPhase : uint8
{
	LoopStarted UMETA(DisplayName = "Loop Started"),
	Finished    UMETA(DisplayName = "Finished")
};

/**
 * 
 */
UCLASS()
class UAN_Stun : public UAnimNotify
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere, Category = "Stun")
	EStunNotifyPhase Phase = EStunNotifyPhase::LoopStarted;

	virtual void Notify(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, const FAnimNotifyEventReference& EventReference) override;
	
	virtual FString GetNotifyName_Implementation() const override;
};
