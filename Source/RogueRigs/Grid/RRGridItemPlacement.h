// Rogue Rigs - spread placement of secondary objective items on the grid (armored crates, black boxes, special barrels).

#pragma once

#include "CoreMinimal.h"
#include "Grid/RRCellType.h"

/**
 * Shared placement pass of the secondary objective items (sys-objectives-secondary): candidates in their seeded order, first
 * MinSpacing apart, then half of it, then no spacing, until Limit items are placed. PlacedCenters holds the centres of the items
 * already placed (kept across calls, so a second pass of another kind spaces from the first).
 */
namespace RRGridItemPlacement
{
	/**
	 * Distance in cells (Chebyshev, 8 neighbours) from each cell to the nearest floor cell the miner can walk to from Spawn (floor
	 * and spawn cells joined by their 4 sides), row-major: 0 on such floor, 1 on a cell touching it, INDEX_NONE when none can be
	 * reached. Task-569: items are placed by this distance, so none lies deep in rock, in the void edge or in a sealed pocket.
	 * An invalid Spawn (layouts without one) counts every floor cell as walkable.
	 */
	inline TArray<int32> ComputePathDistances(const TArray<ERRCellType>& Cells, int32 Width, int32 Height, FIntPoint Spawn)
	{
		TArray<int32> Distance;
		Distance.Init(INDEX_NONE, Cells.Num());
		if (Width <= 0 || Height <= 0 || Cells.Num() != Width * Height)
		{
			return Distance;
		}
		auto IsWalkable = [&Cells, Width](int32 X, int32 Y)
		{
			const ERRCellType Type = Cells[Y * Width + X];
			return Type == ERRCellType::Floor || Type == ERRCellType::Spawn;
		};
		TArray<FIntPoint> Queue;
		Queue.Reserve(Cells.Num());
		if (Spawn.X >= 0 && Spawn.Y >= 0 && Spawn.X < Width && Spawn.Y < Height)
		{
			// The walkable floor joined to the spawn by its 4 sides.
			Distance[Spawn.Y * Width + Spawn.X] = 0;
			Queue.Add(Spawn);
			const FIntPoint Sides[] = { FIntPoint(1, 0), FIntPoint(-1, 0), FIntPoint(0, 1), FIntPoint(0, -1) };
			for (int32 Head = 0; Head < Queue.Num(); ++Head)
			{
				for (const FIntPoint& Side : Sides)
				{
					const FIntPoint Next = Queue[Head] + Side;
					if (Next.X >= 0 && Next.Y >= 0 && Next.X < Width && Next.Y < Height && Distance[Next.Y * Width + Next.X] == INDEX_NONE
						&& IsWalkable(Next.X, Next.Y))
					{
						Distance[Next.Y * Width + Next.X] = 0;
						Queue.Add(Next);
					}
				}
			}
		}
		else
		{
			for (int32 Y = 0; Y < Height; ++Y)
			{
				for (int32 X = 0; X < Width; ++X)
				{
					if (IsWalkable(X, Y))
					{
						Distance[Y * Width + X] = 0;
						Queue.Add(FIntPoint(X, Y));
					}
				}
			}
		}
		// Rings outward from that floor (8 neighbours: Chebyshev distance).
		for (int32 Head = 0; Head < Queue.Num(); ++Head)
		{
			const FIntPoint Cell = Queue[Head];
			const int32 Next = Distance[Cell.Y * Width + Cell.X] + 1;
			for (int32 DY = -1; DY <= 1; ++DY)
			{
				for (int32 DX = -1; DX <= 1; ++DX)
				{
					const FIntPoint Around = Cell + FIntPoint(DX, DY);
					if (Around.X >= 0 && Around.Y >= 0 && Around.X < Width && Around.Y < Height && Distance[Around.Y * Width + Around.X] == INDEX_NONE)
					{
						Distance[Around.Y * Width + Around.X] = Next;
						Queue.Add(Around);
					}
				}
			}
		}
		return Distance;
	}

	/** Smallest ComputePathDistances value over the Side x Side square at Min (INDEX_NONE when no cell has one). */
	inline int32 SquarePathDistance(const TArray<int32>& Distance, int32 Width, FIntPoint Min, int32 Side)
	{
		int32 Best = INDEX_NONE;
		for (int32 DY = 0; DY < Side; ++DY)
		{
			for (int32 DX = 0; DX < Side; ++DX)
			{
				const int32 Index = (Min.Y + DY) * Width + Min.X + DX;
				if (Distance.IsValidIndex(Index) && Distance[Index] != INDEX_NONE)
				{
					Best = Best == INDEX_NONE ? Distance[Index] : FMath::Min(Best, Distance[Index]);
				}
			}
		}
		return Best;
	}

	/**
	 * Places candidates (TCandidate has a FVector2D Center) in order: a candidate is skipped when IsStillValid(Candidate) is false
	 * (an item placed meanwhile changed the cells) or when it is closer than the current spacing to a placed centre; otherwise
	 * Place(Candidate) runs and its centre joins PlacedCenters. Stops once PlacedCenters holds Limit centres.
	 */
	template <typename TCandidate, typename TIsStillValid, typename TPlace>
	void PlaceSpread(const TArray<TCandidate>& Candidates, double MinSpacing, int32 Limit, TArray<FVector2D>& PlacedCenters,
		TIsStillValid IsStillValid, TPlace Place)
	{
		for (const float SpacingScale : { 1.f, 0.5f, 0.f })
		{
			const double Spacing = MinSpacing * SpacingScale;
			for (const TCandidate& Candidate : Candidates)
			{
				if (PlacedCenters.Num() >= Limit)
				{
					return;
				}
				if (!IsStillValid(Candidate))
				{
					continue;
				}
				bool bTooClose = false;
				for (const FVector2D& PlacedCenter : PlacedCenters)
				{
					bTooClose |= FVector2D::Distance(PlacedCenter, Candidate.Center) < Spacing;
				}
				if (bTooClose)
				{
					continue;
				}
				Place(Candidate);
				PlacedCenters.Add(Candidate.Center);
			}
		}
	}
}
