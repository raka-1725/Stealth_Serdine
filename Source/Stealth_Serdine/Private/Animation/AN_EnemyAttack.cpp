// Fill out your copyright notice in the Description page of Project Settings.


#include "Animation/AN_EnemyAttack.h"

#include "AbilitySystemBlueprintLibrary.h"
#include "AbilitySystemComponent.h"
#include "AbilitySystem/EnemyAbilities/GA_Attack.h"

void UAN_EnemyAttack::Notify(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation,
                             const FAnimNotifyEventReference& EventReference)
{
	Super::Notify(MeshComp, Animation, EventReference);
	
	UAbilitySystemComponent* ASC = UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(MeshComp->GetOwner());
	if (!ASC) return;

	for (const FGameplayAbilitySpec& Spec : ASC->GetActivatableAbilities())
	{
		UE_LOG(LogTemp, Warning, TEXT("AN_EnemyAttack: spec %s active=%d instance=%s"),
		  *GetNameSafe(Spec.Ability), Spec.IsActive(), *GetNameSafe(Spec.GetPrimaryInstance()));
		
		if (!Spec.IsActive()) continue;
		
		if (UGA_Attack* Attack = Cast<UGA_Attack>(Spec.GetPrimaryInstance()))
		{
			UE_LOG(LogTemp, Warning, TEXT("DO Damage"))
			Attack->DoDamage(FGameplayEventData());
			return;
		}
	}
}

