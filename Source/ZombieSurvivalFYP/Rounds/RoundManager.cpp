#include "RoundManager.h"

// Sets the default properties of the round manager.
ARoundManager::ARoundManager()
{
	// Round management does not require continuous per-frame updates.
	PrimaryActorTick.bCanEverTick = false;
}

// Called when the game starts.
void ARoundManager::BeginPlay()
{
	Super::BeginPlay();

	// Initialise the round manager's gameplay state.
	CurrentRoundState = ERoundState::Initialising;
	
}