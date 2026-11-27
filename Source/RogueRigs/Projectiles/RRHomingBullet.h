// Rogue Rigs - homing bullet: the homing SMG bullet, turning in flight toward the robot it was fired at.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/ProjectileMovementComponent.h"
#include "Projectiles/RRProjectile.h"
#include "RRHomingBullet.generated.h"

class ARREnemy;
class ARRHomingSmg;

/**
 * Movement of a homing bullet (task-600): the projectile movement, plus a flat steering each movement step. The velocity keeps its
 * speed and stays horizontal; its yaw turns toward the owning ARRHomingBullet's target (GetSteerPoint) by at most TurnRateDeg x step.
 * Without a target the bullet flies straight on.
 */
UCLASS()
class ROGUERIGS_API URRHomingMovementComponent : public UProjectileMovementComponent
{
	GENERATED_BODY()

public:
	/** Largest yaw turn in degrees per second toward the target. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Homing", meta = (ClampMin = 0))
	float TurnRateDeg = 540.f;

protected:
	/** Base velocity (no gravity, MaxSpeed), then turned toward the steer point in yaw, speed kept, Z = 0. */
	virtual FVector ComputeVelocity(FVector InitialVelocity, float DeltaTime) const override;
};

/**
 * Bullet of the homing SMG (task-600, homing-smg gdd, sys-projectiles). Same collision, damage, pierce and rock stop as ARRProjectile;
 * its movement (URRHomingMovementComponent) turns it toward its target robot in flight. The weapon sets the target at spawn
 * (SetHomingTarget: the robot of its salvo slot); when that robot dies or leaves for the actor pool, the bullet asks the weapon for
 * the slot's new robot (ARRHomingSmg::ResolveSlotTarget: the nearest robot not locked, else the nearest living one), and flies straight
 * when there is none. Concrete, so the native SMG fires without a Blueprint (no mesh: invisible); subclass in Blueprint
 * (BP_HomingSmgBullet) for the look.
 */
UCLASS(Blueprintable)
class ROGUERIGS_API ARRHomingBullet : public ARRProjectile
{
	GENERATED_BODY()

public:
	/** Replaces the projectile movement with URRHomingMovementComponent. */
	ARRHomingBullet(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());

	/** Target robot (Robot, null = straight flight) and the salvo slot of Weapon it belongs to (for the retarget on death). */
	void SetHomingTarget(ARRHomingSmg* Weapon, int32 Slot, ARREnemy* Robot);

	/** Current target robot, null when none (it died and nothing replaced it, or straight flight). */
	ARREnemy* GetHomingTarget() const;

	/** Salvo slot of the weapon this bullet was fired for (INDEX_NONE when none). */
	int32 GetHomingSlot() const { return HomingSlot; }

	/**
	 * Robot this bullet's damage is committed to (task-615 no overkill): its live target, not yet hit by this bullet; null when the
	 * bullet is spent or being destroyed, flies straight, or its target died or was already hit (pierce).
	 */
	ARREnemy* GetCommittedTarget() const;

	/** Non-crit damage this bullet carries (ARRProjectile::GetCarriedDamage). */
	float GetCommittedDamage() const { return GetCarriedDamage(); }

	/**
	 * Point the bullet steers to: the target robot's location, after replacing a dead or pooled target through the weapon slot.
	 * False when there is no target (straight flight). Called by the movement each step.
	 */
	bool GetSteerPoint(FVector& OutPoint) const;

protected:
	/** Weapon that fired this bullet. */
	TWeakObjectPtr<ARRHomingSmg> HomingWeapon;

	/** Salvo slot of HomingWeapon (round-robin index of the locked robot). */
	int32 HomingSlot = INDEX_NONE;

	/** Target robot (mutable: replaced on death from the const steering query). */
	mutable TWeakObjectPtr<ARREnemy> HomingTarget;

	/** Pool life of HomingTarget when set: a robot reused from the pool is a new robot, not this target. */
	mutable int32 HomingTargetLife = 0;

	/** True once the bullet has no target and no replacement: it flies straight on (no more queries). True until SetHomingTarget. */
	mutable bool bStraight = true;
};
