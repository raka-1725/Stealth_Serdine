// Fill out your copyright notice in the Description page of Project Settings.


#include "Animation/AN_Stun.h"

#include "AbilitySystemBlueprintLibrary.h"
#include "AbilitySystemComponent.h"
#include "AbilitySystem/EnemyAbilities/GA_Stun.h"

void UAN_Stun::Notify(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, const FAnimNotifyEventReference& EventReference)
{
	Super::Notify(MeshComp, Animation, EventReference);

	if (!MeshComp || !MeshComp->GetOwner()) return;

	UAbilitySystemComponent* ASC = UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(MeshComp->GetOwner());
	if (!ASC) return;

	for (const FGameplayAbilitySpec& Spec : ASC->GetActivatableAbilities())
	{
		if (!Spec.IsActive()) continue;

		if (UGA_Stun* Stun = Cast<UGA_Stun>(Spec.GetPrimaryInstance()))
		{
			if (Phase == EStunNotifyPhase::LoopStarted)
			{
				Stun->NotifyLoopStarted();
			}
			else
			{
				Stun->NotifyFinished();
			}
			
			return;
		}
	}
}

FString UAN_Stun::GetNotifyName_Implementation() const
{
	return Phase == EStunNotifyPhase::LoopStarted ? TEXT("Stun: Loop Started") : TEXT("Stun: Finished");
}