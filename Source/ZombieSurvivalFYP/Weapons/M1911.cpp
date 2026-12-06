// Defines the individual attributes of the M1911 pistol
// by overriding selected values inherited from PistolBase.

#include "M1911.h"

AM1911::AM1911()
{
	// Weapon identification.
	WeaponName = FText::FromString(TEXT("M1911"));
	WeaponDescription = FText::FromString(
		TEXT("Starter pistol, low damage and ammo")
	);

	// Damage.
	BaseDamage = 15.0f;

	// Ammunition.
	MagazineCapacity = 8;
	MaxReserveAmmo = 80;

	// Performance.
	FireRate = 300.0f;
	ReloadDuration = 1.5f;

	// Recoil.
	VerticalRecoil = 1.2f;
	HorizontalRecoil = 0.4f;
}