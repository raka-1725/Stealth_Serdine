// Fill out your copyright notice in the Description page of Project Settings.


#include "Player/Weapons/WeaponTemplate.h"

#include "AbilitySystemComponent.h"
#include "Animation/CAnimInstance.h"
#include "Player/CPlayerCharacter.h"

// Sets default values
AWeaponTemplate::AWeaponTemplate()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	ItemMesh = CreateDefaultSubobject<UStaticMeshComponent>("ItemMesh");
	ItemMesh->SetupAttachment(RootComponent);

}

// Called when the game starts or when spawned
void AWeaponTemplate::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void AWeaponTemplate::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void AWeaponTemplate::OnEquipped(AActor* OwnerActor)
{
	ACPlayerCharacter* PlayerCharacter = Cast<ACPlayerCharacter>(OwnerActor);
	if (PlayerCharacter)
	{
		UAbilitySystemComponent* OwnerASC = PlayerCharacter->GetAbilitySystemComponent();
		for (const TPair<ECAbilityInputID, TSubclassOf<UGameplayAbility>>& GivenAbilityPair :GrantedGameplayAbilities)
		{
			GrantedAbilitiesHandle.Add(OwnerASC->GiveAbility(FGameplayAbilitySpec(GivenAbilityPair.Value, 1, (int32)GivenAbilityPair.Key)));
		}
		
		if (AnimationBlueprint)
		{
			PlayerCharacter->GetMesh()->GetAnimInstance()->LinkAnimClassLayers(AnimationBlueprint);
			//PlayerCharacter->GetFirstPersonMesh()->GetAnimInstance()->LinkAnimClassLayers(AnimationBlueprint);
		}
		
		PlayerCharacter->ApplyTagEffect(TagEffect.GetDefaultObject(), EffectTag);
	}
}

void AWeaponTemplate::OnUnEquipped(AActor* OwnerActor)
{
	UE_LOG(LogTemp, Warning, TEXT("Unequipping Item"));
	ACPlayerCharacter* PlayerCharacter = Cast<ACPlayerCharacter>(OwnerActor);
	if (PlayerCharacter)
	{
		if (AnimationBlueprint)
		{
			PlayerCharacter->GetMesh()->GetAnimInstance()->UnlinkAnimClassLayers(AnimationBlueprint);
			//PlayerCharacter->GetFirstPersonMesh()->GetAnimInstance()->UnlinkAnimClassLayers(AnimationBlueprint);
		}
		UAbilitySystemComponent* OwnerASC = PlayerCharacter->GetAbilitySystemComponent();
		for (FGameplayAbilitySpecHandle Handle : GrantedAbilitiesHandle)
		{
			OwnerASC->ClearAbility(Handle);
		}
		GrantedAbilitiesHandle.Empty();
		
		PlayerCharacter->RemoveTagEffects();
	}
}

