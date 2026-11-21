// Rogue Rigs - cell type of the arena grid and of a layout file, shared by the grid and the layout data (task-206-02).

#pragma once

#include "CoreMinimal.h"
#include "RRCellType.generated.h"

/** Content of one grid cell, as read from the layout file. Unlisted cells are Floor. */
UENUM(BlueprintType)
enum class ERRCellType : uint8
{
	/** Open floor: floor instance, no block. */
	Floor,
	/** Outside the asteroid: no floor, no block. */
	Void,
	/** Rock block standing on floor. */
	Rock,
	/** Ore block standing on floor. */
	Ore,
	/** Healing ore block standing on floor. */
	HealOre,
	/** Special ore block standing on floor. */
	SpecialOre,
	/** Barrel block standing on floor. */
	Barrel,
	/** The miner's start cell: open floor. */
	Spawn,
	/**
	 * One cell of a 2 x 2 armored crate (task-557, objective-variants): placed at build on layout floor, never in a layout file.
	 * A block that the drone cannot dig and shots do not damage; only an explosion (or the extractor) opens the whole crate.
	 */
	ArmoredCrate,
	/**
	 * One cell of a 2 x 2 black box (task-558, rules of task-577, objective-variants): a Rig wreck placed at build, never in a
	 * layout file. The drone does not dig it; shots and explosions lower the health of the whole box (ARRArenaGrid::DamageBlackBox)
	 * and at 0 it breaks apart, counts and pops its data chip.
	 */
	BlackBox
};
