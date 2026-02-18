// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AttributeSet.h"
#include "AbilitySystemComponent.h"
#include "PlayerAttributes.generated.h"


#define ATTRIBUTE_ACCESSORS(ClassName,PropertyName) \
		GAMEPLAYATTRIBUTE_PROPERTY_GETTER(ClassName,PropertyName) \
		GAMEPLAYATTRIBUTE_VALUE_GETTER(PropertyName)\
		GAMEPLAYATTRIBUTE_VALUE_SETTER(PropertyName)\
		GAMEPLAYATTRIBUTE_VALUE_INITTER(PropertyName)
		
/**
 * 
 */
UCLASS()
class LEAPSLAMABILITYPROJ_API UPlayerAttributes : public UAttributeSet
{
	GENERATED_BODY()

public:

	virtual void GetLifetimeReplicatedProps(TArray< FLifetimeProperty >& OutLifetimeProps) const override;

	UPROPERTY(EditAnywhere,BlueprintReadOnly,Category="Health")
	FGameplayAttributeData Health;
	ATTRIBUTE_ACCESSORS(UPlayerAttributes, Health);

	UPROPERTY(BlueprintReadOnly, Category = "Health")
	FGameplayAttributeData MaxHealth;
	ATTRIBUTE_ACCESSORS(UPlayerAttributes, MaxHealth)

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Mana")
	FGameplayAttributeData Mana;
	ATTRIBUTE_ACCESSORS(UPlayerAttributes, Mana);

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Attack")
	FGameplayAttributeData AttackSpeed;
	ATTRIBUTE_ACCESSORS(UPlayerAttributes, AttackSpeed);

	UPROPERTY(BlueprintReadOnly, Category = "Damage")
	FGameplayAttributeData Damage;
	ATTRIBUTE_ACCESSORS(UPlayerAttributes, Damage);


	virtual void PostGameplayEffectExecute(const FGameplayEffectModCallbackData& Data) override;

};
