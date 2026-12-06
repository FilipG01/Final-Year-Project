/*
* Abstract light machine gun superclass that inherits shared weapon attributes and
* functionality from WeaponBase.
 */
#pragma once

#include "CoreMinimal.h"
#include "WeaponBase.h"
#include "LMGBase.generated.h"

UCLASS(Abstract, Blueprintable)
class ZOMBIESURVIVALFYP_API ALMGBase : public AWeaponBase
{
	GENERATED_BODY()

public:

	ALMGBase();
};