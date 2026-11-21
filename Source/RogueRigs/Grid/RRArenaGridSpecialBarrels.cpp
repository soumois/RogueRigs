// Rogue Rigs - arena grid, special barrels (task-559, objective-variants): marked company barrels hidden in walls along paths and
// inside rock masses; placement at build, band and beacon markers, destruction count.

#include "Grid/RRArenaGrid.h"

#include "Grid/RRGridItemPlacement.h"
#include "RogueRigs.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/World.h"
#include "Misc/Crc.h"
#include "Objectives/RRSecondaryObjectiveSubsystem.h"

namespace RRArenaGridSpecialBarrelsPrivate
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

int32 ARRArenaGrid::GetSpecialBarrelId(FIntPoint Cell) const
{
	if (!IsValidCell(Cell) || !CellSpecialBarrelId.IsValidIndex(GetCellIndex(Cell)) || Cells[GetCellIndex(Cell)] != ERRCellType::Barrel)
	{
		return INDEX_NONE;
	}
	const int32 SpecialBarrelId = CellSpecialBarrelId[GetCellIndex(Cell)];
	return SpecialBarrels.IsValidIndex(SpecialBarrelId) ? SpecialBarrelId : INDEX_NONE;
}

int32 ARRArenaGrid::GetDestroyedSpecialBarrelCount() const
{
	int32 Destroyed = 0;
	for (const FRRGridSpecialBarrel& SpecialBarrel : SpecialBarrels)
	{
		Destroyed += SpecialBarrel.bDestroyed ? 1 : 0;
	}
	return Destroyed;
}

UStaticMeshComponent* ARRArenaGrid::GetSpecialBarrelMarker(int32 SpecialBarrelId) const
{
	return SpecialBarrelMarkers.IsValidIndex(SpecialBarrelId) ? SpecialBarrelMarkers[SpecialBarrelId].Get() : nullptr;
}

FTransform ARRArenaGrid::GetSpecialBarrelRenderTransform(FIntPoint Cell) const
{
	if (!SpecialBarrelMesh)
	{
		return GetBlockRenderTransform(Cell);
	}
	const FBox Box = SpecialBarrelMesh->GetBoundingBox();
	const FVector Size = Box.GetSize();
	const float Width = static_cast<float>(FMath::Max(Size.X, Size.Y));
	if (Width <= UE_KINDA_SMALL_NUMBER || Size.Z <= UE_KINDA_SMALL_NUMBER)
	{
		return GetBlockInstanceTransform(Cell);
	}
	// Same fit as the barrel (GetBlockRenderTransform): one cell wide, BarrelHeight high, bounds bottom centre on the floor top.
	// Task-578-06: then SpecialBarrelScale times larger, still centred on the cell and standing on the floor top.
	const float Scale = FMath::Min(CellSize / Width, BarrelHeight / static_cast<float>(Size.Z)) * FMath::Max(SpecialBarrelScale, 0.1f);
	const FVector Anchor(Box.GetCenter().X, Box.GetCenter().Y, Box.Min.Z);
	const FVector Location = FVector((Cell.X + 0.5f) * CellSize, (Cell.Y + 0.5f) * CellSize, 0.f) - Scale * Anchor;
	return FTransform(FRotator::ZeroRotator, Location, FVector(Scale));
}

FTransform ARRArenaGrid::GetBarrelCollisionTransform(FIntPoint Cell) const
{
	FTransform Transform = GetBlockInstanceTransform(Cell);
	if (!SpecialBarrelMesh || GetSpecialBarrelId(Cell) == INDEX_NONE)
	{
		return Transform;
	}
	// Centred box of the block, widened by SpecialBarrelScale; its top raised by the same factor (bottom kept).
	const float Factor = FMath::Max(SpecialBarrelScale, 0.1f);
	const FVector Scale = Transform.GetScale3D();
	const float Bottom = static_cast<float>(Transform.GetLocation().Z - 0.5 * Scale.Z * MeshBaseSize);
	const float Top = static_cast<float>(Transform.GetLocation().Z + 0.5 * Scale.Z * MeshBaseSize);
	const float NewTop = Bottom + (Top - Bottom) * Factor;
	Transform.SetScale3D(FVector(Scale.X * Factor, Scale.Y * Factor, (NewTop - Bottom) / MeshBaseSize));
	Transform.SetLocation(FVector(Transform.GetLocation().X, Transform.GetLocation().Y, 0.5f * (Bottom + NewTop)));
	return Transform;
}

void ARRArenaGrid::PlaceSpecialBarrels()
{
	using RRArenaGridSpecialBarrelsPrivate::Mix;
	SpecialBarrels.Reset();
	SpecialBarrelClearedCells.Reset();
	CellSpecialBarrelId.Init(INDEX_NONE, Cells.Num());
	FRRSecondaryObjectiveRow Row;
	if (static_cast<ERRSecondaryObjectiveType>(DrawnSecondaryObjective) != ERRSecondaryObjectiveType::SpecialBarrels
		|| !URRSecondaryObjectiveSubsystem::GetRow(ERRSecondaryObjectiveType::SpecialBarrels, Row) || Row.ItemCount <= 0)
	{
		return;
	}

	auto TypeAt = [this](int32 X, int32 Y) { return IsValidCell(FIntPoint(X, Y)) ? Cells[GetCellIndex(FIntPoint(X, Y))] : ERRCellType::Void; };
	// Rock-piece cells (rock and the ore kinds) around the cell at Chebyshev distance 1..MaxDepth: how deep it lies in the mass.
	auto RingDepth = [&TypeAt](int32 X, int32 Y, int32 MaxDepth)
	{
		int32 Depth = 0;
		for (int32 Ring = 1; Ring <= MaxDepth; ++Ring)
		{
			for (int32 DY = -Ring; DY <= Ring; ++DY)
			{
				for (int32 DX = -Ring; DX <= Ring; ++DX)
				{
					if ((FMath::Abs(DX) == Ring || FMath::Abs(DY) == Ring) && !IsRockPieceType(TypeAt(X + DX, Y + DY)))
					{
						return Depth;
					}
				}
			}
			Depth = Ring;
		}
		return Depth;
	};
	// A wall barrel replaces plain layout rock on the edge of a path: a floor cell beside it (4 sides) and rock on the side opposite
	// that floor, so it sits in the wall, not in a lone pillar. No other barrel in its 8 neighbours (no accidental chain).
	auto IsWallSpot = [&TypeAt](int32 X, int32 Y)
	{
		if (TypeAt(X, Y) != ERRCellType::Rock)
		{
			return false;
		}
		for (int32 DY = -1; DY <= 1; ++DY)
		{
			for (int32 DX = -1; DX <= 1; ++DX)
			{
				if (TypeAt(X + DX, Y + DY) == ERRCellType::Barrel)
				{
					return false;
				}
			}
		}
		const FIntPoint Sides[] = { FIntPoint(1, 0), FIntPoint(-1, 0), FIntPoint(0, 1), FIntPoint(0, -1) };
		for (const FIntPoint& Side : Sides)
		{
			if (TypeAt(X + Side.X, Y + Side.Y) == ERRCellType::Floor && IsRockPieceType(TypeAt(X - Side.X, Y - Side.Y)))
			{
				return true;
			}
		}
		return false;
	};

	struct FCandidate
	{
		FIntPoint Cell;
		FVector2D Center;
		int32 Depth;
		uint32 Order;
	};
	const int32 MinDepth = FMath::Max(Row.BurialDepth, 1);
	const uint32 LayoutHash = FCrc::StrCrc32(*LayoutName);
	// Task-569: a wall barrel touches a floor path the miner walks from his spawn; a rock barrel lies exactly MinDepth cells of rock
	// from one (nearest walkable floor on ring MinDepth + 1). Other spots (deeper, by the void edge, by a sealed pocket) are fallbacks.
	const TArray<int32> PathDistance = RRGridItemPlacement::ComputePathDistances(Cells, GridWidth, GridHeight, SpawnCell);
	TArray<FCandidate> WallCandidates;
	TArray<FCandidate> MassCandidates;
	TArray<FCandidate> FallbackWallCandidates;
	TArray<FCandidate> FallbackMassCandidates;
	for (int32 Y = 0; Y < GridHeight; ++Y)
	{
		for (int32 X = 0; X < GridWidth; ++X)
		{
			if (TypeAt(X, Y) != ERRCellType::Rock)
			{
				continue;
			}
			const uint32 Order = Mix(Mix(static_cast<uint32>(X) * 0xcc9e2d51u ^ static_cast<uint32>(OreSeed) * 0x1b873593u)
				^ static_cast<uint32>(Y) * 0xe6546b64u ^ LayoutHash);
			const FVector2D Center((X + 0.5) * CellSize, (Y + 0.5) * CellSize);
			const int32 Path = PathDistance[GetCellIndex(FIntPoint(X, Y))];
			if (IsWallSpot(X, Y))
			{
				(Path == 1 ? WallCandidates : FallbackWallCandidates).Add({ FIntPoint(X, Y), Center, 0, Order });
				continue;
			}
			const int32 Depth = RingDepth(X, Y, MinDepth);
			if (Depth >= MinDepth)
			{
				(Path == MinDepth + 1 ? MassCandidates : FallbackMassCandidates).Add({ FIntPoint(X, Y), Center, Depth, Order });
			}
		}
	}
	auto ByOrder = [](const FCandidate& A, const FCandidate& B)
	{
		return A.Order != B.Order ? A.Order < B.Order : (A.Cell.Y != B.Cell.Y ? A.Cell.Y < B.Cell.Y : A.Cell.X < B.Cell.X);
	};
	WallCandidates.Sort(ByOrder);
	MassCandidates.Sort(ByOrder);
	FallbackWallCandidates.Sort(ByOrder);
	FallbackMassCandidates.Sort(ByOrder);

	// Half in walls along paths, half inside rock masses (the wall half rounded up); a short kind is filled from the other.
	const int32 WallWanted = (Row.ItemCount + 1) / 2;
	TArray<FVector2D> PlacedCenters;
	auto Take = [&](const TArray<FCandidate>& Candidates, bool bWall, int32 Limit)
	{
		RRGridItemPlacement::PlaceSpread(Candidates, Row.MinItemSpacing, Limit, PlacedCenters,
			[&](const FCandidate& Candidate)
			{
				// A barrel placed meanwhile changed the cells: re-check the spot.
				return bWall ? IsWallSpot(Candidate.Cell.X, Candidate.Cell.Y)
					: (TypeAt(Candidate.Cell.X, Candidate.Cell.Y) == ERRCellType::Rock && RingDepth(Candidate.Cell.X, Candidate.Cell.Y, MinDepth) >= MinDepth);
			},
			[&](const FCandidate& Candidate)
			{
				const int32 Index = GetCellIndex(Candidate.Cell);
				CellSpecialBarrelId[Index] = SpecialBarrels.Num();
				Cells[Index] = ERRCellType::Barrel;
				FRRGridSpecialBarrel& SpecialBarrel = SpecialBarrels.AddDefaulted_GetRef();
				SpecialBarrel.Cell = Candidate.Cell;
				SpecialBarrel.bInWall = bWall;
				SpecialBarrel.BurialDepth = Candidate.Depth;
				// Task-578 (owner 2026-11-21, "un peu d'espace autour des barils spéciaux"): a wall barrel gets FreeCells rings of
				// floor around it, carved from plain layout rock only (ore, deposits and other barrels stay). A rock-mass barrel
				// stays buried: a carved pocket there would be a sealed floor area.
				if (bWall)
				{
					const int32 Free = FMath::Max(Row.FreeCells, 0);
					for (int32 DY = -Free; DY <= Free; ++DY)
					{
						for (int32 DX = -Free; DX <= Free; ++DX)
						{
							const FIntPoint Around(Candidate.Cell.X + DX, Candidate.Cell.Y + DY);
							if ((DX != 0 || DY != 0) && TypeAt(Around.X, Around.Y) == ERRCellType::Rock)
							{
								Cells[GetCellIndex(Around)] = ERRCellType::Floor;
								SpecialBarrelClearedCells.Add(Around);
								++SpecialBarrel.ClearedCells;
							}
						}
					}
				}
			});
	};
	Take(WallCandidates, /*bWall*/ true, WallWanted);
	Take(MassCandidates, /*bWall*/ false, Row.ItemCount);
	Take(WallCandidates, /*bWall*/ true, Row.ItemCount);
	Take(FallbackWallCandidates, /*bWall*/ true, Row.ItemCount);
	Take(FallbackMassCandidates, /*bWall*/ false, Row.ItemCount);

	FString Spots;
	int32 InWall = 0;
	for (const FRRGridSpecialBarrel& SpecialBarrel : SpecialBarrels)
	{
		InWall += SpecialBarrel.bInWall ? 1 : 0;
		Spots += FString::Printf(TEXT("%s(%d, %d) %s"), Spots.IsEmpty() ? TEXT("") : TEXT(", "), SpecialBarrel.Cell.X, SpecialBarrel.Cell.Y,
			SpecialBarrel.bInWall ? TEXT("wall") : *FString::Printf(TEXT("rock depth %d"), SpecialBarrel.BurialDepth));
	}
	UE_LOG(LogRogueRigs, Log, TEXT("ARRArenaGrid %s: %d special barrel(s) placed of %d (%d in walls, %d in rock; %d wall and %d rock candidate spots by a path, %d and %d off the paths, depth >= %d) on layout %s, seed %d: %s."),
		*GetName(), SpecialBarrels.Num(), Row.ItemCount, InWall, SpecialBarrels.Num() - InWall, WallCandidates.Num(), MassCandidates.Num(),
		FallbackWallCandidates.Num(), FallbackMassCandidates.Num(), MinDepth,
		*LayoutName, OreSeed, *Spots);
	if (SpecialBarrels.Num() < Row.ItemCount)
	{
		UE_LOG(LogRogueRigs, Warning, TEXT("ARRArenaGrid %s: only %d special barrel(s) fit layout %s (wanted %d)."), *GetName(), SpecialBarrels.Num(), *LayoutName, Row.ItemCount);
	}
}

void ARRArenaGrid::BuildSpecialBarrelMarkers()
{
	DestroySpecialBarrelMarkers();
	if (!SpecialBarrelMarkerMesh && !SpecialBarrelMesh)
	{
		return;
	}
	SpecialBarrelMarkers.SetNum(SpecialBarrels.Num());
	for (int32 Id = 0; Id < SpecialBarrels.Num(); ++Id)
	{
		const FRRGridSpecialBarrel& SpecialBarrel = SpecialBarrels[Id];
		if (SpecialBarrel.bDestroyed)
		{
			continue;
		}
		UStaticMeshComponent* Marker = NewObject<UStaticMeshComponent>(this, MakeUniqueObjectName(this, UStaticMeshComponent::StaticClass(),
			*FString::Printf(TEXT("SpecialBarrelMarker_%d"), Id)), RF_Transient);
		Marker->SetupAttachment(GridRoot);
		Marker->SetStaticMesh(SpecialBarrelMesh ? SpecialBarrelMesh.Get() : SpecialBarrelMarkerMesh.Get());
		Marker->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		Marker->SetCanEverAffectNavigation(false);
		// Barrels cast no light shadow (task-472-01): their blob shadow already lies under the marker.
		Marker->SetCastShadow(false);
		Marker->SetRelativeTransform(GetSpecialBarrelRenderTransform(SpecialBarrel.Cell));
		if (GetWorld())
		{
			Marker->RegisterComponent();
		}
		SpecialBarrelMarkers[Id] = Marker;
	}
}

void ARRArenaGrid::DestroySpecialBarrelMarkers()
{
	for (TObjectPtr<UStaticMeshComponent>& Marker : SpecialBarrelMarkers)
	{
		if (IsValid(Marker))
		{
			Marker->DestroyComponent();
		}
	}
	SpecialBarrelMarkers.Reset();
}

void ARRArenaGrid::UpdateSpecialBarrelMarker(FIntPoint Cell, const FVector& Offset)
{
	if (UStaticMeshComponent* Marker = GetSpecialBarrelMarker(GetSpecialBarrelId(Cell)))
	{
		FTransform Transform = GetSpecialBarrelRenderTransform(Cell);
		Transform.AddToTranslation(Offset);
		Marker->SetRelativeTransform(Transform, /*bSweep*/ false, nullptr, ETeleportType::TeleportPhysics);
	}
}

void ARRArenaGrid::OnSpecialBarrelDestroyed(FIntPoint Cell, ERRTerrainDamageSource Source)
{
	const int32 Index = GetCellIndex(Cell);
	const int32 SpecialBarrelId = CellSpecialBarrelId.IsValidIndex(Index) ? CellSpecialBarrelId[Index] : INDEX_NONE;
	if (!SpecialBarrels.IsValidIndex(SpecialBarrelId) || SpecialBarrels[SpecialBarrelId].bDestroyed)
	{
		return;
	}
	CellSpecialBarrelId[Index] = INDEX_NONE;
	SpecialBarrels[SpecialBarrelId].bDestroyed = true;
	if (SpecialBarrelMarkers.IsValidIndex(SpecialBarrelId))
	{
		if (IsValid(SpecialBarrelMarkers[SpecialBarrelId]))
		{
			SpecialBarrelMarkers[SpecialBarrelId]->DestroyComponent();
		}
		SpecialBarrelMarkers[SpecialBarrelId] = nullptr;
	}

	// Any destruction counts (shots, dig, any explosion: objective-variants); the extractor removing it at the landing does not.
	const bool bCounts = Source != ERRTerrainDamageSource::Extractor;
	UE_LOG(LogRogueRigs, Log, TEXT("ARRArenaGrid: special barrel %d at (%d, %d) destroyed by %s%s (%d/%d destroyed)."), SpecialBarrelId, Cell.X, Cell.Y,
		*UEnum::GetValueAsString(Source), bCounts ? TEXT("") : TEXT(", not counted"), GetDestroyedSpecialBarrelCount(), SpecialBarrels.Num());
	if (!bCounts)
	{
		return;
	}
	if (UWorld* World = GetWorld())
	{
		if (URRSecondaryObjectiveSubsystem* Objective = World->GetSubsystem<URRSecondaryObjectiveSubsystem>())
		{
			Objective->ReportItemDone(ERRSecondaryObjectiveType::SpecialBarrels);
		}
	}
}
