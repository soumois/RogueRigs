// Rogue Rigs - arc turret: a placed turret that pulses its damage on every robot within its Radius in grid line of sight.

#pragma once

#include "CoreMinimal.h"
#include "Weapons/RRTurret.h"
#include "RRArcTurret.generated.h"

class ARREnemy;

/**
 * Arc turret placed by ARRArcTurretLauncher (task-597, arc-turret gdd). Same rules as ARRTurret (stat copy at placement, fixed
 * lifetime, invincible, no collision, auto-fire without magazine at the copied FireRate, started while a robot is in reach), but
 * its reach is the copied Radius (InitFromLauncher sets Range = Radius, so targeting and IsValidTarget use it) and each shot is a
 * pulse: every robot valid now (alive, within Radius 2D of the targeting origin, in grid line of sight: none behind a rock block)
 * takes one application of the damage spec (crit rolled per robot by the damage execution; instigator and causer the turret). No
 * projectile. After each pulse OnArcPulse gives the Blueprint the arc origin (the Muzzle), the hit robots' locations and the
 * Radius for the electric look (arcs and ring).
 */
UCLASS(Blueprintable)
class ROGUERIGS_API ARRArcTurret : public ARRTurret
{
	GENERATED_BODY()

public:
	ARRArcTurret(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());

	/** ARRTurret::InitFromLauncher, then Range = the copied Radius (the reach of targeting and pulses). */
	virtual bool InitFromLauncher(const ARRTurretLauncher& Launcher) override;

	/** Robots a pulse would hit now: every valid target (IsValidTarget) of the world. */
	UFUNCTION(BlueprintCallable, Category = "Turret|Arc")
	TArray<ARREnemy*> FindPulseTargets() const;

	/** Pulses since placement. */
	UFUNCTION(BlueprintPure, Category = "Turret|Arc")
	int32 GetPulseCount() const { return GetShotCount(); }

	/** Robot hits since placement (one per robot per pulse). */
	UFUNCTION(BlueprintPure, Category = "Turret|Arc")
	int32 GetPulseHitCount() const { return PulseHitCount; }

protected:
	/** One pulse: the damage spec applied once to every FindPulseTargets robot, then OnArcPulse; skipped when none is in reach. */
	virtual void FireOnce() override;

	/**
	 * Blueprint hook for the electric look, after each pulse: ArcOrigin = the Muzzle world location (top of the body), HitLocations
	 * = the hit robots' locations (actor centres), Radius = the pulse reach in uu.
	 */
	UFUNCTION(BlueprintImplementableEvent, Category = "Turret|Arc")
	void OnArcPulse(FVector ArcOrigin, const TArray<FVector>& HitLocations, float Radius);

	/** Robot hits since placement. */
	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category = "Turret|Arc")
	int32 PulseHitCount = 0;
};
