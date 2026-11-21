// Rogue Rigs - arena grid, armored crates (task-557, objective-variants): placement at build, display actors, opening by explosions.

#include "Grid/RRArenaGrid.h"

#include "Grid/RRGridItemPlacement.h"
#include "RogueRigs.h"
#include "Engine/World.h"
#include "Misc/Crc.h"
#include "Objectives/RRArmoredCrate.h"
#include "Objectives/RRSecondaryObjectiveSubsystem.h"
#include "Run/RRRunSubsystem.h"

namespace RRArenaGridCratesPrivate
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

int32 ARRArenaGrid::GetArmoredCrateId(FIntPoint Cell) const
{
	if (!IsValidCell(Cell) || !CellCrateId.IsValidIndex(GetCellIndex(Cell)) || Cells[GetCellIndex(Cell)] != ERRCellType::ArmoredCrate)
	{
		return INDEX_NONE;
	}
	const int32 CrateId = CellCrateId[GetCellIndex(Cell)];
	return ArmoredCrates.IsValidIndex(CrateId) ? CrateId : INDEX_NONE;
}

int32 ARRArenaGrid::GetOpenedArmoredCrateCount() const
{
	int32 Opened = 0;
	for (const FRRGridArmoredCrate& Crate : ArmoredCrates)
	{
		Opened += Crate.bOpened ? 1 : 0;
	}
	return Opened;
}

FVector ARRArenaGrid::GetArmoredCrateCenter(int32 CrateId) const
{
	if (!ArmoredCrates.IsValidIndex(CrateId))
	{
		return FVector::ZeroVector;
	}
	const FIntPoint Min = ArmoredCrates[CrateId].MinCell;
	return GetActorTransform().TransformPosition(FVector((Min.X + 1) * CellSize, (Min.Y + 1) * CellSize, 0.f));
}

ARRArmoredCrate* ARRArenaGrid::GetArmoredCrateActor(int32 CrateId) const
{
	return ArmoredCrateActors.IsValidIndex(CrateId) ? ArmoredCrateActors[CrateId].Get() : nullptr;
}

bool ARRArenaGrid::IsDiggableCell(FIntPoint Cell) const
{
	const ERRCellType Type = GetCellType(Cell);
	return IsBlockType(Type) && Type != ERRCellType::ArmoredCrate && Type != ERRCellType::BlackBox;
}

void ARRArenaGrid::PlaceArmoredCrates()
{
	using RRArenaGridCratesPrivate::Mix;
	ArmoredCrates.Reset();
	CellCrateId.Init(INDEX_NONE, Cells.Num());
	DrawnSecondaryObjective = static_cast<uint8>(ERRSecondaryObjectiveType::None);
	if (!bPlaceArmoredCrates || GridWidth < 4 || GridHeight < 4)
	{
		return;
	}

	// The level's secondary objective (objective-variants): drawn from the run level and the grid seed (ChooseSecondaryObjective).
	const ERRSecondaryObjectiveType Type = static_cast<ERRSecondaryObjectiveType>(ChooseSecondaryObjective());
	DrawnSecondaryObjective = static_cast<uint8>(Type);
	const int32 Level = GetObjectiveRunLevel();
	FRRSecondaryObjectiveRow Row;
	if (Type != ERRSecondaryObjectiveType::ArmoredCrates || !URRSecondaryObjectiveSubsystem::GetRow(Type, Row) || Row.ItemCount <= 0)
	{
		return;
	}

	auto TypeAt = [this](int32 X, int32 Y) { return IsValidCell(FIntPoint(X, Y)) ? Cells[GetCellIndex(FIntPoint(X, Y))] : ERRCellType::Void; };
	// A crate square (2 x 2) and its one-cell ring are all plain floor: it never closes a passage, never sits on the spawn,
	// a barrel or a block.
	auto IsFreeSquare = [&TypeAt](int32 X, int32 Y)
	{
		for (int32 DY = -1; DY <= 2; ++DY)
		{
			for (int32 DX = -1; DX <= 2; ++DX)
			{
				if (TypeAt(X + DX, Y + DY) != ERRCellType::Floor)
				{
					return false;
				}
			}
		}
		return true;
	};

	TArray<FVector2D> Barrels;
	for (int32 Y = 0; Y < GridHeight; ++Y)
	{
		for (int32 X = 0; X < GridWidth; ++X)
		{
			if (Cells[GetCellIndex(FIntPoint(X, Y))] == ERRCellType::Barrel)
			{
				Barrels.Emplace((X + 0.5) * CellSize, (Y + 0.5) * CellSize);
			}
		}
	}

	struct FCandidate
	{
		FIntPoint MinCell;
		FVector2D Center;
		float BarrelDistance;
		uint32 Order;
	};
	const uint32 LayoutHash = FCrc::StrCrc32(*LayoutName);
	// Task-569: a crate stands on floor the miner can walk to from his spawn; a square in a sealed floor pocket is only a fallback.
	const TArray<int32> PathDistance = RRGridItemPlacement::ComputePathDistances(Cells, GridWidth, GridHeight, SpawnCell);
	TArray<FCandidate> Candidates;
	TArray<FCandidate> FallbackCandidates;
	for (int32 Y = 1; Y + 2 < GridHeight; ++Y)
	{
		for (int32 X = 1; X + 2 < GridWidth; ++X)
		{
			if (!IsFreeSquare(X, Y))
			{
				continue;
			}
			const FVector2D Center((X + 1) * CellSize, (Y + 1) * CellSize);
			double Nearest = TNumericLimits<double>::Max();
			for (const FVector2D& Barrel : Barrels)
			{
				Nearest = FMath::Min(Nearest, FVector2D::Distance(Center, Barrel));
			}
			if (Nearest > Row.BarrelMaxDistance)
			{
				continue;
			}
			const uint32 Order = Mix(Mix(static_cast<uint32>(X) * 0x85ebca6bu ^ static_cast<uint32>(OreSeed) * 0x27d4eb2fu)
				^ static_cast<uint32>(Y) * 0xc2b2ae35u ^ LayoutHash);
			const bool bOnPath = RRGridItemPlacement::SquarePathDistance(PathDistance, GridWidth, FIntPoint(X, Y), 2) == 0;
			(bOnPath ? Candidates : FallbackCandidates).Add({ FIntPoint(X, Y), Center, static_cast<float>(Nearest), Order });
		}
	}
	auto ByOrder = [](const FCandidate& A, const FCandidate& B)
	{
		return A.Order != B.Order ? A.Order < B.Order : (A.MinCell.Y != B.MinCell.Y ? A.MinCell.Y < B.MinCell.Y : A.MinCell.X < B.MinCell.X);
	};
	Candidates.Sort(ByOrder);
	FallbackCandidates.Sort(ByOrder);

	// Spread first (MinItemSpacing), then relaxed spacing when the layout has too few far-apart spots; walkable spots before the rest.
	TArray<FVector2D> PlacedCenters;
	for (const TArray<FCandidate>* Pass : { &Candidates, &FallbackCandidates })
	{
		RRGridItemPlacement::PlaceSpread(*Pass, Row.MinItemSpacing, Row.ItemCount, PlacedCenters,
			[&](const FCandidate& Candidate) { return IsFreeSquare(Candidate.MinCell.X, Candidate.MinCell.Y); },
			[&](const FCandidate& Candidate)
			{
				const int32 CrateId = ArmoredCrates.Num();
				FRRGridArmoredCrate& Crate = ArmoredCrates.AddDefaulted_GetRef();
				Crate.MinCell = Candidate.MinCell;
				Crate.BarrelDistance = Candidate.BarrelDistance;
				for (int32 DY = 0; DY < 2; ++DY)
				{
					for (int32 DX = 0; DX < 2; ++DX)
					{
						const int32 Index = GetCellIndex(Candidate.MinCell + FIntPoint(DX, DY));
						Cells[Index] = ERRCellType::ArmoredCrate;
						CellCrateId[Index] = CrateId;
					}
				}
			});
	}

	FString Distances;
	for (const FRRGridArmoredCrate& Crate : ArmoredCrates)
	{
		Distances += FString::Printf(TEXT("%s(%d, %d) %.0f"), Distances.IsEmpty() ? TEXT("") : TEXT(", "), Crate.MinCell.X, Crate.MinCell.Y, Crate.BarrelDistance);
	}
	UE_LOG(LogRogueRigs, Log, TEXT("ARRArenaGrid %s: %d armored crate(s) placed of %d (%d candidate spots on walkable floor, %d off it) on layout %s, level %d, seed %d; nearest barrel: %s."),
		*GetName(), ArmoredCrates.Num(), Row.ItemCount, Candidates.Num(), FallbackCandidates.Num(), *LayoutName, Level, OreSeed, *Distances);
	if (ArmoredCrates.Num() < Row.ItemCount)
	{
		UE_LOG(LogRogueRigs, Warning, TEXT("ARRArenaGrid %s: only %d armored crate(s) fit layout %s (wanted %d)."), *GetName(), ArmoredCrates.Num(), *LayoutName, Row.ItemCount);
	}
}

void ARRArenaGrid::BeginArmoredCrates()
{
	DestroyArmoredCrateActors();
	UWorld* World = GetWorld();
	if (!World || !World->IsGameWorld())
	{
		return;
	}
	if (ArmoredCrateClass)
	{
		ArmoredCrateActors.SetNum(ArmoredCrates.Num());
		for (int32 CrateId = 0; CrateId < ArmoredCrates.Num(); ++CrateId)
		{
			if (ArmoredCrates[CrateId].bOpened)
			{
				continue;
			}
			FActorSpawnParameters Params;
			Params.Owner = this;
			Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
			const FTransform Transform(GetActorRotation(), GetArmoredCrateCenter(CrateId));
			if (ARRArmoredCrate* Actor = World->SpawnActor<ARRArmoredCrate>(ArmoredCrateClass, Transform, Params))
			{
				Actor->SetCrateId(CrateId);
				ArmoredCrateActors[CrateId] = Actor;
			}
		}
	}
	BeginBlackBoxes();
	BeginRareVeins();
	if (URRSecondaryObjectiveSubsystem* Objective = World->GetSubsystem<URRSecondaryObjectiveSubsystem>())
	{
		const ERRSecondaryObjectiveType Type = static_cast<ERRSecondaryObjectiveType>(DrawnSecondaryObjective);
		const int32 Items = Type == ERRSecondaryObjectiveType::ArmoredCrates ? ArmoredCrates.Num()
			: (Type == ERRSecondaryObjectiveType::BlackBoxes ? BlackBoxes.Num()
			: (Type == ERRSecondaryObjectiveType::SpecialBarrels ? SpecialBarrels.Num()
			: (Type == ERRSecondaryObjectiveType::RareOre ? RareVeins.Num() : 0)));
		Objective->Begin(Type, Items);
	}
}

void ARRArenaGrid::DestroyArmoredCrateActors()
{
	for (TObjectPtr<ARRArmoredCrate>& Actor : ArmoredCrateActors)
	{
		if (IsValid(Actor))
		{
			Actor->Destroy();
		}
	}
	ArmoredCrateActors.Reset();
}

bool ARRArenaGrid::OpenArmoredCrate(int32 CrateId, ERRTerrainDamageSource Source)
{
	if (!ArmoredCrates.IsValidIndex(CrateId) || ArmoredCrates[CrateId].bOpened)
	{
		return false;
	}
	ArmoredCrates[CrateId].bOpened = true;
	const FIntPoint Min = ArmoredCrates[CrateId].MinCell;

	// The 4 cells become floor (OnCellDestroyed per cell: flow field, minimap, run log), then the crate's Duskite pops, shared over
	// its cells; under the extractor it appears at rest (extractor rule, sys-grid-deposits).
	const bool bExtractor = Source == ERRTerrainDamageSource::Extractor;
	FRRSecondaryObjectiveRow Row;
	const int32 Drop = URRSecondaryObjectiveSubsystem::GetRow(ERRSecondaryObjectiveType::ArmoredCrates, Row) ? FMath::Max(Row.DuskiteDrop, 0) : 0;
	int32 Quarter = 0;
	for (int32 DY = 0; DY < 2; ++DY)
	{
		for (int32 DX = 0; DX < 2; ++DX, ++Quarter)
		{
			const FIntPoint Cell = Min + FIntPoint(DX, DY);
			if (GetCellType(Cell) != ERRCellType::ArmoredCrate)
			{
				continue;
			}
			CellCrateId[GetCellIndex(Cell)] = INDEX_NONE;
			DestroySingleCell(Cell, Source);
			SpawnPickups(Cell, ERRCellType::Ore, Drop / 4 + (Quarter < Drop % 4 ? 1 : 0), 1, 0.f, bExtractor);
		}
	}

	if (ARRArmoredCrate* Actor = GetArmoredCrateActor(CrateId))
	{
		Actor->Open();
	}
	UE_LOG(LogRogueRigs, Log, TEXT("ARRArenaGrid: armored crate %d at (%d, %d) opened by %s, %d Duskite popped (%d/%d opened)."), CrateId, Min.X, Min.Y,
		*UEnum::GetValueAsString(Source), Drop, GetOpenedArmoredCrateCount(), ArmoredCrates.Num());
	OnArmoredCrateOpened.Broadcast(CrateId, Source);
	if (UWorld* World = GetWorld())
	{
		if (URRSecondaryObjectiveSubsystem* Objective = World->GetSubsystem<URRSecondaryObjectiveSubsystem>())
		{
			Objective->ReportItemDone(ERRSecondaryObjectiveType::ArmoredCrates);
		}
	}
	return true;
}
