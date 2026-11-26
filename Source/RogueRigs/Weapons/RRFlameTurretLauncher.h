// Rogue Rigs - flame turret launcher: a click weapon that places flame turrets (flamethrower cone on the nearest robot) under the turret launcher rules.

#pragma once

#include "CoreMinimal.h"
#include "Weapons/RRTurretLauncher.h"
#include "RRFlameTurretLauncher.generated.h"

/**
 * Flame turret launcher (task-602, flame-turret gdd): an ARRTurretLauncher (click weapon, charges, one recharge at a time, placement
 * cell, 100 uu spacing, stat copy at placement) whose CSV row is FlameTurret and whose TurretClass is ARRFlameTurret: the placed
 * turret sprays the flamethrower cone at the nearest robot within Range, one flame tick per shot at its FireRate, instead of firing
 * bullets. No projectile. Subclass in Blueprint for the flame turret Blueprint (placeholder body and flame look).
 */
UCLASS(Blueprintable)
class ROGUERIGS_API ARRFlameTurretLauncher : public ARRTurretLauncher
{
	GENERATED_BODY()

public:
	/** StatsRowName FlameTurret, TurretClass ARRFlameTurret, no projectile. */
	ARRFlameTurretLauncher(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());
};
