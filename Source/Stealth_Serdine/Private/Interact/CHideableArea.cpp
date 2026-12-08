// Fill out your copyright notice in the Description page of Project Settings.


#include "CHideableArea.h"

#include "AIController.h"
#include "EngineUtils.h"
#include "Components/BoxComponent.h"
#include "GameFramework/Character.h"
#include "Perception/AIPerceptionSystem.h"
#include "Perception/AIPerceptionComponent.h"
#include "Perception/AISense_Sight.h"

ACHideableArea::ACHideableArea()
{
    PrimaryActorTick.bCanEverTick = false;
    
    HideBox = CreateDefaultSubobject<UBoxComponent>(TEXT("HideBox"));
    SetRootComponent(HideBox);
    HideBox->SetBoxExtent(FVector(200.f, 200.f, 100.f));
    HideBox->SetCollisionProfileName(TEXT("OverlapAllDynamic"));
    HideBox->SetGenerateOverlapEvents(true);
}

bool ACHideableArea::IsAnyAIAwareOf(const UWorld* World, AActor* Player)
{
    if (!World || !Player)
    {
        return false;
    }

    for (TActorIterator<AAIController> It(World); It; ++It)
    {
        const UAIPerceptionComponent* Perception = It->GetAIPerceptionComponent();
        if (!Perception)
        {
            continue;
        }

        TArray<AActor*> KnownActors;
        Perception->GetKnownPerceivedActors(UAISense_Sight::StaticClass(), KnownActors);

        if (KnownActors.Contains(Player))
        {
            return true;
        }
    }

    return false;
}

void ACHideableArea::BeginPlay()
{
    Super::BeginPlay();

    HideBox->OnComponentBeginOverlap.AddDynamic(this, &ACHideableArea::OnBeginOverlap);
    HideBox->OnComponentEndOverlap.AddDynamic(this, &ACHideableArea::OnEndOverlap);
}


void ACHideableArea::OnBeginOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
    UPrimitiveComponent* OtherComp, int32 OtherBodyIndex,
    bool bFromSweep, const FHitResult& SweepResult)
{
    ACharacter* Player = Cast<ACharacter>(OtherActor);
    if (!Player || !Player->IsPlayerControlled())
    {
        return;
    }

    UE_LOG(LogTemp, Warning, TEXT("HideArea: player entered. Already hidden=%d, AI aware=%d"), bPlayerHidden, IsAnyAIAwareOf(GetWorld(), Player));

    if (bPlayerHidden || IsAnyAIAwareOf(GetWorld(), Player))
    {
        return;
    }

    SetPlayerSeen(Player, false);
    bPlayerHidden = true;
    UE_LOG(LogTemp, Warning, TEXT("Hidden"));
}

void ACHideableArea::OnEndOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
    UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
    ACharacter* Player = Cast<ACharacter>(OtherActor);
    if (!Player || !Player->IsPlayerControlled())
    {
        return;
    }
    
    if (bPlayerHidden)
    {
        SetPlayerSeen(Player, true);
        bPlayerHidden = false;
    }
}


void ACHideableArea::SetPlayerSeen(AActor* Player, bool bCanBeSeen)
{
    UAIPerceptionSystem* PerceptionSystem = UAIPerceptionSystem::GetCurrent(GetWorld());
    if (!PerceptionSystem || !Player)
    {
        return;
    }

    if (bCanBeSeen)
    {
        UAIPerceptionSystem::RegisterPerceptionStimuliSource(this, UAISense_Sight::StaticClass(), Player);
    }
    else
    {
        PerceptionSystem->UnregisterSource(*Player, UAISense_Sight::StaticClass());
    }
}
