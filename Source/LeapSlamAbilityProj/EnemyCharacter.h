// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "AbilitySystemInterface.h"
#include "EnemyCharacter.generated.h"

UCLASS()
class LEAPSLAMABILITYPROJ_API AEnemyCharacter : public ACharacter, public IAbilitySystemInterface
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	AEnemyCharacter();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Ability Component")
	class UPlayerAbilitySystemComponent* AbilityComponent;

	UPROPERTY(EditDefaultsOnly, Category = "Abilities|Attributes")
	TSubclassOf<class UGameplayEffect> DefaultAttributesEffect;

	UPROPERTY()
	class UPlayerAttributes* Attributes;
private:
	void InitializeAttributes();

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	

};
