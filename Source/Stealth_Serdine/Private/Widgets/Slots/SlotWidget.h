// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameplayAbilitySpec.h"
#include "AbilitySystem/CAbilityInputID.h"
#include "Blueprint/UserWidget.h"
#include "Styling/SlateColor.h"
#include "Blueprint/IUserObjectListEntry.h"
#include "SlotWidget.generated.h"

USTRUCT(BlueprintType)
struct FAbilityWidgetData : public FTableRowBase
{
	GENERATED_BODY()
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TSubclassOf<class UGameplayAbility> AbilityClass;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FName AbilityName;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FGameplayTag WeaponTag;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	ECAbilityInputID InputID;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TSoftObjectPtr<UTexture2D> Icon;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FText Description;
};
/**
 * 
 */
UCLASS()
class USlotWidget : public UUserWidget, public IUserObjectListEntry
{
	GENERATED_BODY()
public:
	virtual void NativeConstruct() override;
	
	virtual void NativeOnListItemObjectSet(UObject* ListItemObject) override;
	void ConfigureWithWidgetData(const FAbilityWidgetData* Data);
	
private:
	UPROPERTY(EditDefaultsOnly, Category = "Widget")
	FName IconTextureParamName = "Icon";
	
	UPROPERTY(meta=(BindWidget))
	class UImage* Icon;
	
	UPROPERTY()
	const class UGameplayAbility* CachedAbilityCDO;
	
	
	TWeakObjectPtr<UAbilitySystemComponent> CachedASC;
	
	FGameplayTag  CachedWeaponTag;
	
	bool bAbilityRunning = false;
	
	const FAbilityWidgetData* SlotWidgetData = nullptr;
		
public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Weapon")
	FSlateColor WeaponSelectedColor;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Weapon")
	FSlateColor WeaponSlotNormalColor;
	
	void ApplyActiveVisuals(bool bActive);
	
	FGameplayTag GetWeaponTag() const;
};
