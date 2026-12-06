// Concrete pistol class inheriting shared weapon functionality
// and pistol-specific attributes from PistolBase.
// Represents the M1911 weapon within the game.

#pragma once

#include "CoreMinimal.h"
#include "PistolBase.h"
#include "M1911.generated.h"

UCLASS(Blueprintable)
class ZOMBIESURVIVALFYP_API AM1911 : public APistolBase
{
	GENERATED_BODY()

public:

	AM1911();
};