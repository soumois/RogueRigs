// Rogue Rigs - automation test of the ground aim marker of lobbed weapons (RogueRigs.Weapons.GroundAimZone, task-614, reworked by task-616): opt-in per weapon, one marker at the cursor distance on the aim line, stopped by blocks and not by robots, never capped by Range, dimmer past the longest Range, gamepad virtual cursor from the stick deflection and the gamepad throws at it.

#include "CoreMinimal.h"
#include "Misc/AutomationTest.h"

#if WITH_DEV_AUTOMATION_TESTS

#include "AimIndicator/RRGroundAimZoneComponent.h"
#include "Components/StaticMeshComponent.h"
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
	if (!TestNotNull(TEXT("miner has the ground aim marker"), ZoneComponent))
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

	// A1/A7: opt-in per weapon; the starting rifle has none, so nothing is drawn.
	TestFalse(TEXT("rifle: no marker"), ZoneComponent->ComputeZone(Miner).bVisible);
	float Unused = 0.f;
	TestFalse(TEXT("rifle: no virtual cursor distance"), Miner->GetStickAimDistance(Unused));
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
	const float LongestRange = FMath::Max(Grenade->GetRange(), Launcher->GetRange());
	TestEqual(TEXT("longest lobbed Range"), Miner->GetLongestLobbedRange(), LongestRange);

	// A1: one marker plane at most, whatever the number of lobbed weapons (no strip, no per-weapon circle).
	int32 MarkerPlanes = 0;
	Miner->ForEachComponent<UStaticMeshComponent>(false, [&MarkerPlanes](const UStaticMeshComponent* Component)
	{
		MarkerPlanes += Component->GetName().StartsWith(TEXT("GroundAim")) ? 1 : 0;
	});
	TestTrue(TEXT("one marker plane at most"), MarkerPlanes <= 1);

	// A robot on the -X aim line, between the miner and the rock: it must not stop the marker (a grenade flies over it).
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

	const FVector MinerLocation = Miner->GetActorLocation();
	// Mouse cursor straight above a floor point: the cursor ray meets the aim plane there.
	auto AimMouseAt = [Miner](const FVector& FloorPoint)
	{
		Miner->UseMouseAim();
		Miner->ApplyMouseAimRay(FloorPoint + FVector(0.f, 0.f, 3000.f), FVector(0.f, 0.f, -1.f));
	};
	const float OpenClear = Grid->GetClearDistance(MinerLocation, FVector(1.f, 0.f, 0.f), 10000.f);
	TestTrue(TEXT("setup: +X open past the longest Range"), OpenClear > LongestRange + 300.f);

	// A2: mouse, +X, cursor at half the longest Range: one marker at the cursor distance, in range.
	const float NearDistance = 0.5f * LongestRange;
	AimMouseAt(MinerLocation + FVector(NearDistance, 0.f, 0.f));
	FRRGroundAimZone Zone = ZoneComponent->ComputeZone(Miner);
	TestTrue(TEXT("mouse: marker shown with lobbed weapons"), Zone.bVisible);
	TestFalse(TEXT("mouse: not the virtual cursor"), Zone.bVirtualCursor);
	TestEqual(TEXT("mouse: marker at the cursor distance"), Zone.Distance, NearDistance, 1.f);
	TestTrue(TEXT("mouse: marker on the aim line"), FVector::Dist2D(Zone.Centre, MinerLocation + FVector(NearDistance, 0.f, 0.f)) < 1.f);
	TestTrue(TEXT("mouse: in range"), Zone.bInRange);
	TestFalse(TEXT("mouse: not stopped"), Zone.bStoppedOnBlock);

	// A2: it follows the cursor.
	AimMouseAt(MinerLocation + FVector(NearDistance + 150.f, 0.f, 0.f));
	TestEqual(TEXT("mouse: marker follows the cursor"), ZoneComponent->ComputeZone(Miner).Distance, NearDistance + 150.f, 1.f);

	// A3: mouse, -X, cursor beyond the rock 300 uu away with the robot on the line: the marker stops at the rock face.
	AimMouseAt(MinerLocation + FVector(-700.f, 0.f, 0.f));
	Zone = ZoneComponent->ComputeZone(Miner);
	TestTrue(TEXT("rock: stopped on the block"), Zone.bStoppedOnBlock);
	const FVector RingFront = Zone.Centre + Zone.Direction * (0.5f * ZoneComponent->GetMarkerDiameter() - 1.f);
	const FVector PastRing = Zone.Centre + Zone.Direction * (0.5f * ZoneComponent->GetMarkerDiameter() + 2.f);
	TestFalse(TEXT("rock: the whole ring on the floor"), Grid->IsBlockCell(Grid->GetCellAtWorld(RingFront)));
	TestEqual(TEXT("rock: the rock right past the ring (not the robot)"), Grid->GetCellAtWorld(PastRing), ZoneRockCell);
	TestTrue(TEXT("rock: in range"), Zone.bInRange);

	// A3/A4: mouse, +X, cursor past the longest Range: not capped by Range, dimmer state.
	const float FarDistance = LongestRange + 250.f;
	AimMouseAt(MinerLocation + FVector(FarDistance, 0.f, 0.f));
	Zone = ZoneComponent->ComputeZone(Miner);
	TestEqual(TEXT("beyond: not capped by Range"), Zone.Distance, FarDistance, 1.f);
	TestFalse(TEXT("beyond: beyond-range state"), Zone.bInRange);

	// A8: mouse throws unchanged: capped by their Range.
	for (const ARRWeapon* Weapon : { static_cast<const ARRWeapon*>(Grenade), static_cast<const ARRWeapon*>(Launcher) })
	{
		FVector Start, Landing;
		bool bStopped = false;
		Weapon == Grenade ? Grenade->ComputeThrow(Start, Landing, bStopped) : Launcher->ComputeThrow(Start, Landing, bStopped);
		TestEqual(TEXT("mouse throw: capped at Range"), static_cast<float>(FVector::Dist2D(Landing, MinerLocation)), Weapon->GetRange(), 1.f);
	}

	// A5: gamepad virtual cursor. Stick (0, +1) = +X (open floor), held over updates of 1/60 s.
	const float Step = 1.f / 60.f;
	auto HoldStick = [Miner, Step](const FVector2D& Input, float Seconds)
	{
		for (float Time = 0.f; Time < Seconds; Time += Step)
		{
			Miner->ApplyStickAimInput(Input);
			Miner->UpdateStickAimDistance(Step);
		}
	};
	auto StickDistance = [Miner]()
	{
		float Distance = -1.f;
		Miner->GetStickAimDistance(Distance);
		return Distance;
	};

	HoldStick(FVector2D(0.f, 0.101f), 3.f);
	TestEqual(TEXT("gamepad: just past the dead zone = about 100 uu"), StickDistance(), 100.f, 3.f);
	Zone = ZoneComponent->ComputeZone(Miner);
	TestTrue(TEXT("gamepad: virtual cursor"), Zone.bVirtualCursor);
	TestEqual(TEXT("gamepad: marker at the virtual cursor"), Zone.Distance, StickDistance(), 0.5f);

	HoldStick(FVector2D(0.f, 1.f), Step);
	TestTrue(TEXT("gamepad: smoothed, not a jump"), StickDistance() < 0.5f * LongestRange);
	HoldStick(FVector2D(0.f, 1.f), 3.f);
	TestEqual(TEXT("gamepad: full deflection = longest Range"), StickDistance(), LongestRange, 3.f);

	// Released stick: it springs back through small deflections, then no input; the distance held before the release is kept.
	const float HalfDeflection = 0.55f;
	HoldStick(FVector2D(0.f, HalfDeflection), 3.f);
	const float HeldDistance = StickDistance();
	TestEqual(TEXT("gamepad: half deflection"), HeldDistance, FMath::Lerp(100.f, LongestRange, 0.5f), 3.f);
	HoldStick(FVector2D(0.f, 0.3f), Step);
	HoldStick(FVector2D(0.f, 0.15f), Step);
	for (int32 Index = 0; Index < 180; ++Index)
	{
		Miner->UpdateStickAimDistance(Step);
	}
	TestEqual(TEXT("gamepad: released stick keeps the distance"), StickDistance(), HeldDistance, 3.f);
	TestEqual(TEXT("gamepad: marker kept"), ZoneComponent->ComputeZone(Miner).Distance, HeldDistance, 3.f);

	// A5: gamepad throws aim at the virtual cursor, capped by their Range (half and full deflection).
	for (const float Deflection : { HalfDeflection, 1.f })
	{
		HoldStick(FVector2D(0.f, Deflection), 3.f);
		const float Cursor = StickDistance();
		for (const ARRWeapon* Weapon : { static_cast<const ARRWeapon*>(Grenade), static_cast<const ARRWeapon*>(Launcher) })
		{
			FVector Start, Landing;
			bool bStopped = false;
			Weapon == Grenade ? Grenade->ComputeThrow(Start, Landing, bStopped) : Launcher->ComputeThrow(Start, Landing, bStopped);
			TestEqual(FString::Printf(TEXT("gamepad throw at the virtual cursor capped by Range (deflection %.2f)"), Deflection),
				static_cast<float>(FVector::Dist2D(Landing, MinerLocation)), FMath::Min(Cursor, Weapon->GetRange()), 1.f);
		}
	}

	// A5: gamepad, -X toward the rock: the virtual cursor is stopped at the rock face like the mouse.
	HoldStick(FVector2D(0.f, -1.f), 3.f);
	Zone = ZoneComponent->ComputeZone(Miner);
	TestTrue(TEXT("gamepad rock: stopped on the block"), Zone.bStoppedOnBlock);
	TestEqual(TEXT("gamepad rock: the rock right past the ring"), Grid->GetCellAtWorld(Zone.Centre + Zone.Direction * (0.5f * ZoneComponent->GetMarkerDiameter() + 2.f)), ZoneRockCell);
	return true;
}

#endif
