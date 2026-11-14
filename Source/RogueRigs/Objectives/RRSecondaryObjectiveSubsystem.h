// Rogue Rigs - secondary objective of a level (task-557, objective-variants): drawn type, counter, completion and the luck reward.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/WorldSubsystem.h"
#include "Objectives/RRSecondaryObjectiveRow.h"
#include "RRSecondaryObjectiveSubsystem.generated.h"

/** Secondary objective type of a level. Only the types built so far can be drawn (task-557: armored crates; task-558: black boxes; task-559: special barrels). */
UENUM(BlueprintType)
enum class ERRSecondaryObjectiveType : uint8
{
	/** No secondary objective this level (no item placed, or no grid). */
	None,
	/** Open armored crates with explosions (ARRArenaGrid crates). */
	ArmoredCrates,
	/** Dig out black boxes buried in rock and pick up their data chips (ARRArenaGrid black boxes, task-558). */
	BlackBoxes,
	/** Find and destroy the marked special barrels hidden in walls and rock masses (ARRArenaGrid special barrels, task-559). */
	SpecialBarrels
};

/** Fired when the counter changes (and once at Begin): type, items done, items to do. */
DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FRROnSecondaryObjectiveChangedSignature, ERRSecondaryObjectiveType, Type, int32, Count, int32, Target);

/** Fired once when the objective is finished: type, luck given for the rest of the run. */
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FRROnSecondaryObjectiveCompletedSignature, ERRSecondaryObjectiveType, Type, float, LuckReward);

/**
 * Optional counted objective of the current level (objective-variants "Secondary objective", owner 2026-11-14, provisional).
 * One per world: the arena grid draws the type at build (DrawType), places its items and calls Begin with the items placed;
 * each finished item calls ReportItemDone. At TargetCount (SecondaryObjectives.csv, capped at the items placed) the objective
 * completes once: the miner gets LuckReward luck as a player stat card (URRUpgradeComponent::ApplyUpgrade, so it is kept in the
 * picked cards and replayed on the next levels of the run), then OnCompleted fires (HUD banner). It never touches the alert
 * bar; unfinished at the end of the level it gives nothing. Event driven, no tick.
 */
UCLASS()
class ROGUERIGS_API URRSecondaryObjectiveSubsystem : public UWorldSubsystem
{
	GENERATED_BODY()

public:
	/** CSV of the secondary objective rows, Content-relative. */
	static const TCHAR* TablePath;

	/** Types that can be drawn now, in a fixed order (ArmoredCrates, BlackBoxes, SpecialBarrels). */
	static TArray<ERRSecondaryObjectiveType> GetBuiltTypes();

	/** Deterministic draw among GetBuiltTypes for a run level (1-based) and a seed: same level and seed, same type. */
	static ERRSecondaryObjectiveType DrawType(int32 LevelIndex, int32 Seed);

	/** Row name of Type in SecondaryObjectives.csv (ArmoredCrates); NAME_None for None. */
	static FName GetRowName(ERRSecondaryObjectiveType Type);

	/** Reads the row of Type; false (logged) when the table or the row is missing. */
	static bool GetRow(ERRSecondaryObjectiveType Type, FRRSecondaryObjectiveRow& OutRow);

	/**
	 * Starts the objective of this level: Type with ItemsPlaced items (0 or None = no objective). Resets the counter, reads the
	 * row (label, target capped at ItemsPlaced, luck reward), logs and broadcasts OnChanged. A new call replaces the previous one.
	 */
	void Begin(ERRSecondaryObjectiveType Type, int32 ItemsPlaced);

	/** One item of Type finished (a crate opened, a black box data chip picked up): counts it when Type is the active type; completes at the target. */
	void ReportItemDone(ERRSecondaryObjectiveType Type);

	UFUNCTION(BlueprintPure, Category = "Secondary Objective")
	ERRSecondaryObjectiveType GetType() const { return Type; }

	/** True while a secondary objective exists this level (finished or not). */
	UFUNCTION(BlueprintPure, Category = "Secondary Objective")
	bool IsActive() const { return Type != ERRSecondaryObjectiveType::None && Target > 0; }

	UFUNCTION(BlueprintPure, Category = "Secondary Objective")
	int32 GetCount() const { return Count; }

	UFUNCTION(BlueprintPure, Category = "Secondary Objective")
	int32 GetTarget() const { return Target; }

	/** Items placed this level (armored crates: 4). */
	UFUNCTION(BlueprintPure, Category = "Secondary Objective")
	int32 GetItemsPlaced() const { return ItemsPlaced; }

	UFUNCTION(BlueprintPure, Category = "Secondary Objective")
	bool IsCompleted() const { return bCompleted; }

	/** HUD label of the active type (ARMORED CRATES); empty when none. */
	UFUNCTION(BlueprintPure, Category = "Secondary Objective")
	FText GetLabel() const { return Label; }

	/** Counter text: "ARMORED CRATES 0/3"; empty when none. */
	UFUNCTION(BlueprintPure, Category = "Secondary Objective")
	FText GetCounterText() const;

	/** Luck the objective gives when finished (row LuckReward). */
	UFUNCTION(BlueprintPure, Category = "Secondary Objective")
	float GetLuckReward() const { return LuckReward; }

	/** True once the luck card reached the miner (false when completed without a miner: logged). */
	bool WasRewardGranted() const { return bRewardGranted; }

	UPROPERTY(BlueprintAssignable, Category = "Secondary Objective")
	FRROnSecondaryObjectiveChangedSignature OnChanged;

	UPROPERTY(BlueprintAssignable, Category = "Secondary Objective")
	FRROnSecondaryObjectiveCompletedSignature OnCompleted;

protected:
	virtual bool DoesSupportWorldType(const EWorldType::Type WorldType) const override;

	/** Gives the luck card to the player's miner; false (logged) without one. */
	bool GrantLuckReward();

	ERRSecondaryObjectiveType Type = ERRSecondaryObjectiveType::None;
	int32 Count = 0;
	int32 Target = 0;
	int32 ItemsPlaced = 0;
	float LuckReward = 0.f;
	FText Label;
	bool bCompleted = false;
	bool bRewardGranted = false;
};
