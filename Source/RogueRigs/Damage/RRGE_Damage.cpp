// Rogue Rigs - instant damage effect of player weapons: URRDamageExecution, refused on dead or invulnerable targets.

#include "Damage/RRGE_Damage.h"

#include "Damage/RRDamageExecution.h"

#include UE_INLINE_GENERATED_CPP_BY_NAME(RRGE_Damage)

URRGE_Damage::URRGE_Damage(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	FGameplayEffectExecutionDefinition Execution;
	Execution.CalculationClass = URRDamageExecution::StaticClass();
	Executions.Add(Execution);
}
