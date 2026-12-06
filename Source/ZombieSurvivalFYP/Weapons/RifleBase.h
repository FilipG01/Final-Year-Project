/*
* Abstract rifle superclass that inherits shared weapon attributes and
* functionality from WeaponBase.
 */
#pragma once

#include "CoreMinimal.h"
#include "WeaponBase.h"
#include "RifleBase.generated.h"

UCLASS(Abstract, Blueprintable)
class ZOMBIESURVIVALFYP_API ARifleBase : public AWeaponBase
{
	GENERATED_BODY()

public:

	ARifleBase();
};