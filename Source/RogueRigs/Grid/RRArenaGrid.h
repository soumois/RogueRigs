// Rogue Rigs - arena grid actor: loads a layout JSON, builds floor and block instances, and owns terrain damage and destruction.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Grid/RRCellType.h"
#include "RRArenaGrid.generated.h"

class ARRArmoredCrate;
class ARRBlackBox;
class ARRRareOreVein;
class ARRPickup;
class URRBarrelSource;
class URRBlobShadowComponent;
class URRGroundTelegraphComponent;
class UHierarchicalInstancedStaticMeshComponent;
class UInstancedStaticMeshComponent;
class UMaterialInterface;
class UPrimitiveComponent;
class USceneComponent;
class UStaticMesh;
class UStaticMeshComponent;
struct FHitResult;
struct FRROreTypeRow;
struct FRRLayoutData;

/** What damaged or destroyed a block: the four terrain-breaking sources (destruction-rules), plus shots, which only break barrels. */
UENUM(BlueprintType)
enum class ERRTerrainDamageSource : uint8
{
	/** The drone's cutting laser (dig). */
	Drone,
	/** An exploding barrel. */
	Barrel,
	/** An exploding kamikaze robot. */
	Kamikaze,
	/** Projectiles: only barrels take shot damage (BarrelShotHealth); the barrel then explodes. */
	Shot,
	/**
	 * The extractor set on the ground (arrival and extraction landing, task-372-01): ARRArenaGrid::ClearExtractorFootprint.
	 * Breaks a touched deposit whole, its pickups appear at rest on their cells (no pop), and a barrel is removed without exploding.
	 */
	Extractor
};

/** Counts of one ARRArenaGrid::ClearExtractorFootprint call (task-372-01), by block type; logged once per extractor placement. */
USTRUCT(BlueprintType)
struct FRRFootprintClearResult
{
	GENERATED_BODY()

	/** Rock blocks destroyed (inside the footprint, or in a deposit broken whole). */
	UPROPERTY(BlueprintReadOnly, Category = "Grid|Destruction")
	int32 Rock = 0;

	/** Ore blocks destroyed. */
	UPROPERTY(BlueprintReadOnly, Category = "Grid|Destruction")
	int32 Ore = 0;

	/** Heal ore blocks destroyed. */
	UPROPERTY(BlueprintReadOnly, Category = "Grid|Destruction")
	int32 HealOre = 0;

	/** Special ore blocks destroyed. */
	UPROPERTY(BlueprintReadOnly, Category = "Grid|Destruction")
	int32 SpecialOre = 0;

	/** Barrels removed (never exploded). */
	UPROPERTY(BlueprintReadOnly, Category = "Grid|Destruction")
	int32 Barrel = 0;

	/** Blocks of the counts above that lie outside the footprint: the other blocks of the deposits it broke whole. */
	UPROPERTY(BlueprintReadOnly, Category = "Grid|Destruction")
	int32 OutsideFootprint = 0;

	/** Deposits (ore or heal vein) broken whole. */
	UPROPERTY(BlueprintReadOnly, Category = "Grid|Destruction")
	int32 Deposits = 0;

	/** Pickups requested at rest on the floor (ore chunks and heal pickups). */
	UPROPERTY(BlueprintReadOnly, Category = "Grid|Destruction")
	int32 Pickups = 0;

	/** Every block destroyed or removed (sum of the type counts). */
	int32 GetTotal() const { return Rock + Ore + HealOre + SpecialOre + Barrel; }
};

/**
 * One visual type in one chunk of ChunkCells x ChunkCells cells: its rendering HISM (floor slabs, barrels, and the crystal
 * clusters of ore and heal ore since task-230-08), its hidden collision ISM (block types only) and the instance index -> cell
 * map shared by both. Rock and special ore cells have no per-cell rendering instance since task-230-07 (dual-grid rock pieces
 * draw them, FRRGridPieceVisual): their visual holds the collision ISM alone. Components are created when the chunk first holds an instance.
 */
USTRUCT()
struct FRRGridChunkVisual
{
	GENERATED_BODY()

	/** Visual type: Floor (floor slabs, every non-void cell) or a block type. */
	UPROPERTY()
	ERRCellType MapKey = ERRCellType::Floor;

	/** Chunk coordinates (cell / ChunkCells). */
	UPROPERTY()
	FIntPoint Chunk = FIntPoint::ZeroValue;

	/** Rendering HISM of this type in this chunk; null until the chunk holds one instance, and always null for rock and special ore (ARRArenaGrid::HasCellRenderInstance). */
	UPROPERTY()
	TObjectPtr<UHierarchicalInstancedStaticMeshComponent> Render;

	/** Hidden collision ISM of this block type in this chunk, instance for instance with Render when both exist; null for Floor (the floor HISM collides). */
	UPROPERTY()
	TObjectPtr<UInstancedStaticMeshComponent> Collision;

	/** Cell of each instance, in instance order (Render and Collision share it). Kept in sync with remove-at-swap of both components. */
	UPROPERTY()
	TArray<FIntPoint> InstanceCells;
};

/**
 * Dual-grid rock piece shapes (rock-render-piece-set): one piece per cell corner, chosen by which of the 4 cells around the
 * corner are solid (rock, ore, heal ore, special ore). Rotations by 90 degree steps cover the 15 non-empty cases.
 */
UENUM(BlueprintType)
enum class ERRRockPieceShape : uint8
{
	/** 4 solid cells: flat top, no outline. */
	Full,
	/** 2 solid cells on one side. */
	Edge,
	/** 1 solid cell (convex corner). */
	Outer,
	/** 3 solid cells (concave corner). */
	Inner,
	/** 2 opposite solid cells (joined saddle). */
	Diagonal
};

/** Piece sets of the dual grid: intact pieces, and broken pieces (own ISMs) around damaged cells (task-230-08). */
UENUM(BlueprintType)
enum class ERRRockPieceSet : uint8
{
	/** Intact pieces (RockPieceMeshes). */
	Intact,
	/** Broken pieces (RockPieceBrokenMeshes, fractured prisms): a corner switches to it as soon as one of its 4 cells has display damage above 0, and never switches back. */
	Broken
};

/**
 * Meshes of the dual-grid rock pieces, one list per shape; each entry is one variant (several supported, the variant of a
 * corner is chosen by a hash of the corner). Canonical orientation of the source meshes (SM_RockSlab.report.json): pivot at
 * the piece centre (a cell corner) on the floor top, RockPieceMeshSize wide, top at RockPieceMeshHeight. Null or empty
 * entries are tolerated: the instances are still placed and tracked, nothing is drawn.
 */
USTRUCT(BlueprintType)
struct FRRRockPieceMeshes
{
	GENERATED_BODY()

	/** Variants of the full piece (4 solid cells; Blender canonical rock corners A B C D). */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Rock Pieces")
	TArray<TObjectPtr<UStaticMesh>> Full;

	/** Variants of the edge piece (canonical rock corners B C, rock on +X). */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Rock Pieces")
	TArray<TObjectPtr<UStaticMesh>> Edge;

	/** Variants of the outer corner piece (canonical rock corner C). */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Rock Pieces")
	TArray<TObjectPtr<UStaticMesh>> Outer;

	/** Variants of the inner corner piece (canonical rock corners B C D, notch at A). */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Rock Pieces")
	TArray<TObjectPtr<UStaticMesh>> Inner;

	/** Variants of the diagonal piece (canonical rock corners A C). */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Rock Pieces")
	TArray<TObjectPtr<UStaticMesh>> Diagonal;

	/** Variant list of Shape. */
	const TArray<TObjectPtr<UStaticMesh>>& GetMeshes(ERRRockPieceShape Shape) const
	{
		switch (Shape)
		{
		case ERRRockPieceShape::Edge:     return Edge;
		case ERRRockPieceShape::Outer:    return Outer;
		case ERRRockPieceShape::Inner:    return Inner;
		case ERRRockPieceShape::Diagonal: return Diagonal;
		default:                          return Full;
		}
	}
};

/**
 * One rock piece ISM: one piece set, one shape, one variant, one chunk (rendering only, no collision). Holds the corner index
 * of each instance in instance order, kept in sync with remove-at-swap.
 */
USTRUCT()
struct FRRGridPieceVisual
{
	GENERATED_BODY()

	/** Piece set of every instance (intact or broken). */
	UPROPERTY()
	ERRRockPieceSet Set = ERRRockPieceSet::Intact;

	/** Shape of every instance. */
	UPROPERTY()
	ERRRockPieceShape Shape = ERRRockPieceShape::Full;

	/** Variant index of every instance (index in the shape's mesh list). */
	UPROPERTY()
	int32 Variant = 0;

	/** Chunk coordinates (corner / ChunkCells, clamped to the last chunk: a corner on a chunk line belongs to the higher chunk). */
	UPROPERTY()
	FIntPoint Chunk = FIntPoint::ZeroValue;

	/**
	 * Rendering ISM (remove at swap); null until the chunk holds one instance of this shape and variant. A plain ISM, not a HISM
	 * (task-230-14): a HISM removal leaves its render slot unmapped until the async tree rebuild, and that slot holds uninitialized
	 * instance data that the distance field and Lumen card scenes read (precision ensure, LumenMeshCards assert).
	 */
	UPROPERTY()
	TObjectPtr<UInstancedStaticMeshComponent> Render;

	/** Corner index (ARRArenaGrid::GetCornerIndex) of each instance, in instance order. */
	UPROPERTY()
	TArray<int32> InstanceCorners;
};

/**
 * One deposit crystal ISM (task-234-03): one block type (ore or heal ore), one mesh variant of its deposit mesh list, over the
 * whole grid (rendering only, no collision). One instance per standing deposit of that type and variant, at the deposit centre
 * on the block top. A plain ISM with remove-at-swap, as the rock pieces (task-230-14: a HISM removal leaves an uninitialized
 * render slot read by the distance field and Lumen card scenes).
 */
USTRUCT()
struct FRRGridDepositVisual
{
	GENERATED_BODY()

	/** Block type of every deposit drawn here (Ore or HealOre). */
	UPROPERTY()
	ERRCellType CellType = ERRCellType::Ore;

	/** Index of the mesh in the type's deposit mesh list (non-null entries only). */
	UPROPERTY()
	int32 Variant = 0;

	/** Rendering ISM (remove at swap); null when the build placed no deposit of this type and variant. */
	UPROPERTY()
	TObjectPtr<UInstancedStaticMeshComponent> Render;

	/** Deposit id (index in ARRArenaGrid::Deposits) of each instance, in instance order. */
	UPROPERTY()
	TArray<int32> InstanceDeposits;

	/** True when the instances carry the pulse phase and rate (task-257-02); false for a mesh whose rock slot would read them as shake (task-258-01). */
	UPROPERTY()
	bool bPulseData = false;
};

/**
 * One deposit: blocks of one type mined as one (ore-blocks, heal-ore). Ore table deposits are GroupSize x GroupSize squares
 * laid in veins at build (OreTypes.csv, task-552); layout veins (ore or heal ore cells written in the layout) are their 4-connected groups.
 * A deposit is identified by its id (index in ARRArenaGrid::Deposits), never by neighbouring blocks: deposits may touch.
 */
USTRUCT(BlueprintType)
struct FRRGridDeposit
{
	GENERATED_BODY()

	/** Ore type row (OreTypes.csv row name) the deposit was placed from, or the first row of its block type for a layout vein; None when no row matches. */
	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category = "Deposit")
	FName OreId;

	/** Block type of every cell of the deposit. */
	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category = "Deposit")
	ERRCellType CellType = ERRCellType::Ore;

	/** Every cell of the deposit as built (destroyed cells stay listed; GetDepositCells filters them). */
	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category = "Deposit")
	TArray<FIntPoint> Cells;

	/** Ore value of each chunk dropped by a block of this deposit (row ChunkValue; 1 without a row). */
	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category = "Deposit")
	int32 ChunkValue = 1;

	/** Health restored by each heal pickup dropped by a block of this deposit (row HealValue; 0 without a row). */
	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category = "Deposit")
	float HealValue = 0.f;

	/** Ore colour of the row (written into the instance custom data when bHasColor). */
	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category = "Deposit")
	FLinearColor Color = FLinearColor::White;

	/** True when an ore type row with a colour (alpha above 0) gave the deposit its colour. */
	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category = "Deposit")
	bool bHasColor = false;

	/** Pickup class of the ore type row (null = the grid's class of CellType). */
	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category = "Deposit")
	TSubclassOf<ARRPickup> PickupClass;

	/** Crystal slot material of the ore type row (null = the grid's material of CellType). */
	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category = "Deposit")
	TObjectPtr<UMaterialInterface> CrystalMaterial;

	/** True when the deposit came from the ore table placement (not from the layout file). */
	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category = "Deposit")
	bool bPlacedFromTable = false;

	/** Vein of the ore table placement the deposit belongs to (task-552: index in placement order, per ore type); INDEX_NONE for layout veins. */
	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category = "Deposit")
	int32 VeinId = INDEX_NONE;

	/**
	 * Pickups already popped from the deposit (task-235-01, loot over the dig): out of ARRArenaGrid::GetDepositPickupCount;
	 * kept when the dig stops, so digging again resumes. Runtime state, 0 at build.
	 */
	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category = "Deposit")
	int32 PoppedPickups = 0;

	/** Blocks of the deposit destroyed so far (runtime state, 0 at build): a block broken outright owes its own pickups. */
	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category = "Deposit")
	int32 BrokenBlocks = 0;
};

/** One block an explosion broke or queued for breaking (QueueDestroyCellsInRadius): a barrel whose fuse it only lit is not one. */
struct FRRExplosionBrokenBlock
{
	/** Cell of the block. */
	FIntPoint Cell = FIntPoint::ZeroValue;
	/** What the cell held before the explosion. */
	ERRCellType Type = ERRCellType::Rock;
};

/** One armored crate of the grid (task-557): four ArmoredCrate cells from MinCell to MinCell + (1, 1). */
USTRUCT(BlueprintType)
struct FRRGridArmoredCrate
{
	GENERATED_BODY()

	/** Lowest corner cell of the 2 x 2 crate. */
	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category = "Armored Crate")
	FIntPoint MinCell = FIntPoint::ZeroValue;

	/** Distance in cm from the crate centre to the nearest barrel centre at placement. */
	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category = "Armored Crate")
	float BarrelDistance = 0.f;

	/** True once an explosion opened it (its cells are Floor). */
	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category = "Armored Crate")
	bool bOpened = false;
};

/** One special barrel of the grid (task-559): a Barrel cell made from layout rock, marked with the company band and the white beacon. */
USTRUCT(BlueprintType)
struct FRRGridSpecialBarrel
{
	GENERATED_BODY()

	/** Its barrel cell. */
	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category = "Special Barrel")
	FIntPoint Cell = FIntPoint::ZeroValue;

	/** Rings of plain floor beyond its crate's overhang at placement (at least the row FreeCells, measured up to 12, task-578-07). */
	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category = "Special Barrel")
	int32 FreeCells = 0;

	/** True once its cell was destroyed (it exploded, or the extractor removed it). */
	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category = "Special Barrel")
	bool bDestroyed = false;
};

/**
 * One black box of the grid (task-558, rules of task-577): a square of BlackBox cells from MinCell, ARRArenaGrid::BlackBoxCells
 * on a side (4 x 4 since task-590, was 2 x 2), a Rig wreck with its own health (SecondaryObjectives.csv BlackBoxes Health), lowered by shots and explosions.
 */
USTRUCT(BlueprintType)
struct FRRGridBlackBox
{
	GENERATED_BODY()

	/** Lowest corner cell of the black box square (BlackBoxCells on a side). */
	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category = "Black Box")
	FIntPoint MinCell = FIntPoint::ZeroValue;

	/** Rings of plain floor all around the square at placement (at least the row FreeCells, measured up to 12, task-577). */
	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category = "Black Box")
	int32 FreeCells = 0;

	/** Health left (task-577): starts at MaxHealth, lowered by DamageBlackBox; the box breaks apart at 0. */
	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category = "Black Box")
	float Health = 0.f;

	/** Health at placement (the row Health, 150). */
	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category = "Black Box")
	float MaxHealth = 0.f;

	/** True once destroyed (health 0, or removed by the extractor): its cells are Floor, its data chip popped. */
	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category = "Black Box")
	bool bOpened = false;
};

/**
 * One rare ore vein of the grid (task-579): a SpecialOre cell made from layout rock in a wall along a path, marked by its display
 * actor (vein look and the blinking white beacon); the drone digs it like an ore deposit and it pops one rare ore shard.
 */
USTRUCT(BlueprintType)
struct FRRGridRareVein
{
	GENERATED_BODY()

	/** Its SpecialOre cell. */
	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category = "Rare Ore")
	FIntPoint Cell = FIntPoint::ZeroValue;

	/** Unit grid step from the vein to the open floor beside it ((1, 0), (-1, 0), (0, 1) or (0, -1)): the wall face it shows on. */
	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category = "Rare Ore")
	FIntPoint FloorSide = FIntPoint(1, 0);

	/** True once its cell was destroyed (dug, blown up, or removed by the extractor); its shard was popped then. */
	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category = "Rare Ore")
	bool bDug = false;
};

/** Fired once when an armored crate opens: crate id, source (Barrel, Kamikaze or Extractor). */
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FRROnArmoredCrateOpenedSignature, int32, CrateId, ERRTerrainDamageSource, Source);

/** Fired when a block takes terrain damage without necessarily being destroyed: cell, block type, damage applied (dig-seconds), source. */
DECLARE_DYNAMIC_MULTICAST_DELEGATE_FourParams(FRROnCellDamagedSignature, FIntPoint, Cell, ERRCellType, Type, float, Amount, ERRTerrainDamageSource, Source);

/** Fired once when a block is destroyed (the cell is Floor afterwards): cell, block type it had, source. */
DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FRROnCellDestroyedSignature, FIntPoint, Cell, ERRCellType, Type, ERRTerrainDamageSource, Source);

/**
 * Arena terrain built from a layout JSON (Content/RogueRigs/Data/Levels/<LayoutName>.json), or, on levels 2+ of a run, from
 * the layout the run subsystem prepared off the game thread (URRRunSubsystem::GetPreparedLayout, see LoadLayout).
 * Rebuilds in OnConstruction so the arena shows in the editor viewport, and again in BeginPlay so runtime
 * state (health, instance maps) always exists; OnConstruction is ignored once play has begun, so runtime
 * destruction is never wiped. Instances are split in chunks of ChunkCells x ChunkCells cells: one HISM per visual type
 * (floor and each block type) per chunk, created at build (FRRGridChunkVisual), so a destruction updates one small component;
 * the default-subobject HISMs and ISMs are empty templates that hold the per-type settings. Block HISMs only render, and each
 * block chunk HISM has a hidden collision ISM holding the same instances in the same order (same indices), always at rest, so
 * the dig shake moves the rendering only (see SetCellShaking). Floor HISMs render and collide. No grid component affects
 * navigation (robots use the flow field, the map has no navmesh). Grid origin is
 * the actor; the floor top is at the actor's Z; cell (x, y) center is at ((x + 0.5) * CellSize, (y + 0.5) * CellSize)
 * in actor space. A floor slab lies under every non-void cell (task-230-07). Rock display (dual grid, task-230-07): rock,
 * ore, heal ore and special ore cells have no per-cell rendering instance; one rock piece per cell corner (corner (x, y) at
 * (x * CellSize, y * CellSize)), chosen by its 4 surrounding cells, is drawn by per-chunk piece ISMs (one per piece set,
 * shape and variant, FRRGridPieceVisual); a destroyed cell rebuilds its 4 corner pieces. Collision stays one cube per cell.
 * Damage display (task-230-08): each piece carries per-quadrant custom data (damage, shake, marked, solid mask; layout at
 * PieceDamageCustomDataIndex) read by the piece material; a corner switches to the broken piece set at the first damage of
 * one of its cells; ore and heal ore cells also draw one crystal cluster each (OreCrystalMesh) in their own chunk HISMs, or,
 * when their type has deposit meshes (task-234-03), one crystal formation per deposit in the deposit crystal ISMs.
 * Terrain damage (dig) and destruction (explosions) go through ApplyTerrainDamage / DestroyCell / DestroyCellsInRadius.
 * Drops (task-235-01, loot over the dig): a deposit holds N = blocks x DestroyDropCount pickups (4 for a 2 x 2); while dug,
 * pickup k pops when the dig progress of the damaged block (all deposit blocks take the same drone damage) reaches k / N,
 * from the block it belongs to (Cells[k / DestroyDropCount]); a block destroyed outright owes its own share, and an explosion
 * pops all the remaining ones at once. Ore and heal ore blocks outside any deposit keep the former rule: one pickup per
 * multiple of DropInterval crossed while standing, DestroyDropCount when destroyed. Each pickup is worth its deposit's
 * ChunkValue / HealValue, spawned through URRPickupSubsystem (per-frame cap, queue).
 * Deposits (ore-blocks, owner 2026-10-10): the layout's ore and heal veins plus the OreTypes.csv deposits placed at build on
 * rock (BuildDeposits); every deposit has an id and is mined as one (GetDepositCells). Derive a Blueprint to assign meshes,
 * materials and pickup classes.
 */
UCLASS(Blueprintable)
class ROGUERIGS_API ARRArenaGrid : public AActor
{
	GENERATED_BODY()

public:
	/** Creates the root and the template components: one HISM per visual type and one hidden collision ISM per block type, none navigation relevant. Tick is enabled only while a block shakes. */
	ARRArenaGrid();

	/** Reloads the layout and rebuilds every instance. Runs on placement, move and property edit; ignored once play has begun. */
	virtual void OnConstruction(const FTransform& Transform) override;

	/** Advances barrel fuses, destroys queued explosion blocks under the frame budget and advances the jitter of shaking blocks. */
	virtual void Tick(float DeltaSeconds) override;

	/** World-space center of cell (X, Y) at floor-top height. Cells outside the grid are not clamped. */
	UFUNCTION(BlueprintPure, Category = "Grid")
	FVector GetCellCenter(int32 X, int32 Y) const;

	/** Radius in uu of the drawn barrel body (BarrelMesh bounds at its render scale, see GetBlockRenderTransform); half a cell without a BarrelMesh. Used by the aim laser to stop on the barrel itself (task-561). */
	float GetBarrelBodyRadius() const;

	/** Cell containing a world position (projected on the grid plane). May be outside the grid: check with GetCellType or IsBlockCell. */
	UFUNCTION(BlueprintPure, Category = "Grid")
	FIntPoint GetCellAtWorld(FVector WorldLocation) const;

	/**
	 * World-space center of the vertical face of the block in Cell that looks toward the neighbour Cell + Side,
	 * at half the block height above the floor top. Side is a unit grid step: (1, 0), (-1, 0), (0, 1) or (0, -1)
	 * (other values are reduced to their dominant axis). Does not check that Cell holds a block.
	 */
	UFUNCTION(BlueprintPure, Category = "Grid")
	FVector GetCellFaceCenter(FIntPoint Cell, FIntPoint Side) const;

	/** Edge length of one cell in uu. */
	UFUNCTION(BlueprintPure, Category = "Grid")
	float GetCellSize() const { return CellSize; }

	/** Layout file name without extension (Content/RogueRigs/Data/Levels/<LayoutName>.json); the run uses it for level 1 of a run started on this map. */
	const FString& GetLayoutName() const { return LayoutName; }

	/** Layout dimensions in cells (width, height); (0, 0) when no layout is loaded. */
	UFUNCTION(BlueprintPure, Category = "Grid")
	FIntPoint GetGridSize() const { return FIntPoint(GridWidth, GridHeight); }

	/** Height of a block above the floor top in uu. */
	UFUNCTION(BlueprintPure, Category = "Grid")
	float GetBlockHeight() const { return BlockHeight; }

	/** Top height above the floor top of the block in Cell: BarrelHeight for a barrel cell, BlockHeight otherwise. */
	float GetCellBlockTopHeight(FIntPoint Cell) const;

	/** Spawn cell read from the layout; (-1, -1) when no layout is loaded or it has no spawn. */
	UFUNCTION(BlueprintPure, Category = "Grid")
	FIntPoint GetSpawnCell() const;

	/** Current type of a cell (a destroyed block reads Floor); Void when outside the grid or when no layout is loaded. */
	UFUNCTION(BlueprintPure, Category = "Grid")
	ERRCellType GetCellType(FIntPoint Cell) const;

	/** True when the cell currently holds a block (rock, ore, heal ore, special ore, barrel). */
	UFUNCTION(BlueprintPure, Category = "Grid")
	bool IsBlockCell(FIntPoint Cell) const;

	/**
	 * Deposit of Cell (ore-blocks, heal-ore: a deposit is mined as one): when Cell belongs to a deposit, every block of that
	 * deposit still standing, Cell included (by deposit id, never by neighbouring blocks); otherwise Cell alone when it is a
	 * block, else nothing. Returns the count. The drone expands each dug cell with it.
	 */
	int32 GetDepositCells(FIntPoint Cell, TArray<FIntPoint>& OutCells) const;

	/** Id of the deposit holding the standing block in Cell (index into the deposit list); INDEX_NONE for any other cell. */
	UFUNCTION(BlueprintPure, Category = "Grid|Deposits")
	int32 GetDepositId(FIntPoint Cell) const;

	/** True when Cell is a standing block of a deposit placed from the ore table (consoles never mark those). */
	UFUNCTION(BlueprintPure, Category = "Grid|Deposits")
	bool IsTableDepositCell(FIntPoint Cell) const;

	/** Pickups a deposit holds in all (task-235-01): its block count x DestroyDropCount; 0 for an invalid id. */
	int32 GetDepositPickupCount(int32 DepositId) const;

	/** Deposit DepositId as built, or nullptr for an invalid id. */
	const FRRGridDeposit* GetDeposit(int32 DepositId) const { return Deposits.IsValidIndex(DepositId) ? &Deposits[DepositId] : nullptr; }

	/** Number of deposits built (layout veins and table deposits), destroyed ones included. */
	int32 GetDepositCount() const { return Deposits.Num(); }

	/** Number of deposits placed from the ore table row OreId at the last build. */
	UFUNCTION(BlueprintPure, Category = "Grid|Deposits")
	int32 GetPlacedDepositCount(FName OreId) const;

	/** Number of veins placed from the ore table row OreId at the last build (task-552). */
	UFUNCTION(BlueprintPure, Category = "Grid|Deposits")
	int32 GetPlacedVeinCount(FName OreId) const;

	// --- Armored crates (task-557, objective-variants; implementation in RRArenaGridCrates.cpp) ---

	/** Crate id of a standing crate cell; INDEX_NONE elsewhere (and once opened). */
	UFUNCTION(BlueprintPure, Category = "Grid|Armored Crates")
	int32 GetArmoredCrateId(FIntPoint Cell) const;

	/** Crates placed at the last build. */
	UFUNCTION(BlueprintPure, Category = "Grid|Armored Crates")
	int32 GetArmoredCrateCount() const { return ArmoredCrates.Num(); }

	/** Crates opened since the last build. */
	UFUNCTION(BlueprintPure, Category = "Grid|Armored Crates")
	int32 GetOpenedArmoredCrateCount() const;

	/** Crate CrateId, or null. */
	const FRRGridArmoredCrate* GetArmoredCrate(int32 CrateId) const { return ArmoredCrates.IsValidIndex(CrateId) ? &ArmoredCrates[CrateId] : nullptr; }

	/** World centre of crate CrateId on the floor top (the corner shared by its 4 cells); zero for a bad id. */
	UFUNCTION(BlueprintPure, Category = "Grid|Armored Crates")
	FVector GetArmoredCrateCenter(int32 CrateId) const;

	/** Display actor of crate CrateId (game worlds), or null. */
	ARRArmoredCrate* GetArmoredCrateActor(int32 CrateId) const;

	/** True for a block the drone may dig: every block but an armored crate cell (task-557) and a black box cell (task-577). */
	UFUNCTION(BlueprintPure, Category = "Grid")
	bool IsDiggableCell(FIntPoint Cell) const;

	/** See FRROnArmoredCrateOpenedSignature. */
	UPROPERTY(BlueprintAssignable, Category = "Grid|Armored Crates")
	FRROnArmoredCrateOpenedSignature OnArmoredCrateOpened;

	// --- Black boxes (task-558, objective-variants; implementation in RRArenaGridBlackBoxes.cpp) ---

	/** Black box id of a standing black box cell; INDEX_NONE elsewhere (and once opened). */
	UFUNCTION(BlueprintPure, Category = "Grid|Black Boxes")
	int32 GetBlackBoxId(FIntPoint Cell) const;

	/** Black boxes placed at the last build. */
	UFUNCTION(BlueprintPure, Category = "Grid|Black Boxes")
	int32 GetBlackBoxCount() const { return BlackBoxes.Num(); }

	/** Black boxes destroyed since the last build. */
	UFUNCTION(BlueprintPure, Category = "Grid|Black Boxes")
	int32 GetOpenedBlackBoxCount() const;

	/** Black box BlackBoxId, or null. */
	const FRRGridBlackBox* GetBlackBox(int32 BlackBoxId) const { return BlackBoxes.IsValidIndex(BlackBoxId) ? &BlackBoxes[BlackBoxId] : nullptr; }

	/** Side of a black box square in cells (BlackBoxCells, at least 1). */
	int32 GetBlackBoxCells() const { return FMath::Max(BlackBoxCells, 1); }

	/** Half width in uu of a black box footprint (GetBlackBoxCells() * CellSize / 2): its collision square, aim assist outline (task-590). */
	float GetBlackBoxHalfExtent() const { return 0.5f * GetBlackBoxCells() * CellSize; }

	/** World centre of black box BlackBoxId on the floor top (centre of its square of cells); zero for a bad id. */
	UFUNCTION(BlueprintPure, Category = "Grid|Black Boxes")
	FVector GetBlackBoxCenter(int32 BlackBoxId) const;

	/** Display actor of black box BlackBoxId (game worlds), or null. */
	ARRBlackBox* GetBlackBoxActor(int32 BlackBoxId) const;

	/** Data chip pickup class the black boxes pop (BP_PickupXPBig by default). */
	TSubclassOf<ARRPickup> GetBlackBoxChipClass() const { return BlackBoxChipClass; }

	/**
	 * Damage to black box BlackBoxId (task-577): lowers its health, shows the hit (damage number above it, ARRBlackBox::NotifyDamaged:
	 * white flash and health bar) and destroys it at 0 (DestroyBlackBox: it breaks apart, counts, pops its data chip). Returns true
	 * when this call destroyed it; false for a bad id, a destroyed box or Damage <= 0.
	 */
	UFUNCTION(BlueprintCallable, Category = "Grid|Black Boxes")
	bool DamageBlackBox(int32 BlackBoxId, float Damage, ERRTerrainDamageSource Source);

	/**
	 * Explosion damage to the black boxes (task-577, called by URRExplosionSubsystem::Explode with the row Damage): every standing
	 * black box with a cell centre within Radius (2D) of Center takes Damage once. Returns the number of boxes hit.
	 */
	int32 DamageBlackBoxesInRadius(FVector Center, float Radius, float Damage, ERRTerrainDamageSource Source);

	// --- Special barrels (task-559, objective-variants; implementation in RRArenaGridSpecialBarrels.cpp) ---

	/** Special barrel id of a standing special barrel cell; INDEX_NONE elsewhere (and once destroyed). */
	UFUNCTION(BlueprintPure, Category = "Grid|Special Barrels")
	int32 GetSpecialBarrelId(FIntPoint Cell) const;

	/** Special barrels placed at the last build. */
	UFUNCTION(BlueprintPure, Category = "Grid|Special Barrels")
	int32 GetSpecialBarrelCount() const { return SpecialBarrels.Num(); }

	/** Special barrels destroyed since the last build. */
	UFUNCTION(BlueprintPure, Category = "Grid|Special Barrels")
	int32 GetDestroyedSpecialBarrelCount() const;

	/** Special barrel SpecialBarrelId, or null. */
	const FRRGridSpecialBarrel* GetSpecialBarrel(int32 SpecialBarrelId) const { return SpecialBarrels.IsValidIndex(SpecialBarrelId) ? &SpecialBarrels[SpecialBarrelId] : nullptr; }

	/** Visual of special barrel SpecialBarrelId (a component of the grid: SpecialBarrelMesh, else the band and beacon marker), or null. */
	UStaticMeshComponent* GetSpecialBarrelMarker(int32 SpecialBarrelId) const;

	/** Rings around its cell that a special barrel crate overhangs: ceil((SpecialBarrelScale - 1) / 2) with SpecialBarrelMesh (1 at scale 2), else 0 (task-578-07). */
	int32 GetSpecialBarrelOverhangRings() const;

	/**
	 * Rest transform of the visual of the special barrel in Cell: SpecialBarrelMesh uniformly scaled from its bounds to fit one cell in
	 * width and BarrelHeight in height, bounds bottom centre on the cell centre at z 0; without SpecialBarrelMesh the barrel render transform.
	 */
	FTransform GetSpecialBarrelRenderTransform(FIntPoint Cell) const;

	/** Collision instance transform of a barrel cell: the block transform, widened and raised by SpecialBarrelScale for a special barrel drawn with SpecialBarrelMesh (task-578-06). */
	FTransform GetBarrelCollisionTransform(FIntPoint Cell) const;

	/** Half width in uu of the collision of the barrel in Cell (GetBarrelCollisionTransform): half a cell, SpecialBarrelScale times that for a special barrel. Aim assist outline (task-589). */
	float GetBarrelCollisionRadius(FIntPoint Cell) const;

	// --- Rare ore veins (task-579, objective-variants; implementation in RRArenaGridRareOre.cpp) ---

	/** Rare vein id of a standing rare vein cell; INDEX_NONE elsewhere (and once dug). */
	UFUNCTION(BlueprintPure, Category = "Grid|Rare Ore")
	int32 GetRareVeinId(FIntPoint Cell) const;

	/** Rare veins placed at the last build. */
	UFUNCTION(BlueprintPure, Category = "Grid|Rare Ore")
	int32 GetRareVeinCount() const { return RareVeins.Num(); }

	/** Rare veins dug (destroyed) since the last build. */
	UFUNCTION(BlueprintPure, Category = "Grid|Rare Ore")
	int32 GetDugRareVeinCount() const;

	/** Rare vein RareVeinId, or null. */
	const FRRGridRareVein* GetRareVein(int32 RareVeinId) const { return RareVeins.IsValidIndex(RareVeinId) ? &RareVeins[RareVeinId] : nullptr; }

	/** Display actor of rare vein RareVeinId (game worlds), or null. */
	ARRRareOreVein* GetRareVeinActor(int32 RareVeinId) const;

	/** Rare ore shard pickup class the veins pop (RareOreShardClass, else BlackBoxChipClass as a placeholder). */
	TSubclassOf<ARRPickup> GetRareOreShardClass() const;

	/** Path of the ore type table, relative to FPaths::ProjectContentDir(). */
	static const TCHAR* OreTypesPath;

	/** Copies row OreId of OreTypes.csv into OutRow. Returns false (logged) when the file or the row is missing. */
	static bool GetOreType(FName OreId, FRROreTypeRow& OutRow);

	/**
	 * Grid line of sight on the XY plane (Z ignored): distance from From along Direction to the first block cell crossed,
	 * capped at MaxDistance. 0 when From is inside a block cell. A ray passing exactly through a cell corner is blocked if
	 * either side cell is a block. Void and floor never block. Assumes an unscaled grid actor. Use it for sight checks and
	 * to clip effects at rock (shotgun wave).
	 */
	UFUNCTION(BlueprintPure, Category = "Grid|Sight")
	float GetClearDistance(FVector From, FVector Direction, float MaxDistance) const;

	/** True when no block cell lies between From and To on the XY plane (To's own cell included). See GetClearDistance. */
	UFUNCTION(BlueprintPure, Category = "Grid|Sight")
	bool HasLineOfSight(FVector From, FVector To) const;

	/** Remaining health of a block in dig-seconds at mining speed 1; 0 when the cell has no block. */
	UFUNCTION(BlueprintPure, Category = "Grid|Destruction")
	float GetCellHealth(FIntPoint Cell) const;

	/**
	 * Removes Amount dig-seconds of health from the block in Cell (the drone passes DeltaSeconds * MiningSpeed).
	 * Spawns the dig drops of ore and heal ore when the hit does not destroy the block, broadcasts OnCellDamaged,
	 * then destroys the block (DestroyCell) when its health reaches 0.
	 * Returns true when this call destroyed the block (or lit a barrel's fuse, see DestroyCell); false otherwise (no block,
	 * Amount <= 0, still standing, or a barrel already fusing: damage during the fuse is ignored).
	 */
	UFUNCTION(BlueprintCallable, Category = "Grid|Destruction")
	bool ApplyTerrainDamage(FIntPoint Cell, float Amount, ERRTerrainDamageSource Source);

	/**
	 * Destroys the block in Cell outright, whatever its health: removes its collision (and barrel) instance, keeps the floor
	 * slab already under it, sets the cell to Floor, rebuilds its 4 corner rock pieces (rock piece types), spawns DestroyDropCount pickups for ore and heal ore, and broadcasts OnCellDestroyed.
	 * Returns false when the cell has no block.
	 * Barrels (task-114-01, barrel gdd): during play a barrel brought to 0 is not destroyed at once: it lights its fuse
	 * (BarrelFuseSeconds) and returns true; the cell, mesh and collision stay, a Danger ground telegraph is drawn at the
	 * explosion radius, further calls return false (ignored) until the fuse ends; then the explosion is queued and the cell
	 * is destroyed when that explosion resolves (it is inside its own radius). BarrelFuseSeconds 0, or outside a game world:
	 * destroyed at once and queued as before.
	 * Whole deposits (task-187-01, ore-blocks): when an explosion source (Barrel, Kamikaze) destroys a block of a deposit,
	 * the deposit's other standing blocks are destroyed in the same call, each with its own drops and OnCellDestroyed;
	 * Drone and Shot destroy the single block (the drone mines whole deposits itself).
	 * Deposit pickups (task-235-01): a destroyed deposit block pops what the deposit still owes for its broken blocks; an
	 * explosion source pops every remaining pickup of the deposit at once.
	 */
	UFUNCTION(BlueprintCallable, Category = "Grid|Destruction")
	bool DestroyCell(FIntPoint Cell, ERRTerrainDamageSource Source);

	/**
	 * Destroys every block whose cell center lies within Radius (horizontal distance) of Center, whatever its type
	 * or health (explosions rule). Returns the number of blocks destroyed (barrels whose fuse it lit included, and the
	 * blocks outside the radius of the deposits it breaks whole, task-187-01).
	 */
	UFUNCTION(BlueprintCallable, Category = "Grid|Destruction")
	int32 DestroyCellsInRadius(FVector Center, float Radius, ERRTerrainDamageSource Source);

	/**
	 * Explosion terrain path (task-121-01): same cells as DestroyCellsInRadius, but the destruction is spread over frames.
	 * Barrels in the radius are handled at once (fuse lit, or the exploding barrel's own cell broken), so chains keep their
	 * timing; the other blocks are queued nearest to Center first and destroyed under CellDestructionBudgetMs of game-thread
	 * time per frame (at least one block per frame), starting in this call. A queued block stays a block for every reader
	 * until its frame. Budget 0 or outside a game world: destroyed at once (DestroyCellsInRadius). Returns the number of
	 * blocks handled at once or queued. OutBrokenBlocks, when given, receives the blocks of the radius that break by this call
	 * or by the queue, nearest first, barrels last; a barrel whose fuse this only lights stays out (it still stands), and so do
	 * the blocks outside the radius of a deposit broken whole.
	 */
	int32 QueueDestroyCellsInRadius(FVector Center, float Radius, ERRTerrainDamageSource Source, TArray<FRRExplosionBrokenBlock>* OutBrokenBlocks = nullptr);

	/**
	 * Extractor ground placement (task-372-01, destruction-rules item 4): destroys at once every block of the Size footprint
	 * whose lowest cell is MinCell (cells outside the grid ignored), with source Extractor. A deposit (ore or heal vein) touching
	 * the footprint breaks whole, every pickup it still owes appearing at rest on the floor of its own block (no pop arc); an ore
	 * or heal block outside any deposit leaves its DestroyDropCount pickups at rest the same way; a barrel is removed without
	 * exploding (a lit fuse is ended). OnCellDestroyed fires per block (run log source "extractor"). Logs one line on LogRogueRigs
	 * with Context and the counts by type, even when nothing was in the way. Call before the extractor is shown.
	 */
	FRRFootprintClearResult ClearExtractorFootprint(FIntPoint MinCell, FIntPoint Size, const FString& Context);

	/** Blocks queued by QueueDestroyCellsInRadius and not destroyed yet. */
	int32 GetPendingCellDestructionCount() const { return PendingCellDestructions.Num() - PendingCellDestructionHead; }

	/** Game-thread time per frame spent destroying queued explosion blocks, in ms (0 = no spreading). */
	float GetCellDestructionBudgetMs() const { return CellDestructionBudgetMs; }

	/** Sets CellDestructionBudgetMs (clamped at 0); for tests and tuning. */
	void SetCellDestructionBudgetMs(float BudgetMs) { CellDestructionBudgetMs = FMath::Max(0.f, BudgetMs); }

	/** Remaining shot health of a barrel cell (separate from its dig health); 0 when the cell holds no barrel. */
	UFUNCTION(BlueprintPure, Category = "Grid|Destruction")
	float GetCellShotHealth(FIntPoint Cell) const;

	/**
	 * Grid cell of a blocking hit on this grid: the cell of the hit instance when the hit component is a block collision
	 * ISM (or block HISM) with a valid Item, else the cell just behind the impact point (impact point minus 1 uu along the impact normal).
	 */
	FIntPoint GetCellFromHit(const FHitResult& Hit) const;

	/**
	 * Applies Damage from a projectile to the block in Cell. Only barrels and black boxes take shot damage (shots never break
	 * other blocks): a barrel's shot health drops and the cell is destroyed (DestroyCell, source Shot) at 0, which queues its
	 * explosion (after the barrel fuse); a black box cell passes the damage to its box (DamageBlackBox, task-577). Returns true
	 * when this call brought the barrel or the black box to 0; a fusing barrel ignores shots.
	 */
	UFUNCTION(BlueprintCallable, Category = "Grid|Destruction")
	bool ApplyShotDamage(FIntPoint Cell, float Damage);

	/**
	 * Explosion source object of the barrel in Cell: one per cell, created on first request and kept by the grid, so
	 * URRExplosionSubsystem lets each barrel explode only once. Returns nullptr when Cell is outside the grid.
	 */
	UFUNCTION(BlueprintCallable, Category = "Grid|Destruction")
	URRBarrelSource* GetBarrelSource(FIntPoint Cell);

	/** Fuse of a barrel brought to 0 before it explodes, in seconds (BarrelFuseSeconds). */
	UFUNCTION(BlueprintPure, Category = "Grid|Destruction")
	float GetBarrelFuseSeconds() const { return BarrelFuseSeconds; }

	/** True while the barrel in Cell is fusing: at 0 health, still standing, its explosion not yet resolved. */
	UFUNCTION(BlueprintPure, Category = "Grid|Destruction")
	bool IsBarrelFusing(FIntPoint Cell) const { return BarrelFuses.Contains(Cell); }

	/** Elapsed fuse fraction of the barrel in Cell, 0..1 (1 once its explosion is queued); 0 when it is not fusing. */
	UFUNCTION(BlueprintPure, Category = "Grid|Destruction")
	float GetBarrelFuseProgress(FIntPoint Cell) const;

	/** Number of barrels currently fusing. */
	int32 GetFusingBarrelCount() const { return BarrelFuses.Num(); }

	/** Ground telegraph drawn for the fusing barrel in Cell; nullptr when it is not fusing. Pooled: do not keep it. */
	URRGroundTelegraphComponent* GetBarrelTelegraph(FIntPoint Cell) const;

	/** Telegraph components created so far for barrel fuses (in use and free); for tests and stress checks. */
	int32 GetBarrelTelegraphPoolSize() const { return BarrelTelegraphs.Num(); }

	/** Light-independent shadow under the barrel of Cell (task-472-01); nullptr when the cell holds no barrel (or once it is destroyed). */
	URRBlobShadowComponent* GetBarrelShadow(FIntPoint Cell) const;

	/** Barrel shadows alive (one per barrel cell still standing). */
	int32 GetBarrelShadowCount() const { return BarrelShadows.Num(); }

	/**
	 * Starts or stops the jitter of the block in Cell (dig feedback). Only the rendering instance moves (barrels, ore crystals);
	 * rock piece cells write the shake float of their quadrant in the 4 corner pieces instead (the material shakes, task-230-08).
	 * The collision instance stays at the cell, so a shaking block never pushes a character. Stopping restores the rest transform.
	 * Ignored on cells without a block. A fusing barrel keeps its fuse shake until it is destroyed: stopping it is ignored.
	 */
	UFUNCTION(BlueprintCallable, Category = "Grid|Destruction")
	void SetCellShaking(FIntPoint Cell, bool bShaking);

	/**
	 * Marks or unmarks the block in Cell as an objective rock (console marked rocks, pulsing white outline). Writes
	 * MarkedCustomDataValue / 0 into per-instance custom data float MarkedCustomDataIndex of the block's rendering HISM (a
	 * material reads it with PerInstanceCustomData), then calls OnCellMarkedChanged. Marking is refused on cells without a
	 * block; a destroyed marked block is unmarked by DestroyCell (event called with bMarked false). Returns true when the
	 * mark changed.
	 */
	UFUNCTION(BlueprintCallable, Category = "Grid|Objectives")
	bool SetCellMarked(FIntPoint Cell, bool bMarked);

	/** True while the block in Cell is marked (SetCellMarked). */
	UFUNCTION(BlueprintPure, Category = "Grid|Objectives")
	bool IsCellMarked(FIntPoint Cell) const { return MarkedCells.Contains(Cell); }

	/** Every marked cell, in no particular order. */
	UFUNCTION(BlueprintPure, Category = "Grid|Objectives")
	TArray<FIntPoint> GetMarkedCells() const { return MarkedCells.Array(); }

	/** Index of the per-instance custom data float that holds the marked flag on every block HISM. */
	UFUNCTION(BlueprintPure, Category = "Grid|Objectives")
	int32 GetMarkedCustomDataIndex() const { return MarkedCustomDataIndex; }

	// --- Rock piece custom data (task-230-08, read by the rock piece material, task-230-09) ---
	// Every piece instance carries PieceCustomDataCount floats. Quadrant q of a piece at corner (x, y) is the cell
	// (x - 1 + (q & 1), y - 1 + (q >> 1)): q = (+X side) + 2 * (+Y side) in grid actor axes (not the piece's rotated local axes).

	/** First of 4 floats: display damage d per quadrant (GetCellDisplayDamage). */
	static constexpr int32 PieceDamageCustomDataIndex = 0;

	/** First of 4 floats: shake per quadrant, 0 when still, 1 + phase / (2 pi) in [1, 2) while the cell shakes. */
	static constexpr int32 PieceShakeCustomDataIndex = 4;

	/** First of 4 floats: marked outline per quadrant, MarkedCustomDataValue when the cell is marked, else 0. */
	static constexpr int32 PieceMarkedCustomDataIndex = 8;

	/** One float: solid mask of the 4 quadrants (bit q set when quadrant q is a rock piece cell), 0..15 as a float. */
	static constexpr int32 PieceSolidMaskCustomDataIndex = 12;

	/** Number of custom data floats per rock piece instance. */
	static constexpr int32 PieceCustomDataCount = 13;

	/**
	 * Display damage d of Cell for the rock pieces, 0..1. A rock piece cell (rock, ore, heal ore, special ore): 1 - health / max
	 * health (above 0 as soon as the block is below 100 %). Any other cell (open floor, barrel, void, outside the grid): the
	 * largest d of its rock piece 4-neighbours, 0 without one (provisional choice, as in the task-230-06 previews: the slumping
	 * wall next to a dug cell keeps the damage of its side).
	 */
	UFUNCTION(BlueprintPure, Category = "Grid|Destruction")
	float GetCellDisplayDamage(FIntPoint Cell) const;

	/** Pickup class this grid drops for a block type (OrePickupClass for Ore, HealPickupClass for HealOre, none otherwise); used by ARRBonusChest for its ore reward. */
	TSubclassOf<ARRPickup> GetDropPickupClass(ERRCellType Type) const { return GetPickupClass(Type); }

	/** Broadcast each time a block takes terrain damage (ApplyTerrainDamage), before a possible destruction. */
	UPROPERTY(BlueprintAssignable, Category = "Grid|Destruction")
	FRROnCellDamagedSignature OnCellDamaged;

	/** Broadcast once per destroyed block, after the cell has become Floor. */
	UPROPERTY(BlueprintAssignable, Category = "Grid|Destruction")
	FRROnCellDestroyedSignature OnCellDestroyed;

	/**
	 * Next run level prepared in the same world (task-318-01): rebuilds cells, deposits and instances from the layout of the run's
	 * current level (the prepared layout, as in BeginPlay), dropping fuses, queued destructions, marks and shaking. Returns false
	 * when the layout could not be loaded (the grid is then empty).
	 */
	bool RebuildForRunLevel();

	/**
	 * Incremental build (task-493-01, used by URRLayoutLoaderSubsystem): keeps a copy of Layout and plans the build in units,
	 * which StepIncrementalBuild runs over several frames. The units do the same work as RebuildFromLayout on that layout
	 * (deposits, chunk components and instances, corner pieces, deposit crystals, barrel shadows), so the result is the same
	 * grid. Returns false for an invalid layout (grid emptied, logged error).
	 */
	bool BeginIncrementalBuild(const FRRLayoutData& Layout);

	/**
	 * Runs build units until BudgetSeconds of game-thread time is spent (at least one unit per call). Returns true once every
	 * unit has run (also on later calls), false while units remain or when no build was begun.
	 */
	bool StepIncrementalBuild(double BudgetSeconds);

	/** Share of the incremental build units done, 0 to 1 (0 before BeginIncrementalBuild). */
	float GetIncrementalBuildProgress() const;

	/** True between BeginIncrementalBuild and the step that runs the last unit. */
	bool IsIncrementalBuildActive() const { return IncrementalLayout.IsValid() && IncrementalUnitsDone < IncrementalUnitsTotal; }

	/** Units of the current or last incremental build (2 per chunk + 6), 0 before any. */
	int32 GetIncrementalBuildUnitCount() const { return IncrementalUnitsTotal; }

	/**
	 * Set before FinishSpawning by an owner that builds the grid itself (the layout loader): OnConstruction and BeginPlay then
	 * do not read LayoutName and the grid stays empty until BeginIncrementalBuild. Placed grids keep false (their current path).
	 */
	void SetExternalBuild(bool bInExternalBuild) { bExternalBuild = bInExternalBuild; }

	/** True when the grid is built by an external owner (SetExternalBuild). */
	bool IsExternalBuild() const { return bExternalBuild; }

protected:
	/** Rebuilds the grid from the layout so play starts from a fresh, fully indexed state (placed actors do not rerun construction in PIE or cooked builds); in a rendering game world, creates one hidden barrel telegraph so its material is warmed up before the first fuse. */
	virtual void BeginPlay() override;

	/** Drops the queued explosion blocks (level end, grid destroyed): nothing is destroyed after the grid leaves play. */
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

	/** Every block cell whose center lies within Radius (2D) of Center, in row-major order. */
	void CollectBlocksInRadius(const FVector& Center, float Radius, TArray<FIntPoint>& OutCells) const;

	/**
	 * Destroys queued explosion blocks in queue order until this frame's CellDestructionBudgetMs is spent (shared by every
	 * call in the same frame, GFrameCounter); at least one block per frame. Called by QueueDestroyCellsInRadius and Tick.
	 */
	void ProcessPendingCellDestructions();

	/** Empties the queue of explosion blocks (rebuild, end of play) and updates the tick. */
	void ClearPendingCellDestructions();

	/**
	 * Display event: the block in Cell was marked or unmarked (SetCellMarked, or a marked block destroyed). CellCenter is the
	 * world center of the cell on the floor. Implement in Blueprint for an outline that is not driven by the instance custom
	 * data (e.g. spawn and remove an outline mesh).
	 */
	UFUNCTION(BlueprintImplementableEvent, Category = "Grid|Objectives")
	void OnCellMarkedChanged(FIntPoint Cell, bool bMarked, FVector CellCenter);

	/** Writes Value into the marked custom data float of the rendering instance of the block in Cell (ore and heal crystals, barrels; no-op without one), and refreshes the custom data of its 4 corner pieces (rock piece cells). */
	void WriteMarkedCustomData(FIntPoint Cell, float Value);

	/** Writes Value into custom data float DataIndex of the rendering instance of the block in Cell (no-op without one or without that float). */
	void WriteCellCustomData(FIntPoint Cell, int32 DataIndex, float Value);

	/** Loads the layout and builds instances, or clears everything when loading fails. */
	void RebuildFromLayout();

	/** Empties cells, health, deposits, fuses, queued destructions and every instance (layout failed to load). */
	void ResetToEmpty();

	/** Runs incremental build unit Unit (see BeginIncrementalBuild for the order). */
	void RunIncrementalUnit(int32 Unit);

	/**
	 * Builds Deposits and CellDepositId from the freshly loaded Cells: first the layout veins (4-connected Ore and HealOre
	 * groups, as the former vein flood fill), then, when bPlaceOreDeposits, every OreTypes.csv row with a VeinBlockTarget: its
	 * veins of GroupSize x GroupSize deposits on rock (turned into the row CellType, PlaceOreVeins), chosen by hashes of the
	 * start cell, OreSeed, the ore id and the layout name, so the result depends only on the layout, the table and the seed
	 * (never on the spawn position, owner 2026-11-14). Logs the veins and deposits per ore type.
	 */
	void BuildDeposits();

	/**
	 * Places the veins of one ore type row (task-552, ore-blocks owner 2026-11-14; clump shape task-570, owner 2026-11-20). A
	 * vein is a chaotic clump of GroupSize x GroupSize deposits: it starts on a square of rock whose back side touches open floor
	 * (Floor or Spawn) along its whole width, its second deposit goes into the rock away from it, and each next deposit touches
	 * a hashed deposit of the vein on a hashed side, slid by up to GroupSize - 1 cells along it; the third one must make the vein
	 * span two deposits in both axes (never a straight line). A start that cannot grow to the drawn length is skipped.
	 * Every square is all rock with no other vein's ore in its 8-neighbourhood (veins never touch).
	 * Lengths come from a shuffled bag of VeinLengthMin..VeinLengthMax; starts are tried in hash order. Veins are added until
	 * their blocks reach VeinBlockTarget or VeinCountMax veins stand. Returns the deposits placed; OutVeins the veins.
	 */
	int32 PlaceOreVeins(FName OreId, const FRROreTypeRow& Row, int32& OutVeins);

	/** Writes the ore colour of every deposit with a row into the custom data of its rendering instances (OreColorCustomDataIndex). */
	void WriteDepositColors();

	/**
	 * Fills Cells, GridWidth, GridHeight and SpawnCell. In a game world with a run past level 1, from the layout the run
	 * subsystem prepared for the current level (FindRunPreparedLayout; LayoutName then takes its name); otherwise, or when
	 * none is prepared, by reading LayoutName's file synchronously. Returns false on any error (logged).
	 */
	bool LoadLayout();

	/**
	 * Prepared layout of the current run level from URRRunSubsystem (task-206-02): null outside a game world, without a run,
	 * on level 1 or when nothing was requested for the level; a request still in flight is waited for (logged warning).
	 */
	TSharedPtr<const FRRLayoutData> FindRunPreparedLayout() const;

	/** Copies a valid Layout into Cells, GridWidth, GridHeight and SpawnCell. */
	void ApplyLayoutData(const FRRLayoutData& Layout);

	/** Destroys the chunk components, applies meshes and materials to the templates, creates the chunk components and adds floor and block instances from Cells, and resets health, maps and shaking. Runs the steps below in one call. */
	void BuildInstances();

	/** First step of BuildInstances: clears the instances, fuses, marks and shaking, applies meshes and materials to the templates, sizes health, index maps and ChunkVisuals. */
	void BeginBuildInstances();

	/** Creates the chunk components of chunk ChunkIndex (row-major over ChunkCount) and adds the floor and block instances and health of its cells. */
	void BuildCellChunk(int32 ChunkIndex);

	/** Destroys every chunk component, empties the template components and resets the instance maps. */
	void ClearAllInstances();

	/** True for the block types (Rock, Ore, HealOre, SpecialOre, Barrel). */
	static bool IsBlockType(ERRCellType Type);

	/** Template HISM of a visual type (FloorInstances for Floor, the block HISM for a block type); nullptr for Void and Spawn. Holds no instances. */
	UHierarchicalInstancedStaticMeshComponent* GetTemplateComponent(ERRCellType MapKey) const;

	/** Template collision ISM of a block type; nullptr for non-block types. Holds no instances. */
	UInstancedStaticMeshComponent* GetTemplateCollisionComponent(ERRCellType MapKey) const;

	/** Slot of a visual type in ChunkVisuals (Floor 0, Rock 1, Ore 2, HealOre 3, SpecialOre 4, Barrel 5); INDEX_NONE for Void and Spawn. */
	static int32 GetVisualSlot(ERRCellType MapKey);

	/** Index in ChunkVisuals of visual type MapKey in the chunk holding Cell; INDEX_NONE when either is invalid. */
	int32 GetVisualIndex(ERRCellType MapKey, FIntPoint Cell) const;

	/** Visual type currently rendering Cell: its block type, Floor for an open cell, Void (no visual) for a void cell. */
	ERRCellType GetCellMapKey(FIntPoint Cell) const;

	/** Rendering HISM of the chunk visual that holds Cell's current instance; nullptr when none. */
	UHierarchicalInstancedStaticMeshComponent* GetCellRenderComponent(FIntPoint Cell) const;

	/** Chunk visual of type MapKey for the chunk holding Cell, its components created on first use; nullptr for an invalid type or cell. */
	FRRGridChunkVisual* GetOrCreateVisual(ERRCellType MapKey, FIntPoint Cell);

	/** Creates one chunk component of Class, copying the settings of Template, attached to the root (not navigation relevant); floor and terrain block render components (floor, rock, ore, heal ore, special ore templates) go on lighting channels 0 and 1 for the miner's floor-and-walls light, barrels and collision ISMs keep the template's channels; registers it when bRegister (callers that change settings first register it themselves). */
	UInstancedStaticMeshComponent* CreateChunkComponent(TSubclassOf<UInstancedStaticMeshComponent> Class, const UInstancedStaticMeshComponent* Template, FIntPoint Chunk, bool bRegister = true);

	/** Starting health of a block type in dig-seconds; 0 for non-block types. */
	float GetBlockMaxHealth(ERRCellType Type) const;

	/** Creates one HISM default subobject attached to the root: block-all collision when bWithCollision, else render only. */
	UHierarchicalInstancedStaticMeshComponent* CreateGridComponent(FName Name, bool bWithCollision);

	/** Creates one hidden, shadowless ISM default subobject with block-all collision and remove-at-swap, attached to the root. */
	UInstancedStaticMeshComponent* CreateCollisionComponent(FName Name);

	/** Absolute path of the layout file for LayoutName. */
	FString GetLayoutFilePath() const;

	/** True when Cell is inside the loaded grid. */
	bool IsValidCell(FIntPoint Cell) const;

	/** Row-major index of a valid cell. */
	int32 GetCellIndex(FIntPoint Cell) const { return Cell.Y * GridWidth + Cell.X; }

	/** Actor-space rest transform of the floor slab instance of a cell. */
	FTransform GetFloorInstanceTransform(FIntPoint Cell) const;

	/** Actor-space rest transform of the block instance of a cell: the MeshBaseSize cube filling the block volume up to GetCellBlockTopHeight. Collision instances always use it. */
	FTransform GetBlockInstanceTransform(FIntPoint Cell) const;

	/**
	 * Actor-space rest transform of the rendering instance of a block cell. Barrels: BarrelMesh uniformly scaled from its bounds to fit
	 * CellSize in width and BarrelHeight in height (smaller factor), bounds bottom centre on the cell centre at the floor top (z = 0:
	 * a barrel cell keeps its floor slab and the barrel stands on it). Other types, or a null / boundless BarrelMesh: GetBlockInstanceTransform.
	 */
	FTransform GetBlockRenderTransform(FIntPoint Cell) const;

	/** Adds an instance for Cell to the rendering component of MapKey in Cell's chunk (and to its collision ISM for a block) and records it in the chunk map; marks the rendering component's render state dirty so the new instance is drawn on this frame (task-202-01). Returns the instance index, or INDEX_NONE. */
	int32 AddCellInstance(ERRCellType MapKey, FIntPoint Cell, const FTransform& LocalTransform);

	/** Removes Cell's instance InstanceIndex from the rendering component of MapKey in Cell's chunk (and its collision ISM) and patches both maps for the instance moved into the freed slot. */
	void RemoveCellInstance(ERRCellType MapKey, FIntPoint Cell, int32 InstanceIndex);

	/** Cell -> instance index map of a visual type: CellFloorInstanceIndex for Floor, CellInstanceIndex for a block type. */
	TArray<int32>& GetInstanceIndexMap(ERRCellType MapKey);

	/** True when a cell of this type has a floor slab instance: every non-void cell since task-230-07 (rock pieces stand on the floor top, rock-render-piece-set). */
	static bool HasFloorSlab(ERRCellType Type);

	// --- Dual-grid rock pieces (task-230-07, rock-render-piece-set) ---

	/** Number of ERRRockPieceSet values (intact, broken). */
	static constexpr int32 RockPieceSetCount = 2;

	/** Number of ERRRockPieceShape values (full, edge, outer, inner, diagonal). */
	static constexpr int32 RockPieceShapeCount = 5;

	/** Builds the piece table and sizes the corner maps and PieceVisuals; BuildCornerChunk then adds one intact piece per non-empty corner, one batch per ISM. Called by BuildInstances after the cell instances. */
	void BeginCornerPieces();

	/** Adds the rock pieces of the corners of chunk ChunkIndex (corner chunk rule of GetPieceVisualIndex) with their custom data; after every BuildCellChunk. */
	void BuildCornerChunk(int32 ChunkIndex);

	/** Logs the piece and piece ISM counts (game worlds). */
	void FinishCornerPieces();

	/** True for the cell types drawn by the dual-grid rock pieces (solid for the corner masks): Rock, Ore, HealOre, SpecialOre. Barrels are not: they keep their own mesh on a floor slab. */
	static bool IsRockPieceType(ERRCellType Type);

	/** True when Cell is inside the grid and currently holds a rock piece type. */
	bool IsRockPieceCell(FIntPoint Cell) const;

	/** Corner index of Corner (row-major over (GridWidth + 1) x (GridHeight + 1) corners); INDEX_NONE outside. */
	int32 GetCornerIndex(FIntPoint Corner) const;

	/** Corner of a valid corner index. */
	FIntPoint GetCornerFromIndex(int32 CornerIndex) const { return FIntPoint(CornerIndex % (GridWidth + 1), CornerIndex / (GridWidth + 1)); }

	/** 4-bit solid mask of the cells around Corner: bit 0 cell (x-1, y-1), bit 1 (x, y-1), bit 2 (x-1, y), bit 3 (x, y), i.e. bit = (+X side) | (+Y side) << 1. */
	uint8 GetCornerMask(FIntPoint Corner) const;

	/** Fills PieceShapeByMask and PieceTurnsByMask from the canonical rock corners of each shape (Y mirrored when bRockPieceImportFlipsY), by trying the 4 yaw quarter turns. */
	void BuildPieceTable();

	/** Variant of the piece of Set and Shape at Corner: a hash of the corner and RockPieceSeed modulo the variant count of that set and shape (at least 1). */
	int32 GetPieceVariant(FIntPoint Corner, ERRRockPieceShape Shape, ERRRockPieceSet Set = ERRRockPieceSet::Intact) const;

	/** Mesh lists of a piece set: RockPieceMeshes or RockPieceBrokenMeshes. */
	const FRRRockPieceMeshes& GetPieceMeshSet(ERRRockPieceSet Set) const { return Set == ERRRockPieceSet::Broken ? RockPieceBrokenMeshes : RockPieceMeshes; }

	/** Yaw quarter turns of the piece at Corner for Mask: the table value, or a hash-chosen turn for the full piece (random rotation only on full). */
	int32 GetPieceTurns(FIntPoint Corner, uint8 Mask) const;

	/** Mesh of a piece set, shape and variant; nullptr when unset (tolerated: instances are kept, nothing is drawn). */
	UStaticMesh* GetPieceMesh(ERRRockPieceSet Set, ERRRockPieceShape Shape, int32 Variant) const;

	/** Number of variants of a piece set and shape (mesh list length, at least 1). */
	int32 GetPieceVariantCount(ERRRockPieceSet Set, ERRRockPieceShape Shape) const;

	/** Actor-space transform of a piece at Corner: corner position on the floor top, Turns x 90 degrees of yaw, scaled from RockPieceMeshSize and RockPieceMeshHeight to CellSize and BlockHeight. */
	FTransform GetCornerPieceTransform(FIntPoint Corner, int32 Turns) const;

	/** Index in PieceVisuals of a piece set, shape and variant in the chunk of Corner; INDEX_NONE when invalid. */
	int32 GetPieceVisualIndex(ERRRockPieceSet Set, ERRRockPieceShape Shape, int32 Variant, FIntPoint Corner) const;

	/** Piece visual at VisualIndex with its ISM created on first use (settings of the RockInstances template, piece mesh, RockPieceMaterial or RockPieceBrokenMaterial, PieceCustomDataCount custom data floats, no collision, Nanite allowed when bRockPiecesUseNanite, and for the broken set only when bBrokenRockPiecesUseNanite). */
	FRRGridPieceVisual* GetOrCreatePieceVisual(int32 VisualIndex);

	/** Sets the piece of Corner from the current cells and its broken flag: removes its old instance and adds the new set and shape (nothing when the mask is empty); a same-visual change only updates the transform; then writes its custom data. */
	void RefreshCornerPiece(FIntPoint Corner);

	/** Removes the piece instance of a corner index and patches the corner maps for the instance moved into the freed slot (remove at swap). */
	void RemoveCornerPiece(int32 CornerIndex);

	/** Refreshes the 4 corner pieces of Cell (called when the cell stops being solid). */
	void UpdateCellCornerPieces(FIntPoint Cell);

	// --- Rock piece damage display (task-230-08, rock-render-damage) ---

	/** Display damage of a rock piece cell, 1 - health / max health clamped to 0..1; 0 for any other cell. */
	float GetSolidCellDamage(FIntPoint Cell) const;

	/** Fills the PieceCustomDataCount floats of the piece at Corner from the current cells (damage, shake, marked, solid mask). */
	void ComputeCornerPieceData(FIntPoint Corner, float (&OutData)[PieceCustomDataCount]) const;

	/** Writes the custom data of the piece of a corner index (no-op for an empty corner or an ISM without the floats); only writes when a value changed, and then marks the ISM render state dirty. */
	void WriteCornerPieceData(int32 CornerIndex);

	/** Rewrites the custom data of the 4 corner pieces of Cell (shake or mark change of that cell). */
	void RefreshCellCornerPieceData(FIntPoint Cell);

	/** Rewrites the custom data of every piece whose quadrants include Cell or one of its 4-neighbours (corners x - 1 .. x + 2, y - 1 .. y + 2): the damage or solidity of Cell changed, which also changes the derived damage of its empty neighbours. */
	void RefreshPieceDataAround(FIntPoint Cell);

	/** Switches the 4 corner pieces of Cell to the broken set once Cell has display damage above 0 (sticky, CornerBroken). */
	void BreakCellCornerPieces(FIntPoint Cell);

	/** True for the block types with a per-cell rendering instance: barrels (their mesh), ore and heal ore (crystal clusters, task-230-08) unless their deposits draw one crystal each (UsesDepositCrystals, task-234-03). Rock and special ore have only their collision instance. */
	bool HasCellRenderInstance(ERRCellType Type) const;

	// --- Deposit crystals (task-234-03, ore-blocks: a 2 x 2 deposit is one entity, also in its look) ---

	/** True when the deposits of block type Type draw one crystal formation each: Ore or HealOre with at least one non-null mesh in OreDepositMeshes / HealDepositMeshes. Otherwise the type keeps one crystal cluster per cell. */
	bool UsesDepositCrystals(ERRCellType Type) const;

	/** Non-null meshes of the deposit mesh list of Type (OreDepositMeshes for Ore, HealDepositMeshes for HealOre), in list order; empty for other types. */
	void GetDepositMeshes(ERRCellType Type, TArray<UStaticMesh*>& OutMeshes) const;

	/** Override material of the deposit crystals of Type (OreDepositMaterial or HealDepositMaterial), applied to the DepositCrystalSlotName slot only; null keeps the mesh materials. */
	UMaterialInterface* GetDepositMaterial(ERRCellType Type) const;

	/** Hash of a deposit id and DepositCrystalSeed: the mesh variant is Hash % mesh count, the yaw quarter turns a second mix of it. */
	uint32 GetDepositCrystalHash(int32 DepositId) const;

	/** Actor-space transform of the crystal of a deposit: centre of its cells' bounding box on the block top (the mesh pivot is its footprint centre, base at z 0), hashed yaw quarter turn, uniform DepositCrystalScale. */
	FTransform GetDepositCrystalTransform(int32 DepositId) const;

	/** Adds one crystal instance per deposit of a type that UsesDepositCrystals, batched per type and variant, with its marked and ore colour data. Called by BuildInstances. */
	void BuildDepositCrystals();

	/** Removes the crystal of DepositId (no-op without one) and patches the maps for the instance moved into the freed slot (remove at swap). */
	void RemoveDepositCrystal(int32 DepositId);

	/** Deposit crystal ISM of DepositId and its instance in OutInstance; nullptr when the deposit has no crystal. */
	UInstancedStaticMeshComponent* GetDepositCrystalComponent(int32 DepositId, int32& OutInstance) const;

	/** Writes the marked float (MarkedCustomDataValue when one standing block of the deposit is marked, else 0) and the ore colour (when the deposit has one) into the crystal of DepositId; marks the ISM render state dirty when bMarkDirty. */
	void WriteDepositCrystalData(int32 DepositId, bool bMarkDirty);

	/** Custom data floats a per-cell crystal cluster HISM needs for the pulse data: max(PulsePhaseCustomDataIndex, PulseRateCustomDataIndex) + 1 (6 by default). */
	int32 GetCrystalPulseFloatCount() const { return FMath::Max(PulsePhaseCustomDataIndex, PulseRateCustomDataIndex) + 1; }

	/** task-267-01: custom data floats a deposit formation ISM needs for the pulse data: max(DepositPulsePhaseCustomDataIndex, DepositPulseRateCustomDataIndex) + 1 (15 by default). */
	int32 GetDepositPulseFloatCount() const { return FMath::Max(DepositPulsePhaseCustomDataIndex, DepositPulseRateCustomDataIndex) + 1; }

	/**
	 * task-258-01: true when Mesh has a slot other than DepositCrystalSlotName (the `rock` slot of the heal deposit meshes,
	 * MI_RockSlab). Every slot of an ISM reads the same per-instance custom data, and M_RockSlab reads it with the rock piece
	 * layout (0-3 damage, 4-7 shake: a value of 1 or more shakes its quadrant, 8-11 marked, 12 solid mask).
	 */
	bool DepositMeshHasRockSlot(const UStaticMesh* Mesh) const;

	/**
	 * task-258-01: whether the formation ISM of Mesh carries the pulse data: always for a crystal-only mesh; for a mesh with a
	 * rock slot only when both deposit pulse indices are at or above PieceCustomDataCount (indices the rock never reads). Since
	 * task-267-01 the deposit indices are 13 and 14, so the heal deposits carry it again (with 0 at the rock floats 4-12).
	 */
	bool CanWriteDepositPulseData(const UStaticMesh* Mesh) const;

	/**
	 * task-257-02: writes FRRPulseDesync phase and rate of (PulseSeed, Domain, Id) to Instance of Component at PhaseIndex /
	 * RateIndex (no render state dirty; skipped when the component has too few floats). Per-cell clusters pass
	 * PulsePhaseCustomDataIndex / PulseRateCustomDataIndex, deposit formations the Deposit* indices (task-267-01).
	 */
	void WriteCrystalPulseData(UInstancedStaticMeshComponent* Component, int32 Instance, uint32 Domain, uint32 Id, int32 PhaseIndex, int32 RateIndex);

	/** task-257-02: pulse data of every per-cell ore and heal ore crystal cluster (types without deposit meshes), id = cell index. Called by BuildInstances. */
	void WriteCellCrystalPulseData();

	/** True when a standing block of DepositId is in ShakingCells. */
	bool IsDepositShaking(int32 DepositId) const;

	/** Actor-space transform of the crystal cluster of an ore or heal ore cell: cell centre, bottom of the mesh bounds on the block top, uniform OreCrystalScale, yaw hashed from the cell and RockPieceSeed. */
	FTransform GetCrystalTransform(FIntPoint Cell) const;

	/** Stops shaking Cell, restoring its rest transform if it still has a block. */
	void StopShaking(FIntPoint Cell);

	/** Deterministic shake phase of Cell (0..2 pi), so adjacent shaking blocks do not move in lockstep. */
	static float GetShakePhase(FIntPoint Cell);

	/** Pickup class dropped by a block type: OrePickupClass for Ore, HealPickupClass for HealOre, none otherwise. */
	TSubclassOf<ARRPickup> GetPickupClass(ERRCellType Type) const;

	/**
	 * Spawns the dig drops owed by a damaged, still standing block: one per multiple of DropInterval crossed by its
	 * accumulated damage, capped so the multiple equal to its max health (the destroying hit) never drops.
	 */
	void SpawnDigDrops(FIntPoint Cell, ERRCellType Type);

	/**
	 * Pops the pickups of deposit DepositId until PoppedPickups reaches Target (clamped to GetDepositPickupCount), pickup k
	 * from the centre of its block Cells[k / DestroyDropCount]; Progress and Cause are only logged (Log for a dig, Verbose
	 * otherwise, with the world time). bAtRest: the pickups appear at rest on their block's floor instead of popping (source Extractor).
	 */
	void PopDepositPickups(int32 DepositId, int32 Target, float Progress, const TCHAR* Cause, bool bAtRest = false);

	/** Queues the explosion of the barrel in Cell (row BarrelExplosionRow, at the cell center, source GetBarrelSource) in the world's URRExplosionSubsystem, during play only. Returns true when queued. */
	bool QueueBarrelExplosion(FIntPoint Cell);

	/** Fuse state of one barrel brought to 0 (BarrelFuses). The telegraph is kept alive by BarrelTelegraphs. */
	struct FBarrelFuse
	{
		/** World time when the fuse was lit. */
		double StartTime = 0.0;
		/** True once the fuse ended and the explosion was queued: the next DestroyCell on the cell destroys it for real. */
		bool bExplosionQueued = false;
		/** Danger ground telegraph at the cell centre, from the pool. */
		URRGroundTelegraphComponent* Telegraph = nullptr;
	};

	/** Lights the fuse of the barrel in Cell: starts its fuse shake, zeroes its healths, records the start time, writes fuse progress 0 and shows a pooled Danger telegraph at the explosion radius. */
	void StartBarrelFuse(FIntPoint Cell);

	/** Ends the fuse of Cell (if any): stops its shake, writes fuse progress 0, hides its telegraph and returns it to the pool. */
	void EndBarrelFuse(FIntPoint Cell);

	/** Creates a hidden barrel telegraph registered on this actor and adds it to BarrelTelegraphs (the caller puts it in use or in FreeBarrelTelegraphs). */
	URRGroundTelegraphComponent* CreateBarrelTelegraph();

	/** Ends every fuse (rebuild). */
	void ClearBarrelFuses();

	/** Advances every fuse: telegraph progress and fuse custom data = elapsed / BarrelFuseSeconds; at the end queues the explosion (destroys the cell at once if it cannot be queued). */
	void TickBarrelFuses();

	/** Enables the actor tick while a block shakes, a barrel fuses or explosion blocks are queued; disables it otherwise. */
	void UpdateTickEnabled();

	/** Radius of the barrel explosion row (BarrelExplosionRow), 0 when it cannot be read. */
	float GetBarrelExplosionRadius() const;

	/**
	 * Requests Count pickups of the class dropped by Type at the center of Cell (floor top), each worth OreValue (ore) and
	 * HealValue (heal, 0 = pickup default), during play only, through URRPickupSubsystem::RequestSpawn (at most its
	 * MaxSpawnsPerFrame per frame, the rest queued). bAtRest (source Extractor, task-372-01): each pickup starts its life at rest
	 * on that floor (ARRPickup::SetSpawnAtRest) instead of popping. Adds Count to PickupRequestCount when it requests.
	 */
	void SpawnPickups(FIntPoint Cell, ERRCellType Type, int32 Count, int32 OreValue = 1, float HealValue = 0.f, bool bAtRest = false,
		TSubclassOf<ARRPickup> ClassOverride = nullptr);

	/** Copies the values of ore type row OreId (chunk, heal, colour, pickup class, crystal material) into Deposit. */
	static void ApplyOreTypeToDeposit(FRRGridDeposit& Deposit, FName OreId, const FRROreTypeRow& Row);

	/** True for the explosion terrain sources (Barrel, Kamikaze): they break a touched deposit whole (DestroyCell). */
	static bool IsExplosionSource(ERRTerrainDamageSource Source);

	/** True for the sources that break a touched deposit whole and pop all its remaining pickups: the explosion sources and Extractor (task-372-01). */
	static bool BreaksDepositWhole(ERRTerrainDamageSource Source);

	/** Pickups requested by SpawnPickups since the grid was spawned; ClearExtractorFootprint counts its drops with it. */
	int32 PickupRequestCount = 0;

	/**
	 * Destroys the single block in Cell (DestroyCell without the whole-deposit rule): barrel fuse, instances, floor, drops,
	 * unmark, OnCellDestroyed. Returns false when the cell has no block or a fusing barrel ignores it.
	 */
	bool DestroySingleCell(FIntPoint Cell, ERRTerrainDamageSource Source);

	/** Blocks destroyed (or barrel fuses lit) by DestroySingleCell since the grid was spawned; DestroyCellsInRadius counts with it. */
	int32 DestroyedBlockCount = 0;

	// --- Layout and dimensions ---

	/** Layout file name without extension, read from Content/RogueRigs/Data/Levels/<LayoutName>.json. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Grid")
	FString LayoutName = TEXT("arena_m1_fine");

	/** Edge length of one cell in Unreal units (67 since task-029-04: 240 x 240 cells cover the former 80 x 80 cells of 200 uu). */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Grid", meta = (ClampMin = "1.0", Units = "cm"))
	float CellSize = 67.f;

	/**
	 * Height of a rock, ore, heal ore or special ore block above the floor top: 153 since task-475-01 (owner 2026-11-06,
	 * provisional: the top of the 10 % smaller miner's head at rest, 170 x 0.9; was 100). Rock pieces, crystals, collision
	 * and the dig face follow it. Barrels use BarrelHeight. Keep it above the weapons' ShotHeight so shots stop on blocks.
	 */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Grid", meta = (ClampMin = "1.0", Units = "cm"))
	float BlockHeight = 153.f;

	/** Height of a barrel cell (render fit and collision) above the floor top: 100, the block height before task-475-01, so barrels stay unchanged when BlockHeight changes. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Grid", meta = (ClampMin = "1.0", Units = "cm"))
	float BarrelHeight = 100.f;

	/** Thickness of the floor slab under the floor top; thick so the asteroid edge reads as a cliff. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Grid", meta = (ClampMin = "1.0", Units = "cm"))
	float FloorThickness = 200.f;

	/**
	 * When true, a block collision instance (and a barrel without BarrelMesh) extends down through the floor slab (bottom at
	 * -FloorThickness). False (default since task-230-07): blocks stand on the floor top (bottom at the actor's Z), on the
	 * floor slab every non-void cell has, so the rounded rock outline never shows the void (rock-render-piece-set).
	 */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Grid")
	bool bBlocksFillFloorSlab = false;

	/** Edge length of the source meshes (the engine cube is 100 uu, pivot at its center). Used to scale instances. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Grid", meta = (ClampMin = "1.0", Units = "cm"))
	float MeshBaseSize = 100.f;

	/** Side of a render chunk in cells: each visual type gets one HISM (and blocks one collision ISM) per ChunkCells x ChunkCells cells, so a destruction rebuilds one small component. Read at build. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Grid|Rendering", meta = (ClampMin = "1"))
	int32 ChunkCells = 16;

	/** Whether the floor and block chunk HISMs feed the mesh distance field scene (Lumen, distance field shadows and AO). On by default: with chunks, turning it off measured no gain (task-029-01). Read at build. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Grid|Rendering")
	bool bGridAffectsDistanceFields = true;

	// --- Block health, in dig-seconds at mining speed 1 (provisional) ---

	/** Health of a rock block: drone dig time in seconds at mining speed 1 (drone gdd: 0.65 s per 67 uu block, owner 2026-10-20, provisional; was 0.5). */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Grid|Destruction", meta = (ClampMin = "0.01", Units = "s"))
	float RockHealth = 0.65f;

	/** Health of an ore block: drone dig time in seconds at mining speed 1 (ore-blocks gdd: 2 s per 67 uu block, owner 2026-10-20, provisional; was 1.5). */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Grid|Destruction", meta = (ClampMin = "0.01", Units = "s"))
	float OreHealth = 2.f;

	/** Health of a heal ore block: drone dig time in seconds at mining speed 1 (heal-ore gdd: 2 s per 67 uu block, owner 2026-10-20, provisional; was 1.5). */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Grid|Destruction", meta = (ClampMin = "0.01", Units = "s"))
	float HealOreHealth = 2.f;

	/** Health of a special ore block: drone dig time in seconds at mining speed 1 (same as ore: 2 s, was 1.5). */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Grid|Destruction", meta = (ClampMin = "0.01", Units = "s"))
	float SpecialOreHealth = 2.f;

	/** Health of a barrel block: drone dig time in seconds at mining speed 1 (0.5 s, provisional; was equal to rock before rock went to 0.65 s in task-260-01). */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Grid|Destruction", meta = (ClampMin = "0.01", Units = "s"))
	float BarrelHealth = 0.5f;

	/** Health of a barrel against shots (projectile damage, e.g. 10 per rifle bullet); separate from its dig health (provisional, barrel gdd). */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Grid|Destruction", meta = (ClampMin = "0.01"))
	float BarrelShotHealth = 20.f;

	/** Row of ExplosionStats.csv queued when a barrel is destroyed, whatever the source. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Grid|Destruction")
	FName BarrelExplosionRow = TEXT("Barrel");

	/** Delay between a barrel reaching 0 health (any source) and its explosion, in seconds (owner 2026-10-12, barrel gdd). 0 = explodes at once. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Grid|Destruction", meta = (ClampMin = "0.0", Units = "s"))
	float BarrelFuseSeconds = 1.5f;

	/**
	 * Game-thread time per frame for destroying the blocks of explosions, in ms (task-121-01: a 700 uu barrel explosion cost
	 * about 8 ms in one frame). The blocks of an explosion are destroyed nearest first over as many frames as needed, at
	 * least one per frame. 0 = every block destroyed in the explosion frame (former behaviour).
	 */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Grid|Destruction", meta = (ClampMin = "0.0", Units = "ms"))
	float CellDestructionBudgetMs = 2.f;

	// --- Shake (dig feedback) ---

	/** Maximum horizontal offset of a shaking block from its rest position (8, owner 2026-10-19, task-231; was 25). Mirrored by MI_RockSlab ShakeParams r for rock pieces; ore and heal crystals move their instance by it. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Grid|Destruction", meta = (ClampMin = "0.0", Units = "cm"))
	float ShakeAmplitude = 8.f;

	/** Maximum vertical offset (bob) of a shaking block from its rest position, in the same jitter (3, owner 2026-10-19, task-231; was 8). Mirrored by MI_RockSlab ShakeParams g. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Grid|Destruction", meta = (ClampMin = "0.0", Units = "cm"))
	float ShakeVerticalAmplitude = 3.f;

	/** Oscillation frequency of a shaking block. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Grid|Destruction", meta = (ClampMin = "0.0", Units = "Hz"))
	float ShakeFrequency = 8.f;

	// --- Barrel fuse feedback (render only, task-197-01; provisional, owner 2026-10-16) ---

	/** Horizontal shake amplitude of a fusing barrel when its fuse is lit (progress 0). Replaces the dig shake during the fuse. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Grid|Destruction", meta = (ClampMin = "0.0", Units = "cm"))
	float BarrelFuseShakeStartAmplitude = 2.f;

	/** Horizontal shake amplitude of a fusing barrel at the explosion (progress 1). */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Grid|Destruction", meta = (ClampMin = "0.0", Units = "cm"))
	float BarrelFuseShakeEndAmplitude = 12.f;

	/** Vertical shake amplitude (bob) of a fusing barrel when its fuse is lit (progress 0). */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Grid|Destruction", meta = (ClampMin = "0.0", Units = "cm"))
	float BarrelFuseShakeVerticalStartAmplitude = 1.f;

	/** Vertical shake amplitude (bob) of a fusing barrel at the explosion (progress 1). */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Grid|Destruction", meta = (ClampMin = "0.0", Units = "cm"))
	float BarrelFuseShakeVerticalEndAmplitude = 5.f;

	/** Growth curve of the fuse shake: amplitude = lerp(start, end, progress ^ exponent); 1 = linear, above 1 = grows faster near the end. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Grid|Destruction", meta = (ClampMin = "0.1"))
	float BarrelFuseShakeExponent = 2.f;

	/** Per-instance custom data float of the barrel HISMs that receives the fuse progress (after marked flag 0 and ore colour 1..3); the barrel HISM gets index + 1 floats. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Grid|Destruction", meta = (ClampMin = "0", ClampMax = "7"))
	int32 BarrelFuseCustomDataIndex = 4;

	// --- Drops (ore and heal ore) ---

	/** Pickup spawned by ore blocks (a Blueprint subclass of ARRPickup with type Ore). None = ore drops nothing. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Grid|Drops")
	TSubclassOf<ARRPickup> OrePickupClass;

	/** Pickup spawned by heal ore blocks (a Blueprint subclass of ARRPickup with type Heal). None = heal ore drops nothing. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Grid|Drops")
	TSubclassOf<ARRPickup> HealPickupClass;

	/** Accumulated damage, in dig-seconds, between two drops while a block outside any deposit is dug (provisional). Kept equal to the ore health (2, was 1.5; task-259-01) so such a block drops nothing during the dig and DestroyDropCount at destruction. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Grid|Drops", meta = (ClampMin = "0.01", Units = "s"))
	float DropInterval = 2.f;

	/** Pickups spawned when an ore or heal ore block is destroyed, whatever the source (ore-blocks gdd: one chunk per broken 67 uu block, provisional). */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Grid|Drops", meta = (ClampMin = "0"))
	int32 DestroyDropCount = 1;

	// --- Ore deposits (ore-blocks, owner 2026-10-10) ---

	/** When true, the build places the ore table deposits (OreTypes.csv) on the layout rock. Layout veins are deposits either way. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Grid|Deposits")
	bool bPlaceOreDeposits = true;

	/** Seed of the deterministic deposit placement: same layout, table and seed give the same deposits. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Grid|Deposits")
	int32 OreSeed = 1;

	/** First of the 3 per-instance custom data floats (R, G, B) receiving the ore colour on the HISMs of deposit block types with a row (after the marked flag). */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Grid|Deposits", meta = (ClampMin = "0", ClampMax = "5"))
	int32 OreColorCustomDataIndex = 1;

	/** Per-instance custom data float of the block HISMs that holds the marked flag (each block HISM gets index + 1 floats). */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Grid|Objectives", meta = (ClampMin = "0", ClampMax = "7"))
	int32 MarkedCustomDataIndex = 0;

	/** Value written into the marked custom data float of a marked block (0 when unmarked). */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Grid|Objectives")
	float MarkedCustomDataValue = 1.f;

	// --- Visuals per type (assigned in the derived Blueprint) ---

	/** Mesh of the floor slab under every open (non-void, non-block) cell. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Grid|Visuals")
	TObjectPtr<UStaticMesh> FloorMesh;

	/** Material of the floor slab. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Grid|Visuals")
	TObjectPtr<UMaterialInterface> FloorMaterial;

	/** Collision shape of rock blocks (the hidden collision ISM, scaled like a MeshBaseSize cube). Since task-230-07 rock is drawn by the rock pieces, not by this mesh. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Grid|Visuals")
	TObjectPtr<UStaticMesh> RockMesh;

	/** Material of the RockInstances template (unused for drawing since task-230-07: the rock pieces clear it and use RockPieceMaterial). */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Grid|Visuals")
	TObjectPtr<UMaterialInterface> RockMaterial;

	/** Collision shape of ore blocks. Since task-230-07 ore cells are drawn as rock pieces plus a crystal cluster (OreCrystalMesh, task-230-08). */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Grid|Visuals")
	TObjectPtr<UStaticMesh> OreMesh;

	/** Collision shape of healing ore blocks. Since task-230-07 heal ore cells are drawn as rock pieces. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Grid|Visuals")
	TObjectPtr<UStaticMesh> HealOreMesh;

	/** Collision shape of special ore blocks. Since task-230-07 special ore cells are drawn as rock pieces. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Grid|Visuals")
	TObjectPtr<UStaticMesh> SpecialOreMesh;

	/** Material of the SpecialOreInstances template (no per-cell special ore drawing since task-230-07). */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Grid|Visuals")
	TObjectPtr<UMaterialInterface> SpecialOreMaterial;

	// --- Dual-grid rock pieces (task-230-07; meshes assigned in the Blueprint, task-230-11) ---

	/** Intact rock piece meshes per shape, one entry per variant (variant chosen per corner by hash). Unset meshes are tolerated (pieces tracked, not drawn). */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Grid|Rock Pieces")
	FRRRockPieceMeshes RockPieceMeshes;

	/** Material of every rock piece ISM (M_RockSlab instance, task-230-09); null keeps the material of each piece mesh. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Grid|Rock Pieces")
	TObjectPtr<UMaterialInterface> RockPieceMaterial;

	/** Horizontal size of the source piece meshes (SM_RockSlab.report.json: 67 uu); pieces are scaled by CellSize / this. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Grid|Rock Pieces", meta = (ClampMin = "1.0", Units = "cm"))
	float RockPieceMeshSize = 67.f;

	/** Top height of the source piece meshes above their pivot (SM_RockSlab.report.json: 100 uu); pieces are scaled by BlockHeight / this. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Grid|Rock Pieces", meta = (ClampMin = "1.0", Units = "cm"))
	float RockPieceMeshHeight = 100.f;

	/**
	 * True when the imported piece meshes are the Blender canonical pieces mirrored on Y (the FBX import flips Y; provisional:
	 * SM_RockSlab.report.json asks to verify the first placement, task-230-12). Read at build to orient the pieces.
	 */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Grid|Rock Pieces")
	bool bRockPieceImportFlipsY = true;

	/** Broken rock piece meshes per shape (SM_RockSlabBroken_<Shape>_01 and _02, task-230-11), same canonical orientation as the intact pieces; swapped in around damaged cells. Unset meshes are tolerated (pieces tracked, not drawn). */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Grid|Rock Pieces")
	FRRRockPieceMeshes RockPieceBrokenMeshes;

	/** Material of the broken piece ISMs (sag by world position offset, task-230-09); null falls back to RockPieceMaterial, then to the mesh material. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Grid|Rock Pieces")
	TObjectPtr<UMaterialInterface> RockPieceBrokenMaterial;

	/** Crystal cluster drawn on each ore and heal ore cell (rock-render-damage; Duskite: SM_OreChunk_01), one instance per cell in the ore and heal ore chunk HISMs. Null tolerated (instances tracked, not drawn). */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Grid|Ore Crystals")
	TObjectPtr<UStaticMesh> OreCrystalMesh;

	/** Material of the ore crystal clusters, applied to every slot; null keeps the mesh materials. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Grid|Ore Crystals")
	TObjectPtr<UMaterialInterface> OreCrystalMaterial;

	/** Material of the heal ore crystal clusters (same mesh as ore), applied to every slot; null keeps the mesh materials. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Grid|Ore Crystals")
	TObjectPtr<UMaterialInterface> HealOreCrystalMaterial;

	/** Uniform scale of the crystal clusters (provisional: SM_OreChunk_01 is about 30 uu wide, 1.5 gives about 45 uu on a 67 uu cell). */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Grid|Ore Crystals", meta = (ClampMin = "0.01"))
	float OreCrystalScale = 1.5f;

	/**
	 * Crystal formations of the Duskite (Ore) deposits (task-234-03; SM_DuskiteDeposit_01..03 from task-234-02): one instance per
	 * deposit, mesh = entry hash(deposit id, DepositCrystalSeed) % count. Source meshes: pivot at the footprint centre, base at
	 * z 0, footprint 134 x 134 uu (2 x 2 cells of 67). Null entries are skipped; empty (or only null): ore keeps one OreCrystalMesh cluster per cell.
	 */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Grid|Ore Deposits")
	TArray<TObjectPtr<UStaticMesh>> OreDepositMeshes;

	/** Crystal formations of the heal ore deposits (heal veins), same rules as OreDepositMeshes; empty for now: heal ore keeps one cluster per cell. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Grid|Ore Deposits")
	TArray<TObjectPtr<UStaticMesh>> HealDepositMeshes;

	/** Optional override of the Duskite deposit crystals: applied only to the mesh slot named DepositCrystalSlotName. Null (default) keeps every slot material of the mesh (set at import). */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Grid|Ore Deposits")
	TObjectPtr<UMaterialInterface> OreDepositMaterial;

	/** Optional override of the heal deposit crystals (meshes with `rock` and `crystal` slots): applied only to the slot named DepositCrystalSlotName; null (default) keeps the mesh materials. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Grid|Ore Deposits")
	TObjectPtr<UMaterialInterface> HealDepositMaterial;

	/** Material slot name the per-type deposit material overrides (FName compare, case-insensitive); a mesh without such a slot keeps all its materials. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Grid|Ore Deposits")
	FName DepositCrystalSlotName = TEXT("crystal");

	/** Uniform scale of the deposit crystals (1: a 134 uu footprint covers a 2 x 2 deposit of 67 uu cells; provisional). */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Grid|Ore Deposits", meta = (ClampMin = "0.01"))
	float DepositCrystalScale = 1.f;

	/** Seed of the per-deposit mesh variant and quarter-turn hash: same layout, deposits and seed give the same formations. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Grid|Ore Deposits")
	int32 DepositCrystalSeed = 1;

	/**
	 * task-257-02 (owner 2026-10-20, provisional): seed of the crystal pulse desync. Every ore and heal ore crystal instance
	 * (deposit formation: id = deposit id; per-cell cluster: id = cell index) gets FRRPulseDesync phase and rate of (PulseSeed,
	 * id) in its per-instance custom data (deposits: DepositPulsePhaseCustomDataIndex / DepositPulseRateCustomDataIndex; clusters:
	 * PulsePhaseCustomDataIndex / PulseRateCustomDataIndex): same layout and seed, same pulses.
	 */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Grid|Ore Deposits")
	int32 PulseSeed = 1;

	/** Lowest crystal pulse rate (scale of the material PulseFrequency; owner 2026-10-20: -20 percent, provisional). */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Grid|Ore Deposits", meta = (ClampMin = "0.01"))
	float PulseRateMin = 0.8f;

	/** Highest crystal pulse rate (owner 2026-10-20: +20 percent, provisional). */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Grid|Ore Deposits", meta = (ClampMin = "0.01"))
	float PulseRateMax = 1.2f;

	/** Per-instance custom data float of the per-cell crystal cluster HISMs (fallback without deposit meshes, M_XPNutGlow children) receiving the pulse phase in turns (task-257-01: 4, after marked 0 and ore colour 1-3). */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Grid|Ore Deposits", meta = (ClampMin = "0", ClampMax = "15"))
	int32 PulsePhaseCustomDataIndex = 4;

	/** Per-instance custom data float of the per-cell crystal cluster HISMs receiving the pulse rate (M_XPNutGlow, task-257-01: 5). */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Grid|Ore Deposits", meta = (ClampMin = "0", ClampMax = "15"))
	int32 PulseRateCustomDataIndex = 5;

	/**
	 * task-267-01: per-instance custom data float of every deposit formation ISM (Duskite and heal) receiving the pulse phase in
	 * turns (M_DepositCrystalGlow). 13, beyond the 13 rock piece floats (0-12) M_RockSlab reads on the `rock` slot of the heal
	 * deposit meshes, so the heal deposits carry the pulse without touching the rock shake inputs 4-7.
	 */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Grid|Ore Deposits", meta = (ClampMin = "0", ClampMax = "31"))
	int32 DepositPulsePhaseCustomDataIndex = 13;

	/** task-267-01: per-instance custom data float of every deposit formation ISM receiving the pulse rate (M_DepositCrystalGlow): 14. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Grid|Ore Deposits", meta = (ClampMin = "0", ClampMax = "31"))
	int32 DepositPulseRateCustomDataIndex = 14;

	/** When false (default, owner 2026-10-19, task-237-01) the ore and heal ore crystals cast no shadow at all (CastShadow, dynamic, static and contact shadow off): deposit formation ISMs and the per-cell cluster fallback chunks. When true they keep the Ore / HealOre template shadow settings. Read when the components are created (BuildInstances). */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Grid|Ore Deposits")
	bool bDepositCrystalsCastShadow = false;

	/**
	 * When true (default, owner 2026-10-20, task-263-01) every render component built from a block template casts shadows
	 * (CastShadow and dynamic shadow on): rock piece ISMs, barrel HISMs, special ore, and the ore / heal ore crystals unless
	 * bDepositCrystalsCastShadow keeps those off. With the player's light as the only shadow-casting light, rocks cast, nothing else.
	 * The floor chunks never cast (they only receive) and the collision ISMs stay hidden without shadow, whatever this flag.
	 * Read when the components are created (BuildInstances); it overrides the block template shadow flags.
	 */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Grid|Rendering")
	bool bBlocksCastShadows = true;

	/** Seed of the per-corner variant and full-piece rotation hash: same layout and seed give the same pieces. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Grid|Rock Pieces")
	int32 RockPieceSeed = 1;

	/** Allow Nanite on the rock piece ISMs (owner 2026-10-17: Nanite assumed; the meshes need Nanite enabled at import). False forces the fallback mesh. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Grid|Rock Pieces")
	bool bRockPiecesUseNanite = true;

	/** Allow Nanite on the broken piece ISMs too (task-230-17: false). Under Nanite the M_RockSlab broken block sag did not show in game: with r.Nanite 0 the same damaged wall sags. The shake offset does draw on intact Nanite pieces (task-231-01, rr.Debug.ShakeCell captures). Broken pieces exist only around damaged cells, so their non-Nanite fallback costs little. Ignored when bRockPiecesUseNanite is false. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Grid|Rock Pieces")
	bool bBrokenRockPiecesUseNanite = false;

	/** Mesh of barrel blocks (render only). Fitted to one cell from its bounds (GetBlockRenderTransform); its collision is never used. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Grid|Visuals")
	TObjectPtr<UStaticMesh> BarrelMesh;

	/** Shape of the hidden barrel collision ISM, scaled like a MeshBaseSize cube to the block volume. Defaults to the engine cylinder (the barrel shape before task-107); null falls back to BarrelMesh. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Grid|Visuals")
	TObjectPtr<UStaticMesh> BarrelCollisionMesh;

	/** Material of barrel blocks. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Grid|Visuals")
	TObjectPtr<UMaterialInterface> BarrelMaterial;

	/** Opacity of the barrel shadows before the global multiplier (task-472-01, 0.6, owner 2026-11-06 Q3, provisional). Read at BuildInstances. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Grid|Barrel Shadow", meta = (ClampMin = "0", ClampMax = "1"))
	float BarrelShadowOpacity = 0.6f;

	/** Barrel shadow size as a multiple of the barrel width before the global multiplier (task-472-01, 1.2, provisional). Read at BuildInstances. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Grid|Barrel Shadow", meta = (ClampMin = "0", UIMax = "3"))
	float BarrelShadowScale = 1.2f;

	/** Places the armored crates of the secondary objective at build when the level draws them (task-557); off = never placed. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Grid|Armored Crates")
	bool bPlaceArmoredCrates = true;

	/** Collision top of an armored crate cell, the crate mesh height (100 cm, about a barrel). */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Grid|Armored Crates", meta = (ClampMin = "1.0", Units = "cm"))
	float ArmoredCrateHeight = 100.f;

	/** Display actor spawned per crate in game worlds (BP_ArmoredCrate in the arena grid Blueprint); null = no display. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Grid|Armored Crates")
	TSubclassOf<ARRArmoredCrate> ArmoredCrateClass;

	/**
	 * Side of a black box in cells (task-590, owner Q4 2026-11-22: twice the task-577 size, 4 x 4 instead of 2 x 2, provisional):
	 * its BlackBox cells (collision, shots, miner), placement square and free rings, aim assist outline. Keep ARRBlackBox BodyScale
	 * at BlackBoxCells / 2 so the pod drawn matches it.
	 */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Grid|Black Boxes", meta = (ClampMin = "1"))
	int32 BlackBoxCells = 4;

	/** Collision top of a black box cell (task-590: the pod drawn x2 is 142 cm high, was 71 at 90; above the weapons' ShotHeight 50 so shots stop on it). */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Grid|Black Boxes", meta = (ClampMin = "1.0", Units = "cm"))
	float BlackBoxHeight = 180.f;

	/** Display actor spawned per black box in game worlds (BP_BlackBox in the arena grid Blueprint); null = no display. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Grid|Black Boxes")
	TSubclassOf<ARRBlackBox> BlackBoxClass;

	/** Data chip a black box pops when it opens (the big XP chip, BP_PickupXPBig); its XP is the SecondaryObjectives.csv ChipXP. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Grid|Black Boxes")
	TSubclassOf<ARRPickup> BlackBoxChipClass;

	/** Height above the floor top where the data chip pops from (inside the wreck, under its top). */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Grid|Black Boxes", meta = (ClampMin = "0", Units = "cm"))
	float BlackBoxChipHeight = 60.f;

	/** Display actor spawned per rare ore vein in game worlds (task-579: vein look and beacon; BP in the arena grid Blueprint); null = no display. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Grid|Rare Ore")
	TSubclassOf<ARRRareOreVein> RareOreVeinClass;

	/**
	 * Rare ore shard a vein pops when dug (task-579): an objective pickup counted on RARE ORE when collected, worth no Duskite and
	 * no XP. Null = BlackBoxChipClass as a placeholder until the shard Blueprint exists.
	 */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Grid|Rare Ore")
	TSubclassOf<ARRPickup> RareOreShardClass;

	/** Height above the floor top where a shard pops from (on the vein's wall face). */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Grid|Rare Ore", meta = (ClampMin = "0", Units = "cm"))
	float RareOreShardHeight = 60.f;

	/** No rare vein within this Chebyshev distance in cells of the spawn: the arrival extractor clears its footprint there (as black boxes). */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Grid|Rare Ore", meta = (ClampMin = "0"))
	int32 RareVeinSpawnClearCells = 12;

	/** Task-578-07: no special barrel within this many cells (Chebyshev) of the spawn, where the arrival extractor lands and clears its footprint. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Grid|Special Barrels", meta = (ClampMin = "0"))
	int32 SpecialBarrelSpawnClearCells = 12;

	/**
	 * Marker drawn over each special barrel (task-559): the blue-white company band and the white beacon, a mesh built in the space
	 * of BarrelMesh (SM_SpecialBarrelMarker), drawn with the barrel's render transform and its fuse shake; null = no marker.
	 */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Grid|Special Barrels")
	TObjectPtr<UStaticMesh> SpecialBarrelMarkerMesh;

	/**
	 * Task-578: the explosive object drawn instead of the barrel for each special barrel (SM_SpecialBarrel, owner Meshy mesh). When set,
	 * the special barrel's barrel instance is collapsed (scale 0, collision unchanged) and this mesh is drawn in its place, with the
	 * fuse shake, and the fuse progress (0..1) in custom primitive data float BarrelFuseCustomDataIndex for its blink; it replaces
	 * SpecialBarrelMarkerMesh. Null = the barrel with SpecialBarrelMarkerMesh (task-559 look).
	 */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Grid|Special Barrels")
	TObjectPtr<UStaticMesh> SpecialBarrelMesh;

	/**
	 * Task-578-06 (owner 2026-11-21, "Tu peux le faire 2 fois plus gros, il faut qu'il ressorte", provisional): size factor of the
	 * SpecialBarrelMesh crate over the one-cell barrel fit, in every dimension, centred on its cell; its collision instance (width
	 * and top) and its blob shadow grow by the same factor. Rules unchanged. Only used while SpecialBarrelMesh is set.
	 */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Grid|Special Barrels", meta = (ClampMin = "0.1"))
	float SpecialBarrelScale = 2.f;

	// --- Components ---

	/** Root: the grid origin (cell (0, 0) corner, floor top). */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Grid|Components")
	TObjectPtr<USceneComponent> GridRoot;

	/** Template of the floor chunk HISMs (mesh, material, collision, shadow settings); empty. Floor slabs: one per open (non-void, non-block) cell. */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Grid|Components")
	TObjectPtr<UHierarchicalInstancedStaticMeshComponent> FloorInstances;

	/** Template of the rock piece ISMs (rendering only: shadow, distance field and visibility settings; mesh and material are replaced per piece); empty. */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Grid|Components")
	TObjectPtr<UHierarchicalInstancedStaticMeshComponent> RockInstances;

	/** Template of the ore chunk HISMs (rendering only); empty. */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Grid|Components")
	TObjectPtr<UHierarchicalInstancedStaticMeshComponent> OreInstances;

	/** Template of the healing ore chunk HISMs (rendering only); empty. */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Grid|Components")
	TObjectPtr<UHierarchicalInstancedStaticMeshComponent> HealOreInstances;

	/** Template of the special ore chunk HISMs (rendering only); empty. */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Grid|Components")
	TObjectPtr<UHierarchicalInstancedStaticMeshComponent> SpecialOreInstances;

	/** Template of the barrel chunk HISMs (rendering only); empty. */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Grid|Components")
	TObjectPtr<UHierarchicalInstancedStaticMeshComponent> BarrelInstances;

	/** Template of the rock collision chunk ISMs (hidden, remove-at-swap); empty. */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Grid|Components")
	TObjectPtr<UInstancedStaticMeshComponent> RockCollision;

	/** Template of the ore collision chunk ISMs (hidden, remove-at-swap); empty. */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Grid|Components")
	TObjectPtr<UInstancedStaticMeshComponent> OreCollision;

	/** Template of the healing ore collision chunk ISMs (hidden, remove-at-swap); empty. */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Grid|Components")
	TObjectPtr<UInstancedStaticMeshComponent> HealOreCollision;

	/** Template of the special ore collision chunk ISMs (hidden, remove-at-swap); empty. */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Grid|Components")
	TObjectPtr<UInstancedStaticMeshComponent> SpecialOreCollision;

	/** Template of the barrel collision chunk ISMs (hidden, remove-at-swap); empty. */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Grid|Components")
	TObjectPtr<UInstancedStaticMeshComponent> BarrelCollision;

	/** Template of the armored crate cells (task-557): never drawn (the crate actors draw them); empty. */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Grid|Components")
	TObjectPtr<UHierarchicalInstancedStaticMeshComponent> ArmoredCrateInstances;

	/** Template of the armored crate collision chunk ISMs (hidden, remove-at-swap, rock cube shape); empty. */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Grid|Components")
	TObjectPtr<UInstancedStaticMeshComponent> ArmoredCrateCollision;

	/** Template of the black box cells (task-558): never drawn (the black box actors draw them); empty. */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Grid|Components")
	TObjectPtr<UHierarchicalInstancedStaticMeshComponent> BlackBoxInstances;

	/** Template of the black box collision chunk ISMs (hidden, remove-at-swap, rock cube shape); empty. */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Grid|Components")
	TObjectPtr<UInstancedStaticMeshComponent> BlackBoxCollision;

	// --- Loaded layout and runtime state (rebuilt from the file, not saved) ---

	/** Grid width in cells from the loaded layout; 0 when none is loaded. */
	UPROPERTY(VisibleInstanceOnly, Transient, Category = "Grid|State")
	int32 GridWidth = 0;

	/** Grid height in cells from the loaded layout; 0 when none is loaded. */
	UPROPERTY(VisibleInstanceOnly, Transient, Category = "Grid|State")
	int32 GridHeight = 0;

	/** Spawn cell from the loaded layout; (-1, -1) when none. */
	UPROPERTY(VisibleInstanceOnly, Transient, Category = "Grid|State")
	FIntPoint SpawnCell = FIntPoint(-1, -1);

	/** Current cell types, row-major: index = Y * GridWidth + X. The terrain source of truth; destroyed blocks become Floor. */
	UPROPERTY(Transient)
	TArray<ERRCellType> Cells;

	/** Remaining block health per cell in dig-seconds, row-major; 0 on cells without a block. */
	UPROPERTY(Transient)
	TArray<float> CellHealth;

	/** Remaining shot health per cell, row-major: BarrelShotHealth on barrel cells, 0 elsewhere and once destroyed. */
	UPROPERTY(Transient)
	TArray<float> CellShotHealth;

	/** Explosion source object per barrel cell, created on first request (GetBarrelSource); kept so each stays unique and alive. */
	UPROPERTY(Transient)
	TMap<FIntPoint, TObjectPtr<URRBarrelSource>> BarrelSources;

	/** Deposit id per cell, row-major; INDEX_NONE outside deposits and once the block is destroyed. */
	UPROPERTY(Transient)
	TArray<int32> CellDepositId;

	/** Every deposit of the last build, id = index (layout veins first, then table deposits). */
	UPROPERTY(VisibleInstanceOnly, Transient, Category = "Grid|State")
	TArray<FRRGridDeposit> Deposits;

	/** Deposits placed per ore type row at the last build. */
	UPROPERTY(VisibleInstanceOnly, Transient, Category = "Grid|State")
	TMap<FName, int32> PlacedDepositCounts;

	/** Veins placed per ore type row at the last build (task-552). */
	UPROPERTY(VisibleInstanceOnly, Transient, Category = "Grid|State")
	TMap<FName, int32> PlacedVeinCounts;

	/** Dig drops already spawned per cell, row-major; compared with the DropInterval multiples crossed. */
	UPROPERTY(Transient)
	TArray<int32> CellDigDrops;

	/** Cell -> instance index of the cell's block in its chunk block collision ISM (and barrel HISM, same index), row-major; INDEX_NONE on non-block cells. Rock piece types have no per-cell rendering instance. */
	UPROPERTY(Transient)
	TArray<int32> CellInstanceIndex;

	/** Cell -> instance index of the cell's floor slab in its chunk floor HISM, row-major; INDEX_NONE on void cells. */
	UPROPERTY(Transient)
	TArray<int32> CellFloorInstanceIndex;

	/** Every rock piece visual, index = ((set * piece shape count + shape) * PieceVariantSlots + variant) * chunk count + chunk Y * ChunkCount.X + chunk X (GetPieceVisualIndex); owns the piece ISMs. */
	UPROPERTY(Transient)
	TArray<FRRGridPieceVisual> PieceVisuals;

	/** Deposit crystal ISMs (task-234-03), one per block type and mesh variant, created at build for the types that UsesDepositCrystals. */
	UPROPERTY(Transient)
	TArray<FRRGridDepositVisual> DepositVisuals;

	/** Deposit id -> index in DepositVisuals of its crystal; INDEX_NONE without one (type on per-cell clusters, or crystal removed at the first broken block). */
	TArray<int32> DepositCrystalVisual;

	/** Deposit id -> instance index of its crystal in its DepositVisuals ISM; INDEX_NONE without one. */
	TArray<int32> DepositCrystalInstance;

	/** Variant slots per piece set and shape in PieceVisuals: the longest mesh list at the last build (at least 1). */
	int32 PieceVariantSlots = 1;

	/** Corner -> index in PieceVisuals of its piece, row-major over (GridWidth + 1) x (GridHeight + 1); INDEX_NONE for an empty corner. */
	TArray<int32> CornerPieceVisual;

	/** Corner -> instance index of its piece in CornerPieceVisual's ISM; INDEX_NONE for an empty corner. */
	TArray<int32> CornerPieceInstance;

	/** Corner -> broken flag: set when one of its 4 cells first has display damage above 0, never cleared until the next build (damage only rises); the corner's piece uses the broken set. */
	TBitArray<> CornerBroken;

	/** Piece shape per corner mask (0..15), from BuildPieceTable; meaningless for mask 0 (empty corner). */
	ERRRockPieceShape PieceShapeByMask[16] = {};

	/** Yaw quarter turns per corner mask (0..15), from BuildPieceTable. */
	uint8 PieceTurnsByMask[16] = {};

	/** Chunk counts along X and Y at the last build (grid size / ChunkCells, rounded up). */
	UPROPERTY(Transient)
	FIntPoint ChunkCount = FIntPoint::ZeroValue;

	/** Every chunk visual, index = GetVisualSlot(type) * chunk count + chunk Y * ChunkCount.X + chunk X (see GetVisualIndex); owns the chunk components. */
	UPROPERTY(Transient)
	TArray<FRRGridChunkVisual> ChunkVisuals;

	/** Chunk component (render or collision) -> index in ChunkVisuals, for GetCellFromHit. Components are kept alive by ChunkVisuals. */
	TMap<const UPrimitiveComponent*, int32> VisualByComponent;

	/** Cells whose block is currently shaking, with a per-cell phase so neighbors do not move in lockstep. */
	TMap<FIntPoint, float> ShakingCells;

	/** Fusing barrels by cell (task-114-01): lit at 0 health, removed when the cell is destroyed or on rebuild. */
	TMap<FIntPoint, FBarrelFuse> BarrelFuses;

	/** Every ground telegraph created for barrel fuses (one at BeginPlay in a rendering game world, then on demand; registered on this actor, reused). */
	UPROPERTY(Transient)
	TArray<TObjectPtr<URRGroundTelegraphComponent>> BarrelTelegraphs;

	/** Hidden telegraphs of BarrelTelegraphs ready for the next fuse. */
	UPROPERTY(Transient)
	TArray<TObjectPtr<URRGroundTelegraphComponent>> FreeBarrelTelegraphs;

	/** One light-independent shadow per standing barrel cell (task-472-01): built with the instances, destroyed with the barrel. */
	UPROPERTY(Transient)
	TMap<FIntPoint, TObjectPtr<URRBlobShadowComponent>> BarrelShadows;

	/** Creates the shadow of every barrel cell (end of BuildInstances): on the floor top at the cell centre, barrel width footprint. */
	void BuildBarrelShadows();

	/** Destroys the shadow of the barrel in Cell, if any. */
	void RemoveBarrelShadow(FIntPoint Cell);

	/** Armored crates of the last build, id = index (task-557). */
	UPROPERTY(VisibleInstanceOnly, Transient, Category = "Grid|State")
	TArray<FRRGridArmoredCrate> ArmoredCrates;

	/** Crate id per cell, row-major; INDEX_NONE outside crates and once opened. */
	TArray<int32> CellCrateId;

	/** Display actor per crate id (game worlds); destroyed on rebuild. */
	UPROPERTY(Transient)
	TArray<TObjectPtr<ARRArmoredCrate>> ArmoredCrateActors;

	/** ERRSecondaryObjectiveType drawn at the last BuildDeposits. */
	uint8 DrawnSecondaryObjective = 0;

	/** End of BuildDeposits: draws the level's secondary objective and, for armored crates, places them on layout floor. */
	void PlaceArmoredCrates();

	/** End of the build (game worlds): spawns the crate actors and starts the level's secondary objective. */
	void BeginArmoredCrates();

	/** Destroys the crate display actors. */
	void DestroyArmoredCrateActors();

	/** Opens crate CrateId with Source: its 4 cells become floor, Duskite pops, the actor opens, the objective counts. */
	bool OpenArmoredCrate(int32 CrateId, ERRTerrainDamageSource Source);

	/**
	 * Secondary objective type of this build (ERRSecondaryObjectiveType value): ForcedSecondaryObjective when set, else the
	 * rr.SecondaryObjective.Force console variable when above 0 (non-shipping), else the draw of the run level and OreSeed.
	 */
	uint8 ChooseSecondaryObjective() const;

	/** Run level the secondary objective rules use (draw, crate count): the run's level index while a run is in progress, else 1. */
	int32 GetObjectiveRunLevel() const;

	/** Tests: forces the secondary objective type of the next builds (ERRSecondaryObjectiveType value); 0 = drawn. */
	uint8 ForcedSecondaryObjective = 0;

	/** Black boxes of the last build, id = index (task-558). */
	UPROPERTY(VisibleInstanceOnly, Transient, Category = "Grid|State")
	TArray<FRRGridBlackBox> BlackBoxes;

	/** Black box id per cell, row-major; INDEX_NONE outside black boxes and once opened. */
	TArray<int32> CellBlackBoxId;

	/** Display actor per black box id (game worlds); destroyed on rebuild. */
	UPROPERTY(Transient)
	TArray<TObjectPtr<ARRBlackBox>> BlackBoxActors;

	/** After PlaceArmoredCrates: for black boxes, places them on walkable layout floor with FreeCells rings of plain floor all around (task-577). */
	void PlaceBlackBoxes();

	/** End of the build (game worlds), before the objective starts: spawns the black box actors. */
	void BeginBlackBoxes();

	/** Destroys the black box display actors. */
	void DestroyBlackBoxActors();

	/**
	 * Destroys black box BlackBoxId with Source (task-577): its cells become floor, it breaks apart (Rig teal debris through
	 * URRExplosionSubsystem::PlayBlockDebris, the actor's Break), its data chip pops as a reward, and the destruction counts on the
	 * secondary objective (not when the extractor removes it).
	 */
	bool DestroyBlackBox(int32 BlackBoxId, ERRTerrainDamageSource Source);

	/**
	 * No black box cell within this Chebyshev distance in cells of the spawn (task-577): the arrival extractor clears its footprint
	 * (ARRShuttle FootprintCells 16 x 12 plus ClearMarginCells 2, so 10 cells from the spawn) at the level start.
	 */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Grid|Black Boxes", meta = (ClampMin = "0"))
	int32 BlackBoxSpawnClearCells = 12;

	/** Debris particles per cell when a black box breaks apart (BlackBoxCells squared cells; the block debris effect caps the total). */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Grid|Black Boxes", meta = (ClampMin = "1"))
	int32 BlackBoxDebrisPerCell = 8;

	/** Height above the floor top of a black box's damage numbers (above the wreck top, 142 cm since task-590). */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Grid|Black Boxes", meta = (ClampMin = "0", Units = "cm"))
	float BlackBoxDamageNumberHeight = 200.f;

	/** Special barrels of the last build, id = index (task-559). */
	UPROPERTY(VisibleInstanceOnly, Transient, Category = "Grid|State")
	TArray<FRRGridSpecialBarrel> SpecialBarrels;

	/** Special barrel id per cell, row-major; INDEX_NONE elsewhere and once destroyed. */
	TArray<int32> CellSpecialBarrelId;

	/** Marker component per special barrel id (null once destroyed); destroyed on rebuild. */
	UPROPERTY(Transient)
	TArray<TObjectPtr<UStaticMeshComponent>> SpecialBarrelMarkers;

	/**
	 * After PlaceBlackBoxes: for special barrels, turns walkable layout floor cells into Barrel cells with plain floor under the
	 * crate overhang and FreeCells rings beyond (task-578-07), away from the spawn, spread MinItemSpacing apart.
	 */
	void PlaceSpecialBarrels();

	/** End of the build: one marker component per standing special barrel (SpecialBarrelMarkerMesh). */
	void BuildSpecialBarrelMarkers();

	/** Destroys the marker components. */
	void DestroySpecialBarrelMarkers();

	/** Moves the marker of the special barrel in Cell (if any) to the barrel's render transform plus Offset (fuse and dig shake). */
	void UpdateSpecialBarrelMarker(FIntPoint Cell, const FVector& Offset);

	/** The barrel cell of a special barrel was destroyed by Source: its marker goes; it counts unless the extractor removed it. */
	void OnSpecialBarrelDestroyed(FIntPoint Cell, ERRTerrainDamageSource Source);

	/** Rare ore veins of the last build, id = index (task-579). */
	UPROPERTY(VisibleInstanceOnly, Transient, Category = "Grid|State")
	TArray<FRRGridRareVein> RareVeins;

	/** Rare vein id per cell, row-major; INDEX_NONE elsewhere and once dug. */
	TArray<int32> CellRareVeinId;

	/** Display actor per rare vein id (game worlds); destroyed on rebuild. */
	UPROPERTY(Transient)
	TArray<TObjectPtr<ARRRareOreVein>> RareVeinActors;

	/** Dig health of a rare vein cell in dig-seconds (row RareOre Health, read at placement); 0 = SpecialOreHealth. */
	float RareVeinHealth = 0.f;

	/**
	 * After PlaceSpecialBarrels: for rare ore, turns layout rock cells in walls along paths walked from the spawn (a floor cell
	 * beside, rock behind) into SpecialOre cells, spread MinItemSpacing apart, none near the spawn.
	 */
	void PlaceRareVeins();

	/** End of the build (game worlds), before the objective starts: spawns the rare vein display actors. */
	void BeginRareVeins();

	/** Destroys the rare vein display actors. */
	void DestroyRareVeinActors();

	/** The cell of a rare vein was destroyed by Source: its actor goes and its shard pops (at rest under the extractor). */
	void OnRareVeinDestroyed(FIntPoint Cell, ERRTerrainDamageSource Source);

	/** Block cells marked as objective rocks (SetCellMarked). Reset on rebuild; a destroyed block leaves the set. */
	TSet<FIntPoint> MarkedCells;

	/** One queued explosion block (QueueDestroyCellsInRadius). */
	struct FPendingCellDestruction
	{
		/** Cell to destroy; skipped if it is no longer a block when its turn comes. */
		FIntPoint Cell = FIntPoint::ZeroValue;
		/** Terrain source passed to DestroyCell. */
		ERRTerrainDamageSource Source = ERRTerrainDamageSource::Barrel;
	};

	/** Queued explosion blocks, FIFO per explosion, each explosion's blocks nearest to its center first; consumed from PendingCellDestructionHead. */
	TArray<FPendingCellDestruction> PendingCellDestructions;

	/** Index of the next block to destroy in PendingCellDestructions (the array is reset when it is consumed). */
	int32 PendingCellDestructionHead = 0;

	/** GFrameCounter of the frame whose budget DestructionSpentSeconds and DestructionCellsThisFrame count. */
	uint64 DestructionBudgetFrame = MAX_uint64;

	/** Game-thread seconds already spent destroying queued blocks in DestructionBudgetFrame. */
	double DestructionSpentSeconds = 0.0;

	/** Queued blocks destroyed in DestructionBudgetFrame (the first one of a frame ignores the budget). */
	int32 DestructionCellsThisFrame = 0;

	/** Layout of the incremental build in progress (task-493-01); reset when its last unit has run. */
	TSharedPtr<const FRRLayoutData> IncrementalLayout;

	/** Incremental build units done and planned. */
	int32 IncrementalUnitsDone = 0;
	int32 IncrementalUnitsTotal = 0;

	/** Built by an external owner (SetExternalBuild): OnConstruction and BeginPlay skip RebuildFromLayout. */
	bool bExternalBuild = false;
};
