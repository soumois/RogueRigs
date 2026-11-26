// Rogue Rigs - carbine bullet: the concrete projectile the carbine fires by default (heavy damage, pierce set at spawn).

#pragma once

#include "CoreMinimal.h"
#include "Projectiles/RRProjectile.h"
#include "RRCarbineBullet.generated.h"

/**
 * Bullet of the carbine (task-599, carbine gdd, sys-projectiles). Same flight, collision, pierce and rock stop as ARRProjectile; the
 * carbine gives it at spawn its damage spec and MaxHits (the carbine's Pierce, 10 from its CSV row), so one bullet damages up to that
 * many robots in a line (own critical roll each) and stops on the first rock. Concrete, so the native carbine fires without a
 * Blueprint (no mesh: invisible); subclass in Blueprint for the tracer look (BP_CarbineBullet).
 */
UCLASS(Blueprintable)
class ROGUERIGS_API ARRCarbineBullet : public ARRProjectile
{
	GENERATED_BODY()

public:
	/** Default projectile setup (ARRProjectile). */
	ARRCarbineBullet(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());
};
