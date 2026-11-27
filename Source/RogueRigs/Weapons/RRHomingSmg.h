// Rogue Rigs - homing SMG: locks the nearest robots during its reload, then empties its magazine in one staggered homing salvo.

#pragma once

#include "CoreMinimal.h"
#include "Weapons/RRWeapon.h"
#include "RRHomingSmg.generated.h"

class ARREnemy;
class ARRArenaGrid;
class ARRLockMarker;
class ARRHomingBullet;

/** One robot locked by the homing SMG: the robot and its pool life (a robot reused from the pool is not the locked one). */
USTRUCT()
struct FRRHomingLock
{
	GENERATED_BODY()

	/** Locked robot. */
	UPROPERTY()
	TWeakObjectPtr<ARREnemy> Robot;

	/** ARREnemy::GetPoolLifeCount of Robot when locked. */
	int32 Life = 0;

	/** Last location seen of the robot (aim of a slot left without any robot). */
	FVector LastLocation = FVector::ZeroVector;
};

/**
 * Homing SMG (task-600, homing-smg gdd, sys-weapons). An auto weapon with its own CSV row HomingSmg; it ignores the aim.
 * Cycle: the lock is the reload (ReloadTime / ReloadSpeed, so reload-speed upgrades shorten it); after acquisition it starts with a
 * lock (magazine emptied). During the lock, each frame the lock candidates are the up to MaxLockTargets nearest living robots within
 * Range of the lock origin (the miner, or the shot origin without a miner) with no block cell between (ARRArenaGrid::HasLineOfSight);
 * each shows a lock marker (LockMarkerClass). While there is no candidate, the lock starts over (URRAutoFireComponent::RestartReload):
 * no salvo without a robot in range. At the lock end the candidates are frozen as the salvo slots (a robot coming closer later does
 * not change them); when there is none at that moment the magazine is emptied again and a new lock starts.
 * Salvo: the auto-fire empties the magazine one bullet per 1 / FireRate s; shot k goes to slot k mod slots (round-robin, 3 each over 5
 * robots with 15 rounds), from the shot placement of ARRWeapon (hand weapon Muzzle), turned toward its robot, as an ARRHomingBullet
 * that homes on it (MaxHits = Pierce, stopped by rock, lifetime HomingLifetimeScale x Range / ProjectileSpeed). When a slot's robot
 * died or left for the pool, the slot takes the nearest robot not locked (same range and sight rule), else the nearest living robot
 * (locked ones included); with none, the bullet flies straight toward the slot's last seen location. The last bullet empties the
 * magazine: the reload, so the next lock, starts.
 * No overkill (task-615, homing-smg no_overkill): before each bullet, a robot is doomed when the non-crit damage of this weapon's
 * bullets in flight committed to it (ARRHomingBullet::GetCommittedTarget) reaches its Health + Shield; the bullet goes to the next
 * slot in the round-robin whose robot is not doomed (a dead slot's replacement skips doomed robots too). When every slot is doomed the
 * salvo ends early: the magazine is emptied, so the reload (the next lock) starts. A bullet stopped by rock or at the end of its
 * lifetime is destroyed and commits nothing. `log LogRRHomingSmg Verbose` logs each bullet's target, committed damage and health.
 */
UCLASS(Blueprintable)
class ROGUERIGS_API ARRHomingSmg : public ARRWeapon
{
	GENERATED_BODY()

public:
	/** Sets StatsRowName to HomingSmg and ProjectileClass to ARRHomingBullet; ticks after physics (markers follow the robots). */
	ARRHomingSmg(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());

	/** ARRWeapon::Acquire, then binds the lock events and empties the magazine so the first event is a lock. */
	virtual bool Acquire(ARRMiner* InOwnerMiner) override;

	/** Largest number of robots locked at once (5, owner 2026-11-26). */
	int32 GetMaxLockTargets() const { return MaxLockTargets; }

	/** True while the lock runs (the auto-fire reload). */
	bool IsLocking() const;

	/** Current lock candidates (during the lock), nearest first. */
	TArray<ARREnemy*> GetLockCandidates() const;

	/** Robots of the salvo slots (frozen at the lock end), null for a slot without a robot; empty outside a salvo. */
	TArray<ARREnemy*> GetLockedTargets() const;

	/** Shots fired in the current salvo. */
	int32 GetSalvoShotCount() const { return SalvoShotIndex; }

	/**
	 * Robot of salvo slot Slot: its locked robot while alive; else the nearest robot not locked (range and sight rule of the lock),
	 * else the nearest living robot in range and sight, stored in the slot. Null when none (or Slot is not a slot of the current salvo:
	 * then the nearest robot by the same rule, not stored). Used by FireOnce and by the bullets whose target died.
	 */
	ARREnemy* ResolveSlotTarget(int32 Slot);

	/** Non-crit damage of this weapon's bullets in flight committed to Robot (each bullet's GetCommittedTarget); 0 for null. */
	float GetCommittedDamage(const ARREnemy* Robot) const;

	/** True when Robot's committed damage (GetCommittedDamage, > 0) reaches its remaining health (Health + Shield). */
	bool IsDoomed(const ARREnemy* Robot) const;

	/** Health + Shield of Robot; 0 for null or without a health set. */
	static float GetRemainingHealth(const ARREnemy* Robot);

	/** Lock markers spawned so far (at most MaxLockTargets), for tests. */
	const TArray<TObjectPtr<ARRLockMarker>>& GetLockMarkers() const { return LockMarkers; }

	/** Up to MaxLockTargets lockable robots (alive, within Range of the lock origin, in grid sight), nearest first. */
	TArray<ARREnemy*> FindLockCandidates() const;

protected:
	/** Updates the lock candidates (restarting the lock while there is none) and places the lock markers. */
	virtual void Tick(float DeltaSeconds) override;

	/** Hides and destroys the markers. */
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

	/** One bullet of the salvo to the robot of slot (shot index mod slots), see the class comment. */
	virtual void FireOnce() override;

	/** Lock end: freezes the candidates as the salvo slots; none = magazine emptied, a new lock follows. */
	UFUNCTION()
	void HandleLockFinished();

	/** Lock start (the reload after the last bullet): clears the salvo slots. */
	UFUNCTION()
	void HandleLockStarted(float Duration);

	/** Where the lock and its range are measured from: the owning miner's location, else the shot origin. */
	FVector GetLockOrigin() const;

	/** True for a robot that can be locked now: alive, not pooled idle, within Range of the lock origin, in grid sight. */
	bool IsLockable(const ARREnemy* Robot) const;

	/** True when Lock still holds its robot alive (same pool life, not dead, not pooled idle). */
	static bool IsLockAlive(const FRRHomingLock& Lock);

	/**
	 * Nearest lockable robot not in the alive slots, else the nearest lockable robot; null when none. With bSkipDoomed, doomed
	 * robots (IsDoomed) are left out of both.
	 */
	ARREnemy* FindReplacement(bool bSkipDoomed) const;

	/** Shows one marker per robot in Robots (spawned on demand), hides the others. */
	void PlaceMarkers(const TArray<ARREnemy*>& Robots);

	/** Arena grid for the sight rule: the miner's, else the world's. */
	const ARRArenaGrid* GetGrid() const;

	/** Largest number of robots locked at once (owner 2026-11-26: the 5 nearest). */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Weapon|Homing", meta = (ClampMin = 1))
	int32 MaxLockTargets = 5;

	/** Bullet lifetime = this x Range / ProjectileSpeed: a curving bullet flies farther than a straight one to reach a robot at Range. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Weapon|Homing", meta = (ClampMin = 1))
	float HomingLifetimeScale = 1.5f;

	/** Marker shown on each locked robot (BP_LockMarker in BP_HomingSmg; the native ARRLockMarker has no mesh). None = no marker. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Weapon|Homing")
	TSubclassOf<ARRLockMarker> LockMarkerClass;

	/** Lock candidates of the current lock, nearest first (refreshed each frame during the lock). */
	UPROPERTY(Transient)
	TArray<FRRHomingLock> Candidates;

	/** Salvo slots, frozen at the lock end; empty during the lock. */
	UPROPERTY(Transient)
	TArray<FRRHomingLock> Slots;

	/** Shots fired in the current salvo. */
	int32 SalvoShotIndex = 0;

	/** Slot the next shot tries first (round-robin; doomed slots are passed over). */
	int32 NextSlot = 0;

	/** Bullets fired by this weapon, pruned before each shot; the ones still flying carry the committed damage. */
	TArray<TWeakObjectPtr<ARRHomingBullet>> InFlightBullets;

	/** Lock markers spawned so far. */
	UPROPERTY(Transient)
	TArray<TObjectPtr<ARRLockMarker>> LockMarkers;
};
