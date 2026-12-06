/*
* Abstract pistol superclass that inherits shared weapon attributes and
* functionality from WeaponBase.
 */
#pragma once

#include "CoreMinimal.h"
#include "WeaponBase.h"
#include "PistolBase.generated.h"

UCLASS(Abstract, Blueprintable)
class ZOMBIESURVIVALFYP_API APistolBase : public AWeaponBase
{
	GENERATED_BODY()

public:

	APistolBase();
};