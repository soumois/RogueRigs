// Rogue Rigs - flame turret launcher: a click weapon that places flame turrets (flamethrower cone on the nearest robot) under the turret launcher rules.

#include "Weapons/RRFlameTurretLauncher.h"

#include "Weapons/RRFlameTurret.h"

#include UE_INLINE_GENERATED_CPP_BY_NAME(RRFlameTurretLauncher)

ARRFlameTurretLauncher::ARRFlameTurretLauncher(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	StatsRowName = TEXT("FlameTurret");
	TurretClass = ARRFlameTurret::StaticClass();
	ProjectileClass = nullptr;
}
