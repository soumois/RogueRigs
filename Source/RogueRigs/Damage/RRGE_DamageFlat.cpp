// Rogue Rigs - instant flat damage effect (enemy to player): SetByCaller Data.Damage x source AttackPower, refused on dead or invulnerable targets.

#include "Damage/RRGE_DamageFlat.h"

#include "Damage/RRDamageFlatExecution.h"

#include UE_INLINE_GENERATED_CPP_BY_NAME(RRGE_DamageFlat)

URRGE_DamageFlat::URRGE_DamageFlat(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	FGameplayEffectExecutionDefinition Execution;
	Execution.CalculationClass = URRDamageFlatExecution::StaticClass();
	Executions.Add(Execution);
}
