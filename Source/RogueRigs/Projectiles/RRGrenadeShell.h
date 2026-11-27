// Rogue Rigs - grenade shell: the thrown grenade of the grenade weapon, flies a fixed arc to its landing point and explodes there in a radius.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "GameplayEffectTypes.h"
#include "RRGrenadeShell.generated.h"

class ARRArenaGrid;
class ARRExplosionFX;
class ARREnemy;

/** Fired when a grenade explodes: centre (landing point) and damage radius (uu). */
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FRROnGrenadeExplodedSignature, FVector, Center, float, Radius);

/**
 * Grenade shell (task-598, grenade gdd). Spawned by ARRGrenadeWeapon at the shot origin and launched with Launch: it flies a
 * fixed parabola from Start to Landing in FlightTime seconds (horizontal speed constant, apex ApexHeight above the straight line,
 * no collision: it passes over robots), then explodes at Landing. The weapon already stopped the landing point at the first block
 * on the throw line (no shot passes over a rock block). Explosion (task-596 Q7, player explosion): every living robot whose actor
 * location is within Radius (2D) takes the carried damage spec once (the damage execution rolls the crit per robot); every barrel
 * cell and every black box with a cell centre within Radius takes BlockDamage as shot damage (ARRArenaGrid::ApplyShotDamage, one hit
 * per black box); the miner is never hit, no block is broken, no camera shake. Look: ExplosionFXClass (the cartoon explosion of
 * the barrel) sized to URRExplosionSubsystem::GetVisualRadius(Radius), and the explosion sound faded from Radius. Subclass in
 * Blueprint for the visible grenade (a mesh under the root; this actor has no collision).
 */
UCLASS(Blueprintable)
class ROGUERIGS_API ARRGrenadeShell : public AActor
{
	GENERATED_BODY()

public:
	/** Root scene component, ticking flight. */
	ARRGrenadeShell(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());

	/**
	 * Starts the flight: from InStart to InLanding over InFlightTime seconds (<= 0: explodes on the next tick), apex InApexHeight
	 * above the straight line; on landing it explodes with InDamageSpec on robots and InBlockDamage on barrels within InRadius.
	 * InGrid may be null (no barrel damage). Moves the actor to InStart.
	 */
	void Launch(const FVector& InStart, const FVector& InLanding, float InFlightTime, float InApexHeight, const FGameplayEffectSpecHandle& InDamageSpec,
		float InRadius, float InBlockDamage, ARRArenaGrid* InGrid);

	/** Point of the flight at Alpha in 0..1 (0 = Start, 1 = Landing), on the parabola. */
	UFUNCTION(BlueprintPure, Category = "Grenade")
	FVector GetFlightPoint(float Alpha) const;

	/** Explodes now at Landing (damage, look, sound), broadcasts OnExploded, then destroys the shell. Does nothing twice. */
	void Explode();

	/** Robots this grenade would hit if it exploded now: living, not pooled idle, actor location within Radius (2D) of Landing. */
	TArray<ARREnemy*> FindRobotsInRadius() const;

	/** Landing point (explosion centre). */
	UFUNCTION(BlueprintPure, Category = "Grenade")
	FVector GetLanding() const { return Landing; }

	/** Launch point. */
	UFUNCTION(BlueprintPure, Category = "Grenade")
	FVector GetStart() const { return Start; }

	/** Seconds from the launch to the explosion. */
	UFUNCTION(BlueprintPure, Category = "Grenade")
	float GetFlightTime() const { return FlightTime; }

	/** Damage radius in uu. */
	UFUNCTION(BlueprintPure, Category = "Grenade")
	float GetRadius() const { return Radius; }

	/** Robots damaged by the explosion (0 before it). */
	int32 GetRobotsHit() const { return RobotsHit; }

	/** True once exploded. */
	bool HasExploded() const { return bExploded; }

	/** True when this shell tumbles in flight (bTumble). */
	bool IsTumbleEnabled() const { return bTumble; }

	/** Turns the in-flight tumble on or off; takes effect at the next Launch. */
	void SetTumbleEnabled(bool bEnabled) { bTumble = bEnabled; }

	/** Tumble speed rolled at Launch in deg/s (0 when not tumbling). */
	float GetTumbleSpeed() const { return TumbleSpeed; }

	/** Current spin axis of the tumble (unit vector, zero when not tumbling); it drifts during the flight. */
	FVector GetTumbleAxis() const { return TumbleAxis; }

	/** Broadcast once, at the explosion. */
	UPROPERTY(BlueprintAssignable, Category = "Grenade")
	FRROnGrenadeExplodedSignature OnExploded;

	/** Advances the flight; explodes at its end. */
	virtual void Tick(float DeltaSeconds) override;

protected:
	/** Blueprint hook at the explosion (centre, damage radius), before the shell is destroyed. */
	UFUNCTION(BlueprintImplementableEvent, Category = "Grenade")
	void OnGrenadeExploded(FVector Center, float InRadius);

	/** Spawns ExplosionFXClass at Landing sized to the explosion subsystem's visual radius of Radius (no-op when unset or missing). */
	void SpawnExplosionLook() const;

	/** Applies BlockDamage to the barrel cells and black boxes with a cell centre within Radius of Landing. */
	void DamageBlocks() const;

	/** Visual of the explosion: a Blueprint child of ARRExplosionFX. Default: BP_ExplosionFX_Barrel (the cartoon explosion). */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Grenade")
	TSoftClassPtr<ARRExplosionFX> ExplosionFXClass;

	/** Sound event of the explosion (faded from Radius, FRRExplosionSound). None = silent. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Grenade")
	FName ExplosionSoundEvent = TEXT("Explosion");

	/** Applies one tick of the tumble: the spin axis drifts about TumbleDriftAxis, then the actor turns about it. Visual only. */
	void StepTumble(float DeltaSeconds);

	/**
	 * Visual tumble in flight (task-606 Q2, provisional owner 2026-11-27): at Launch a random start orientation, a random spin axis
	 * and a random speed in [TumbleSpeedMin, TumbleSpeedMax] deg/s; during the flight the axis turns at TumbleAxisDrift deg/s about
	 * a random axis perpendicular to it, so the spin wanders smoothly. Rotates the whole shell (no collision, the flight path and
	 * the explosion only use locations). Off on the native class: the grenade launcher shell does not tumble (Q3).
	 */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Grenade|Tumble")
	bool bTumble = false;

	/** Lowest tumble speed rolled per throw, deg/s. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Grenade|Tumble", meta = (ClampMin = "0", Units = "DegreesPerSecond"))
	float TumbleSpeedMin = 180.f;

	/** Highest tumble speed rolled per throw, deg/s. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Grenade|Tumble", meta = (ClampMin = "0", Units = "DegreesPerSecond"))
	float TumbleSpeedMax = 360.f;

	/** How fast the spin axis drifts during the flight, deg/s (0 = fixed axis). */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Grenade|Tumble", meta = (ClampMin = "0", Units = "DegreesPerSecond"))
	float TumbleAxisDrift = 90.f;

	FVector TumbleAxis = FVector::ZeroVector;
	FVector TumbleDriftAxis = FVector::ZeroVector;
	float TumbleSpeed = 0.f;

	FVector Start = FVector::ZeroVector;
	FVector Landing = FVector::ZeroVector;
	float FlightTime = 0.f;
	float ApexHeight = 0.f;
	float Elapsed = 0.f;
	float Radius = 0.f;
	float BlockDamage = 0.f;
	int32 RobotsHit = 0;
	bool bLaunched = false;
	bool bExploded = false;
	FGameplayEffectSpecHandle DamageSpec;
	TWeakObjectPtr<ARRArenaGrid> Grid;
};
