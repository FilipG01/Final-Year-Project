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

