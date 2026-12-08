#include "RoundManager.h"
#include "ZombieEnemy.h"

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
}

void ARoundManager::RegisterEnemy(AZombieEnemy* Enemy)
{
	// Only register enemies during an active round.
	if (CurrentRoundState != ERoundState::RoundActive)
	{
		return;
	}

	// Prevent invalid, dead or already registered enemies from being added to the collection.
	if (!IsValid(Enemy) || Enemy->IsDead() ||
		RegisteredEnemies.Contains(Enemy))
	{
		return;
	}
	
	RegisteredEnemies.Add(Enemy);

	// Subscribe to the enemy's death event.
	Enemy->OnZombieDeath.AddUniqueDynamic(
		this,
		&ARoundManager::OnEnemyKilled
	);
}

void ARoundManager::OnEnemyKilled(AZombieEnemy* DeadZombie)
{
	// Only process kills during an active round.
	if (CurrentRoundState != ERoundState::RoundActive)
	{
		return;
	}

	// Ensure the zombie belongs to the current round.
	if (!RegisteredEnemies.Contains(DeadZombie))
	{
		return;
	}
	
	RegisteredEnemies.Remove(DeadZombie);
	
	EnemiesKilled++;
}