

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystemInterface.h"
#include "AIController.h"
#include "Perception/AIPerceptionComponent.h"
#include "GameplayTagContainer.h"
#include "CAIController.generated.h"

UCLASS()
class ACAIController : public AAIController, public IAbilitySystemInterface
{
	GENERATED_BODY()
public:
	ACAIController();
	
	virtual void OnPossess(APawn* NewPawn) override;
	virtual void BeginPlay() override;

private:
	UPROPERTY(VisibleDefaultsOnly, Category = "Perception")
	class UAIPerceptionComponent* AIPerceptionComponent;
	
	UPROPERTY(VisibleDefaultsOnly, Category = "Perception")
	class UAISenseConfig_Sight* SightConfig;
	
	UPROPERTY(VisibleDefaultsOnly, Category = "Perception")
	class UAISenseConfig_Hearing* HearingConfig;
	
	UPROPERTY(VisibleDefaultsOnly, Category = "Perception | Settings")
	float SightRadius = 1000.0f;
	
	UPROPERTY(VisibleDefaultsOnly, Category = "Perception | Settings")
	float LoseSightRadius = 1200.0f;
	
	UPROPERTY(VisibleDefaultsOnly, Category = "Perception | Settings")
	float SightAge = 5.0f;
	
	UPROPERTY(VisibleDefaultsOnly, Category = "Perception | Settings")
	float VisionAngle = 180.0f;
	
	UPROPERTY(VisibleDefaultsOnly, Category = "Perception | Settings")
	float HearingRange = 800.0f;
	
	
	//damage sense for combat
	//Touch for colliding with other actor
	//Team for sharing target
	
	UPROPERTY(EditDefaultsOnly, Category = "Behavior")
	class UStateTreeAIComponent* StateTreeComponent;
	
	UPROPERTY(EditDefaultsOnly, Category = "Behavior")
	AActor* TargetActor = nullptr;
	
	UPROPERTY(EditDefaultsOnly, Category = "Behavior")
	FVector LastSeenLocation = FVector::ZeroVector;
	
	UPROPERTY(VisibleAnywhere, meta = (AllowPrivateAccess="true"))
	AActor* CurrentTarget;
	
	
	
	
	UFUNCTION()
	void TargetPerceptionUpdated(AActor* Actor, FAIStimulus Stimulus);
	
	UFUNCTION()
	void TargetForgotten(AActor* ForgottenActor);
	
	const UObject* GetCurrentTarget() const;
	
	void SetCurrentTarget(AActor* NewTarget);
	
	AActor* GetNextPerceivedActor() const;
	
	void ForgetActorIfDead(AActor* ActorToForget);
	
	
	void EnableAllSenses();
	
	//ASC
public:
	virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override;
protected:
	UPROPERTY()
	TObjectPtr<UAbilitySystemComponent> AbilitySystemComponent;
	
};
