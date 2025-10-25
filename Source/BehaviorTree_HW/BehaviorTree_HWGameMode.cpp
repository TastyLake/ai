// Copyright Epic Games, Inc. All Rights Reserved.

#include "BehaviorTree_HWGameMode.h"
#include "BehaviorTree_HWCharacter.h"
#include "UObject/ConstructorHelpers.h"

ABehaviorTree_HWGameMode::ABehaviorTree_HWGameMode()
{
	// set default pawn class to our Blueprinted character
	static ConstructorHelpers::FClassFinder<APawn> PlayerPawnBPClass(TEXT("/Game/ThirdPerson/Blueprints/BP_ThirdPersonCharacter"));
	if (PlayerPawnBPClass.Class != NULL)
	{
		DefaultPawnClass = PlayerPawnBPClass.Class;
	}
}
