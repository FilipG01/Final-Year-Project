/*
 *Defines the default attributes for pistols by overriding inherited WeaponBase values.
 */

#include "PistolBase.h"

APistolBase::APistolBase()
{
	// Default pistol identification.
	WeaponName = FText::FromString(TEXT("Pistol"));
	WeaponDescription = FText::FromString(TEXT("Semi-automatic sidearm"));

	// Accuracy.
	HipFireSpread = 2.0f;
	AimSpread = 0.5f;

	// Recoil.
	VerticalRecoil = 1.0f;
	HorizontalRecoil = 0.5f;

	// Mobility.
	MovementSpeedMultiplier = 1.15f;
}