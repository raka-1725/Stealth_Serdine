

#pragma once

#include "CoreMinimal.h"
#include "AIController.h"
#include "Perception/AIPerceptionComponent.h"
#include "GameplayTagContainer.h"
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
	class UAIPerceptionComponent* AIPerceptionComponent;
	
	UPROPERTY(VisibleDefaultsOnly, Category = "Perception")
	class UAISenseConfig_Sight* SightConfig;
	
	UPROPERTY(VisibleDefaultsOnly, Category = "Perception")
	class UAISenseConfig_Hearing* HearingConfig;
	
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
	void TargetForgotten(AActor* ForgottenActor);
	
	const UObject* GetCurrentTarget() const;
	
	void SetCurrentTarget(AActor* NewTarget);
	
	AActor* GetNextPerceivedActor() const;
	
	void ForgetActorIfDead(AActor* ActorToForget);
	
	
	void EnableAllSenses();
	
};
