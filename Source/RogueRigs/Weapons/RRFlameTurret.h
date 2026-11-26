// Rogue Rigs - flame turret: a placed turret that turns its flame cone on the nearest robot and burns every robot inside the cone.

#pragma once

#include "CoreMinimal.h"
#include "Weapons/RRFlameCone.h"
#include "Weapons/RRTurret.h"
#include "RRFlameTurret.generated.h"

class ARREnemy;
class UMaterialInterface;
class URRFlameLookComponent;

/**
 * Flame turret placed by ARRFlameTurretLauncher (task-602, flame-turret gdd). Same rules as ARRTurret (stat copy at placement,
 * fixed lifetime, invincible, no collision, auto-fire without magazine at the copied FireRate, nearest robot within Range in grid
 * line of sight locked and kept, head snapped toward it), but each shot is one flame tick of the flamethrower cone (RRFlameCone):
 * apex the shot origin (the Muzzle at ShotHeight), axis the aim at the locked robot (GetAimDirection), reach the copied Range, half
 * opening the copied SpreadDeg, rock sight from the targeting origin (the turret centre). Every robot inside with no rock block
 * between takes one application of the damage spec (crit rolled per robot; instigator and causer the turret); no projectile, no
 * pierce limit, no burn. Continuous while a robot is locked (the auto-fire pauses without one). Look: FlameLook
 * (URRFlameLookComponent, the flamethrower placeholder puffs) follows the cone every frame and sprays while the turret fires;
 * BP_FlameTurret sets FlameMaterial, given to the look at BeginPlay, and the placeholder body.
 */
UCLASS(Blueprintable)
class ROGUERIGS_API ARRFlameTurret : public ARRTurret
{
	GENERATED_BODY()

public:
	/** Creates FlameLook under Root; no projectile. */
	ARRFlameTurret(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());

	/** ARRTurret::InitFromLauncher; logs when the copied Range or SpreadDeg cannot make a cone. */
	virtual bool InitFromLauncher(const ARRTurretLauncher& Launcher) override;

	/** The flame cone of a tick fired now (apex, sight origin, axis toward the locked robot, copied Range and SpreadDeg). */
	FRRFlameCone GetFlameCone() const;

	/** Robots a tick fired now would hit. */
	UFUNCTION(BlueprintCallable, Category = "Turret|Flame")
	TArray<ARREnemy*> FindFlameTargets() const;

	/** Flame ticks fired since placement. */
	UFUNCTION(BlueprintPure, Category = "Turret|Flame")
	int32 GetTickCount() const { return GetShotCount(); }

	/** Robot hits since placement (one per robot per tick). */
	UFUNCTION(BlueprintPure, Category = "Turret|Flame")
	int32 GetHitCount() const { return FlameHitCount; }

	/** True while the flame is on: armed, a robot locked and the auto-fire firing. */
	UFUNCTION(BlueprintPure, Category = "Turret|Flame")
	bool IsSpraying() const;

	/** Material given to the flame look at BeginPlay (null = mesh default). */
	UMaterialInterface* GetFlameMaterial() const { return FlameMaterial; }

	/** The placeholder flame look. */
	URRFlameLookComponent* GetFlameLook() const { return FlameLook; }

	/** ARRTurret::Tick (targeting, head, auto-fire), then moves the flame look onto the cone and turns it on or off. */
	virtual void Tick(float DeltaSeconds) override;

protected:
	/** Gives FlameMaterial to the flame look; the look is hidden while the blob shadow fits the body meshes. */
	virtual void BeginPlay() override;

	/** One flame tick: head turned to the locked robot, then the damage spec applied once to every FindFlameTargets robot; skipped without a valid target. */
	virtual void FireOnce() override;

	/** Placeholder flame look (material set in BP_FlameTurret). */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<URRFlameLookComponent> FlameLook;

	/** Material of the flame puffs (BP_FlameTurret: M_FlamePuff); None = mesh default. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Turret|Flame")
	TObjectPtr<UMaterialInterface> FlameMaterial;

	/** Robot hits since placement. */
	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category = "Turret|Flame")
	int32 FlameHitCount = 0;
};
