// Rogue Rigs - base of the instant damage effects: instant policy and target tag requirements refusing dead or invulnerable targets.

#pragma once

#include "CoreMinimal.h"
#include "GameplayEffect.h"
#include "RRGE_InstantDamage.generated.h"

/**
 * Shared setup of URRGE_Damage, URRGE_DamageFlat and URRGE_DamageExplosion (sys-damage): instant duration and a
 * UTargetTagRequirementsGameplayEffectComponent (subobject TargetTagRequirements) refusing the application when the target
 * has State.Dead or State.Invulnerable (i-frames). Subclasses add only their execution or modifier.
 */
UCLASS(Abstract)
class ROGUERIGS_API URRGE_InstantDamage : public UGameplayEffect
{
	GENERATED_BODY()

public:
	/** Sets the instant policy and the target tag requirements. */
	URRGE_InstantDamage(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());
};
