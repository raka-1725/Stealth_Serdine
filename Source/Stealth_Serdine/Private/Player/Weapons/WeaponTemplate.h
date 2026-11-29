// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "WeaponTemplate.generated.h"


enum class ECAbilityInputID : uint8;

UCLASS()
class AWeaponTemplate : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AWeaponTemplate();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;
	
private:
	
	UPROPERTY(EditDefaultsOnly, Category = "Mesh")
	TObjectPtr<UStaticMeshComponent> ItemMesh;
	
public:
	UPROPERTY(EditDefaultsOnly, Category = "Sound")
	class USoundBase* AttackSound;
	UPROPERTY(EditDefaultsOnly, Category = "Sound")
	class USoundBase* GunEmptySound;
	UPROPERTY(EditDefaultsOnly, Category = "Sound")
	TArray<USoundBase*> EnvironmentalSound;
	
	UPROPERTY(EditDefaultsOnly, Category = "ItemData")
	TObjectPtr<class UCAnimInstance> AnimationBlueprint;
	UPROPERTY(EditDefaultsOnly, Category = "ItemData")
	TMap<ECAbilityInputID,TSubclassOf<class UGameplayAbility>> GrantedGameplayAbilities;
	
	UPROPERTY(EditDefaultsOnly, Category = "ItemData")
	TArray<struct FGameplayAbilitySpecHandle> GrantedAbilitiesHandle;
	
	UFUNCTION()
	void OnEquipped(AActor* OwnerActor);
	
	UFUNCTION()
	void OnUnEquipped(AActor* OwnerActor);

};
