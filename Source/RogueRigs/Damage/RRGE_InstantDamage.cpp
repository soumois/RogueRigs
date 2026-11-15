// Rogue Rigs - base of the instant damage effects: instant policy and target tag requirements refusing dead or invulnerable targets.

#include "Damage/RRGE_InstantDamage.h"

#include "GameplayEffectComponents/TargetTagRequirementsGameplayEffectComponent.h"
#include "GAS/RRGameplayTags.h"

#include UE_INLINE_GENERATED_CPP_BY_NAME(RRGE_InstantDamage)

URRGE_InstantDamage::URRGE_InstantDamage(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	DurationPolicy = EGameplayEffectDurationType::Instant;

	// GE components in a C++ constructor: CreateDefaultSubobject then GEComponents.Add (gas-api-notes).
	UTargetTagRequirementsGameplayEffectComponent* TargetRequirements = CreateDefaultSubobject<UTargetTagRequirementsGameplayEffectComponent>(TEXT("TargetTagRequirements"));
	TargetRequirements->ApplicationTagRequirements.IgnoreTags.AddTag(RRGameplayTags::State_Dead);
	TargetRequirements->ApplicationTagRequirements.IgnoreTags.AddTag(RRGameplayTags::State_Invulnerable);
	GEComponents.Add(TargetRequirements);
}
