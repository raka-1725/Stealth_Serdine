// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "CHideableArea.generated.h"

class UBoxComponent;

UCLASS()
class STEALTH_SERDINE_API ACHideableArea : public AActor
{
	GENERATED_BODY()

public:
	ACHideableArea();
	
	
	static bool IsAnyAIAwareOf(const UWorld* World, AActor* Player);

protected:
	virtual void BeginPlay() override;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Hide")
	TObjectPtr<UBoxComponent> HideBox;

	UFUNCTION()
	void OnBeginOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
		UPrimitiveComponent* OtherComp, int32 OtherBodyIndex,
		bool bFromSweep, const FHitResult& SweepResult);

	UFUNCTION()
	void OnEndOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
		UPrimitiveComponent* OtherComp, int32 OtherBodyIndex);

private:
	// true = seen, false = cannot
	void SetPlayerSeen(AActor* Player, bool bCanBeSeen);
	bool bPlayerHidden = false; 
};