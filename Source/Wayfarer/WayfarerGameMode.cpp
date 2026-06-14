// Copyright (c) Wayfarer. Co-op game mode implementation.

#include "WayfarerGameMode.h"
#include "WayfarerCharacter.h"
#include "UObject/ConstructorHelpers.h"

AWayfarerGameMode::AWayfarerGameMode()
{
	// Default to the C++ character. A Blueprint subclass (BP_WayfarerCharacter)
	// will normally override this via Project Settings once art/animation exists.
	DefaultPawnClass = AWayfarerCharacter::StaticClass();
}
