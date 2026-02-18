// Copyright Epic Games, Inc. All Rights Reserved.

#include "LeapSlamAbilityProjGameMode.h"
#include "LeapSlamAbilityProjPlayerController.h"
#include "LeapSlamAbilityProjCharacter.h"
#include "UObject/ConstructorHelpers.h"

ALeapSlamAbilityProjGameMode::ALeapSlamAbilityProjGameMode()
{
	// use our custom PlayerController class
	PlayerControllerClass = ALeapSlamAbilityProjPlayerController::StaticClass();

	// set default pawn class to our Blueprinted character
	static ConstructorHelpers::FClassFinder<APawn> PlayerPawnBPClass(TEXT("/Game/TopDown/Blueprints/BP_TopDownCharacter"));
	if (PlayerPawnBPClass.Class != nullptr)
	{
		DefaultPawnClass = PlayerPawnBPClass.Class;
	}

	// set default controller to our Blueprinted controller
	static ConstructorHelpers::FClassFinder<APlayerController> PlayerControllerBPClass(TEXT("/Game/TopDown/Blueprints/BP_TopDownPlayerController"));
	if(PlayerControllerBPClass.Class != NULL)
	{
		PlayerControllerClass = PlayerControllerBPClass.Class;
	}
}