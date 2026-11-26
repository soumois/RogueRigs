// Rogue Rigs - arc turret launcher: a click weapon that places arc turrets (area pulse damage) under the turret launcher rules.

#include "Weapons/RRArcTurretLauncher.h"

#include "Weapons/RRArcTurret.h"

#include UE_INLINE_GENERATED_CPP_BY_NAME(RRArcTurretLauncher)

ARRArcTurretLauncher::ARRArcTurretLauncher(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	StatsRowName = TEXT("ArcTurret");
	TurretClass = ARRArcTurret::StaticClass();
}
