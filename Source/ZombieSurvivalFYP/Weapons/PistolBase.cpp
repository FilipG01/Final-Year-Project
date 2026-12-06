/*
 *Defines the default attributes for pistols by overriding inherited WeaponBase values.
 */

#include "PistolBase.h"

APistolBase::APistolBase()
{
	// Default pistol identification.
	WeaponName = FText::FromString(TEXT("Pistol"));
	WeaponDescription = FText::FromString(TEXT("Semi-automatic sidearm"));

	// Damage.
	BaseDamage = 25.0f;
	HeadshotMultiplier = 2.0f;

	// Ammunition
	MagazineCapacity = 8;
	MaxReserveAmmo = 80;

	// Performance
	FireRate = 300.0f;
	ReloadDuration = 1.5f;
	WeaponRange = 10000.0f;
	bIsAutomatic = false;

	// Accuracy.
	HipFireSpread = 2.0f;
	AimSpread = 0.5f;

	// Recoil.
	VerticalRecoil = 1.0f;
	HorizontalRecoil = 0.5f;

	// Mobility.
	MovementSpeedMultiplier = 1.15f;
}