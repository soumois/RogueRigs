// Rogue Rigs - arc turret launcher: a click weapon that places arc turrets (area pulse damage) under the turret launcher rules.

#pragma once

#include "CoreMinimal.h"
#include "Weapons/RRTurretLauncher.h"
#include "RRArcTurretLauncher.generated.h"

/**
 * Arc turret launcher (task-597, arc-turret gdd): an ARRTurretLauncher (click weapon, charges, one recharge at a time, placement
 * cell, 100 uu spacing, stat copy at placement) whose CSV row is ArcTurret and whose TurretClass is ARRArcTurret: the placed turret
 * pulses its Damage at its FireRate on every robot within Radius in grid line of sight instead of firing bullets. Subclass in
 * Blueprint for the arc turret Blueprint (placeholder body and pulse look).
 */
UCLASS(Blueprintable)
class ROGUERIGS_API ARRArcTurretLauncher : public ARRTurretLauncher
{
	GENERATED_BODY()

public:
	/** StatsRowName ArcTurret, TurretClass ARRArcTurret. */
	ARRArcTurretLauncher(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());
};
