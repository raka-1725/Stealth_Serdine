// Fill out your copyright notice in the Description page of Project Settings.


#include "Player/GC_PlayerDeath.h"

bool UGC_PlayerDeath::OnExecute_Implementation(AActor* MyTarget, const FGameplayCueParameters& Parameters) const
{
	USkeletalMeshComponent* TargetSkeletalMesh = MyTarget->GetComponentByClass<USkeletalMeshComponent>();
	UE_LOG(LogTemp, Warning, TEXT("Death Animation Init"));
	if (TargetSkeletalMesh)
	{
		UAnimInstance* TargetAnimInst = TargetSkeletalMesh->GetAnimInstance(); 
		if (TargetAnimInst)
		{
			TargetAnimInst->Montage_Play(DeathMontage);
			UE_LOG(LogTemp, Warning, TEXT("Death Animation Installed"));
		}
	}
	return true;
}
