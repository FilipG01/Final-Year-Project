/*
*Defines the default attributes for light machine guns by overriding inherited WeaponBase values.
 */

#include "LMGBase.h"

ALMGBase::ALMGBase()
{
	// Default light machine gun identification.
	WeaponName = FText::FromString(TEXT("Light machine gun"));
	WeaponDescription = FText::FromString(TEXT("Heavy light machine gun"));

	// Damage.
	BaseDamage = 50.0f;
	HeadshotMultiplier = 2.0f;

	// Ammunition.
	MagazineCapacity = 60;
	MaxReserveAmmo = 240;

	// Performance.
	FireRate = 500.0f;
	ReloadDuration = 5.0f;
	WeaponRange = 15000.0f;
	bIsAutomatic = true;

	// Accuracy.
	HipFireSpread = 3.0f;
	AimSpread = 0.4f;

	// Recoil.
	VerticalRecoil = 1.5f;
	HorizontalRecoil = 0.8f;

	// Mobility.
	MovementSpeedMultiplier = 0.85f;
}