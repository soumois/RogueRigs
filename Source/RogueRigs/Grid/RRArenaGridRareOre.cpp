// Rogue Rigs - arena grid, rare ore veins (task-579, objective-variants): SpecialOre cells made from rock in walls along paths,
// display actors (vein look and beacon), dig like an ore deposit, one rare ore shard popped per vein.

#include "Grid/RRArenaGrid.h"

#include "Grid/RRGridItemPlacement.h"
#include "RogueRigs.h"
#include "Engine/World.h"
#include "Misc/Crc.h"
#include "Objectives/RRRareOreVein.h"
#include "Objectives/RRSecondaryObjectiveSubsystem.h"
#include "Pickups/RRPickupSubsystem.h"

namespace RRArenaGridRareOrePrivate
{
	/** lowbias32 (same mix as the grid's other placement hashes). */
	uint32 Mix(uint32 Value)
	{
		Value ^= Value >> 16;
		Value *= 0x7feb352du;
		Value ^= Value >> 15;
		Value *= 0x846ca68bu;
		Value ^= Value >> 16;
		return Value;
	}
}

int32 ARRArenaGrid::GetRareVeinId(FIntPoint Cell) const
{
	if (!IsValidCell(Cell) || !CellRareVeinId.IsValidIndex(GetCellIndex(Cell)) || Cells[GetCellIndex(Cell)] != ERRCellType::SpecialOre)
	{
		return INDEX_NONE;
	}
	const int32 RareVeinId = CellRareVeinId[GetCellIndex(Cell)];
	return RareVeins.IsValidIndex(RareVeinId) ? RareVeinId : INDEX_NONE;
}

int32 ARRArenaGrid::GetDugRareVeinCount() const
{
	int32 Dug = 0;
	for (const FRRGridRareVein& RareVein : RareVeins)
	{
		Dug += RareVein.bDug ? 1 : 0;
	}
	return Dug;
}

ARRRareOreVein* ARRArenaGrid::GetRareVeinActor(int32 RareVeinId) const
{
	return RareVeinActors.IsValidIndex(RareVeinId) ? RareVeinActors[RareVeinId].Get() : nullptr;
}

TSubclassOf<ARRPickup> ARRArenaGrid::GetRareOreShardClass() const
{
	return RareOreShardClass ? RareOreShardClass : BlackBoxChipClass;
}

void ARRArenaGrid::PlaceRareVeins()
{
	using RRArenaGridRareOrePrivate::Mix;
	RareVeins.Reset();
	RareVeinHealth = 0.f;
	CellRareVeinId.Init(INDEX_NONE, Cells.Num());
	FRRSecondaryObjectiveRow Row;
	if (static_cast<ERRSecondaryObjectiveType>(DrawnSecondaryObjective) != ERRSecondaryObjectiveType::RareOre
		|| !URRSecondaryObjectiveSubsystem::GetRow(ERRSecondaryObjectiveType::RareOre, Row) || Row.ItemCount <= 0)
	{
		return;
	}
	RareVeinHealth = FMath::Max(Row.Health, 0.f);

	const TArray<int32> PathDistance = RRGridItemPlacement::ComputePathDistances(Cells, GridWidth, GridHeight, SpawnCell);
	auto TypeAt = [this](int32 X, int32 Y) { return IsValidCell(FIntPoint(X, Y)) ? Cells[GetCellIndex(FIntPoint(X, Y))] : ERRCellType::Void; };
	auto IsWalkedFloor = [this, &TypeAt, &PathDistance](int32 X, int32 Y)
	{
		return TypeAt(X, Y) == ERRCellType::Floor && PathDistance[GetCellIndex(FIntPoint(X, Y))] == 0;
	};
	// A vein replaces plain layout rock in a flat wall face along a path: walked floor on one side, rock pieces behind it and on both
	// sides along the face (so the face is a wall, not a pillar tip), no other vein or barrel in its 8 neighbours. Returns the floor side.
	auto FindWallSide = [&TypeAt, &IsWalkedFloor](int32 X, int32 Y, FIntPoint& OutSide)
	{
		if (TypeAt(X, Y) != ERRCellType::Rock)
		{
			return false;
		}
		for (int32 DY = -1; DY <= 1; ++DY)
		{
			for (int32 DX = -1; DX <= 1; ++DX)
			{
				const ERRCellType Around = TypeAt(X + DX, Y + DY);
				if (Around == ERRCellType::SpecialOre || Around == ERRCellType::Barrel)
				{
					return false;
				}
			}
		}
		const FIntPoint Sides[] = { FIntPoint(1, 0), FIntPoint(-1, 0), FIntPoint(0, 1), FIntPoint(0, -1) };
		for (const FIntPoint& Side : Sides)
		{
			const FIntPoint Along(Side.Y, Side.X);
			if (IsWalkedFloor(X + Side.X, Y + Side.Y) && IsRockPieceType(TypeAt(X - Side.X, Y - Side.Y))
				&& IsRockPieceType(TypeAt(X + Along.X, Y + Along.Y)) && IsRockPieceType(TypeAt(X - Along.X, Y - Along.Y)))
			{
				OutSide = Side;
				return true;
			}
		}
		return false;
	};

	struct FCandidate
	{
		FIntPoint Cell;
		FVector2D Center;
		FIntPoint Side;
		uint32 Order;
	};
	const uint32 LayoutHash = FCrc::StrCrc32(*LayoutName);
	TArray<FCandidate> Candidates;
	for (int32 Y = 0; Y < GridHeight; ++Y)
	{
		for (int32 X = 0; X < GridWidth; ++X)
		{
			FIntPoint Side;
			if (!FindWallSide(X, Y, Side))
			{
				continue;
			}
			// The arrival extractor clears its footprint around the spawn at the level start: no vein there.
			if (IsValidCell(SpawnCell) && FMath::Max(FMath::Abs(X - SpawnCell.X), FMath::Abs(Y - SpawnCell.Y)) <= RareVeinSpawnClearCells)
			{
				continue;
			}
			const uint32 Order = Mix(Mix(static_cast<uint32>(X) * 0x85ebca6bu ^ static_cast<uint32>(OreSeed) * 0xc2b2ae35u)
				^ static_cast<uint32>(Y) * 0x27d4eb2fu ^ LayoutHash);
			Candidates.Add({ FIntPoint(X, Y), FVector2D((X + 0.5) * CellSize, (Y + 0.5) * CellSize), Side, Order });
		}
	}
	Candidates.Sort([](const FCandidate& A, const FCandidate& B)
	{
		return A.Order != B.Order ? A.Order < B.Order : (A.Cell.Y != B.Cell.Y ? A.Cell.Y < B.Cell.Y : A.Cell.X < B.Cell.X);
	});

	TArray<FVector2D> PlacedCenters;
	RRGridItemPlacement::PlaceSpread(Candidates, Row.MinItemSpacing, Row.ItemCount, PlacedCenters,
		[&](const FCandidate& Candidate)
		{
			// A vein placed meanwhile changed the cells: re-check the spot.
			FIntPoint Side;
			return FindWallSide(Candidate.Cell.X, Candidate.Cell.Y, Side);
		},
		[&](const FCandidate& Candidate)
		{
			const int32 Index = GetCellIndex(Candidate.Cell);
			CellRareVeinId[Index] = RareVeins.Num();
			Cells[Index] = ERRCellType::SpecialOre;
			FRRGridRareVein& RareVein = RareVeins.AddDefaulted_GetRef();
			RareVein.Cell = Candidate.Cell;
			RareVein.FloorSide = Candidate.Side;
		});

	FString Spots;
	for (const FRRGridRareVein& RareVein : RareVeins)
	{
		Spots += FString::Printf(TEXT("%s(%d, %d)"), Spots.IsEmpty() ? TEXT("") : TEXT(", "), RareVein.Cell.X, RareVein.Cell.Y);
	}
	UE_LOG(LogRogueRigs, Log, TEXT("ARRArenaGrid %s: %d rare vein(s) placed of %d (%d wall candidate spots along the paths) on layout %s, seed %d, dig health %.1f: %s."),
		*GetName(), RareVeins.Num(), Row.ItemCount, Candidates.Num(), *LayoutName, OreSeed, GetBlockMaxHealth(ERRCellType::SpecialOre), *Spots);
	if (RareVeins.Num() < Row.ItemCount)
	{
		UE_LOG(LogRogueRigs, Warning, TEXT("ARRArenaGrid %s: only %d rare vein(s) fit layout %s (wanted %d)."), *GetName(), RareVeins.Num(), *LayoutName, Row.ItemCount);
	}
}

void ARRArenaGrid::BeginRareVeins()
{
	DestroyRareVeinActors();
	UWorld* World = GetWorld();
	if (!World || !World->IsGameWorld() || !RareOreVeinClass)
	{
		return;
	}
	RareVeinActors.SetNum(RareVeins.Num());
	for (int32 RareVeinId = 0; RareVeinId < RareVeins.Num(); ++RareVeinId)
	{
		const FRRGridRareVein& RareVein = RareVeins[RareVeinId];
		if (RareVein.bDug)
		{
			continue;
		}
		FActorSpawnParameters Params;
		Params.Owner = this;
		Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
		// +X of the actor looks at the open floor beside the wall.
		// Variation (task-579 Q8, one mesh): a quarter turn drawn per vein from its cell, so the same layout always looks the same;
		// every face of the mesh carries crystals, so a crystal face always looks at the floor.
		const uint32 CellHash = HashCombine(GetTypeHash(RareVein.Cell.X), GetTypeHash(RareVein.Cell.Y) * 0x9e3779b9u);
		const double QuarterTurn = 90.0 * static_cast<double>((CellHash >> 3) % 4u);
		const FRotator Facing(0.f, FMath::RadiansToDegrees(FMath::Atan2(static_cast<double>(RareVein.FloorSide.Y), static_cast<double>(RareVein.FloorSide.X))) + QuarterTurn, 0.f);
		const FTransform Transform(GetActorRotation().Quaternion() * Facing.Quaternion(), GetCellCenter(RareVein.Cell.X, RareVein.Cell.Y));
		if (ARRRareOreVein* Actor = World->SpawnActor<ARRRareOreVein>(RareOreVeinClass, Transform, Params))
		{
			Actor->SetRareVeinId(RareVeinId);
			RareVeinActors[RareVeinId] = Actor;
		}
	}
}

void ARRArenaGrid::DestroyRareVeinActors()
{
	for (TObjectPtr<ARRRareOreVein>& Actor : RareVeinActors)
	{
		if (IsValid(Actor))
		{
			Actor->Destroy();
		}
	}
	RareVeinActors.Reset();
}

void ARRArenaGrid::OnRareVeinDestroyed(FIntPoint Cell, ERRTerrainDamageSource Source)
{
	const int32 Index = GetCellIndex(Cell);
	const int32 RareVeinId = CellRareVeinId.IsValidIndex(Index) ? CellRareVeinId[Index] : INDEX_NONE;
	if (!RareVeins.IsValidIndex(RareVeinId) || RareVeins[RareVeinId].bDug)
	{
		return;
	}
	CellRareVeinId[Index] = INDEX_NONE;
	FRRGridRareVein& RareVein = RareVeins[RareVeinId];
	RareVein.bDug = true;
	if (ARRRareOreVein* Actor = GetRareVeinActor(RareVeinId))
	{
		Actor->Dig();
	}

	// One shard, whatever destroyed the vein (dig, explosion), on the wall face; under the extractor it appears at rest. The shard
	// is no Duskite and gives no XP (row ChipXP 0): only its pickup counts (objective-variants).
	FRRSecondaryObjectiveRow Row;
	const float ShardXP = URRSecondaryObjectiveSubsystem::GetRow(ERRSecondaryObjectiveType::RareOre, Row) ? FMath::Max(Row.ChipXP, 0.f) : 0.f;
	bool bShardRequested = false;
	UWorld* World = GetWorld();
	const TSubclassOf<ARRPickup> ShardClass = GetRareOreShardClass();
	if (World && ShardClass)
	{
		if (URRPickupSubsystem* Pickups = World->GetSubsystem<URRPickupSubsystem>())
		{
			const FVector Face = GetCellFaceCenter(Cell, RareVein.FloorSide);
			const FVector Location(Face.X, Face.Y, GetActorLocation().Z + RareOreShardHeight);
			// Ejected toward the open floor of the path, never over the wall.
			const FVector Out = GetActorTransform().TransformVectorNoScale(FVector(RareVein.FloorSide.X, RareVein.FloorSide.Y, 0.f));
			const float Yaw = FMath::RadiansToDegrees(FMath::Atan2(Out.Y, Out.X));
			Pickups->RequestObjectiveXPChip(ShardClass, Location, ShardXP, static_cast<uint8>(ERRSecondaryObjectiveType::RareOre),
				Source == ERRTerrainDamageSource::Extractor, Yaw);
			bShardRequested = true;
		}
	}
	UE_LOG(LogRogueRigs, Log, TEXT("ARRArenaGrid: rare vein %d at (%d, %d) dug by %s, shard %s (%d/%d dug)."), RareVeinId, Cell.X, Cell.Y,
		*UEnum::GetValueAsString(Source), bShardRequested ? TEXT("popped") : TEXT("not popped (no shard class)"), GetDugRareVeinCount(), RareVeins.Num());
}
