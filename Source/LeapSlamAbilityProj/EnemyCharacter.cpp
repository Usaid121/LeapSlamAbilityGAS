// Fill out your copyright notice in the Description page of Project Settings.


#include "EnemyCharacter.h"
#include "Abilities/PlayerAbilitySystemComponent.h"
#include "Abilities/PlayerAttributes.h"
// Sets default values
AEnemyCharacter::AEnemyCharacter()
{
 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	AbilityComponent = CreateDefaultSubobject<UPlayerAbilitySystemComponent>(TEXT("AbilitySystemComponent"));
	Attributes = CreateDefaultSubobject<UPlayerAttributes>(TEXT("Attributes"));
}

// Called when the game starts or when spawned
void AEnemyCharacter::BeginPlay()
{
	Super::BeginPlay();
	InitializeAttributes();
}
void AEnemyCharacter::InitializeAttributes()
{
	if (!AbilityComponent) return;

	if (HasAuthority() && DefaultAttributesEffect)
	{
		FGameplayEffectContextHandle Context = AbilityComponent->MakeEffectContext();
		Context.AddSourceObject(this);

		FGameplayEffectSpecHandle SpecHandle =
			AbilityComponent->MakeOutgoingSpec(DefaultAttributesEffect, 1.f, Context);

		if (SpecHandle.IsValid())
		{
			AbilityComponent->ApplyGameplayEffectSpecToSelf(*SpecHandle.Data.Get());
		}
	}
}

UAbilitySystemComponent* AEnemyCharacter::GetAbilitySystemComponent() const
{
	return AbilityComponent;
}

// Called every frame
void AEnemyCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

