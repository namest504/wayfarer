// Copyright (c) Wayfarer. Co-op game mode (server-authoritative).

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "WayfarerGameMode.generated.h"

/**
 * GameMode exists ONLY on the server/host (never on remote clients) — it is the
 * authority for spawning players and session rules. Replicated, shared world
 * state belongs in AWayfarerGameState (added in Phase 2); per-player state in
 * AWayfarerPlayerState.
 */
UCLASS()
class WAYFARER_API AWayfarerGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	AWayfarerGameMode();
};
