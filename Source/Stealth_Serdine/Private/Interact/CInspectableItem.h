// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Interact/CInteractableBase.h"
#include "InputActionValue.h"
#include "CInspectableItem.generated.h"

class USceneComponent;
class USceneCaptureComponent2D;
class UInputMappingContext;
class UInputAction;
class ACPlayerController;
class UCInspectWidget;

UCLASS()
class ACInspectableItem : public ACInteractableBase
{
	GENERATED_BODY()

public:
	ACInspectableItem();
	bool IsInspecting() const { return bIsInspecting; }
	void RotateInspect(const FVector2D& LookDelta);
	void ZoomInspect(float Axis);

protected:
	virtual void BeginPlay() override;
	virtual void PressedInteract_Implementation(ACCharacter* Character, ACPlayerController* PlayerController) override;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Inspection")
	TObjectPtr<USceneComponent> InspectPivot;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Inspection")
	TObjectPtr<USceneCaptureComponent2D> SceneCaptureComp;
	
	// Rotation & Zoom
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Inspection")
	float RotationSpeed = 0.4f;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Inspection")
	float ZoomSpeed = 0.2f;

	UFUNCTION(BlueprintCallable, Category = "Inspection")
	void SetInspectRotation(const FRotator& NewRotation);
	
	UFUNCTION(BlueprintCallable, Category = "Inspection")
	void SetInspectScale(const FVector& NewScale);
	
	void UpdateInspectPivotToCenter();

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Inspection|Info")
	FText ItemName;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Inspection|Info", meta = (MultiLine = true))
	FText ItemDescription;

	UPROPERTY(EditDefaultsOnly, Category = "Inspection|UI")
	TSubclassOf<UCInspectWidget> InspectWidgetClass;
	
private:
	void BeginInspect(ACPlayerController* PlayerController);
	void EndInspect();
	void ApplyInspectView();
	
	UPROPERTY()
	TObjectPtr<ACPlayerController> ActivePlayerController;

	FRotator InspectRotation = FRotator::ZeroRotator;
	float InspectDistance = 100.f;
	float MinInspectDistance = 30.f;
	float MaxInspectDistance = 300.f;

	bool bIsInspecting = false;
	bool bInspectInputBound = false;
	
	UPROPERTY()
	TObjectPtr<UCInspectWidget> InspectWidget;
};
