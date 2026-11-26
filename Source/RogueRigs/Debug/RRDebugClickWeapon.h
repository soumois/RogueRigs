// Rogue Rigs - debug click weapon: a stand-in second click weapon for tests and PIE checks until the first real one exists (task-596).

#pragma once

#include "CoreMinimal.h"
#include "Weapons/RRClickWeapon.h"
#include "RRDebugClickWeapon.generated.h"

/**
 * Stand-in click weapon (task-596 done_when: "a test class is enough until 598 exists"). Never in a catalogue, so never offered by a
 * card; given by tests or by `rr.Debug.AddWeapon /Script/RogueRigs.RRDebugClickWeapon`. Uses the Shotgun row of WeaponStats.csv
 * (its MagazineSize as charges, its ReloadTime as recharge) and fires one native ARRTurretBullet per click (default ActivateClick),
 * logging each use, so a PIE check sees which click answered. Remove once real click weapons cover the tests.
 */
UCLASS(NotBlueprintable, NotPlaceable)
class ROGUERIGS_API ARRDebugClickWeapon : public ARRClickWeapon
{
	GENERATED_BODY()

public:
	/** StatsRowName Shotgun, ProjectileClass ARRTurretBullet. */
	ARRDebugClickWeapon(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());

protected:
	/** One shot (ARRClickWeapon default) and a log line naming the click slot. */
	virtual bool ActivateClick() override;
};
