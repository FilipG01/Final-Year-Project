#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "RoundManager.generated.h"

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

protected:

	// Called when the game starts.
	virtual void BeginPlay() override;

	// Stores the current state of the round-based gameplay loop.
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Round|State")
	ERoundState CurrentRoundState = ERoundState::Initialising;
};