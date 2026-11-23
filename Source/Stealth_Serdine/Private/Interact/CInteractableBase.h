// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "IInteractInterface.h"
#include "GameFramework/Actor.h"
#include "CInteractableBase.generated.h"

class ACCharacter;
class USphereComponent;
class UWidgetComponent;
class UCInteractWidget;

UCLASS()
class ACInteractableBase : public AActor, public IIInteractInterface
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ACInteractableBase();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Interactable")
	TObjectPtr<USceneComponent> SceneComponent;
	
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Interactable")
	TObjectPtr<USphereComponent> CollisionSphere;
	
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Interactable")
	TObjectPtr<UStaticMeshComponent> Mesh;
	
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Interactable")
	TObjectPtr<UWidgetComponent> SpatialWidget;
	

	virtual void PressedInteract_Implementation(ACCharacter* Character, ACPlayerController* PlayerController) override;
	
	virtual void StartInteract_Implementation(ACCharacter* Character, ACPlayerController* PlayerController) override;

	virtual  void EndInteract_Implementation(ACCharacter* Character, ACPlayerController* PlayerController) override;
	
	UFUNCTION()
	void OnInteractBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);
	UFUNCTION()
	void OnInteractEndOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex);
	
public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;
	
private:
	UPROPERTY(EditDefaultsOnly, Category = "Interact|UI")
	TObjectPtr<UCInteractWidget> InteractUI;

};
