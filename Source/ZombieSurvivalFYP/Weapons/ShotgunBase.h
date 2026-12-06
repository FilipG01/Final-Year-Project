/*
* Abstract shotgun superclass that inherits shared weapon attributes and
* functionality from WeaponBase.
 */
#pragma once

#include "CoreMinimal.h"
#include "WeaponBase.h"
#include "ShotgunBase.generated.h"

UCLASS(Abstract, Blueprintable)
class ZOMBIESURVIVALFYP_API AShotgunBase : public AWeaponBase
{
	GENERATED_BODY()

public:

	AShotgunBase();

protected:

	// Number of pellets fired by a single shot.
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Weapon|Shotgun")
	int32 PelletsPerShot = 8;
};