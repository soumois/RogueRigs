// Rogue Rigs - arena grid, black boxes (task-558, rules of task-577, objective-variants): the level's secondary objective choice,
// placement on open floor at build, display actors, health lowered by shots and explosions, destruction (count, debris, data chip).

#include "Grid/RRArenaGrid.h"

#include "Grid/RRGridItemPlacement.h"
#include "RogueRigs.h"
#include "Engine/GameInstance.h"
#include "Damage/RRDamageNumberSubsystem.h"
#include "Engine/World.h"
#include "Explosions/RRExplosionSubsystem.h"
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
	// 3 special barrels, 4 rare ore.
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
	if (Value > 0 && Value <= static_cast<int32>(ERRSecondaryObjectiveType::RareOre))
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
	const float Half = 0.5f * GetBlackBoxCells();
	return GetActorTransform().TransformPosition(FVector((Min.X + Half) * CellSize, (Min.Y + Half) * CellSize, 0.f));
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
	// Task-590: a black box is a square of Side cells (BlackBoxCells, 4 x 4; 2 x 2 before).
	const int32 Side = GetBlackBoxCells();
	const int32 Last = Side - 1;
	// Task-577: the square and every cell around it at Chebyshev distance 1..FreeCells are plain layout floor (no rock, ore, barrel,
	// crate, other black box, spawn or void): the wreck stands in the open with room to shoot it from every side.
	const int32 FreeCells = FMath::Max(Row.FreeCells, 0);
	auto IsOpenSquare = [&TypeAt, Last](int32 X, int32 Y, int32 Rings)
	{
		for (int32 DY = -Rings; DY <= Last + Rings; ++DY)
		{
			for (int32 DX = -Rings; DX <= Last + Rings; ++DX)
			{
				if (TypeAt(X + DX, Y + DY) != ERRCellType::Floor)
				{
					return false;
				}
			}
		}
		return true;
	};
	// Free rings measured at placement (logs, tests), up to MaxMeasured.
	auto MeasureFree = [&IsOpenSquare](int32 X, int32 Y)
	{
		constexpr int32 MaxMeasured = 12;
		int32 Rings = 0;
		while (Rings < MaxMeasured && IsOpenSquare(X, Y, Rings + 1))
		{
			++Rings;
		}
		return Rings;
	};

	struct FCandidate
	{
		FIntPoint MinCell;
		FVector2D Center;
		uint32 Order;
	};
	const uint32 LayoutHash = FCrc::StrCrc32(*LayoutName);
	// Task-569 path rule: a black box stands on floor the miner walks to from his spawn; a square in a sealed pocket is a fallback.
	const TArray<int32> PathDistance = RRGridItemPlacement::ComputePathDistances(Cells, GridWidth, GridHeight, SpawnCell);
	TArray<FCandidate> Candidates;
	TArray<FCandidate> FallbackCandidates;
	for (int32 Y = FreeCells; Y + Last + FreeCells < GridHeight; ++Y)
	{
		for (int32 X = FreeCells; X + Last + FreeCells < GridWidth; ++X)
		{
			// Not under the arrival extractor, which clears its footprint around the spawn at the level start.
			const bool bNearSpawn = IsValidCell(SpawnCell) && FMath::Max(FMath::Max(SpawnCell.X - (X + Last), X - SpawnCell.X),
				FMath::Max(SpawnCell.Y - (Y + Last), Y - SpawnCell.Y)) <= BlackBoxSpawnClearCells;
			if (bNearSpawn || !IsOpenSquare(X, Y, FreeCells))
			{
				continue;
			}
			const uint32 Order = Mix(Mix(static_cast<uint32>(X) * 0x9e3779b1u ^ static_cast<uint32>(OreSeed) * 0x632be5abu)
				^ static_cast<uint32>(Y) * 0x85ebca77u ^ LayoutHash);
			const bool bOnPath = RRGridItemPlacement::SquarePathDistance(PathDistance, GridWidth, FIntPoint(X, Y), Side) == 0;
			(bOnPath ? Candidates : FallbackCandidates).Add({ FIntPoint(X, Y), FVector2D((X + 0.5f * Side) * CellSize, (Y + 0.5f * Side) * CellSize), Order });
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
			[&](const FCandidate& Candidate)
			{
				// A black box placed meanwhile turned floor into BlackBox cells: a square overlapping it or its free rings drops out here.
				return IsOpenSquare(Candidate.MinCell.X, Candidate.MinCell.Y, FreeCells);
			},
			[&](const FCandidate& Candidate)
			{
				const int32 BlackBoxId = BlackBoxes.Num();
				FRRGridBlackBox& BlackBox = BlackBoxes.AddDefaulted_GetRef();
				BlackBox.MinCell = Candidate.MinCell;
				BlackBox.FreeCells = MeasureFree(Candidate.MinCell.X, Candidate.MinCell.Y);
				BlackBox.MaxHealth = FMath::Max(Row.Health, 1.f);
				BlackBox.Health = BlackBox.MaxHealth;
				for (int32 DY = 0; DY < Side; ++DY)
				{
					for (int32 DX = 0; DX < Side; ++DX)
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
		Spots += FString::Printf(TEXT("%s(%d, %d) free %d"), Spots.IsEmpty() ? TEXT("") : TEXT(", "), BlackBox.MinCell.X, BlackBox.MinCell.Y, BlackBox.FreeCells);
	}
	UE_LOG(LogRogueRigs, Log, TEXT("ARRArenaGrid %s: %d black box(es) placed of %d (%d candidate spots on walkable open floor, %d off the paths, free cells >= %d) on layout %s, seed %d: %s."),
		*GetName(), BlackBoxes.Num(), Row.ItemCount, Candidates.Num(), FallbackCandidates.Num(), FreeCells, *LayoutName, OreSeed, *Spots);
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

bool ARRArenaGrid::DamageBlackBox(int32 BlackBoxId, float Damage, ERRTerrainDamageSource Source)
{
	if (Damage <= 0.f || !BlackBoxes.IsValidIndex(BlackBoxId) || BlackBoxes[BlackBoxId].bOpened)
	{
		return false;
	}
	FRRGridBlackBox& BlackBox = BlackBoxes[BlackBoxId];
	const float Applied = FMath::Min(Damage, BlackBox.Health);
	BlackBox.Health -= Applied;
	const bool bDestroyed = BlackBox.Health <= UE_KINDA_SMALL_NUMBER;
	UE_LOG(LogRogueRigs, Verbose, TEXT("ARRArenaGrid: black box %d hit by %s for %.1f, health %.1f / %.1f."), BlackBoxId, *UEnum::GetValueAsString(Source), Damage,
		BlackBox.Health, BlackBox.MaxHealth);

	// Every hit shows (damage-numbers): the number of the hit above the wreck, as on the robots; the actor flashes and shows its bar.
	ARRBlackBox* Actor = GetBlackBoxActor(BlackBoxId);
	if (UWorld* World = GetWorld())
	{
		if (URRDamageNumberSubsystem* Numbers = World->GetSubsystem<URRDamageNumberSubsystem>())
		{
			Numbers->AddHit(Actor, Damage, false, GetBlackBoxCenter(BlackBoxId) + GetActorUpVector() * BlackBoxDamageNumberHeight);
		}
	}
	if (Actor)
	{
		Actor->NotifyDamaged(Damage, FMath::Max(BlackBox.Health, 0.f), BlackBox.MaxHealth);
	}
	return bDestroyed && DestroyBlackBox(BlackBoxId, Source);
}

int32 ARRArenaGrid::DamageBlackBoxesInRadius(FVector Center, float Radius, float Damage, ERRTerrainDamageSource Source)
{
	if (Damage <= 0.f || Radius < 0.f)
	{
		return 0;
	}
	const float RadiusSquared = FMath::Square(Radius);
	int32 Hit = 0;
	for (int32 BlackBoxId = 0; BlackBoxId < BlackBoxes.Num(); ++BlackBoxId)
	{
		if (BlackBoxes[BlackBoxId].bOpened)
		{
			continue;
		}
		// Same reach as the terrain: a cell centre of the square within the 2D radius; the box takes the damage once.
		const FIntPoint Min = BlackBoxes[BlackBoxId].MinCell;
		const int32 Side = GetBlackBoxCells();
		bool bInside = false;
		for (int32 Index = 0; Index < Side * Side && !bInside; ++Index)
		{
			const FIntPoint Cell = Min + FIntPoint(Index % Side, Index / Side);
			bInside = FVector::DistSquared2D(GetCellCenter(Cell.X, Cell.Y), Center) <= RadiusSquared;
		}
		if (bInside)
		{
			++Hit;
			DamageBlackBox(BlackBoxId, Damage, Source);
		}
	}
	return Hit;
}

bool ARRArenaGrid::DestroyBlackBox(int32 BlackBoxId, ERRTerrainDamageSource Source)
{
	if (!BlackBoxes.IsValidIndex(BlackBoxId) || BlackBoxes[BlackBoxId].bOpened)
	{
		return false;
	}
	BlackBoxes[BlackBoxId].bOpened = true;
	BlackBoxes[BlackBoxId].Health = 0.f;
	const FIntPoint Min = BlackBoxes[BlackBoxId].MinCell;

	// Its cells become floor (OnCellDestroyed per cell: flow field, minimap, run log, rock pieces around).
	TArray<FRRExplosionBrokenBlock> Broken;
	const int32 Side = GetBlackBoxCells();
	for (int32 DY = 0; DY < Side; ++DY)
	{
		for (int32 DX = 0; DX < Side; ++DX)
		{
			const FIntPoint Cell = Min + FIntPoint(DX, DY);
			if (GetCellType(Cell) != ERRCellType::BlackBox)
			{
				continue;
			}
			CellBlackBoxId[GetCellIndex(Cell)] = INDEX_NONE;
			DestroySingleCell(Cell, Source);
			Broken.Add({ Cell, ERRCellType::BlackBox });
		}
	}

	UWorld* World = GetWorld();
	// It breaks apart without exploding (no damage): Rig teal pieces thrown from its centre (the block debris effect).
	if (URRExplosionSubsystem* Explosions = World && World->IsGameWorld() ? World->GetSubsystem<URRExplosionSubsystem>() : nullptr)
	{
		Explosions->PlayBlockDebris(GetBlackBoxCenter(BlackBoxId), *this, Broken, BlackBoxDebrisPerCell);
	}

	// One data chip (the big XP chip) as a reward, not counted itself; under the extractor it appears at rest.
	FRRSecondaryObjectiveRow Row;
	const float ChipXP = URRSecondaryObjectiveSubsystem::GetRow(ERRSecondaryObjectiveType::BlackBoxes, Row) ? FMath::Max(Row.ChipXP, 0.f) : 0.f;
	bool bChipRequested = false;
	if (World && BlackBoxChipClass)
	{
		if (URRPickupSubsystem* Pickups = World->GetSubsystem<URRPickupSubsystem>())
		{
			const FVector Location = GetBlackBoxCenter(BlackBoxId) + GetActorUpVector() * BlackBoxChipHeight;
			Pickups->RequestObjectiveXPChip(BlackBoxChipClass, Location, ChipXP, static_cast<uint8>(ERRSecondaryObjectiveType::None),
				Source == ERRTerrainDamageSource::Extractor);
			bChipRequested = true;
		}
	}

	if (ARRBlackBox* Actor = GetBlackBoxActor(BlackBoxId))
	{
		Actor->Break();
	}

	// The destruction counts (objective-variants, task-577); the extractor removing it at the landing does not.
	const bool bCounts = Source != ERRTerrainDamageSource::Extractor;
	UE_LOG(LogRogueRigs, Log, TEXT("ARRArenaGrid: black box %d at (%d, %d) destroyed by %s%s, data chip %s (%.0f XP) (%d/%d destroyed)."), BlackBoxId, Min.X, Min.Y,
		*UEnum::GetValueAsString(Source), bCounts ? TEXT("") : TEXT(", not counted"), bChipRequested ? TEXT("popped") : TEXT("not popped"), ChipXP,
		GetOpenedBlackBoxCount(), BlackBoxes.Num());
	if (bCounts && World)
	{
		if (URRSecondaryObjectiveSubsystem* Objective = World->GetSubsystem<URRSecondaryObjectiveSubsystem>())
		{
			Objective->ReportItemDone(ERRSecondaryObjectiveType::BlackBoxes);
		}
	}
	return true;
}
