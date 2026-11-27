// Rogue Rigs - arc turret: a placed turret that pulses its damage on every robot within its Radius in grid line of sight.

#pragma once

#include "CoreMinimal.h"
#include "Weapons/RRTurret.h"
#include "RRArcTurret.generated.h"

class ARREnemy;
class UMaterialInstanceDynamic;
class UNiagaraSystem;

/**
 * Arc turret placed by ARRArcTurretLauncher (task-597, arc-turret gdd). Same rules as ARRTurret (stat copy at placement, fixed
 * lifetime, invincible, no collision, auto-fire without magazine at the copied FireRate, started while a robot is in reach), but
 * its reach is the copied Radius (InitFromLauncher sets Range = Radius, so targeting and IsValidTarget use it) and each shot is a
 * pulse: every robot valid now (alive, within Radius 2D of the targeting origin, in grid line of sight: none behind a rock block)
 * takes one application of the damage spec (crit rolled per robot by the damage execution; instigator and causer the turret). No
 * projectile. After each pulse OnArcPulse gives the Blueprint the arc origin (the Muzzle), the hit robots' locations and the
 * Radius for the electric look. Look (task-597-02): after each pulse, without rendering skipped, one ArcSystem per hit robot is
 * spawned at the arc origin with its ArcEndParameter (vector, world) set to the robot, and one RingSystem at the actor location
 * with its RingRadiusParameter (float) set to the Radius; both auto-destroy. BP_ArcTurret sets the systems and the body.
 * The arc origin is the Muzzle, placed by BP_ArcTurret at the orb centre (task-609 Q4). Orb flash (task-609-03, Q3): at BeginPlay
 * a dynamic material instance is made on the first mesh component slot named OrbMaterialSlot; after each pulse its scalar
 * OrbFlashParameter rises to OrbFlashPeak and falls back to 0 over OrbFlashDuration (Tick). Look only: no gameplay effect.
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

	/**
	 * Orb flash value at Elapsed seconds after a pulse, as a fraction of the peak: rises linearly to 1 over the first
	 * OrbFlashRiseFraction of Duration, then falls linearly to 0 at Duration; 0 before 0, at or after Duration, or without a
	 * positive Duration.
	 */
	static float OrbFlashAlpha(float Elapsed, float Duration);

	/** Flash value written on the orb material now (0 between pulses). */
	UFUNCTION(BlueprintPure, Category = "Turret|Arc")
	float GetOrbFlashValue() const { return OrbFlashValue; }

	/** Dynamic material instance on the orb slot, made at BeginPlay; null when no mesh has a slot named OrbMaterialSlot. */
	UMaterialInstanceDynamic* GetOrbMaterial() const { return OrbMaterial; }

	/** Share of OrbFlashDuration spent rising (the rest falls back). */
	static constexpr float OrbFlashRiseFraction = 0.2f;

	/** ARRTurret::Tick, then the orb flash. */
	virtual void Tick(float DeltaSeconds) override;

	/** Advances the orb flash by DeltaSeconds and writes it on the orb material (called by Tick; tests may call it). */
	void UpdateOrbFlash(float DeltaSeconds);

protected:
	/** ARRTurret::BeginPlay, then the dynamic orb material (OrbMaterialSlot). */
	virtual void BeginPlay() override;

	/** Starts the orb flash (after each pulse). */
	void StartOrbFlash();

	/** One pulse: the damage spec applied once to every FindPulseTargets robot, then OnArcPulse; skipped when none is in reach. */
	virtual void FireOnce() override;

	/**
	 * Blueprint hook for the electric look, after each pulse: ArcOrigin = the Muzzle world location (top of the body), HitLocations
	 * = the hit robots' locations (actor centres), Radius = the pulse reach in uu.
	 */
	UFUNCTION(BlueprintImplementableEvent, Category = "Turret|Arc")
	void OnArcPulse(FVector ArcOrigin, const TArray<FVector>& HitLocations, float Radius);

	/** Spawns ArcSystem per hit location and RingSystem once (no-op without rendering or without the systems). */
	void SpawnPulseLook(const FVector& ArcOrigin, const TArray<FVector>& HitLocations) const;

	/** Electric arc of one hit, spawned at the arc origin; ArcEndParameter receives the robot location (world). Set in BP_ArcTurret. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Turret|Arc")
	TObjectPtr<UNiagaraSystem> ArcSystem;

	/** User vector parameter of ArcSystem holding the arc end (world). */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Turret|Arc")
	FName ArcEndParameter = TEXT("User.BeamEnd");

	/** Short ring at Radius, spawned once per pulse at the actor location (floor top); RingRadiusParameter receives the Radius. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Turret|Arc")
	TObjectPtr<UNiagaraSystem> RingSystem;

	/** User float parameter of RingSystem holding the ring radius in uu. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Turret|Arc")
	FName RingRadiusParameter = TEXT("User.WaveRadius");

	/** Height of the ring above the actor location (floor top), in uu. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Turret|Arc", meta = (Units = "cm"))
	float RingHeight = 3.f;

	/** Robot hits since placement. */
	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category = "Turret|Arc")
	int32 PulseHitCount = 0;

	/** Material slot name of the glowing orb on the turret mesh (task-609: SM_ArcTurret slot 1). */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Turret|Arc|Orb")
	FName OrbMaterialSlot = TEXT("M_ArcTurretOrb");

	/** Scalar parameter of the orb material raised by the flash (0 between pulses). */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Turret|Arc|Orb")
	FName OrbFlashParameter = TEXT("Flash");

	/** Flash value at its peak (the orb material multiplies its glow by 1 + Flash x FlashBoost). */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Turret|Arc|Orb", meta = (ClampMin = "0"))
	float OrbFlashPeak = 1.f;

	/** Length of one flash, rise and fall, in seconds (Q3: about 0.15 s). */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Turret|Arc|Orb", meta = (ClampMin = "0", Units = "s"))
	float OrbFlashDuration = 0.15f;

private:
	UPROPERTY(Transient)
	TObjectPtr<UMaterialInstanceDynamic> OrbMaterial;

	/** Seconds since the last flash started; negative while no flash runs. */
	float OrbFlashElapsed = -1.f;

	float OrbFlashValue = 0.f;
};
