#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "Engine/DamageEvents.h"
#include "ZombieEnemy.generated.h"

class AZombieEnemy;

// Notifies other gameplay systems when a zombie is killed.
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnZombieDeath, AZombieEnemy*, 
	DeadZombie
);

UCLASS()
class ZOMBIESURVIVALFYP_API AZombieEnemy : public ACharacter
{
	GENERATED_BODY()

public:
	//Sets default values for this character's properties
	AZombieEnemy();

	// Receives damage through Unreal Engine's damage framework.
	virtual float TakeDamage(float DamageAmount, const FDamageEvent& DamageEvent, AController* EventInstigator, AActor* DamageCauser
	) override;
	
protected:
	//Called when the game starts or when spawned
	virtual void BeginPlay() override;
	
	//Speed of enemy
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Enemy|Movement")
	float MovementSpeed = 250.0f;
	
	//Distance at which enemy will begin following you
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Enemy|Movement")
	float AcceptanceRadius = 100.0f;
	
	//How often enemy pursuit logic is updated per instance
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Enemy|Behaviour")
	float BehaviourUpdateInterval = 0.25f;
	
	void FindPlayer();
	
	void ChasePlayer();
	
	UPROPERTY()
	//Target player position set null default till found
	APawn* TargetPlayer = nullptr;
	
	//Implemented updated timer for enemy pursuit behaviour
	FTimerHandle BehaviourTimerHandle;
	
	// Health

	// Maximum health available to the zombie.
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Enemy|Health", meta = (ClampMin = "1.0"))
	float MaxHealth = 100.0f;

	// Current health remaining.
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Enemy|Health")
	float CurrentHealth = 100.0f;

	// Death

	// Tracks whether the zombie has been defeated.
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Enemy|Death")
	bool bIsDead = false;

	// Duration before the defeated zombie is removed.
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Enemy|Death", meta = (ClampMin = "0.1")) 
	float DeathSequenceDuration = 1.0f;

	// Handles the gameplay consequences of enemy death.
	void Die();

	// Allows visual death behaviour to be defined in Blueprint.
	UFUNCTION(BlueprintImplementableEvent, Category = "Enemy|Death") void PlayDeathSequence();
	
public:	
	//Called every frame, unused
	virtual void Tick(float DeltaTime) override;

	//Called to bind functionality to input, unused
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

};
