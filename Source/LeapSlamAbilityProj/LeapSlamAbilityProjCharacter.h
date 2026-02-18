// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "AbilitySystemInterface.h"
#include "LeapSlamAbilityProjCharacter.generated.h"


UENUM(BlueprintType)
enum class EAbilityInputID : uint8
{
	None        UMETA(DisplayName = "None"),
	Confirm     UMETA(DisplayName = "Confirm"),
	Cancel      UMETA(DisplayName = "Cancel"),
	LeapSlam    UMETA(DisplayName = "LeapSlam")
};
class UPlayerAbilitySystemComponent;
struct FInputActionValue;
UCLASS(Blueprintable)
class ALeapSlamAbilityProjCharacter : public ACharacter, public IAbilitySystemInterface
{
	GENERATED_BODY()

public:
	ALeapSlamAbilityProjCharacter();

	virtual void BeginPlay() override;
	
	// Called every frame.
	virtual void Tick(float DeltaSeconds) override;

	/** Returns TopDownCameraComponent subobject **/
	FORCEINLINE class UCameraComponent* GetTopDownCameraComponent() const { return TopDownCameraComponent; }
	/** Returns CameraBoom subobject **/
	FORCEINLINE class USpringArmComponent* GetCameraBoom() const { return CameraBoom; }

	virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override;

	virtual void SetupPlayerInputComponent(UInputComponent* InputComp) override;

	void InputTriggered();

	void HandleMovement(const FInputActionValue& Value);

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	class UInputMappingContext* DefaultMappingContext;

private:
	/** Top down camera */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Camera, meta = (AllowPrivateAccess = "true"))
	class UCameraComponent* TopDownCameraComponent;

	/** Camera boom positioning the camera above the character */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Camera, meta = (AllowPrivateAccess = "true"))
	class USpringArmComponent* CameraBoom;

	void GiveAbilities();
	void InitializeAttributes();
protected:

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	class UInputAction* LeapSlamAbilityAction;

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	class UInputAction* MovementAction;

	/** Ability system Component   */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly,Category ="Ability Component")
	class UPlayerAbilitySystemComponent* AbilityComponent;

	UPROPERTY()
	class UPlayerAttributes* Attributes;

	UPROPERTY(EditDefaultsOnly,BlueprintReadOnly,Category = "Abilities")
	TArray<TSubclassOf<class UGameplayAbility>> Abilities;

	UPROPERTY(EditDefaultsOnly, Category = "Abilities|Attributes")
	TSubclassOf<class UGameplayEffect> DefaultAttributesEffect;
	
};

