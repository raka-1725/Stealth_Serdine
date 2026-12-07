// Fill out your copyright notice in the Description page of Project Settings.


#include "Widgets/GameplayWidget.h"
#include "AbilitySystemBlueprintLibrary.h"
#include "AbilitySystemComponent.h"
#include "AbilitySystem/CAttributeSet.h"
#include "AbilitySystem/CAbilitySystemComponent.h"
#include "Widgets/SlotListView.h"

void UGameplayWidget::NativeConstruct()
{
	Super::NativeConstruct();
	
	UCAbilitySystemComponent* AbilitySystemComponent = Cast<UCAbilitySystemComponent>(UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(GetOwningPlayerPawn()));
	OwnerAbilitySystemComponent = AbilitySystemComponent;
}

void UGameplayWidget::InitializedWithAbilities(const TMap<ECAbilityInputID, TSubclassOf<UGameplayAbility>>& Abilities)
{
	SlotListView->ConfigureAbilities(Abilities);
}
