/*
 * Declares and defines all default attributes for all weapon categories
 */

#include "WeaponBase.h"
#include "Components/SkeletalMeshComponent.h"
#include "Components/SceneComponent.h"
#include "GameFramework/Character.h"

AWeaponBase::AWeaponBase()
{
	// Weapons do not require continuous per-frame updates (save on mem).
	PrimaryActorTick.bCanEverTick = false;

	// Create the weapon mesh as the root component.
	WeaponMesh = CreateDefaultSubobject<USkeletalMeshComponent>(
		TEXT("WeaponMesh")
	);

	SetRootComponent(WeaponMesh);

	// Disable collision while the weapon is held by the player(might be adjusted later ).
	WeaponMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);

	// Create a reference point for the weapon's muzzle(for asset modeling later).
	MuzzlePoint = CreateDefaultSubobject<USceneComponent>(
		TEXT("MuzzlePoint")
	);

	MuzzlePoint->SetupAttachment(WeaponMesh);

	// Default weapon identification.
	WeaponName = FText::FromString(TEXT("Weapon Default"));
	WeaponDescription = FText::FromString(TEXT("This is the default desc of any weapon"));
}


// Init

void AWeaponBase::BeginPlay()
{
	Super::BeginPlay();

	// Initialise the weapon with a full magazine.
	CurrentAmmo = MagazineCapacity;

	// Initialise the weapon with full reserve ammunition.
	CurrentReserveAmmo = MaxReserveAmmo;
}


// Weapon info

int32 AWeaponBase::GetCurrentAmmo() const
{
	return CurrentAmmo;
}

int32 AWeaponBase::GetCurrentReserveAmmo() const
{
	return CurrentReserveAmmo;
}

int32 AWeaponBase::GetMagazineCapacity() const
{
	return MagazineCapacity;
}

FText AWeaponBase::GetWeaponName() const
{
	return WeaponName;
}

float AWeaponBase::GetFireInterval() const
{
	// Prevent division by zero.
	if (FireRate <= 0.0f)
	{
		return 0.0f;
	}

	// Convert rounds per minute into seconds between shots for easier balancing later.
	return 60.0f / FireRate;
}

bool AWeaponBase::EquipWeapon(ACharacter* NewOwner,USkeletalMeshComponent* AttachMesh,FName SocketName)
{
	// Ensure the character, mesh and attachment socket are valid.
	if (!IsValid(NewOwner) || !IsValid(AttachMesh))
	{
		return false;
	}

	if (!AttachMesh->DoesSocketExist(SocketName))
	{
		UE_LOG(LogTemp, Warning, TEXT("Weapon socket does not exist."));
		return false;
	}

	// Assign ownership of the weapon to the character.
	SetOwner(NewOwner);
	SetInstigator(NewOwner);

	// Disable physics and collision while the weapon is held.
	WeaponMesh->SetSimulatePhysics(false);
	WeaponMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);

	// Attach the weapon to the specified socket.
	bIsEquipped = AttachToComponent(
		AttachMesh,
		FAttachmentTransformRules::SnapToTargetNotIncludingScale,
		SocketName
	);

	return bIsEquipped;
}

bool AWeaponBase::IsEquipped() const
{
	return bIsEquipped;
}