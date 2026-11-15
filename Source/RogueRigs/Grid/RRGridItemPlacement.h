// Rogue Rigs - spread placement of secondary objective items on the grid (armored crates, black boxes, special barrels).

#pragma once

#include "CoreMinimal.h"

/**
 * Shared placement pass of the secondary objective items (sys-objectives-secondary): candidates in their seeded order, first
 * MinSpacing apart, then half of it, then no spacing, until Limit items are placed. PlacedCenters holds the centres of the items
 * already placed (kept across calls, so a second pass of another kind spaces from the first).
 */
namespace RRGridItemPlacement
{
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
