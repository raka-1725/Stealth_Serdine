// Fill out your copyright notice in the Description page of Project Settings.


#include "AbilitySystem/PlayerAbilities/TA_ItemGroundPick.h"

#include "AbilitySystemBlueprintLibrary.h"
#include "GameplayCueSet.h"
#include "Abilities/GameplayAbility.h"
#include "Animation/AnimInstanceProxy.h"
#include "Components/DecalComponent.h"
#include "Engine/OverlapResult.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/GameplayStaticsTypes.h"
#include "Player/CPlayerCharacter.h"
#include "Stealth_Serdine/Stealth_Serdine.h"

ATA_ItemGroundPick::ATA_ItemGroundPick()
{
	PrimaryActorTick.bCanEverTick = true;
	SetRootComponent(CreateDefaultSubobject<USceneComponent>("RootComp"));
	DecalComponent = CreateDefaultSubobject<UDecalComponent>("DecalComponent");
	DecalComponent->SetupAttachment(GetRootComponent());
	
}

void ATA_ItemGroundPick::ConfirmTargetingAndContinue()
{
	TArray<FOverlapResult> OverlapResults;
	FCollisionObjectQueryParams ObjectQueryParams;
	ObjectQueryParams.AddObjectTypesToQuery(ECC_Pawn);
	GetWorld()->OverlapMultiByObjectType(OverlapResults, GetActorLocation(), FQuat::Identity, ObjectQueryParams, FCollisionShape::MakeSphere(TargetAreaRadius));
	
	TSet<AActor*> TargetActors;
	IGenericTeamAgentInterface* OwnerAgentInterface = nullptr;
	if (OwningAbility)
	{
		OwnerAgentInterface = Cast<IGenericTeamAgentInterface>(OwningAbility->GetAvatarActorFromActorInfo());
	}
	
	for (const FOverlapResult& OverlapResult : OverlapResults)
	{
		if (OwnerAgentInterface)
		{
			ETeamAttitude::Type OtherTeamAttitude = OwnerAgentInterface->GetTeamAttitudeTowards(*OverlapResult.GetActor());
			if (!TargetTeamAttitutes.Contains(OtherTeamAttitude))
			{
				continue;
			}
		}
		
		TargetActors.Add(OverlapResult.GetActor());
	}
	
	FGameplayAbilityTargetDataHandle TargetData =  UAbilitySystemBlueprintLibrary::AbilityTargetDataFromActorArray(TargetActors.Array(), false);
	
	FGameplayAbilityTargetData_SingleTargetHit* HitLoc = new FGameplayAbilityTargetData_SingleTargetHit;
	HitLoc->HitResult.ImpactPoint = GetActorLocation();
	HitLoc->HitResult.ImpactNormal = FVector::UpVector;
	
	TargetData.Add(HitLoc);
	TargetDataReadyDelegate.Broadcast(TargetData);
}

void ATA_ItemGroundPick::SetTargetAreaRadius(float NewTargetAreaRadius)
{
	TargetAreaRadius = NewTargetAreaRadius;
	DecalComponent->DecalSize = FVector{TargetAreaRadius};
}

void ATA_ItemGroundPick::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	
	AActor* AbilityOwner = OwningAbility->GetAvatarActorFromActorInfo();
	ACPlayerCharacter* Player = Cast<ACPlayerCharacter>(AbilityOwner);
	FPredictProjectilePathParams PredictProjectilePathParams;
	PredictProjectilePathParams.ActorsToIgnore.Add(AbilityOwner);
	FVector StartPosition = FVector(AbilityOwner->GetActorLocation().X, AbilityOwner->GetActorLocation().Y, AbilityOwner->GetActorLocation().Z + 50.0f);
	PredictProjectilePathParams.StartLocation = StartPosition;
	PredictProjectilePathParams.LaunchVelocity = Player->GetLookFwdDirection() * ThrowImpulseSpeed;
	PredictProjectilePathParams.bTraceWithCollision = true;
	PredictProjectilePathParams.DrawDebugType = EDrawDebugTrace::ForOneFrame;
	FPredictProjectilePathResult PredictProjectilePathResult;
	UGameplayStatics::PredictProjectilePath(this, PredictProjectilePathParams, PredictProjectilePathResult);
	
	if (PrimaryPC && PrimaryPC->IsLocalPlayerController())
	{
		SetActorLocation(PredictProjectilePathResult.HitResult.ImpactPoint);
		//SetActorLocation(GetTargetPoint());
	}
}

FVector ATA_ItemGroundPick::GetTargetPoint() const
{
	if (!PrimaryPC || !PrimaryPC->IsLocalPlayerController()){return GetActorLocation();}
	
	FVector ViewLocation;
	FRotator ViewRotation;
	
	PrimaryPC->GetPlayerViewPoint(ViewLocation, ViewRotation);
	
	FVector TraceEnd = ViewLocation + ViewRotation.Vector() * TargetTraceRange;
	FHitResult TraceResult;
	if (!GetWorld()->LineTraceSingleByChannel(TraceResult, ViewLocation, TraceEnd, ECC_TARGET))
	{
		GetWorld()->LineTraceSingleByChannel(TraceResult, TraceEnd, TraceEnd + FVector::DownVector * TNumericLimits<float>::Max(), ECC_TARGET);
	}
	
	if (!TraceResult.bBlockingHit)
	{
		return GetActorLocation();
	}
	
	if (bShouldDrawDebug)
	{
		DrawDebugSphere(GetWorld(), TraceResult.ImpactPoint, TargetAreaRadius, 32, FColor::Blue);
	}
	return TraceResult.ImpactPoint;
	
}