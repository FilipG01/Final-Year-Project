// Copyright Epic Games, Inc. All Rights Reserved.

#include "ZombieSurvivalFYPCharacter.h"
#include "Animation/AnimInstance.h"
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "EnhancedInputComponent.h"
#include "InputActionValue.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "ZombieSurvivalFYP.h"
#include "Weapons/WeaponBase.h"
#include "Engine/World.h"

AZombieSurvivalFYPCharacter::AZombieSurvivalFYPCharacter()
{
	// Set size for collision capsule
	GetCapsuleComponent()->InitCapsuleSize(55.f, 96.0f);
	
	// Create the first person mesh that will be viewed only by this character's owner
	FirstPersonMesh = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("First Person Mesh"));

	FirstPersonMesh->SetupAttachment(GetMesh());
	FirstPersonMesh->SetOnlyOwnerSee(true);
	FirstPersonMesh->FirstPersonPrimitiveType = EFirstPersonPrimitiveType::FirstPerson;
	FirstPersonMesh->SetCollisionProfileName(FName("NoCollision"));

	// Create the Camera Component	
	FirstPersonCameraComponent = CreateDefaultSubobject<UCameraComponent>(TEXT("First Person Camera"));
	FirstPersonCameraComponent->SetupAttachment(FirstPersonMesh, FName("head"));
	FirstPersonCameraComponent->SetRelativeLocationAndRotation(FVector(-2.8f, 5.89f, 0.0f), FRotator(0.0f, 90.0f, -90.0f));
	FirstPersonCameraComponent->bUsePawnControlRotation = true;
	FirstPersonCameraComponent->bEnableFirstPersonFieldOfView = true;
	FirstPersonCameraComponent->bEnableFirstPersonScale = true;
	FirstPersonCameraComponent->FirstPersonFieldOfView = 70.0f;
	FirstPersonCameraComponent->FirstPersonScale = 0.6f;

	// configure the character comps
	GetMesh()->SetOwnerNoSee(true);
	GetMesh()->FirstPersonPrimitiveType = EFirstPersonPrimitiveType::WorldSpaceRepresentation;

	GetCapsuleComponent()->SetCapsuleSize(34.0f, 96.0f);

	// Configure character movement
	GetCharacterMovement()->BrakingDecelerationFalling = 1500.0f;
	GetCharacterMovement()->AirControl = 0.5f;
	
	//Initialise the player's default walking speed
	GetCharacterMovement()->MaxWalkSpeed = WalkSpeed;
	
	// Enable per-frame character updates.
	PrimaryActorTick.bCanEverTick = true;
}

void AZombieSurvivalFYPCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{	
	// Set up action bindings
	if (UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(PlayerInputComponent))
	{
		// Jumping
		EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Started, this, &AZombieSurvivalFYPCharacter::DoJumpStart);
		EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Completed, this, &AZombieSurvivalFYPCharacter::DoJumpEnd);

		// Sprinting
		if (SprintAction)
		{
			//Begin sprinting when the sprint key is pressed
			EnhancedInputComponent->BindAction(SprintAction, ETriggerEvent::Started, this, &AZombieSurvivalFYPCharacter::StartSprinting);

			//Stop sprinting when the sprint key is released
			EnhancedInputComponent->BindAction(SprintAction, ETriggerEvent::Completed, this, &AZombieSurvivalFYPCharacter::StopSprinting);

			//Stop sprinting if the input action is cancelled
			EnhancedInputComponent->BindAction(SprintAction, ETriggerEvent::Canceled, this, &AZombieSurvivalFYPCharacter::StopSprinting);
		}
		
		// Moving
		EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Triggered, this, &AZombieSurvivalFYPCharacter::MoveInput);

		// Looking/Aiming
		EnhancedInputComponent->BindAction(LookAction, ETriggerEvent::Triggered, this, &AZombieSurvivalFYPCharacter::LookInput);
		EnhancedInputComponent->BindAction(MouseLookAction, ETriggerEvent::Triggered, this, &AZombieSurvivalFYPCharacter::LookInput);
		
		// Firing
		if (WeaponFireAction)
		{
			EnhancedInputComponent->BindAction(WeaponFireAction,ETriggerEvent::Started,this,&AZombieSurvivalFYPCharacter::FireWeapon
			);
		}

		// Reloading
		if (WeaponReloadAction)
		{
			EnhancedInputComponent->BindAction(WeaponReloadAction,ETriggerEvent::Started,this,&AZombieSurvivalFYPCharacter::ReloadWeapon
			);
		}
	}
	else
		{
			UE_LOG(LogZombieSurvivalFYP, Error, TEXT("'%s' Failed to find an Enhanced Input Component! This template is built to use the Enhanced Input system. If you intend to use the legacy system, then you will need to update this C++ file."), *GetNameSafe(this));
		}
}


void AZombieSurvivalFYPCharacter::MoveInput(const FInputActionValue& Value)
{
	// get the Vector2D move axis
	FVector2D MovementVector = Value.Get<FVector2D>();

	// pass the axis values to the move input
	DoMove(MovementVector.X, MovementVector.Y);

}

void AZombieSurvivalFYPCharacter::LookInput(const FInputActionValue& Value)
{
	// get the Vector2D look axis
	FVector2D LookAxisVector = Value.Get<FVector2D>();

	// pass the axis values to the aim input
	DoAim(LookAxisVector.X, LookAxisVector.Y);

}

AWeaponBase* AZombieSurvivalFYPCharacter::GetEquippedWeapon() const
{
	return EquippedWeapon;
}

void AZombieSurvivalFYPCharacter::DoAim(float Yaw, float Pitch)
{
	if (GetController())
	{
		// pass the rotation inputs
		AddControllerYawInput(Yaw);
		AddControllerPitchInput(Pitch);
	}
}

void AZombieSurvivalFYPCharacter::DoMove(float Right, float Forward)
{
	if (GetController())
	{
		// pass the move inputs
		AddMovementInput(GetActorRightVector(), Right);
		AddMovementInput(GetActorForwardVector(), Forward);
	}
}

void AZombieSurvivalFYPCharacter::DoJumpStart()
{
	// pass Jump to the character
	Jump();
}

void AZombieSurvivalFYPCharacter::DoJumpEnd()
{
	// pass StopJumping to the character
	StopJumping();
}

//Increases player movement speed and activates the sprinting state
void AZombieSurvivalFYPCharacter::StartSprinting()
{
	// Prevent sprinting when the player is exhausted or has no stamina remaining.
	if (bIsExhausted || CurrentStamina <= 0.0f)
	{
		return;
	}

	bIsSprinting = true;

	GetCharacterMovement()->MaxWalkSpeed = SprintSpeed;
}

//Restores normal walking speed and deactivates the sprinting state
void AZombieSurvivalFYPCharacter::StopSprinting()
{
	bIsSprinting = false;

	GetCharacterMovement()->MaxWalkSpeed = WalkSpeed;
}

void AZombieSurvivalFYPCharacter::BeginPlay()
{
	Super::BeginPlay();

	// Initialise stamina using the configured maximum.
	CurrentStamina = MaxStamina;

	// Apply the configured walking speed.
	GetCharacterMovement()->MaxWalkSpeed = WalkSpeed;
	
	// Give the player their default starting weapon.
	EquipDefaultWeapon();
}

void AZombieSurvivalFYPCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	// Update the player's stamina every frame.
	UpdateStamina(DeltaTime);
}

void AZombieSurvivalFYPCharacter::UpdateStamina(float DeltaTime)
{
	// Determine whether the player is moving horizontally.
	const bool bIsMoving = GetVelocity().SizeSquared2D() > 1.0f;

	// Consume stamina while sprinting and moving.
	if (bIsSprinting && bIsMoving)
	{
		CurrentStamina -= StaminaDrainRate * DeltaTime;

		// Prevent stamina from falling below zero.
		CurrentStamina = FMath::Clamp(
			CurrentStamina, 0.0f, MaxStamina
		);

		// Reset the regeneration delay.
		TimeSinceStaminaDrain = 0.0f;

		// Force the player to stop sprinting when exhausted.
		if (CurrentStamina <= 0.0f)
		{
			bIsExhausted = true;

			StopSprinting();
		}
	}
	else
	{
		// Track the time since stamina was last consumed.
		TimeSinceStaminaDrain += DeltaTime;

		// Regenerate stamina after the configured delay.
		if (TimeSinceStaminaDrain >= StaminaRegenDelay)
		{
			CurrentStamina += StaminaRegenRate * DeltaTime;

			// Prevent stamina from exceeding its maximum.
			CurrentStamina = FMath::Clamp(
				CurrentStamina, 0.0f, MaxStamina
			);
		}

		// Remove exhaustion once sufficient stamina has recovered.
		if (bIsExhausted &&
			CurrentStamina >= StaminaRecoveryThreshold)
		{
			bIsExhausted = false;
		}
	}
}
	
void AZombieSurvivalFYPCharacter::EquipDefaultWeapon()
{
	// Prevent spawning another weapon if one is already equipped.
	if (IsValid(EquippedWeapon))
	{
		return;
	}

	// Ensure a default weapon class has been assigned.
	if (!DefaultWeaponClass)
	{
		UE_LOG(LogTemp, Warning, TEXT("No default weapon assigned."));
		return;
	}

	// Configure the weapon's ownership and spawning behavioir.
	FActorSpawnParameters SpawnParameters;

	SpawnParameters.Owner = this;
	SpawnParameters.Instigator = this;
	SpawnParameters.SpawnCollisionHandlingOverride =
		ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

	// Spawn an instance of the configured default weapon.
	AWeaponBase* SpawnedWeapon = GetWorld()->SpawnActor<AWeaponBase>(
		DefaultWeaponClass,
		GetActorLocation(),
		GetActorRotation(),
		SpawnParameters
	);

	// Ensure the weapon was successfully spawned.
	if (!IsValid(SpawnedWeapon))
	{
		UE_LOG(LogTemp, Warning, TEXT("Failed to spawn default weapon."));
		return;
	}

	// Attach the weapon to the player's first-person mesh.
	if (SpawnedWeapon->EquipWeapon(
		this,
		GetFirstPersonMesh(),
		WeaponSocketName))
	{
		EquippedWeapon = SpawnedWeapon;

		UE_LOG(
			LogTemp,
			Log,
			TEXT("Equipped weapon: %s"),
			*EquippedWeapon->GetWeaponName().ToString()
		);
	}
	else
	{
		// Remove the weapon if it could not be equipped.
		SpawnedWeapon->Destroy();

		UE_LOG(LogTemp, Warning, TEXT("Failed to equip default weapon."));
	}
}

void AZombieSurvivalFYPCharacter::FireWeapon()
{
	// Ensure the player has a valid equipped weapon.
	if (!IsValid(EquippedWeapon))
	{
		return;
	}

	// Retrieve the player's first-person camera.
	UCameraComponent* Camera = GetFirstPersonCameraComponent();

	if (!IsValid(Camera))
	{
		return;
	}

	// Retrieve the player's current viewing position and direction.
	const FVector TraceStart = Camera->GetComponentLocation();

	const FVector TraceDirection = Camera->GetForwardVector();

	// Request the equipped weapon to fire.
	EquippedWeapon->Fire(TraceStart, TraceDirection);
}

void AZombieSurvivalFYPCharacter::ReloadWeapon()
{
	// Ensure the player has a valid equipped weapon.
	if (!IsValid(EquippedWeapon))
	{
		return;
	}

	// Request the equipped weapon to reload.
	EquippedWeapon->Reload();
}

	// Removes the equipped weapon when the player character
	// is destroyed or removed from the game.
	void AZombieSurvivalFYPCharacter::EndPlay(
		const EEndPlayReason::Type EndPlayReason)
	{
		if (IsValid(EquippedWeapon))
		{
			EquippedWeapon->Destroy();
			EquippedWeapon = nullptr;
		}

		Super::EndPlay(EndPlayReason);
	}

float AZombieSurvivalFYPCharacter::GetCurrentStamina() const
{
	return CurrentStamina;
}

float AZombieSurvivalFYPCharacter::GetMaxStamina() const
{
	return MaxStamina;
}

float AZombieSurvivalFYPCharacter::GetStaminaPercent() const
{
	// Prevent division by zero.
	if (MaxStamina <= 0.0f)
	{
		return 0.0f;
	}

	// Convert stamina into a value between 0 and 1.
	return FMath::Clamp(
		CurrentStamina / MaxStamina,
		0.0f,
		1.0f
	);
}

bool AZombieSurvivalFYPCharacter::IsExhausted() const
{
	return bIsExhausted;
}