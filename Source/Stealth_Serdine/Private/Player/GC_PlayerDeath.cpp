// Fill out your copyright notice in the Description page of Project Settings.


#include "Player/GC_PlayerDeath.h"

#include "CPlayerCharacter.h"

bool UGC_PlayerDeath::OnActive_Implementation(AActor* MyTarget, const FGameplayCueParameters& Parameters) const
{
	PlayDeathMontage(MyTarget);
	return true;
}

bool UGC_PlayerDeath::OnExecute_Implementation(AActor* MyTarget, const FGameplayCueParameters& Parameters) const
{
	PlayDeathMontage(MyTarget);
	return true;
}

void UGC_PlayerDeath::PlayDeathMontage(AActor* Target) const
{
	ACPlayerCharacter* Character = Cast<ACPlayerCharacter>(Target);
	if (!Character || !DeathMontage)
	{
		return;
	}
	Character->GetMesh()->GetAnimClass();
	Character->PlayAnimMontage(DeathMontage);
}