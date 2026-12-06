/*
*Defines the default attributes for rifles by overriding inherited WeaponBase values.
 */

#include "RifleBase.h"

ARifleBase::ARifleBase()
{
	// Default rifle identification.
	WeaponName = FText::FromString(TEXT("Rifle"));
	WeaponDescription = FText::FromString(TEXT("Automatic rifle"));

	// Damage.
	BaseDamage = 30.0f;
	HeadshotMultiplier = 2.0f;

	// Ammunition.
	MagazineCapacity = 30;
	MaxReserveAmmo = 120;

	// Performance.
	FireRate = 600.0f;
	ReloadDuration = 2.5f;
	WeaponRange = 15000.0f;
	bIsAutomatic = true;

	// Accuracy.
	HipFireSpread = 3.0f;
	AimSpread = 0.4f;

	// Recoil.
	VerticalRecoil = 1.5f;
	HorizontalRecoil = 0.8f;

	// Mobility.
	MovementSpeedMultiplier = 0.95f;
}