#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "ZombieEnemy.generated.h"

UCLASS()
class ZOMBIESURVIVALFYP_API AZombieEnemy : public ACharacter
{
	GENERATED_BODY()

public:
	//Sets default values for this character's properties
	AZombieEnemy();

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
	
public:	
	//Called every frame, unused
	virtual void Tick(float DeltaTime) override;

	//Called to bind functionality to input, unused
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

};
