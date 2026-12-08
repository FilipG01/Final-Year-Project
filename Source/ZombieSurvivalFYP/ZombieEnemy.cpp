#include "ZombieEnemy.h"
#include "AIController.h"
#include "Kismet/GameplayStatics.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "TimerManager.h"

//Find players current location and store the reference
void AZombieEnemy::FindPlayer()
{
	TargetPlayer = UGameplayStatics::GetPlayerPawn(
		GetWorld(), 0
	);
}

void AZombieEnemy::ChasePlayer()
{
	// Prevent defeated zombies from pursuing the player.
	if (bIsDead)
	{
		return;
	}
	
	//Checks if player location reference is valid
	if (!IsValid(TargetPlayer))
	{
		FindPlayer();

		if (!IsValid(TargetPlayer))
		{
			//Exits function if valid location is not found
			return;
		}
	}
	
	//Casts an AIController to the controller currently possessing the enemy
	AAIController* AIController =
		Cast<AAIController>(GetController());

	if (AIController == nullptr)
	{
		return;
	}

	//Requests movement toward target player
	AIController->MoveToActor(
		TargetPlayer,
		AcceptanceRadius
	);
}

//Sets default values
AZombieEnemy::AZombieEnemy()
{
 	//Set this character to not call Tick() every frame. Custom behaviour is handled using timer instead.
	PrimaryActorTick.bCanEverTick = false;

}

//Called when the game starts or when spawned
void AZombieEnemy::BeginPlay()
{
	Super::BeginPlay();
	// Ensure the configured maximum health is valid.
	MaxHealth = FMath::Max(1.0f, MaxHealth);

	// Initialise the zombie with full health.
	CurrentHealth = MaxHealth;

	// Ensure the zombie begins in a living state.
	bIsDead = false;

	// Allow the zombie to receive damage.
	SetCanBeDamaged(true);
	
	//Set enemy maximum walking speed using speed config in .h
	GetCharacterMovement()->MaxWalkSpeed = MovementSpeed;

	//Identifies where the player is
	FindPlayer();

	//Initiates pursuit of the player
	ChasePlayer();

	//Create repeating timer to update enemy pursuit behaviour
	GetWorldTimerManager().SetTimer(
		BehaviourTimerHandle,
		this, //What is being updated
		&AZombieEnemy::ChasePlayer, //Function executed by timer
		BehaviourUpdateInterval, //Timer interval set in .h
		true //loop
	);
}

//Called every frame to updated inherited ACharacter function
void AZombieEnemy::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

//Called to bind functionality to input, currently unused
void AZombieEnemy::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

}

float AZombieEnemy::TakeDamage(
	float DamageAmount,
	const FDamageEvent& DamageEvent,
	AController* EventInstigator,
	AActor* DamageCauser)
{
	// Prevent dead zombies or invalid damage values from affecting the enemy's health.
	if (bIsDead || !CanBeDamaged() || DamageAmount <= 0.0f)
	{
		return 0.0f;
	}

	// Process damage through Unreal Engine's inherited damage handling functionality.
	const float ActualDamage = Super::TakeDamage(DamageAmount, DamageEvent, EventInstigator, DamageCauser
	);

	if (ActualDamage <= 0.0f)
	{
		return 0.0f;
	}

	// Store health before applying damage.
	const float PreviousHealth = CurrentHealth;

	// Reduce health without allowing it to fall below zero.
	CurrentHealth = FMath::Clamp(CurrentHealth - ActualDamage, 0.0f, MaxHealth
	);

	// Calculate how much health was actually removed.
	const float DamageReceived =
		PreviousHealth - CurrentHealth;

	// Trigger enemy death when health is depleted.
	if (CurrentHealth <= 0.0f)
	{
		Die();
	}

	return DamageReceived;
}

void AZombieEnemy::Die()
{
	// Prevent the zombie from being killed multiple times.
	if (bIsDead)
	{
		return;
	}

	// Update the enemy's gameplay state.
	bIsDead = true;
	CurrentHealth = 0.0f;

	// Prevent further damage from being applied.
	SetCanBeDamaged(false);

	// Stop the repeating enemy pursuit timer.
	GetWorldTimerManager().ClearTimer(BehaviourTimerHandle);

	// Cancel the current AI movement request.
	if (AAIController* AIController =
		Cast<AAIController>(GetController()))
	{
		AIController->StopMovement();
	}

	// Stop enemy movement.
	GetCharacterMovement()->StopMovementImmediately();
	GetCharacterMovement()->DisableMovement();

	// Remove enemy collision.
	SetActorEnableCollision(false);

	// Clear the reference to the player.
	TargetPlayer = nullptr;

	// Temporary output for death testing.
	UE_LOG(
		LogTemp,
		Log,
		TEXT("%s has been killed."),
		*GetName()
	);

	// Notify subscribed gameplay systems of the kill.
	OnZombieDeath.Broadcast(this);

	// Remove the defeated zombie from the game world.
	Destroy();
}

float AZombieEnemy::GetCurrentHealth() const
{
	return CurrentHealth;
}

float AZombieEnemy::GetMaxHealth() const
{
	return MaxHealth;
}

float AZombieEnemy::GetHealthPercent() const
{
	// Prevent division by zero.
	if (MaxHealth <= 0.0f)
	{
		return 0.0f;
	}

	// Convert health into a value between 0 and 1.
	return FMath::Clamp(
		CurrentHealth / MaxHealth,
		0.0f,
		1.0f
	);
}

bool AZombieEnemy::IsDead() const
{
	return bIsDead;
}