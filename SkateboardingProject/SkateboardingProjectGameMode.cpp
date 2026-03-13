// Copyright Epic Games, Inc. All Rights Reserved.

#include "SkateboardingProjectGameMode.h"
#include "SkateboardingProjectCharacter.h"
#include "UObject/ConstructorHelpers.h"

ASkateboardingProjectGameMode::ASkateboardingProjectGameMode()
{
	// set default pawn class to our Blueprinted character
	static ConstructorHelpers::FClassFinder<APawn> PlayerPawnBPClass(TEXT("/Game/ThirdPerson/Blueprints/BP_ThirdPersonCharacter"));
	if (PlayerPawnBPClass.Class != NULL)
	{
		DefaultPawnClass = PlayerPawnBPClass.Class;
	}
}
