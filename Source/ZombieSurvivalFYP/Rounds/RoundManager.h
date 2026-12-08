#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "RoundManager.generated.h"

class AZombieEnemy;

// Defines the possible states of the round-based gameplay loop.
UENUM(BlueprintType)
enum class ERoundState : uint8
{
	Initialising UMETA(DisplayName = "Initialising"),
	RoundActive UMETA(DisplayName = "Round Active"),
	Intermission UMETA(DisplayName = "Intermission"),
	GameOver UMETA(DisplayName = "Game Over")
};

UCLASS()
class ZOMBIESURVIVALFYP_API ARoundManager : public AActor
{
	GENERATED_BODY()

public:

	// Sets the default properties of the round manager.
	ARoundManager();

	// Registers a zombie as belonging to the current round.
	UFUNCTION(BlueprintCallable, Category = "Round|Enemies")
	void RegisterEnemy(AZombieEnemy* Enemy);
	
protected:

	// Called when the game starts.
	virtual void BeginPlay() override;

	// Stores the current state of the round-based gameplay loop.
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Round|State")
	ERoundState CurrentRoundState = ERoundState::Initialising;
	
	// Round config

	// Number of zombies required to complete the first round.
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Round|Configuration", meta = (ClampMin = "1"))
	int32 StartingZombieCount = 6;

	// Round progression
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Round|Progression")
	int32 CurrentRound = 0;

	// Total number of zombies required to complete the current round.
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Round|Progression")
	int32 TotalEnemiesForRound = 0;

	// Number of zombies defeated during the current round.
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Round|Progression")
	int32 EnemiesKilled = 0;
	
	// Stores the living zombies registered with the round manager.
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Round|Enemies")
	TArray<AZombieEnemy*> RegisteredEnemies;
	
	UFUNCTION()
	void OnEnemyKilled(AZombieEnemy* DeadZombie);
	
	void StartRound();
};