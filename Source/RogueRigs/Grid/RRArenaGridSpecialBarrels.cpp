// Rogue Rigs - arena grid, special barrels (task-559, objective-variants): marked company barrels hidden in walls along paths and
// inside rock masses; placement at build, band and beacon markers, destruction count.

#include "Grid/RRArenaGrid.h"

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

void ARRArenaGrid::PlaceSpecialBarrels()
{
	using RRArenaGridSpecialBarrelsPrivate::Mix;
	SpecialBarrels.Reset();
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
	TArray<FCandidate> WallCandidates;
	TArray<FCandidate> MassCandidates;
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
			if (IsWallSpot(X, Y))
			{
				WallCandidates.Add({ FIntPoint(X, Y), Center, 0, Order });
				continue;
			}
			const int32 Depth = RingDepth(X, Y, MinDepth);
			if (Depth >= MinDepth)
			{
				MassCandidates.Add({ FIntPoint(X, Y), Center, Depth, Order });
			}
		}
	}
	auto ByOrder = [](const FCandidate& A, const FCandidate& B)
	{
		return A.Order != B.Order ? A.Order < B.Order : (A.Cell.Y != B.Cell.Y ? A.Cell.Y < B.Cell.Y : A.Cell.X < B.Cell.X);
	};
	WallCandidates.Sort(ByOrder);
	MassCandidates.Sort(ByOrder);

	// Half in walls along paths, half inside rock masses (the wall half rounded up); a short kind is filled from the other.
	const int32 WallWanted = (Row.ItemCount + 1) / 2;
	auto Take = [&](const TArray<FCandidate>& Candidates, bool bWall, int32 Limit)
	{
		for (const float SpacingScale : { 1.f, 0.5f, 0.f })
		{
			const double Spacing = Row.MinItemSpacing * SpacingScale;
			for (const FCandidate& Candidate : Candidates)
			{
				if (SpecialBarrels.Num() >= Limit)
				{
					return;
				}
				// A barrel placed meanwhile changed the cells: re-check the spot.
				if (bWall ? !IsWallSpot(Candidate.Cell.X, Candidate.Cell.Y)
					: (TypeAt(Candidate.Cell.X, Candidate.Cell.Y) != ERRCellType::Rock || RingDepth(Candidate.Cell.X, Candidate.Cell.Y, MinDepth) < MinDepth))
				{
					continue;
				}
				bool bTooClose = false;
				for (const FRRGridSpecialBarrel& Placed : SpecialBarrels)
				{
					bTooClose |= FVector2D::Distance(FVector2D((Placed.Cell.X + 0.5) * CellSize, (Placed.Cell.Y + 0.5) * CellSize), Candidate.Center) < Spacing;
				}
				if (bTooClose)
				{
					continue;
				}
				const int32 Index = GetCellIndex(Candidate.Cell);
				CellSpecialBarrelId[Index] = SpecialBarrels.Num();
				Cells[Index] = ERRCellType::Barrel;
				FRRGridSpecialBarrel& SpecialBarrel = SpecialBarrels.AddDefaulted_GetRef();
				SpecialBarrel.Cell = Candidate.Cell;
				SpecialBarrel.bInWall = bWall;
				SpecialBarrel.BurialDepth = Candidate.Depth;
			}
		}
	};
	Take(WallCandidates, /*bWall*/ true, WallWanted);
	Take(MassCandidates, /*bWall*/ false, Row.ItemCount);
	Take(WallCandidates, /*bWall*/ true, Row.ItemCount);

	FString Spots;
	int32 InWall = 0;
	for (const FRRGridSpecialBarrel& SpecialBarrel : SpecialBarrels)
	{
		InWall += SpecialBarrel.bInWall ? 1 : 0;
		Spots += FString::Printf(TEXT("%s(%d, %d) %s"), Spots.IsEmpty() ? TEXT("") : TEXT(", "), SpecialBarrel.Cell.X, SpecialBarrel.Cell.Y,
			SpecialBarrel.bInWall ? TEXT("wall") : *FString::Printf(TEXT("rock depth %d"), SpecialBarrel.BurialDepth));
	}
	UE_LOG(LogRogueRigs, Log, TEXT("ARRArenaGrid %s: %d special barrel(s) placed of %d (%d in walls, %d in rock; %d wall and %d rock candidate spots, depth >= %d) on layout %s, seed %d: %s."),
		*GetName(), SpecialBarrels.Num(), Row.ItemCount, InWall, SpecialBarrels.Num() - InWall, WallCandidates.Num(), MassCandidates.Num(), MinDepth,
		*LayoutName, OreSeed, *Spots);
	if (SpecialBarrels.Num() < Row.ItemCount)
	{
		UE_LOG(LogRogueRigs, Warning, TEXT("ARRArenaGrid %s: only %d special barrel(s) fit layout %s (wanted %d)."), *GetName(), SpecialBarrels.Num(), *LayoutName, Row.ItemCount);
	}
}

void ARRArenaGrid::BuildSpecialBarrelMarkers()
{
	DestroySpecialBarrelMarkers();
	if (!SpecialBarrelMarkerMesh)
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
		Marker->SetStaticMesh(SpecialBarrelMarkerMesh);
		Marker->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		Marker->SetCanEverAffectNavigation(false);
		// Barrels cast no light shadow (task-472-01): their blob shadow already lies under the marker.
		Marker->SetCastShadow(false);
		Marker->SetRelativeTransform(GetBlockRenderTransform(SpecialBarrel.Cell));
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
		FTransform Transform = GetBlockRenderTransform(Cell);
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
