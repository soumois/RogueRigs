// Rogue Rigs - debug click weapon: a stand-in second click weapon for tests and PIE checks until the first real one exists (task-596).

#include "Debug/RRDebugClickWeapon.h"

#include "Player/RRMiner.h"
#include "Projectiles/RRTurretBullet.h"
#include "RogueRigs.h"

#include UE_INLINE_GENERATED_CPP_BY_NAME(RRDebugClickWeapon)

ARRDebugClickWeapon::ARRDebugClickWeapon(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	StatsRowName = TEXT("Shotgun");
	ProjectileClass = ARRTurretBullet::StaticClass();
}

bool ARRDebugClickWeapon::ActivateClick()
{
	const bool bUsed = Super::ActivateClick();
	int32 Slot = INDEX_NONE;
	if (OwnerMiner)
	{
		for (int32 Index = 0; Index < OwnerMiner->GetMaxClickWeapons(); ++Index)
		{
			Slot = OwnerMiner->GetClickWeapon(Index) == this ? Index : Slot;
		}
	}
	UE_LOG(LogRogueRigs, Log, TEXT("%s: click slot %d used (%s), %d charge(s) before it."), *GetName(), Slot, bUsed ? TEXT("shot") : TEXT("no shot"), GetCharges());
	return bUsed;
}
