// Rogue Rigs - automation test of the ground aim zone of lobbed weapons (RogueRigs.Weapons.GroundAimZone, task-614): opt-in per weapon, strip stopped by blocks and not by robots, bright part up to the longest Range, one landing circle per lobbed weapon at its throw landing.

#include "CoreMinimal.h"
#include "Misc/AutomationTest.h"

#if WITH_DEV_AUTOMATION_TESTS

#include "AimIndicator/RRGroundAimZoneComponent.h"
#include "Enemies/RRChaser.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Grid/RRArenaGrid.h"
#include "Tests/RRTestAccess.h"
#include "Tests/RRTestHarness.h"
#include "Tests/RRTestPickupXP.h"
#include "Weapons/RRAutoFireComponent.h"
#include "Weapons/RRGrenadeLauncher.h"
#include "Weapons/RRGrenadeWeapon.h"

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FRRGroundAimZoneTest, "RogueRigs.Weapons.GroundAimZone",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FRRGroundAimZoneTest::RunTest(const FString& Parameters)
{
	using namespace RRTestHarness;
	using namespace RRTestAccess;

	// Rock row 40 of the legacy layout (cells of 200 uu): rock (34, 40), floor from x 35 to 45 (as the grenade launcher tests).
	const FIntPoint ZoneMinerCell(36, 40);
	const FIntPoint ZoneRockCell(34, 40);

	FTestWorld TestWorld(TEXT("RRGroundAimZone"));
	ARRArenaGrid* Grid = SpawnGrid(*this, TestWorld);
	ARRMiner* Miner = Grid ? SpawnMiner(*this, TestWorld, Grid, ZoneMinerCell) : nullptr;
	if (!Miner)
	{
		return false;
	}
	URRGroundAimZoneComponent* ZoneComponent = Miner->GetGroundAimZone();
	if (!TestNotNull(TEXT("miner has the ground aim zone"), ZoneComponent))
	{
		return false;
	}
	for (ARRWeapon* Weapon : Miner->GetWeapons())
	{
		if (IsValid(Weapon))
		{
			Weapon->GetAutoFireComponent()->StopFiring();
		}
	}
	Miner->ApplyStickAimInput(FVector2D(0.f, -1.f));

	// A1: opt-in per weapon; the starting rifle has none, so nothing is drawn.
	TestFalse(TEXT("rifle: no zone"), ZoneComponent->ComputeZone(Miner).bVisible);
	TestTrue(TEXT("grenade opts in"), GetDefault<ARRGrenadeWeapon>()->ShowsGroundAimZone());
	TestTrue(TEXT("grenade launcher opts in"), GetDefault<ARRGrenadeLauncher>()->ShowsGroundAimZone());
	TestFalse(TEXT("base weapon does not"), GetDefault<ARRWeapon>()->ShowsGroundAimZone());

	ARRGrenadeWeapon* Grenade = Cast<ARRGrenadeWeapon>(Miner->AddWeapon(ARRGrenadeWeapon::StaticClass()));
	ARRGrenadeLauncher* Launcher = Cast<ARRGrenadeLauncher>(Miner->AddWeapon(ARRGrenadeLauncher::StaticClass()));
	if (!TestNotNull(TEXT("grenade added"), Grenade) || !TestNotNull(TEXT("launcher added"), Launcher))
	{
		return false;
	}
	Grenade->GetAutoFireComponent()->StopFiring();
	Launcher->GetAutoFireComponent()->StopFiring();

	// A robot on the aim line, between the miner and the rock: it must not stop the strip (a grenade flies over it).
	const FVector RobotFloor = Grid->GetCellCenter(35, 40);
	const float HalfHeight = GetDefault<ARRChaser>()->GetCapsuleComponent()->GetScaledCapsuleHalfHeight();
	const FTransform RobotTransform(RobotFloor + FVector(0.f, 0.f, HalfHeight + 2.f));
	ARRChaser* Robot = TestWorld.Get()->SpawnActorDeferred<ARRChaser>(ARRChaser::StaticClass(), RobotTransform, nullptr, nullptr,
		ESpawnActorCollisionHandlingMethod::AlwaysSpawn);
	if (Robot)
	{
		FEnemyAccess::XPPickupClassOf(Robot) = ARRTestPickupXP::StaticClass();
		Robot->FinishSpawning(RobotTransform);
		Robot->SetActorTickEnabled(false);
		Robot->GetCharacterMovement()->SetComponentTickEnabled(false);
	}

	// A2 and A3, aim -X toward the rock 300 uu away (closer than either Range).
	FRRGroundAimZone Zone = ZoneComponent->ComputeZone(Miner);
	TestTrue(TEXT("zone shown with lobbed weapons"), Zone.bVisible);
	const FVector End = Zone.Origin + Zone.Direction * Zone.StripLength;
	TestTrue(TEXT("strip stops at the rock face: last point on floor"), !Grid->IsBlockCell(Grid->GetCellAtWorld(End - Zone.Direction * 2.f)));
	TestEqual(TEXT("strip stops at the rock face: next point in the rock"), Grid->GetCellAtWorld(End + Zone.Direction * 2.f), ZoneRockCell);
	TestEqual(TEXT("bright part = strip when the rock is inside Range"), Zone.InRangeLength, Zone.StripLength, 1e-3f);
	if (TestEqual(TEXT("one circle per lobbed weapon"), Zone.Circles.Num(), 2))
	{
		for (const FRRGroundAimCircle& Circle : Zone.Circles)
		{
			const ARRWeapon* Weapon = Circle.Weapon.Get();
			FVector Start, Landing;
			bool bStopped = false;
			const bool bThrow = Weapon == Grenade ? Grenade->ComputeThrow(Start, Landing, bStopped) : Launcher->ComputeThrow(Start, Landing, bStopped);
			TestTrue(TEXT("circle weapon is one of the two"), bThrow);
			TestEqual(TEXT("circle radius = weapon Radius"), Circle.Radius, Weapon->GetRadius());
			TestTrue(TEXT("circle centre = throw landing (XY)"), FVector::Dist2D(Circle.Centre, Landing) < 0.01f);
			TestTrue(TEXT("throw stopped by the rock"), bStopped);
			TestTrue(TEXT("circle on the floor, under the explosion centre"), Circle.Centre.Z < Landing.Z);
		}
	}

	// Aim +X: open floor up to x 45, then the arena rock; the strip runs past the longest Range, the bright part ends at it.
	Miner->ApplyStickAimInput(FVector2D(0.f, 1.f));
	Zone = ZoneComponent->ComputeZone(Miner);
	const float LongestRange = FMath::Max(Grenade->GetRange(), Launcher->GetRange());
	TestTrue(TEXT("open aim: strip past the longest Range"), Zone.StripLength > LongestRange + 1.f);
	TestEqual(TEXT("open aim: bright part = longest Range"), Zone.InRangeLength, LongestRange, 1e-3f);
	for (const FRRGroundAimCircle& Circle : Zone.Circles)
	{
		TestTrue(TEXT("gamepad: circle Range ahead"), FMath::IsNearlyEqual(FVector::Dist2D(Circle.Centre, Zone.Origin), Circle.Weapon->GetRange(), 1.f));
	}
	return true;
}

#endif
