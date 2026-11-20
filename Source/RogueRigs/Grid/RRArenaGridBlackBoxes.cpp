// Rogue Rigs - arena grid, black boxes (task-558, objective-variants): the level's secondary objective choice, placement deep in
// rock at build, display actors, opening by dig or explosion and the data chip.

#include "Grid/RRArenaGrid.h"

#include "Grid/RRGridItemPlacement.h"
#include "RogueRigs.h"
#include "Engine/GameInstance.h"
#include "Engine/World.h"
#include "HAL/IConsoleManager.h"
#include "Misc/CommandLine.h"
#include "Misc/Crc.h"
#include "Misc/Parse.h"
#include "Objectives/RRBlackBox.h"
#include "Objectives/RRSecondaryObjectiveSubsystem.h"
#include "Pickups/RRPickupSubsystem.h"
#include "Run/RRRunSubsystem.h"

namespace RRArenaGridBlackBoxesPrivate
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

int32 ARRArenaGrid::GetObjectiveRunLevel() const
{
	const UWorld* World = GetWorld();
	const UGameInstance* GameInstance = World ? World->GetGameInstance() : nullptr;
	const URRRunSubsystem* Run = GameInstance ? GameInstance->GetSubsystem<URRRunSubsystem>() : nullptr;
	return Run && Run->IsRunInProgress() ? FMath::Max(1, Run->GetLevelIndex()) : 1;
}

uint8 ARRArenaGrid::ChooseSecondaryObjective() const
{
	if (ForcedSecondaryObjective != 0)
	{
		return ForcedSecondaryObjective;
	}
#if !UE_BUILD_SHIPPING
	// Captures and checks (rr.SecondaryObjective.Force, Debug/RRBlackBoxDebugCommands.cpp): 1 armored crates, 2 black boxes,
	// 3 special barrels.
	// The command line switch -RRSecondaryObjective=<n> works from the first build of a -game run (a console variable set by
	// -ExecCmds or -dpcvars arrives after the map's grid is built).
	int32 Value = 0;
	if (!FParse::Value(FCommandLine::Get(), TEXT("RRSecondaryObjective="), Value))
	{
		if (const IConsoleVariable* Force = IConsoleManager::Get().FindConsoleVariable(TEXT("rr.SecondaryObjective.Force")))
		{
			Value = Force->GetInt();
		}
	}
	if (Value > 0 && Value <= static_cast<int32>(ERRSecondaryObjectiveType::SpecialBarrels))
	{
		return static_cast<uint8>(Value);
	}
#endif
	return static_cast<uint8>(URRSecondaryObjectiveSubsystem::DrawType(GetObjectiveRunLevel(), OreSeed));
}

int32 ARRArenaGrid::GetBlackBoxId(FIntPoint Cell) const
{
	if (!IsValidCell(Cell) || !CellBlackBoxId.IsValidIndex(GetCellIndex(Cell)) || Cells[GetCellIndex(Cell)] != ERRCellType::BlackBox)
	{
		return INDEX_NONE;
	}
	const int32 BlackBoxId = CellBlackBoxId[GetCellIndex(Cell)];
	return BlackBoxes.IsValidIndex(BlackBoxId) ? BlackBoxId : INDEX_NONE;
}

int32 ARRArenaGrid::GetOpenedBlackBoxCount() const
{
	int32 Opened = 0;
	for (const FRRGridBlackBox& BlackBox : BlackBoxes)
	{
		Opened += BlackBox.bOpened ? 1 : 0;
	}
	return Opened;
}

FVector ARRArenaGrid::GetBlackBoxCenter(int32 BlackBoxId) const
{
	if (!BlackBoxes.IsValidIndex(BlackBoxId))
	{
		return FVector::ZeroVector;
	}
	const FIntPoint Min = BlackBoxes[BlackBoxId].MinCell;
	return GetActorTransform().TransformPosition(FVector((Min.X + 1) * CellSize, (Min.Y + 1) * CellSize, 0.f));
}

ARRBlackBox* ARRArenaGrid::GetBlackBoxActor(int32 BlackBoxId) const
{
	return BlackBoxActors.IsValidIndex(BlackBoxId) ? BlackBoxActors[BlackBoxId].Get() : nullptr;
}

void ARRArenaGrid::PlaceBlackBoxes()
{
	using RRArenaGridBlackBoxesPrivate::Mix;
	BlackBoxes.Reset();
	CellBlackBoxId.Init(INDEX_NONE, Cells.Num());
	FRRSecondaryObjectiveRow Row;
	if (static_cast<ERRSecondaryObjectiveType>(DrawnSecondaryObjective) != ERRSecondaryObjectiveType::BlackBoxes
		|| !URRSecondaryObjectiveSubsystem::GetRow(ERRSecondaryObjectiveType::BlackBoxes, Row) || Row.ItemCount <= 0)
	{
		return;
	}

	auto TypeAt = [this](int32 X, int32 Y) { return IsValidCell(FIntPoint(X, Y)) ? Cells[GetCellIndex(FIntPoint(X, Y))] : ERRCellType::Void; };
	// Rock-piece cells (rock and the ore kinds) around the 2 x 2 square at Chebyshev distance 1..Depth: how deep it is buried.
	auto RingDepth = [this, &TypeAt](int32 X, int32 Y, int32 MaxDepth)
	{
		int32 Depth = 0;
		for (int32 Ring = 1; Ring <= MaxDepth; ++Ring)
		{
			for (int32 DY = -Ring; DY <= 1 + Ring; ++DY)
			{
				for (int32 DX = -Ring; DX <= 1 + Ring; ++DX)
				{
					const bool bOnRing = DX == -Ring || DX == 1 + Ring || DY == -Ring || DY == 1 + Ring;
					if (bOnRing && !IsRockPieceType(TypeAt(X + DX, Y + DY)))
					{
						return Depth;
					}
				}
			}
			Depth = Ring;
		}
		return Depth;
	};
	// The 2 x 2 itself is plain layout rock (never ore, never another black box).
	auto IsRockSquare = [&TypeAt](int32 X, int32 Y)
	{
		return TypeAt(X, Y) == ERRCellType::Rock && TypeAt(X + 1, Y) == ERRCellType::Rock && TypeAt(X, Y + 1) == ERRCellType::Rock
			&& TypeAt(X + 1, Y + 1) == ERRCellType::Rock;
	};

	struct FCandidate
	{
		FIntPoint MinCell;
		FVector2D Center;
		int32 Depth;
		uint32 Order;
	};
	const int32 MinDepth = FMath::Max(Row.BurialDepth, 0);
	const uint32 LayoutHash = FCrc::StrCrc32(*LayoutName);
	// Task-569: a black box lies exactly BurialDepth cells of rock from a floor path the miner walks from his spawn (its nearest
	// walkable floor on ring BurialDepth + 1); deeper spots, or spots near only the void edge or a sealed pocket, are fallbacks.
	const TArray<int32> PathDistance = RRGridItemPlacement::ComputePathDistances(Cells, GridWidth, GridHeight, SpawnCell);
	TArray<FCandidate> Candidates;
	TArray<FCandidate> FallbackCandidates;
	for (int32 Y = 0; Y + 1 < GridHeight; ++Y)
	{
		for (int32 X = 0; X + 1 < GridWidth; ++X)
		{
			if (!IsRockSquare(X, Y))
			{
				continue;
			}
			const int32 Depth = RingDepth(X, Y, MinDepth);
			if (Depth < MinDepth)
			{
				continue;
			}
			const uint32 Order = Mix(Mix(static_cast<uint32>(X) * 0x9e3779b1u ^ static_cast<uint32>(OreSeed) * 0x632be5abu)
				^ static_cast<uint32>(Y) * 0x85ebca77u ^ LayoutHash);
			const bool bNearPath = RRGridItemPlacement::SquarePathDistance(PathDistance, GridWidth, FIntPoint(X, Y), 2) == MinDepth + 1;
			(bNearPath ? Candidates : FallbackCandidates).Add({ FIntPoint(X, Y), FVector2D((X + 1) * CellSize, (Y + 1) * CellSize), Depth, Order });
		}
	}
	auto ByOrder = [](const FCandidate& A, const FCandidate& B)
	{
		return A.Order != B.Order ? A.Order < B.Order : (A.MinCell.Y != B.MinCell.Y ? A.MinCell.Y < B.MinCell.Y : A.MinCell.X < B.MinCell.X);
	};
	Candidates.Sort(ByOrder);
	FallbackCandidates.Sort(ByOrder);

	// Spread first (MinItemSpacing), then relaxed spacing when the layout has too few far-apart spots; spots by a path before the rest.
	TArray<FVector2D> PlacedCenters;
	for (const TArray<FCandidate>* Pass : { &Candidates, &FallbackCandidates })
	{
		RRGridItemPlacement::PlaceSpread(*Pass, Row.MinItemSpacing, Row.ItemCount, PlacedCenters,
			[&](const FCandidate& Candidate)
			{
				// A black box placed meanwhile turned rock into BlackBox cells: overlapping and touching squares drop out here.
				return IsRockSquare(Candidate.MinCell.X, Candidate.MinCell.Y) && RingDepth(Candidate.MinCell.X, Candidate.MinCell.Y, MinDepth) >= MinDepth;
			},
			[&](const FCandidate& Candidate)
			{
				const int32 BlackBoxId = BlackBoxes.Num();
				FRRGridBlackBox& BlackBox = BlackBoxes.AddDefaulted_GetRef();
				BlackBox.MinCell = Candidate.MinCell;
				BlackBox.BurialDepth = Candidate.Depth;
				for (int32 DY = 0; DY < 2; ++DY)
				{
					for (int32 DX = 0; DX < 2; ++DX)
					{
						const int32 Index = GetCellIndex(Candidate.MinCell + FIntPoint(DX, DY));
						Cells[Index] = ERRCellType::BlackBox;
						CellBlackBoxId[Index] = BlackBoxId;
					}
				}
			});
	}

	FString Spots;
	for (const FRRGridBlackBox& BlackBox : BlackBoxes)
	{
		Spots += FString::Printf(TEXT("%s(%d, %d)"), Spots.IsEmpty() ? TEXT("") : TEXT(", "), BlackBox.MinCell.X, BlackBox.MinCell.Y);
	}
	UE_LOG(LogRogueRigs, Log, TEXT("ARRArenaGrid %s: %d black box(es) placed of %d (%d candidate spots by a path, %d deeper or off the paths, burial depth >= %d) on layout %s, seed %d: %s."),
		*GetName(), BlackBoxes.Num(), Row.ItemCount, Candidates.Num(), FallbackCandidates.Num(), MinDepth, *LayoutName, OreSeed, *Spots);
	if (BlackBoxes.Num() < Row.ItemCount)
	{
		UE_LOG(LogRogueRigs, Warning, TEXT("ARRArenaGrid %s: only %d black box(es) fit layout %s (wanted %d)."), *GetName(), BlackBoxes.Num(), *LayoutName, Row.ItemCount);
	}
}

void ARRArenaGrid::BeginBlackBoxes()
{
	DestroyBlackBoxActors();
	UWorld* World = GetWorld();
	if (!World || !World->IsGameWorld() || !BlackBoxClass)
	{
		return;
	}
	BlackBoxActors.SetNum(BlackBoxes.Num());
	for (int32 BlackBoxId = 0; BlackBoxId < BlackBoxes.Num(); ++BlackBoxId)
	{
		if (BlackBoxes[BlackBoxId].bOpened)
		{
			continue;
		}
		FActorSpawnParameters Params;
		Params.Owner = this;
		Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
		const FTransform Transform(GetActorRotation(), GetBlackBoxCenter(BlackBoxId));
		if (ARRBlackBox* Actor = World->SpawnActor<ARRBlackBox>(BlackBoxClass, Transform, Params))
		{
			Actor->SetBlackBoxId(BlackBoxId);
			BlackBoxActors[BlackBoxId] = Actor;
		}
	}
}

void ARRArenaGrid::DestroyBlackBoxActors()
{
	for (TObjectPtr<ARRBlackBox>& Actor : BlackBoxActors)
	{
		if (IsValid(Actor))
		{
			Actor->Destroy();
		}
	}
	BlackBoxActors.Reset();
}

bool ARRArenaGrid::OpenBlackBox(int32 BlackBoxId, ERRTerrainDamageSource Source)
{
	if (!BlackBoxes.IsValidIndex(BlackBoxId) || BlackBoxes[BlackBoxId].bOpened)
	{
		return false;
	}
	BlackBoxes[BlackBoxId].bOpened = true;
	const FIntPoint Min = BlackBoxes[BlackBoxId].MinCell;

	// The 4 cells become floor (OnCellDestroyed per cell: flow field, minimap, run log, rock pieces around).
	for (int32 DY = 0; DY < 2; ++DY)
	{
		for (int32 DX = 0; DX < 2; ++DX)
		{
			const FIntPoint Cell = Min + FIntPoint(DX, DY);
			if (GetCellType(Cell) != ERRCellType::BlackBox)
			{
				continue;
			}
			CellBlackBoxId[GetCellIndex(Cell)] = INDEX_NONE;
			DestroySingleCell(Cell, Source);
		}
	}

	// One data chip (the big XP chip) whose pickup counts for the objective; under the extractor it appears at rest.
	FRRSecondaryObjectiveRow Row;
	const float ChipXP = URRSecondaryObjectiveSubsystem::GetRow(ERRSecondaryObjectiveType::BlackBoxes, Row) ? FMath::Max(Row.ChipXP, 0.f) : 0.f;
	bool bChipRequested = false;
	if (UWorld* World = GetWorld(); World && BlackBoxChipClass)
	{
		if (URRPickupSubsystem* Pickups = World->GetSubsystem<URRPickupSubsystem>())
		{
			const FVector Location = GetBlackBoxCenter(BlackBoxId) + GetActorUpVector() * BlackBoxChipHeight;
			Pickups->RequestObjectiveXPChip(BlackBoxChipClass, Location, ChipXP, static_cast<uint8>(ERRSecondaryObjectiveType::BlackBoxes),
				Source == ERRTerrainDamageSource::Extractor);
			bChipRequested = true;
		}
	}

	if (ARRBlackBox* Actor = GetBlackBoxActor(BlackBoxId))
	{
		Actor->Open();
	}
	UE_LOG(LogRogueRigs, Log, TEXT("ARRArenaGrid: black box %d at (%d, %d) opened by %s, data chip %s (%.0f XP) (%d/%d opened)."), BlackBoxId, Min.X, Min.Y,
		*UEnum::GetValueAsString(Source), bChipRequested ? TEXT("popped") : TEXT("not popped"), ChipXP, GetOpenedBlackBoxCount(), BlackBoxes.Num());
	return true;
}
