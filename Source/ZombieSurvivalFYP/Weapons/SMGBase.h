/*
* Abstract rifle superclass that inherits shared weapon attributes and
* functionality from WeaponBase.
 */
#pragma once

#include "CoreMinimal.h"
#include "WeaponBase.h"
#include "SMGBase.generated.h"

UCLASS(Abstract, Blueprintable)
class ZOMBIESURVIVALFYP_API ASMGBase : public AWeaponBase
{
	GENERATED_BODY()

public:

	ASMGBase();
};
