/*
*Defines the default attributes for shotguns by overriding inherited WeaponBase values.
 */

#include "ShotgunBase.h"

AShotgunBase::AShotgunBase()
{
	// Default shotgun identification.
	WeaponName = FText::FromString(TEXT("Shotgun"));
	WeaponDescription = FText::FromString(TEXT("Close range shotgun"));

	// Damage per individual pellet.
	BaseDamage = 15.0f;
	HeadshotMultiplier = 1.5f;

	// Ammunition.
	MagazineCapacity = 8;
	MaxReserveAmmo = 32;

	// Performance.
	FireRate = 80.0f;
	ReloadDuration = 3.5f;
	WeaponRange = 3000.0f;
	bIsAutomatic = false;

	// Accuracy.
	HipFireSpread = 6.0f;
	AimSpread = 4.0f;

	// Recoil.
	VerticalRecoil = 4.0f;
	HorizontalRecoil = 1.5f;

	// Mobility.
	MovementSpeedMultiplier = 0.95f;
}