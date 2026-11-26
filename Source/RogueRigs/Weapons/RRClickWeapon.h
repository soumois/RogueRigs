// Rogue Rigs - click weapon: a miner weapon used by a mouse click (or a gamepad trigger), one charge per press, charges recharge one at a time.

#pragma once

#include "CoreMinimal.h"
#include "Weapons/RRWeapon.h"
#include "RRClickWeapon.generated.h"

/** Fired when the charge count, the maximum or the recharge state changes: charges ready, maximum, duration of the running recharge (0 = none). */
DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FRROnClickChargesChangedSignature, int32, Charges, int32, MaxCharges, float, RechargeDuration);

/**
 * Click weapon (task-596, weapons-index, sys-weapons): a weapon of the miner that never fires on its own (bStartFiringOnAcquire off,
 * auto-fire tick off). The miner binds its first click weapon acquired to the left click and the second to the right click
 * (ARRMiner::UseClickWeapon; gamepad right / left trigger), and owns at most ARRMiner::GetMaxClickWeapons of them (new-weapon card
 * filter). Charges = the Ammo attribute, maximum = MagazineSize. UseClick (one call per press, no repeat while held) does nothing
 * without a ready charge; else ActivateClick does the weapon's action and, when it succeeded, one charge is spent
 * (URRGE_ConsumeAmmo), the recharge starts and HandleClickUsed runs. Recharge (Tick, AdvanceRecharge): while Charges < MaxCharges one
 * charge recharges at a time over ReloadTime / ReloadSpeed seconds (ReloadSpeed <= 0 = never), then Ammo + 1; a MagazineSize upgrade
 * starts one. Default ActivateClick fires one shot (ARRWeapon::FireOnce); the turret launcher places a turret instead.
 */
UCLASS(Abstract)
class ROGUERIGS_API ARRClickWeapon : public ARRWeapon
{
	GENERATED_BODY()

public:
	/** Ticks (recharge); no auto-fire. */
	ARRClickWeapon(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());

	/**
	 * One press of this weapon's click: false (nothing spent) without a ready charge or when ActivateClick fails; else one charge
	 * is spent, the recharge starts if none runs, OnClickChargesChanged is broadcast, HandleClickUsed runs and true is returned.
	 */
	UFUNCTION(BlueprintCallable, Category = "Weapon|Click")
	bool UseClick();

	/** Charges ready now (Ammo rounded down). */
	UFUNCTION(BlueprintPure, Category = "Weapon|Click")
	int32 GetCharges() const;

	/** Maximum charges (MagazineSize rounded down). */
	UFUNCTION(BlueprintPure, Category = "Weapon|Click")
	int32 GetMaxCharges() const;

	/** True while a charge is recharging. */
	UFUNCTION(BlueprintPure, Category = "Weapon|Click")
	bool IsRecharging() const { return bRecharging; }

	/** Seconds left on the running recharge (0 when none). */
	UFUNCTION(BlueprintPure, Category = "Weapon|Click")
	float GetRechargeRemaining() const { return bRecharging ? RechargeRemaining : 0.f; }

	/** Duration of one charge's recharge: ReloadTime / ReloadSpeed (0 when ReloadSpeed <= 0: never recharges). */
	UFUNCTION(BlueprintPure, Category = "Weapon|Click")
	float GetRechargeDuration() const;

	/** Progress of the running recharge, 0..1 (0 when none). */
	UFUNCTION(BlueprintPure, Category = "Weapon|Click")
	float GetRechargeProgress() const;

	/** Uses since BeginPlay (successful UseClick calls). */
	UFUNCTION(BlueprintPure, Category = "Weapon|Click")
	int32 GetClickUses() const { return ClickUses; }

	/** Advances the recharge by DeltaSeconds (one charge at a time; leftover time carries to the next charge). Called by Tick; tests may call it. */
	void AdvanceRecharge(float DeltaSeconds);

	/** Advances the recharge. */
	virtual void Tick(float DeltaSeconds) override;

	/** Broadcast when the charges, their maximum or the recharge state change (HUD). */
	UPROPERTY(BlueprintAssignable, Category = "Weapon|Click")
	FRROnClickChargesChangedSignature OnClickChargesChanged;

protected:
	/** The weapon's action for one press, a charge being ready (not spent yet). Default: one shot (CanFireShot, FireOnce). False = nothing done, nothing spent. */
	virtual bool ActivateClick();

	/** Runs after a successful use, once the charge is spent and the charges broadcast (the turret launcher broadcasts OnTurretPlaced). */
	virtual void HandleClickUsed() {}

	/** Starts a recharge when charges are missing and none runs; stops it when full (no broadcast). */
	void RefreshRecharge();

	/** Broadcasts OnClickChargesChanged when the charges, the maximum or the recharge state differ from the last broadcast (bForce: always). */
	void BroadcastChargesIfChanged(bool bForce = false);

	/** True while a charge is recharging. */
	bool bRecharging = false;

	/** Seconds left on the running recharge. */
	float RechargeRemaining = 0.f;

	/** Charges sent by the last OnClickChargesChanged (-1 before the first). */
	int32 LastBroadcastCharges = -1;

	/** Maximum sent by the last OnClickChargesChanged (-1 before the first). */
	int32 LastBroadcastMaxCharges = -1;

	/** Recharge state sent by the last OnClickChargesChanged. */
	bool bLastBroadcastRecharging = false;

	/** Successful uses since BeginPlay. */
	int32 ClickUses = 0;
};
