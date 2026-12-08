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

	// Temporary output to verify successful initialisation.
	UE_LOG(
		LogTemp,
		Log,
		TEXT("Round Manager initialised.")
	);

	// Begin the first round.
	StartRound();
}

void ARoundManager::StartRound()
{
	// Prevent a new round from starting while one is already active or after the gameplay session has ended.
	if (CurrentRoundState == ERoundState::RoundActive ||
		CurrentRoundState == ERoundState::GameOver)
	{
		return;
	}

	// Advance the current round number.
	CurrentRound++;

	// Reset the number of defeated enemies.
	EnemiesKilled = 0;

	// Set the number of enemies required to complete the round.
	TotalEnemiesForRound = FMath::Max(1, StartingZombieCount);

	// Mark the round as active.
	CurrentRoundState = ERoundState::RoundActive;

	// Temporary output for round initialisation testing.
	UE_LOG(
		LogTemp,
		Log,
		TEXT("Round %d started. Zombies required: %d"),
		CurrentRound,
		TotalEnemiesForRound
	);
}