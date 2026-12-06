/*
*Defines the default attributes for sub machine guns by overriding inherited WeaponBase values.
 */

#include "SMGBase.h"

ASMGBase::ASMGBase()
{
	// Default SMG identification.
	WeaponName = FText::FromString(TEXT("SMG"));
	WeaponDescription = FText::FromString(TEXT("Automatic sub machine gun"));

	// Damage.
	BaseDamage = 20.0f;
	HeadshotMultiplier = 3.0f;

	// Ammunition.
	MagazineCapacity = 40;
	MaxReserveAmmo = 160;

	// Performance.
	FireRate = 800.0f;
	ReloadDuration = 2.0f;
	WeaponRange = 10000.0f;
	bIsAutomatic = true;

	// Accuracy.
	HipFireSpread = 4.0f;
	AimSpread = 0.3f;

	// Recoil.
	VerticalRecoil = 2.0f;
	HorizontalRecoil = 0.8f;

	// Mobility.
	MovementSpeedMultiplier = 0.1f;
}