// Rogue Rigs - carbine: an automatic weapon firing one slow, heavy, piercing bullet at a time toward the aim.

#include "Weapons/RRCarbine.h"

#include "Projectiles/RRCarbineBullet.h"

#include UE_INLINE_GENERATED_CPP_BY_NAME(RRCarbine)

ARRCarbine::ARRCarbine(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	StatsRowName = TEXT("Carbine");
	ProjectileClass = ARRCarbineBullet::StaticClass();
}
