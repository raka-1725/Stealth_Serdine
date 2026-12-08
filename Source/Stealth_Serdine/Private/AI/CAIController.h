

#pragma once

#include "CoreMinimal.h"

#include "AIController.h"
#include "Perception/AIPerceptionComponent.h"
#include "Perception/AIPerceptionTypes.h" 
#include "Perception/AISenseConfig_Sight.h"
#include "Perception/AISenseConfig_Team.h"
#include "Perception/AISense_Team.h"

#include "GenericTeamAgentInterface.h"

#include "GameplayTagContainer.h"
#include "Abilities/GameplayAbility.h"
#include "CAIController.generated.h"

UCLASS()
class ACAIController : public AAIController
{
	GENERATED_BODY()
public:
	ACAIController();
	
	virtual void OnPossess(APawn* NewPawn) override;
	virtual void BeginPlay() override;

private:
	
	UPROPERTY(VisibleDefaultsOnly, Category = "Perception")
	class UAISenseConfig_Sight* SightConfig;
	
	UPROPERTY(VisibleDefaultsOnly, Category = "Perception")
	class UAISenseConfig_Hearing* HearingConfig;
	
	UPROPERTY(VisibleDefaultsOnly, Category = "Perception")
	class UAISenseConfig_Team* TeamConfig;
	
	UPROPERTY(VisibleDefaultsOnly, Category = "Perception | Settings")
	float SightRadius = 1000.0f;
	
	UPROPERTY(VisibleDefaultsOnly, Category = "Perception | Settings")
	float AbsoluteSightRadius = 200.0f;
	
	UPROPERTY(VisibleDefaultsOnly, Category = "Perception | Settings")
	float LoseSightRadius = 1200.0f;
	
	UPROPERTY(VisibleDefaultsOnly, Category = "Perception | Settings")
	float SightAge = 5.0f;
	
	UPROPERTY(VisibleDefaultsOnly, Category = "Perception | Settings")
	float VisionAngle = 60.0f;
	
	UPROPERTY(VisibleDefaultsOnly, Category = "Perception | Settings")
	float HearingRange = 800.0f;
	
	UPROPERTY(VisibleAnywhere, Category = "Perception | Settings")
	float EventRange = 2000.0f;
	
	UPROPERTY(EditDefaultsOnly, Category = "Team")
	uint8 TeamID = 1;
	
	//damage sense for combat
	//Touch for colliding with other actor
	//Team for sharing target
	

	UPROPERTY(EditDefaultsOnly, Category = "StateTree")
	class UStateTreeAIComponent* StateTreeComponent;
	
public:	
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Behavior")
	AActor* TargetActor = nullptr;
	
	UPROPERTY(EditDefaultsOnly, Category = "Behavior")
	FVector LastSeenLocation = FVector::ZeroVector;
	
	UPROPERTY(EditAnywhere, Category="Behavior")
	bool bHasSharedTarget = false;

	UPROPERTY(EditAnywhere, Category="Behavior")
	bool bCanSeeTarget = false;
	
	UPROPERTY(EditAnywhere, Category="Behavior")
	float LastSightingTime = 0.0f;
	
	UPROPERTY(EditDefaultsOnly, Category="Perception | TAG")
	FGameplayTagContainer IgnoreTargetTags;
	
	bool IsActorIgnored(AActor* ActorToIgnore) const;
	
	AActor* GetCurrentTarget() const;
	void BroadcastTargetToTeam(AActor* Target);
	void ReceiveTeamInformation(AActor* Actor,const FAIStimulus& Stimulus);
	
	void ClearCurrentTarget();
	
	bool IsTargetCurrentlySeen() const;
	
private:
	UFUNCTION()
	void TargetPerceptionUpdated(AActor* Actor, FAIStimulus Stimulus);
	
	UFUNCTION()
	void TargetForgotten(AActor* ForgottenActor);
	
	void SetCurrentTarget(AActor* NewTarget);
	
	AActor* GetNextPerceivedActor() const;
	
	void ForgetActorIfDead(AActor* ActorToForget);
	
	void ClearAndDisableAllSenses();
	void EnableAllSenses();
	
	//tags
	void PawnDeadTagUpdated(const FGameplayTag Tag, int32 NewCount);
	void PawnStunTagUpdated(const FGameplayTag Tag, int32 NewCount);
	
	bool HasGameplayTag(AActor* ActorToCheck, FGameplayTag Tag);
	bool IsValidTarget(AActor* ActorToCheck);
public:
	//Stun
	UPROPERTY(EditDefaultsOnly, Category = "Stun")
	TSubclassOf<UGameplayAbility> StunAbilityClass;
	
	UFUNCTION(BlueprintCallable, Category = "Stun")
	bool ActivateStun();
	
	//Attack
	UPROPERTY(EditDefaultsOnly, Category = "Attack")
	TSubclassOf<UGameplayAbility> AttackAbilityClass;
	
	UFUNCTION(BlueprintCallable, Category = "Attack")
	bool ActivateAttack();
};
