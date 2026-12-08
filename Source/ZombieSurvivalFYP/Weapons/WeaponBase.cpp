/*
 * Declares and defines all default attributes for all weapon categories
 */

#include "WeaponBase.h"
#include "Components/SkeletalMeshComponent.h"
#include "Components/SceneComponent.h"
#include "GameFramework/Character.h"
#include "Engine/World.h"
#include "DrawDebugHelpers.h"
#include "Kismet/GameplayStatics.h"
#include "GameFramework/DamageType.h"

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

bool AWeaponBase::CanFire() const
{
	// Prevent firing if the weapon is not equipped, is reloading or has no ammunition.
	if (!bIsEquipped || bIsReloading || CurrentAmmo <= 0)
	{
		return false;
	}

	// Prevent firing with an invalid fire rate or world.
	if (FireRate <= 0.0f || !GetWorld())
	{
		return false;
	}

	// Allow the first shot immediately.
	if (LastFireTime < 0.0f)
	{
		return true;
	}

	// Calculate the time elapsed since the previous shot.
	const float CurrentTime = GetWorld()->GetTimeSeconds();

	const float TimeSinceLastShot = CurrentTime - LastFireTime;

	// Only allow firing if the required interval has passed.
	return TimeSinceLastShot >= GetFireInterval();
}

bool AWeaponBase::Fire(const FVector& TraceStart,
                       const FVector& TraceDirection)
{
    // Check whether the weapon is allowed to fire.
    if (!CanFire())
    {
        return false;
    }

    // Calculate the endpoint using the weapon's maximum range.
    const FVector TraceEnd =
        TraceStart + (TraceDirection.GetSafeNormal() * WeaponRange);

    // Stores information about any object hit by the trace.
    FHitResult HitResult;

    // Configure the trace to ignore the weapon and its owner.
    FCollisionQueryParams TraceParams;

    TraceParams.AddIgnoredActor(this);
    TraceParams.AddIgnoredActor(GetOwner());

    // Perform the hitscan line trace.
    const bool bHit = GetWorld()->LineTraceSingleByChannel(
        HitResult,
        TraceStart,
        TraceEnd,
        ECC_Visibility,
        TraceParams
    );

    // Consume one round from the magazine.
    CurrentAmmo--;

    // Record the time of the successful shot.
    LastFireTime = GetWorld()->GetTimeSeconds();

    // Temporary debug visualisation.
    if (bHit)
    {
        DrawDebugLine(
            GetWorld(),
            TraceStart,
            HitResult.ImpactPoint,
            FColor::Green,
            false,
            1.0f
        );

        DrawDebugSphere(
            GetWorld(),
            HitResult.ImpactPoint,
            5.0f,
            12,
            FColor::Red,
            false,
            1.0f
        );

    	// Retrieve the actor hit by the weapon's line trace.
    	AActor* HitActor = HitResult.GetActor();

    	if (IsValid(HitActor))
    	{
    		// Apply the weapon's configured damage to the hit actor.
    		UGameplayStatics::ApplyPointDamage(
				HitActor,
				BaseDamage,
				TraceDirection.GetSafeNormal(),
				HitResult,
				GetInstigatorController(),
				this,
				UDamageType::StaticClass()
			);
    	}
    }
    else
    {
        DrawDebugLine(
            GetWorld(),
            TraceStart,
            TraceEnd,
            FColor::Red,
            false,
            1.0f
        );
    }

    // Display remaining ammunition for testing.
    UE_LOG(
        LogTemp,
        Log,
        TEXT("%s fired. Ammo: %d / %d"),
        *WeaponName.ToString(),
        CurrentAmmo,
        CurrentReserveAmmo
    );

    return true;
}

bool AWeaponBase::CanReload() const
{
	// Prevent reloading if the weapon is not equipped or is alredy reloading.
	if (!bIsEquipped || bIsReloading)
	{
		return false;
	}

	// Prevent reloading a full magazine.
	if (CurrentAmmo >= MagazineCapacity)
	{
		return false;
	}

	// Prevent reloading without reserve ammunition.
	if (CurrentReserveAmmo <= 0)
	{
		return false;
	}

	return true;
}

bool AWeaponBase::Reload()
{
	// Check whether reloading is permitted.
	if (!CanReload() || !GetWorld())
	{
		return false;
	}

	// Set the weapon's reloading state.
	bIsReloading = true;

	UE_LOG(
		LogTemp,
		Log,
		TEXT("%s started reloading."),
		*WeaponName.ToString()
	);

	// Complete immediately if no reload duration is configured.
	if (ReloadDuration <= 0.0f)
	{
		FinishReload();
		return true;
	}

	// Complete the reload after the configured duration.
	GetWorldTimerManager().SetTimer(ReloadTimerHandle, this,&AWeaponBase::FinishReload, ReloadDuration, false);

	return true;
}

void AWeaponBase::FinishReload()
{
	// Ensure the weapon is currently reloading.
	if (!bIsReloading)
	{
		return;
	}

	// Calculate how much ammunition is missing from the magazine.
	const int32 AmmoNeeded =
		FMath::Max(0, MagazineCapacity - CurrentAmmo);

	// Determine how much ammunition can actually be transferred from the reserve.
	const int32 AmmoToLoad =
		FMath::Min(AmmoNeeded, CurrentReserveAmmo);

	// Transfer ammunition into the magazine.
	CurrentAmmo += AmmoToLoad;

	// Remove transferred ammunition from the reserve.
	CurrentReserveAmmo -= AmmoToLoad;

	// Allow the weapon to fire again.
	bIsReloading = false;

	UE_LOG(
		LogTemp,
		Log,
		TEXT("%s finished reloading. Ammo: %d / %d"),
		*WeaponName.ToString(),
		CurrentAmmo,
		CurrentReserveAmmo
	);
}

bool AWeaponBase::IsReloading() const
{
	return bIsReloading;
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