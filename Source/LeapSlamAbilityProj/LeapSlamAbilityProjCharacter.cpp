// Copyright Epic Games, Inc. All Rights Reserved.

#include "LeapSlamAbilityProjCharacter.h"
#include "UObject/ConstructorHelpers.h"
#include "Camera/CameraComponent.h"
#include "Components/DecalComponent.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/PlayerController.h"
#include "GameFramework/SpringArmComponent.h"
#include "Materials/Material.h"
#include "Engine/World.h"
#include "Abilities/PlayerAbilitySystemComponent.h"
#include "Abilities/PlayerAttributes.h"
#include "EnhancedInputComponent.h"
#include "InputActionValue.h"
#include "EnhancedInputSubsystems.h"

ALeapSlamAbilityProjCharacter::ALeapSlamAbilityProjCharacter()
{
	// Set size for player capsule
	GetCapsuleComponent()->InitCapsuleSize(42.f, 96.0f);

	// Don't rotate character to camera direction
	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = false;
	bUseControllerRotationRoll = false;

	// Configure character movement
	GetCharacterMovement()->bOrientRotationToMovement = true; // Rotate character to moving direction
	GetCharacterMovement()->RotationRate = FRotator(0.f, 640.f, 0.f);
	GetCharacterMovement()->bConstrainToPlane = true;
	GetCharacterMovement()->bSnapToPlaneAtStart = true;

	// Create a camera boom...
	CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
	CameraBoom->SetupAttachment(RootComponent);
	CameraBoom->SetUsingAbsoluteRotation(true); // Don't want arm to rotate when character does
	CameraBoom->TargetArmLength = 800.f;
	CameraBoom->SetRelativeRotation(FRotator(-60.f, 0.f, 0.f));
	CameraBoom->bDoCollisionTest = false; // Don't want to pull camera in when it collides with level

	// Create a camera...
	TopDownCameraComponent = CreateDefaultSubobject<UCameraComponent>(TEXT("TopDownCamera"));
	TopDownCameraComponent->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);
	TopDownCameraComponent->bUsePawnControlRotation = false; // Camera does not rotate relative to arm

	// Activate ticking in order to update the cursor every frame.
	PrimaryActorTick.bCanEverTick = true;
	PrimaryActorTick.bStartWithTickEnabled = true;

	AbilityComponent = CreateDefaultSubobject<UPlayerAbilitySystemComponent>(TEXT("AbilitySystemComponent"));
	Attributes = CreateDefaultSubobject<UPlayerAttributes>(TEXT("Attributes"));
}

void ALeapSlamAbilityProjCharacter::BeginPlay()
{
	Super::BeginPlay();
	AbilityComponent->InitAbilityActorInfo(this, this);
	if (HasAuthority()) {
		GiveAbilities();
		InitializeAttributes();
	}
}
void ALeapSlamAbilityProjCharacter::GiveAbilities()
{
	if (!AbilityComponent) return;

	for (auto& Ability : Abilities) {
		if (Ability)
		{
			AbilityComponent->GiveAbility(
				FGameplayAbilitySpec(
					Ability.Get(),
					1,
					static_cast<int32>(EAbilityInputID::Confirm)
				)
			);
		}
	}
}
void ALeapSlamAbilityProjCharacter::InitializeAttributes()
{
	if (DefaultAttributesEffect)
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
void ALeapSlamAbilityProjCharacter::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
}

UAbilitySystemComponent* ALeapSlamAbilityProjCharacter::GetAbilitySystemComponent() const
{
	return AbilityComponent;
}

void ALeapSlamAbilityProjCharacter::SetupPlayerInputComponent(UInputComponent* InputComp)
{

	// Add Input Mapping Context
	if (auto PlayerController = Cast<APlayerController>(GetController())) {
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PlayerController->GetLocalPlayer()))
		{
			Subsystem->AddMappingContext(DefaultMappingContext, 0);
		}
	}

	// Set up action bindings
	if (UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(InputComp))
	{
		if (AbilityComponent)
		{
			AbilityComponent->BindAbilityActivationToInputComponent(InputComp, FGameplayAbilityInputBinds
			(
				"Confirm",
				"Cancel",
				"EAbilityInputID",
				static_cast<int32>(EAbilityInputID::Confirm),
				static_cast<int32>(EAbilityInputID::Cancel)
			)
			);
		}
		EnhancedInputComponent->BindAction(
			LeapSlamAbilityAction,
			ETriggerEvent::Started,
			this,
			&ALeapSlamAbilityProjCharacter::InputTriggered
		);
		EnhancedInputComponent->BindAction(
			MovementAction,
			ETriggerEvent::Triggered,
			this,
			&ALeapSlamAbilityProjCharacter::HandleMovement
		);
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("'%s' Failed to find an Enhanced Input Component! This template is built to use the Enhanced Input system. If you intend to use the legacy system, then you will need to update this C++ file."), *GetNameSafe(this));
	}
}
void ALeapSlamAbilityProjCharacter::InputTriggered()
{
	if (AbilityComponent)
	{
		AbilityComponent->AbilityLocalInputPressed(
			static_cast<int32>(EAbilityInputID::Confirm)
		);
	}
}
void ALeapSlamAbilityProjCharacter::HandleMovement(const FInputActionValue& Value)
{
	FVector2D MovementVector = Value.Get<FVector2D>();

	if (Controller != nullptr)
	{
		FRotator ControlRotation = Controller->GetControlRotation();
		FRotator YawRotation(0, ControlRotation.Yaw, 0);

		FVector ForwardDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);
		FVector RightDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);

		AddMovementInput(ForwardDirection, MovementVector.Y);
		AddMovementInput(RightDirection, MovementVector.X);
	}
}

