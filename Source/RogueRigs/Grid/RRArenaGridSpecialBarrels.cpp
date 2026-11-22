// Rogue Rigs - arena grid, special barrels (task-559, objective-variants; task-578: explosive crate on open floor): placement at
// build, crate visual, destruction count.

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

int32 ARRArenaGrid::GetSpecialBarrelOverhangRings() const
{
	// A crate SpecialBarrelScale cells wide centred on its cell reaches (Scale - 1) / 2 cells into the rings around it.
	return SpecialBarrelMesh ? FMath::Max(0, FMath::CeilToInt32((FMath::Max(SpecialBarrelScale, 0.1f) - 1.f) * 0.5f - UE_KINDA_SMALL_NUMBER)) : 0;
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

float ARRArenaGrid::GetBarrelCollisionRadius(FIntPoint Cell) const
{
	// The collision ISM is scaled like a MeshBaseSize cube (or cylinder) to the block volume.
	return 0.5f * static_cast<float>(GetBarrelCollisionTransform(Cell).GetScale3D().X) * MeshBaseSize;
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
	// Task-578-07 (owner 2026-11-21, "Il y a encore, des cas ou c'est dans le mur"): a special barrel stands on walkable open floor,
	// never in a wall or a rock mass. Every cell its crate overhangs (GetSpecialBarrelOverhangRings) and FreeCells rings beyond
	// are plain layout floor (no rock, ore, barrel, item, spawn or void).
	const int32 Rings = GetSpecialBarrelOverhangRings() + FMath::Max(Row.FreeCells, 0);
	auto IsOpenAround = [&TypeAt](int32 X, int32 Y, int32 R)
	{
		for (int32 DY = -R; DY <= R; ++DY)
		{
			for (int32 DX = -R; DX <= R; ++DX)
			{
				if (TypeAt(X + DX, Y + DY) != ERRCellType::Floor)
				{
					return false;
				}
			}
		}
		return true;
	};
	// Free rings beyond the crate measured at placement (logs, tests), up to MaxMeasured.
	auto MeasureFree = [&IsOpenAround, this](int32 X, int32 Y)
	{
		constexpr int32 MaxMeasured = 12;
		const int32 Overhang = GetSpecialBarrelOverhangRings();
		int32 Free = 0;
		while (Free < MaxMeasured && IsOpenAround(X, Y, Overhang + Free + 1))
		{
			++Free;
		}
		return Free;
	};

	struct FCandidate
	{
		FIntPoint Cell;
		FVector2D Center;
		uint32 Order;
	};
	const uint32 LayoutHash = FCrc::StrCrc32(*LayoutName);
	// Task-569 path rule: on floor the miner walks to from his spawn; an open spot in a sealed pocket is a fallback.
	const TArray<int32> PathDistance = RRGridItemPlacement::ComputePathDistances(Cells, GridWidth, GridHeight, SpawnCell);
	TArray<FCandidate> Candidates;
	TArray<FCandidate> FallbackCandidates;
	for (int32 Y = Rings; Y + Rings < GridHeight; ++Y)
	{
		for (int32 X = Rings; X + Rings < GridWidth; ++X)
		{
			// Not under the arrival extractor, which clears its footprint around the spawn at the level start.
			const bool bNearSpawn = IsValidCell(SpawnCell) && FMath::Max(FMath::Abs(SpawnCell.X - X), FMath::Abs(SpawnCell.Y - Y)) <= SpecialBarrelSpawnClearCells;
			if (bNearSpawn || !IsOpenAround(X, Y, Rings))
			{
				continue;
			}
			const uint32 Order = Mix(Mix(static_cast<uint32>(X) * 0xcc9e2d51u ^ static_cast<uint32>(OreSeed) * 0x1b873593u)
				^ static_cast<uint32>(Y) * 0xe6546b64u ^ LayoutHash);
			const bool bOnPath = PathDistance[GetCellIndex(FIntPoint(X, Y))] == 0;
			(bOnPath ? Candidates : FallbackCandidates).Add({ FIntPoint(X, Y), FVector2D((X + 0.5) * CellSize, (Y + 0.5) * CellSize), Order });
		}
	}
	auto ByOrder = [](const FCandidate& A, const FCandidate& B)
	{
		return A.Order != B.Order ? A.Order < B.Order : (A.Cell.Y != B.Cell.Y ? A.Cell.Y < B.Cell.Y : A.Cell.X < B.Cell.X);
	};
	Candidates.Sort(ByOrder);
	FallbackCandidates.Sort(ByOrder);

	// Spread first (MinItemSpacing), then relaxed spacing when the layout has too few far-apart spots; walkable spots before the rest.
	TArray<FVector2D> PlacedCenters;
	for (const TArray<FCandidate>* Pass : { &Candidates, &FallbackCandidates })
	{
		RRGridItemPlacement::PlaceSpread(*Pass, Row.MinItemSpacing, Row.ItemCount, PlacedCenters,
			[&](const FCandidate& Candidate)
			{
				// A barrel placed meanwhile turned floor into a Barrel cell: a spot whose rings reach it drops out here.
				return IsOpenAround(Candidate.Cell.X, Candidate.Cell.Y, Rings);
			},
			[&](const FCandidate& Candidate)
			{
				// Measured while its own cell is still floor.
				const int32 Free = MeasureFree(Candidate.Cell.X, Candidate.Cell.Y);
				const int32 Index = GetCellIndex(Candidate.Cell);
				CellSpecialBarrelId[Index] = SpecialBarrels.Num();
				Cells[Index] = ERRCellType::Barrel;
				FRRGridSpecialBarrel& SpecialBarrel = SpecialBarrels.AddDefaulted_GetRef();
				SpecialBarrel.Cell = Candidate.Cell;
				SpecialBarrel.FreeCells = Free;
			});
	}

	FString Spots;
	for (const FRRGridSpecialBarrel& SpecialBarrel : SpecialBarrels)
	{
		Spots += FString::Printf(TEXT("%s(%d, %d) free %d"), Spots.IsEmpty() ? TEXT("") : TEXT(", "), SpecialBarrel.Cell.X, SpecialBarrel.Cell.Y, SpecialBarrel.FreeCells);
	}
	UE_LOG(LogRogueRigs, Log, TEXT("ARRArenaGrid %s: %d special barrel(s) placed of %d on open floor (%d rings of floor around, %d walkable and %d other candidate spots) on layout %s, seed %d: %s."),
		*GetName(), SpecialBarrels.Num(), Row.ItemCount, Rings, Candidates.Num(), FallbackCandidates.Num(), *LayoutName, OreSeed, *Spots);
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
