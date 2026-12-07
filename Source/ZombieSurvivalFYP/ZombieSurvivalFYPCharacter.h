// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "Logging/LogMacros.h"
#include "ZombieSurvivalFYPCharacter.generated.h"

class UInputComponent;
class USkeletalMeshComponent;
class UCameraComponent;
class UInputAction;
class AWeaponBase;
struct FInputActionValue;

DECLARE_LOG_CATEGORY_EXTERN(LogTemplateCharacter, Log, All);

/**
 *  The player character attributes
 */
UCLASS(abstract)
class AZombieSurvivalFYPCharacter : public ACharacter
{
	GENERATED_BODY()

	/** Pawn mesh: first person view (arms; seen only by self) */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Components", meta = (AllowPrivateAccess = "true"))
	USkeletalMeshComponent* FirstPersonMesh;

	/** First person camera */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Components", meta = (AllowPrivateAccess = "true"))
	UCameraComponent* FirstPersonCameraComponent;

protected:
	
	// Initialises gameplay attributes when the character spawns.
	virtual void BeginPlay() override;

	// Updates continuous player gameplay systems.
	virtual void Tick(float DeltaTime) override;

	/** Jump Input Action */
	UPROPERTY(EditAnywhere, Category ="Input")
	UInputAction* JumpAction;

	/** Move Input Action */
	UPROPERTY(EditAnywhere, Category ="Input")
	UInputAction* MoveAction;

	/** Look Input Action */
	UPROPERTY(EditAnywhere, Category ="Input")
	class UInputAction* LookAction;

	/** Mouse Look Input Action */
	UPROPERTY(EditAnywhere, Category ="Input")
	class UInputAction* MouseLookAction;
	
	//Input action used to start and stop sprinting
	UPROPERTY(EditAnywhere, Category = "Input")
	UInputAction* SprintAction;
	
	// Input action used to fire the equipped weapon.
	UPROPERTY(EditAnywhere, Category = "Input")
	UInputAction* WeaponFireAction;

	// Input action used to reload the equipped weapon.
	UPROPERTY(EditAnywhere, Category = "Input")
	UInputAction* WeaponReloadAction;
	
	//Default movement speed in centimetres per second
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Movement|Sprinting")
	float WalkSpeed = 400.0f;

	//Increased movement speed while sprinting
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Movement|Sprinting")
	float SprintSpeed = 650.0f;

	//Tracks whether the player is currently sprinting
	UPROPERTY(BlueprintReadOnly, Category = "Movement|Sprinting")
	bool bIsSprinting = false;

	//Initiates sprinting by increasing movement speed
	void StartSprinting();

	//Stops sprinting and restores normal movement speed
	void StopSprinting();
	
	// Maximum stamina available to the player.
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Movement|Stamina")
	float MaxStamina = 100.0f;

	// Current stamina remaining.
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Movement|Stamina")
	float CurrentStamina = 100.0f;

	// Amount of stamina consumed per second while sprinting.
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Movement|Stamina")
	float StaminaDrainRate = 20.0f;

	// Amount of stamina recovered per second.
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Movement|Stamina")
	float StaminaRegenRate = 15.0f;

	// Delay before stamina begins regenerating.
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Movement|Stamina")
	float StaminaRegenDelay = 1.5f;

	// Minimum stamina required to recover from exhaustion.
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Movement|Stamina")
	float StaminaRecoveryThreshold = 20.0f;

	// Tracks whether the player has exhausted their stamina.
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Movement|Stamina")
	bool bIsExhausted = false;

	// Tracks elapsed time since stamina was last consumed.
	float TimeSinceStaminaDrain = 0.0f;

	// Updates stamina consumption and regeneration.
	void UpdateStamina(float DeltaTime);

	// Weapon automatically given to the player upon spawning.
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Weapons")
	TSubclassOf<AWeaponBase> DefaultWeaponClass;

	// Reference to the player's currently equipped weapon.
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Weapons")
	AWeaponBase* EquippedWeapon = nullptr;

	// Socket used to attach weapons to the first-person mesh.
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Weapons")
	FName WeaponSocketName = FName("HandGrip_R");

	// Spawns and equips the player's default weapon.
	void EquipDefaultWeapon();

	// Cleans up the equipped weapon when the character is removed.
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
	
	// Requests the currently equipped weapon to fire.
	void FireWeapon();
	
	// Requests the currently equipped weapon to reload.
	void ReloadWeapon();
	
public:
	AZombieSurvivalFYPCharacter();
	
	// Returns the player's currently equipped weapon.
	UFUNCTION(BlueprintPure, Category = "Weapons")
	AWeaponBase* GetEquippedWeapon() const;
	
	// Returns the player's current stamina.
	UFUNCTION(BlueprintPure, Category = "Stamina")
	float GetCurrentStamina() const;

	// Returns the player's maximum stamina.
	UFUNCTION(BlueprintPure, Category = "Stamina")
	float GetMaxStamina() const;

	// Returns stamina as a percentage between 0 and 1 for HUD render.
	UFUNCTION(BlueprintPure, Category = "Stamina")
	float GetStaminaPercent() const;

	// Returns whether the player is currently exhausted.
	UFUNCTION(BlueprintPure, Category = "Stamina")
	bool IsExhausted() const;
	
protected:

	/** Called from Input Actions for movement input */
	void MoveInput(const FInputActionValue& Value);

	/** Called from Input Actions for looking input */
	void LookInput(const FInputActionValue& Value);

	/** Handles aim inputs from either controls or UI interfaces */
	UFUNCTION(BlueprintCallable, Category="Input")
	virtual void DoAim(float Yaw, float Pitch);

	/** Handles move inputs from either controls or UI interfaces */
	UFUNCTION(BlueprintCallable, Category="Input")
	virtual void DoMove(float Right, float Forward);

	/** Handles jump start inputs from either controls or UI interfaces */
	UFUNCTION(BlueprintCallable, Category="Input")
	virtual void DoJumpStart();

	/** Handles jump end inputs from either controls or UI interfaces */
	UFUNCTION(BlueprintCallable, Category="Input")
	virtual void DoJumpEnd();

protected:

	/** Set up input action bindings */
	virtual void SetupPlayerInputComponent(UInputComponent* InputComponent) override;
	

public:

	/** Returns the first person mesh **/
	USkeletalMeshComponent* GetFirstPersonMesh() const { return FirstPersonMesh; }

	/** Returns first person camera component **/
	UCameraComponent* GetFirstPersonCameraComponent() const { return FirstPersonCameraComponent; }

};

