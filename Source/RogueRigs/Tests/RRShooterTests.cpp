// Rogue Rigs - automation tests of the shooter (RogueRigs.Shooter.*): CSV stats, approach then aim and fire cadence, on-screen gating, repositioning for line of sight, holding when approached, robot shots on rock and through robots, spawner share.

#include "CoreMinimal.h"
#include "FlowField/RREnemyMovementComponent.h"
#include "Misc/AutomationTest.h"

#if WITH_DEV_AUTOMATION_TESTS

#include "AbilitySystemComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Enemies/RRChaser.h"
#include "Enemies/RREnemySpawner.h"
#include "Enemies/RRKamikaze.h"
#include "Enemies/RRShooter.h"
#include "EngineUtils.h"
#include "FlowField/RRFlowFieldSubsystem.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GAS/RRHealthAttributeSet.h"
#include "Projectiles/RREliteShell.h"
#include "Projectiles/RREnemyProjectile.h"
#include "Telegraph/RRGroundTelegraphComponent.h"
#include "Tests/RRTestAccess.h"
#include "Tests/RRTestHarness.h"
#include "Tests/RRTestPickupXP.h"
#include "Tests/RRTestStatsRows.h"
#include "Weapons/RRAutoFireComponent.h"
#include "Weapons/RRWeapon.h"

namespace RRShooterTests
{
	using namespace RRTestHarness;
	using namespace RRTestAccess;

	/** Open row 43 of arena_m1 (x 28 to 51 floor): miner on the west, shooter 8 cells east in plain sight. */
	const FIntPoint OpenMinerCell(30, 43);
	constexpr float OpenShooterOffset = 1600.f;

	/** Miner north of the rock mass x 35-41, rows 45-47; shooter 5 cells south of it (1000 uu, in the ring) without sight. */
	const FIntPoint CoverMinerCell(39, 43);
	const FIntPoint CoverShooterCell(39, 48);

	/** Stops every weapon of Miner (robots must not die). */
	void StopWeapons(const ARRMiner* Miner)
	{
		RRTestHarness::StopMinerWeapons(Miner);
	}

	/** Grid, unarmed miner on StartCell; false when something failed. */
	bool MakeArena(FAutomationTestBase& Test, const FTestWorld& TestWorld, FIntPoint StartCell, ARRArenaGrid*& OutGrid, ARRMiner*& OutMiner)
	{
		OutGrid = SpawnGrid(Test, TestWorld);
		OutMiner = OutGrid ? SpawnMiner(Test, TestWorld, OutGrid, StartCell) : nullptr;
		if (!OutMiner)
		{
			return false;
		}
		StopWeapons(OutMiner);
		return true;
	}

	/** View rectangle of +/- HalfSize around Center (XY). */
	FBox2D ViewAround(const FVector& Center, float HalfSize)
	{
		return FBox2D(FVector2D(Center.X - HalfSize, Center.Y - HalfSize), FVector2D(Center.X + HalfSize, Center.Y + HalfSize));
	}

	/** Live robot shots in the world. */
	int32 CountEnemyShots(UWorld* World)
	{
		int32 Count = 0;
		for (TActorIterator<ARREnemyProjectile> It(World); It; ++It)
		{
			Count += IsValid(*It) && !It->IsActorBeingDestroyed() ? 1 : 0;
		}
		return Count;
	}
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FRRShooterStatsTest, "RogueRigs.Shooter.StatsFromCSV",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FRRShooterStatsTest::RunTest(const FString& Parameters)
{
	using namespace RRShooterTests;

	// The values live in the CSV (task-420): the rows must be usable, the robots must carry them.
	FRREnemyStatsRow Row;
	FRREnemyStatsRow KamikazeRow;
	if (!TestTrue(TEXT("EnemyStats.csv row Shooter read"), ARREnemy::LoadStatsRow(TEXT("Shooter"), Row))
		|| !TestTrue(TEXT("EnemyStats.csv row Kamikaze read"), ARREnemy::LoadStatsRow(TEXT("Kamikaze"), KamikazeRow)))
	{
		return false;
	}
	TestTrue(TEXT("MaxHealth > 0"), Row.MaxHealth > 0.f);
	TestTrue(TEXT("MoveSpeed > 0"), Row.MoveSpeed > 0.f);
	TestTrue(TEXT("Damage > 0"), Row.Damage > 0.f);
	TestTrue(TEXT("AttackRate > 0"), Row.AttackRate > 0.f);
	TestTrue(TEXT("WindUp > 0 (laser)"), Row.WindUp > 0.f);
	TestTrue(TEXT("XPValue > 0"), Row.XPValue > 0);
	TestTrue(TEXT("KnockbackResistance in [0, 1]"), Row.KnockbackResistance >= 0.f && Row.KnockbackResistance <= 1.f);
	TestTrue(TEXT("ProjectileSpeed > 0"), Row.ProjectileSpeed > 0.f);
	TestTrue(TEXT("PreferredDistance > PreferredDistanceTolerance > 0"), Row.PreferredDistance > Row.PreferredDistanceTolerance && Row.PreferredDistanceTolerance > 0.f);
	TestTrue(TEXT("kamikaze arm range and fuse > 0"), KamikazeRow.AttackRange > 0.f && KamikazeRow.WindUp > 0.f);

	FTestWorld TestWorld(TEXT("RRShooterStats"));
	ARRArenaGrid* Grid = SpawnGrid(*this, TestWorld);
	if (!Grid)
	{
		return false;
	}
	ARRShooter* Shooter = SpawnRobot<ARRShooter>(*this, TestWorld, Grid->GetCellCenter(OpenMinerCell.X, OpenMinerCell.Y));
	ARRKamikaze* Kamikaze = SpawnRobot<ARRKamikaze>(*this, TestWorld, Grid->GetCellCenter(OpenMinerCell.X + 4, OpenMinerCell.Y));
	if (!Shooter || !Kamikaze)
	{
		return false;
	}
	TestEqual(TEXT("Health = CSV MaxHealth"), Health(Shooter), Row.MaxHealth);
	TestEqual(TEXT("MaxWalkSpeed = CSV MoveSpeed"), Shooter->GetCharacterMovement()->MaxWalkSpeed, Row.MoveSpeed);
	TestEqual(TEXT("knockback resistance from the CSV"), Shooter->GetKnockbackResistance(), Row.KnockbackResistance);
	TestEqual(TEXT("arrival at the preferred distance"), Shooter->GetEnemyMovement()->GetArrivalDistance(), Row.PreferredDistance);
	TestEqual(TEXT("body radius 34 (miner size)"), Shooter->GetBodyRadius(), 34.f);
	TestFalse(TEXT("laser hidden at rest"), FShooterAccess::LaserOf(Shooter)->IsVisible());
	TestEqual(TEXT("kamikaze arm range = CSV AttackRange"), Kamikaze->GetArmRange(), KamikazeRow.AttackRange);
	TestEqual(TEXT("kamikaze fuse = CSV WindUp"), Kamikaze->GetFuseTime(), KamikazeRow.WindUp);
	TestEqual(TEXT("kamikaze arrival 0.5 x the arm range"), Kamikaze->GetEnemyMovement()->GetArrivalDistance(), 0.5f * KamikazeRow.AttackRange);

	const TSubclassOf<ARRProjectile> ShotClass = FShooterAccess::ProjectileClassOf(Shooter);
	TestTrue(TEXT("default shot class is ARREnemyProjectile"), ShotClass == ARREnemyProjectile::StaticClass());
	const ARRProjectile* ShotDefaults = ShotClass ? ShotClass->GetDefaultObject<ARRProjectile>() : nullptr;
	if (TestNotNull(TEXT("shot defaults"), ShotDefaults))
	{
		TestFalse(TEXT("robot shots do not damage the terrain"), ShotDefaults->DamagesTerrain());
		TestFalse(TEXT("robot shots never hit robots"), ShotDefaults->CanHit(Kamikaze));
		TestTrue(TEXT("robot shots hit the miner class"), ShotDefaults->CanHit(GetDefault<ARRMiner>()));
	}
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FRRShooterFireTest, "RogueRigs.Shooter.ApproachAimFire",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FRRShooterFireTest::RunTest(const FString& Parameters)
{
	using namespace RRShooterTests;

	FTestWorld TestWorld(TEXT("RRShooterFire"));
	ARRArenaGrid* Grid = nullptr;
	ARRMiner* Miner = nullptr;
	if (!MakeArena(*this, TestWorld, OpenMinerCell, Grid, Miner))
	{
		return false;
	}
	const FVector MinerFloor = Grid->GetCellCenter(OpenMinerCell.X, OpenMinerCell.Y);
	ARRShooter* Shooter = SpawnRobot<ARRShooter>(*this, TestWorld, MinerFloor + FVector(OpenShooterOffset, 0.f, 0.f));
	if (!Shooter)
	{
		return false;
	}
	Shooter->SetViewRectangleOverride(ViewAround(MinerFloor, 4000.f));
	const float HealthBefore = Health(Miner);
	UStaticMeshComponent* Laser = FShooterAccess::LaserOf(Shooter);
	const FRREnemyStatsRow Row = RRTestStats::EnemyRow(*this, RRTestStats::ShooterRow);

	float AimStartDistance = -1.f;
	double FirstAimStart = -1.0;
	double FirstShotTime = -1.0;
	double SecondShotTime = -1.0;
	bool bLaserShownWhileAiming = true;
	float LaserLengthError = 0.f;
	bool bStoppedWhileAiming = true;
	float HealthAfterFirstHit = -1.f;
	int32 MaxShots = 0;
	for (int32 Frame = 0; Frame < 60 * 7 && SecondShotTime < 0.0; ++Frame)
	{
		const ERRShooterState Previous = Shooter->GetState();
		TestWorld.Tick();
		const double Now = TestWorld.Get()->GetTimeSeconds();
		const float Distance = FVector::Dist2D(Shooter->GetActorLocation(), Miner->GetActorLocation());
		if (Previous != ERRShooterState::Aim && Shooter->IsAiming() && FirstAimStart < 0.0)
		{
			FirstAimStart = Now;
			AimStartDistance = Distance;
		}
		if (Shooter->IsAiming())
		{
			bLaserShownWhileAiming &= Laser->IsVisible();
			LaserLengthError = FMath::Max(LaserLengthError, FMath::Abs(Shooter->GetLaserLength()
				- FVector::Dist2D(Shooter->GetAimOrigin(), Shooter->GetAimTargetPoint())));
			bStoppedWhileAiming &= Shooter->GetVelocity().Size2D() < 1.f;
		}
		if (Shooter->GetShotCount() == 1 && FirstShotTime < 0.0)
		{
			FirstShotTime = Shooter->GetLastShotTime();
		}
		if (Shooter->GetShotCount() == 2)
		{
			SecondShotTime = Shooter->GetLastShotTime();
		}
		if (HealthAfterFirstHit < 0.f && Health(Miner) < HealthBefore)
		{
			HealthAfterFirstHit = Health(Miner);
		}
		MaxShots = FMath::Max(MaxShots, CountEnemyShots(TestWorld.Get()));
	}
	const float FinalDistance = FVector::Dist2D(Shooter->GetActorLocation(), Miner->GetActorLocation());
	AddInfo(FString::Printf(TEXT("first aim at t=%.3f s, %.0f uu; shots at %.3f and %.3f s; miner health %.0f -> %.0f; distance after the second shot %.0f uu, state %d"),
		FirstAimStart, AimStartDistance, FirstShotTime, SecondShotTime, HealthBefore, HealthAfterFirstHit, FinalDistance, static_cast<int32>(Shooter->GetState())));

	TestTrue(TEXT("aimed once within the CSV AttackRange"), AimStartDistance > 0.f && AimStartDistance <= Row.AttackRange);
	TestTrue(TEXT("first aim only after approaching (beyond range at spawn)"), FirstAimStart > 0.0);
	TestTrue(TEXT("first shot WindUp s after the aim start (within one frame)"),
		FirstShotTime > 0.0 && FMath::Abs(FirstShotTime - FirstAimStart - Row.WindUp) <= FrameSeconds + 1e-3);
	TestTrue(TEXT("second shot 1 / AttackRate s after the first (within one frame)"),
		SecondShotTime > 0.0 && FMath::Abs(SecondShotTime - FirstShotTime - 1.0 / Row.AttackRate) <= FrameSeconds + 1e-3);
	TestTrue(TEXT("laser visible during every aim frame"), bLaserShownWhileAiming);
	TestTrue(TEXT("laser length = muzzle to aim point in open sight"), LaserLengthError < 1.f);
	TestTrue(TEXT("stopped while aiming"), bStoppedWhileAiming);
	TestEqual(TEXT("first hit deals the CSV Damage"), HealthAfterFirstHit, HealthBefore - Row.Damage);
	TestTrue(TEXT("shots were live projectiles"), MaxShots >= 1);
	TestTrue(TEXT("keeps to the preferred ring (PreferredDistance +/- PreferredDistanceTolerance)"),
		FinalDistance >= Row.PreferredDistance - Row.PreferredDistanceTolerance && FinalDistance <= Row.PreferredDistance + Row.PreferredDistanceTolerance);
	TestFalse(TEXT("laser hidden after the shot"), Shooter->IsAiming() && !Laser->IsVisible());
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FRRShooterOnScreenTest, "RogueRigs.Shooter.FiresOnlyOnScreen",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FRRShooterOnScreenTest::RunTest(const FString& Parameters)
{
	using namespace RRShooterTests;

	FTestWorld TestWorld(TEXT("RRShooterOnScreen"));
	ARRArenaGrid* Grid = nullptr;
	ARRMiner* Miner = nullptr;
	if (!MakeArena(*this, TestWorld, OpenMinerCell, Grid, Miner))
	{
		return false;
	}
	const FVector MinerFloor = Grid->GetCellCenter(OpenMinerCell.X, OpenMinerCell.Y);
	ARRShooter* Shooter = SpawnRobot<ARRShooter>(*this, TestWorld, MinerFloor + FVector(800.f, 0.f, 0.f));
	if (!Shooter)
	{
		return false;
	}

	// The camera fallback (miner camera, headless; floor rectangle about miner X -883 to +2123 uu) sees a robot 800 uu east, not one 2600 uu east.
	TestWorld.Tick();
	TestTrue(TEXT("camera rectangle: shooter 800 uu east is on screen"), Shooter->IsOnScreen());
	ARRShooter* FarShooter = SpawnRobot<ARRShooter>(*this, TestWorld, Grid->GetCellCenter(OpenMinerCell.X + 13, OpenMinerCell.Y));
	TestTrue(TEXT("camera rectangle: shooter 13 cells east is off screen"), FarShooter && !FarShooter->IsOnScreen());
	if (FarShooter)
	{
		FarShooter->Destroy();
	}

	// View that shows the miner only: in range with sight, it never aims.
	Shooter->SetViewRectangleOverride(ViewAround(MinerFloor, 300.f));
	bool bAimedOffScreen = false;
	bool bSightHeld = true;
	for (int32 Frame = 0; Frame < 60 * 3; ++Frame)
	{
		TestWorld.Tick();
		bAimedOffScreen |= Shooter->IsAiming() || Shooter->GetShotCount() > 0;
		bSightHeld &= Shooter->HasSightOfTarget();
	}
	TestTrue(TEXT("sight held while off screen"), bSightHeld);
	TestFalse(TEXT("no aim, no shot while off screen"), bAimedOffScreen);
	TestEqual(TEXT("holds in the ring"), Shooter->GetState(), ERRShooterState::Hold);

	// Back on screen: aims on the next frame; leaving the screen mid-aim cancels it without a shot.
	Shooter->SetViewRectangleOverride(ViewAround(MinerFloor, 4000.f));
	TestWorld.Tick();
	TestTrue(TEXT("aims as soon as it is on screen"), Shooter->IsAiming());
	TestNotNull(TEXT("aim target is the miner"), Shooter->GetAimTarget());
	for (int32 Frame = 0; Frame < 10; ++Frame)
	{
		TestWorld.Tick();
	}
	Shooter->SetViewRectangleOverride(ViewAround(MinerFloor, 300.f));
	TestWorld.Tick();
	TestFalse(TEXT("aim cancelled off screen"), Shooter->IsAiming());
	TestFalse(TEXT("laser hidden after the cancel"), FShooterAccess::LaserOf(Shooter)->IsVisible());
	for (int32 Frame = 0; Frame < 60; ++Frame)
	{
		TestWorld.Tick();
	}
	TestEqual(TEXT("no shot from a cancelled aim"), Shooter->GetShotCount(), 0);
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FRRShooterRepositionTest, "RogueRigs.Shooter.RepositionsForSight",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FRRShooterRepositionTest::RunTest(const FString& Parameters)
{
	using namespace RRShooterTests;

	FTestWorld TestWorld(TEXT("RRShooterReposition"));
	ARRArenaGrid* Grid = nullptr;
	ARRMiner* Miner = nullptr;
	if (!MakeArena(*this, TestWorld, CoverMinerCell, Grid, Miner))
	{
		return false;
	}
	URRFlowFieldSubsystem* FlowField = TestWorld.Get()->GetSubsystem<URRFlowFieldSubsystem>();
	ARRShooter* Shooter = SpawnRobot<ARRShooter>(*this, TestWorld, Grid->GetCellCenter(CoverShooterCell.X, CoverShooterCell.Y));
	if (!Shooter || !TestNotNull(TEXT("flow field"), FlowField))
	{
		return false;
	}
	Shooter->SetViewRectangleOverride(ViewAround(Miner->GetActorLocation(), 4000.f));
	const FVector MinerLocation = Miner->GetActorLocation();
	TestFalse(TEXT("no sight through the rock at spawn"), Grid->HasLineOfSight(Shooter->GetActorLocation(), MinerLocation));

	bool bRepositioned = false;
	bool bAimedWithoutSight = false;
	double FirstAim = -1.0;
	float MaxRetreat = 0.f;
	float RetreatAt = 0.f;
	for (int32 Frame = 0; Frame < 60 * 10 && Shooter->GetShotCount() == 0; ++Frame)
	{
		const ERRShooterState Previous = Shooter->GetState();
		const float Before = FVector::Dist2D(Shooter->GetActorLocation(), MinerLocation);
		TestWorld.Tick();
		const float Step = static_cast<float>(FVector::Dist2D(Shooter->GetActorLocation(), MinerLocation)) - Before;
		// Only the detour itself (Reposition before and after the step): beyond the hold distance Approach is a plain flow-field walk.
		if (Previous == ERRShooterState::Reposition && Shooter->GetState() == ERRShooterState::Reposition && Step > MaxRetreat)
		{
			MaxRetreat = Step;
			RetreatAt = Before;
		}
		bRepositioned |= Shooter->GetState() == ERRShooterState::Reposition;
		if (Previous != ERRShooterState::Aim && Shooter->IsAiming())
		{
			bAimedWithoutSight |= !Grid->HasLineOfSight(Shooter->GetActorLocation(), Miner->GetActorLocation());
			if (FirstAim < 0.0)
			{
				FirstAim = TestWorld.Get()->GetTimeSeconds();
			}
		}
	}
	const float Distance = FVector::Dist2D(Shooter->GetActorLocation(), Miner->GetActorLocation());
	const FIntPoint EndCell = Grid->GetCellAtWorld(Shooter->GetActorLocation());
	AddInfo(FString::Printf(TEXT("first aim at t=%.3f s from cell (%d, %d), %.0f uu; shots %d; largest detour step away %.2f uu at %.0f uu"), FirstAim, EndCell.X, EndCell.Y, Distance,
		Shooter->GetShotCount(), MaxRetreat, RetreatAt));
	TestTrue(TEXT("entered Reposition (flow-field detour)"), bRepositioned);
	TestTrue(TEXT("never increases its distance to the miner while detouring (0.5 uu tolerance)"), MaxRetreat <= 0.5f);
	TestFalse(TEXT("never aimed without sight"), bAimedWithoutSight);
	TestTrue(TEXT("fired after moving to a firing position"), Shooter->GetShotCount() >= 1);
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FRRShooterHoldsWhenApproachedTest, "RogueRigs.Shooter.HoldsWhenApproached",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FRRShooterHoldsWhenApproachedTest::RunTest(const FString& Parameters)
{
	using namespace RRShooterTests;

	// Open floor, shooter 800 uu east of the miner with sight; the miner walks into it at 300 uu/s and stays in contact.
	FTestWorld TestWorld(TEXT("RRShooterHoldsWhenApproached"));
	ARRArenaGrid* Grid = nullptr;
	ARRMiner* Miner = nullptr;
	if (!MakeArena(*this, TestWorld, OpenMinerCell, Grid, Miner))
	{
		return false;
	}
	const FVector MinerFloor = Grid->GetCellCenter(OpenMinerCell.X, OpenMinerCell.Y);
	ARRShooter* Shooter = SpawnRobot<ARRShooter>(*this, TestWorld, MinerFloor + FVector(800.f, 0.f, 0.f));
	if (!Shooter)
	{
		return false;
	}
	Shooter->SetViewRectangleOverride(ViewAround(MinerFloor, 4000.f));
	for (int32 Frame = 0; Frame < 60; ++Frame)
	{
		TestWorld.Tick();
	}
	float MaxRetreat = 0.f;
	float MinDistance = TNumericLimits<float>::Max();
	bool bRepositioned = false;
	for (int32 Frame = 0; Frame < 60 * 5; ++Frame)
	{
		// The miner walks east until 150 uu from the shooter (capsules almost touching), then stays.
		const FVector ToShooter = Shooter->GetActorLocation() - Miner->GetActorLocation();
		if (ToShooter.Size2D() > 150.f)
		{
			Miner->SetActorLocation(Miner->GetActorLocation() + FVector(ToShooter.GetSafeNormal2D() * 300.f * FrameSeconds), false, nullptr, ETeleportType::TeleportPhysics);
		}
		// The shooter's own move this frame, measured against the miner's new position.
		const FVector MinerLocation = Miner->GetActorLocation();
		const float Before = FVector::Dist2D(Shooter->GetActorLocation(), MinerLocation);
		TestWorld.Tick();
		const float After = FVector::Dist2D(Shooter->GetActorLocation(), MinerLocation);
		MaxRetreat = FMath::Max(MaxRetreat, After - Before);
		MinDistance = FMath::Min(MinDistance, After);
		bRepositioned |= Shooter->GetState() == ERRShooterState::Reposition;
	}
	AddInfo(FString::Printf(TEXT("approached shooter: largest step away %.2f uu, closest %.0f uu, state %d, shots %d"), MaxRetreat, MinDistance,
		static_cast<int32>(Shooter->GetState()), Shooter->GetShotCount()));
	TestTrue(TEXT("never increases its distance to the miner (0.5 uu tolerance)"), MaxRetreat <= 0.5f);
	TestTrue(TEXT("the miner came into contact range"), MinDistance <= 160.f);
	TestFalse(TEXT("never repositions with sight"), bRepositioned);
	TestTrue(TEXT("keeps firing at point blank"), Shooter->GetShotCount() >= 2);
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FRRShooterShotRulesTest, "RogueRigs.Shooter.ShotRules",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FRRShooterShotRulesTest::RunTest(const FString& Parameters)
{
	using namespace RRShooterTests;

	FTestWorld TestWorld(TEXT("RRShooterShotRules"));
	ARRArenaGrid* Grid = nullptr;
	ARRMiner* Miner = nullptr;
	if (!MakeArena(*this, TestWorld, OpenMinerCell, Grid, Miner))
	{
		return false;
	}
	const FVector MinerFloor = Grid->GetCellCenter(OpenMinerCell.X, OpenMinerCell.Y);
	// The shooter stays off screen (no own shot); it is only the owner and the damage source of the hand-fired shots.
	ARRShooter* Shooter = SpawnRobot<ARRShooter>(*this, TestWorld, Grid->GetCellCenter(52, 48));
	ARRChaser* Chaser = SpawnRobot<ARRChaser>(*this, TestWorld, MinerFloor + FVector(600.f, 0.f, 0.f));
	if (!Shooter || !Chaser)
	{
		return false;
	}
	Shooter->SetViewRectangleOverride(FBox2D(FVector2D(-2.f, -2.f), FVector2D(-1.f, -1.f)));
	const float MinerHealth = Health(Miner);
	const float ChaserHealth = Health(Chaser);
	const float ShotHeight = 50.f;
	const FRREnemyStatsRow Row = RRTestStats::EnemyRow(*this, RRTestStats::ShooterRow);

	// 1. Through a robot to the miner: fired west along row 43 from 1000 uu, the chaser in between.
	const FVector Origin = MinerFloor + FVector(1000.f, 0.f, ShotHeight);
	TWeakObjectPtr<ARRProjectile> Shot = ARRProjectile::SpawnProjectile(TestWorld.Get(), ARREnemyProjectile::StaticClass(),
		FTransform(FRotator(0.f, 180.f, 0.f), Origin), Shooter, Shooter, FShooterAccess::DamageSpecOf(Shooter), Row.ProjectileSpeed, 1.f);
	TestTrue(TEXT("shot spawned"), Shot.IsValid());
	for (int32 Frame = 0; Frame < 60 && Shot.IsValid() && !Shot->IsActorBeingDestroyed(); ++Frame)
	{
		TestWorld.Tick();
	}
	TestEqual(TEXT("chaser untouched"), Health(Chaser), ChaserHealth);
	TestEqual(TEXT("miner hit for the CSV Damage"), Health(Miner), MinerHealth - Row.Damage);

	// 2. Into rock (43, 38) from (42, 38): stops, the rock keeps its health.
	const float RockHealth = Grid->GetCellHealth(RockCell);
	const FVector RockOrigin = Grid->GetCellCenter(RockWestFloorCell.X, RockWestFloorCell.Y) + FVector(0.f, 0.f, ShotHeight);
	Shot = ARRProjectile::SpawnProjectile(TestWorld.Get(), ARREnemyProjectile::StaticClass(), FTransform(FRotator::ZeroRotator, RockOrigin),
		Shooter, Shooter, FShooterAccess::DamageSpecOf(Shooter), Row.ProjectileSpeed, 1.f);
	int32 StopFrame = -1;
	for (int32 Frame = 0; Frame < 30; ++Frame)
	{
		TestWorld.Tick();
		if (!Shot.IsValid() || Shot->IsActorBeingDestroyed())
		{
			StopFrame = Frame;
			break;
		}
	}
	TestTrue(TEXT("shot stops on the rock within 10 frames"), StopFrame >= 0 && StopFrame < 10);
	TestEqual(TEXT("rock still standing"), Grid->GetCellType(RockCell), ERRCellType::Rock);
	TestEqual(TEXT("rock health unchanged"), Grid->GetCellHealth(RockCell), RockHealth);

	// 3. Into the barrel (48, 41) from (48, 43): stops, the barrel keeps its shot health.
	const FIntPoint BarrelCell(48, 41);
	if (TestEqual(TEXT("barrel cell"), Grid->GetCellType(BarrelCell), ERRCellType::Barrel))
	{
		const float BarrelShotHealth = Grid->GetCellShotHealth(BarrelCell);
		const FVector BarrelOrigin = Grid->GetCellCenter(48, 43) + FVector(0.f, 0.f, ShotHeight);
		Shot = ARRProjectile::SpawnProjectile(TestWorld.Get(), ARREnemyProjectile::StaticClass(), FTransform(FRotator(0.f, -90.f, 0.f), BarrelOrigin),
			Shooter, Shooter, FShooterAccess::DamageSpecOf(Shooter), Row.ProjectileSpeed, 1.f);
		for (int32 Frame = 0; Frame < 30 && Shot.IsValid() && !Shot->IsActorBeingDestroyed(); ++Frame)
		{
			TestWorld.Tick();
		}
		TestTrue(TEXT("shot stopped at the barrel"), !Shot.IsValid() || Shot->IsActorBeingDestroyed());
		TestEqual(TEXT("barrel still standing"), Grid->GetCellType(BarrelCell), ERRCellType::Barrel);
		TestEqual(TEXT("barrel shot health unchanged"), Grid->GetCellShotHealth(BarrelCell), BarrelShotHealth);
	}
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FRRShooterSpawnerShareTest, "RogueRigs.Shooter.SpawnerShare",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FRRShooterSpawnerShareTest::RunTest(const FString& Parameters)
{
	using namespace RRShooterTests;

	FTestWorld TestWorld(TEXT("RRShooterSpawnerShare"));
	ARREnemySpawner* Spawner = TestWorld.Spawn<ARREnemySpawner>(ARREnemySpawner::StaticClass(), FVector::ZeroVector);
	if (!TestNotNull(TEXT("spawner spawned"), Spawner))
	{
		return false;
	}
	Spawner->SetSpawningEnabled(false);

	// Default of the placed spawner (set on BP_EnemySpawner): chaser 70, kamikaze 15, shooter 15.
	FRRWeightedEnemyClass ChaserEntry;
	ChaserEntry.EnemyClass = ARRChaser::StaticClass();
	ChaserEntry.Weight = 70.f;
	FRRWeightedEnemyClass KamikazeEntry;
	KamikazeEntry.EnemyClass = ARRKamikaze::StaticClass();
	KamikazeEntry.Weight = 15.f;
	FRRWeightedEnemyClass ShooterEntry;
	ShooterEntry.EnemyClass = ARRShooter::StaticClass();
	ShooterEntry.Weight = 15.f;
	FSpawnerAccess::WeightsOf(Spawner) = { ChaserEntry, KamikazeEntry, ShooterEntry };

	FRandomStream Stream(20261004);
	constexpr int32 Picks = 2000;
	int32 Counts[3] = { 0, 0, 0 };
	for (int32 Index = 0; Index < Picks; ++Index)
	{
		const TSubclassOf<ARREnemy> Picked = Spawner->PickEnemyClass(Stream);
		Counts[0] += Picked == ARRChaser::StaticClass() ? 1 : 0;
		Counts[1] += Picked == ARRKamikaze::StaticClass() ? 1 : 0;
		Counts[2] += Picked == ARRShooter::StaticClass() ? 1 : 0;
	}
	AddInfo(FString::Printf(TEXT("%d chasers, %d kamikazes, %d shooters over %d seeded picks"), Counts[0], Counts[1], Counts[2], Picks));
	TestEqual(TEXT("every pick is one of the three classes"), Counts[0] + Counts[1] + Counts[2], Picks);
	TestTrue(TEXT("66 to 74 % chasers"), Counts[0] >= 1320 && Counts[0] <= 1480);
	TestTrue(TEXT("12 to 18 % kamikazes"), Counts[1] >= 240 && Counts[1] <= 360);
	TestTrue(TEXT("12 to 18 % shooters"), Counts[2] >= 240 && Counts[2] <= 360);

	TArray<TSubclassOf<ARREnemy>> Classes;
	Spawner->GetSpawnableClasses(Classes);
	TestTrue(TEXT("shooter listed as spawnable"), Classes.Contains(ARRShooter::StaticClass()));
	return true;
}

namespace RRShooterTests
{
	/** ARRShooter elite lob values (protected). */
	struct FEliteShotAccess : public ARRShooter
	{
		static float LobSpeedOf(const ARRShooter* Shooter) { return Shooter->*(&FEliteShotAccess::GroundShotLobSpeed); }
		static float LobGravityOf(const ARRShooter* Shooter) { return Shooter->*(&FEliteShotAccess::GroundShotLobGravity); }
		static float MinApexOf(const ARRShooter* Shooter) { return Shooter->*(&FEliteShotAccess::GroundShotMinApexHeight); }
	};

	/** Result of following one elite ground shot from its commit to its impact. */
	struct FGroundShotTrace
	{
		bool bFound = false;
		bool bTelegraphShownAtShot = false;
		bool bLaunchedAtShot = false;
		bool bProgressMonotonic = true;
		float Radius = 0.f;
		float LaunchDelay = 0.f;
		float MaxHeight = 0.f;
		float ArmPitchAtShot = 0.f;
		float ProgressBeforeImpact = 0.f;
		FRRLobArc Arc;
		FVector Center = FVector::ZeroVector;
		FVector LaunchOrigin = FVector::ZeroVector;
		double ShotTime = -1.0;
		double LaunchTime = -1.0;
		double ZoneShownTime = -1.0;
		double ImpactTime = -1.0;
		float HealthBefore = 0.f;
		float HealthAfter = 0.f;
	};

	/** Ticks until the shooter's next ground shot (at most MaxFrames), runs OnShot once it exists, then ticks until its impact. */
	FGroundShotTrace FollowGroundShot(FTestWorld& TestWorld, ARRShooter* Shooter, ARRMiner* Miner, int32 MaxFrames, TFunctionRef<void()> OnShot)
	{
		FGroundShotTrace Trace;
		const int32 ShotsBefore = Shooter->GetShotCount();
		for (int32 Frame = 0; Frame < MaxFrames && Shooter->GetShotCount() == ShotsBefore; ++Frame)
		{
			TestWorld.Tick();
		}
		TWeakObjectPtr<ARREliteShell> Shell = Shooter->GetLastGroundShot();
		if (!Shell.IsValid() || Shooter->GetShotCount() == ShotsBefore)
		{
			return Trace;
		}
		Trace.bFound = true;
		Trace.Radius = Shell->GetZoneRadius();
		Trace.LaunchDelay = Shell->GetLaunchDelay();
		Trace.Center = Shell->GetZoneCenter();
		Trace.ShotTime = Shell->GetShotTime();
		Trace.ArmPitchAtShot = Shooter->GetArmPitchDegrees();
		Trace.bTelegraphShownAtShot = Shell->GetGroundTelegraph()->IsShown();
		Trace.bLaunchedAtShot = Shell->IsLaunched();
		Trace.LaunchTime = Trace.bLaunchedAtShot ? Trace.ShotTime : -1.0;
		Trace.ZoneShownTime = Trace.bTelegraphShownAtShot ? Trace.ShotTime : -1.0;
		OnShot();
		Trace.HealthBefore = Health(Miner);
		float LastProgress = -1.f;
		for (int32 Frame = 0; Frame < 60 * 4 && Shell.IsValid() && !Shell->IsActorBeingDestroyed(); ++Frame)
		{
			const float Progress = Shell->GetGroundTelegraph()->GetProgress();
			Trace.bProgressMonotonic &= Progress >= LastProgress;
			LastProgress = Progress;
			Trace.ProgressBeforeImpact = Progress;
			Trace.MaxHeight = Shell->GetMaxShellHeight();
			Trace.Arc = Shell->GetArc();
			Trace.LaunchOrigin = Shell->GetLaunchOrigin();
			TestWorld.Tick();
			const double Now = TestWorld.Get()->GetTimeSeconds();
			if (Shell.IsValid() && !Shell->IsActorBeingDestroyed())
			{
				if (Trace.LaunchTime < 0.0 && Shell->IsLaunched())
				{
					Trace.LaunchTime = Now;
				}
				if (Trace.ZoneShownTime < 0.0 && Shell->GetGroundTelegraph()->IsShown())
				{
					Trace.ZoneShownTime = Now;
				}
			}
			Trace.ImpactTime = Now;
		}
		Trace.HealthAfter = Health(Miner);
		return Trace;
	}

	/** Elite shooter (scale 1.75) at Offset (uu, +X) from the miner's floor point, range widened to Range, view over both. */
	ARRShooter* SpawnEliteShooter(FAutomationTestBase& Test, FTestWorld& TestWorld, const FVector& MinerFloor, float Offset, float Range)
	{
		ARRShooter* Shooter = SpawnRobot<ARRShooter>(Test, TestWorld, MinerFloor + FVector(Offset, 0.f, 0.f));
		if (Shooter)
		{
			Shooter->MakeElite(6000.f, 1.75f, 1.f, 1.f);
			FEnemyAccess::StatsOf(Shooter).AttackRange = Range;
			Shooter->SetViewRectangleOverride(ViewAround(MinerFloor, 4000.f));
		}
		return Shooter;
	}
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FRRShooterLobArcTest, "RogueRigs.Shooter.EliteLobArc",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FRRShooterLobArcTest::RunTest(const FString& Parameters)
{
	using namespace RRShooterTests;

	// task-565: the lob arc alone. Constant horizontal speed, apex >= the minimum, lands on the floor point at the flight time.
	const ARRShooter* Defaults = GetDefault<ARRShooter>();
	const float Speed = FEliteShotAccess::LobSpeedOf(Defaults);
	const float Gravity = FEliteShotAccess::LobGravityOf(Defaults);
	const float MinApex = FEliteShotAccess::MinApexOf(Defaults);
	TestEqual(TEXT("minimum apex 200 uu (Q2)"), MinApex, 200.f);
	const FVector Origin(0.f, 0.f, 190.f);
	float NearPitch = 0.f;
	for (const float Distance : {50.f, 250.f, 500.f, 800.f, 960.f, 1400.f})
	{
		const FVector Center(Distance, 0.f, 0.f);
		const FRRLobArc Arc = ARREliteShell::ComputeLobArc(Origin, Center, Speed, Gravity, MinApex);
		const double LandZ = Origin.Z + Arc.VerticalSpeed * Arc.FlightTime - 0.5 * Arc.Gravity * Arc.FlightTime * Arc.FlightTime;
		const double ApexAbove = static_cast<double>(Arc.VerticalSpeed) * Arc.VerticalSpeed / (2.0 * Arc.Gravity);
		AddInfo(FString::Printf(TEXT("d=%.0f: flight %.3f s, speed %.1f, apex %.0f, gravity %.0f, pitch %.1f deg"), Distance, Arc.FlightTime,
			Arc.HorizontalSpeed, Arc.ApexHeight, Arc.Gravity, Arc.LaunchPitchDegrees));
		TestTrue(FString::Printf(TEXT("d=%.0f: same horizontal speed"), Distance), FMath::IsNearlyEqual(Arc.HorizontalSpeed, Speed, 0.5f));
		TestTrue(FString::Printf(TEXT("d=%.0f: flight = d / speed"), Distance), FMath::IsNearlyEqual(Arc.FlightTime, Distance / Speed, 1e-3f));
		TestTrue(FString::Printf(TEXT("d=%.0f: apex >= minimum"), Distance), Arc.ApexHeight >= MinApex - 1e-3f && ApexAbove >= MinApex - 0.5);
		TestTrue(FString::Printf(TEXT("d=%.0f: apex consistent"), Distance), FMath::IsNearlyEqual(ApexAbove, static_cast<double>(Arc.ApexHeight), 0.5));
		TestTrue(FString::Printf(TEXT("d=%.0f: lands on the floor point"), Distance), FMath::IsNearlyEqual(LandZ, 0.0, 0.5));
		TestTrue(FString::Printf(TEXT("d=%.0f: launch angle up"), Distance), Arc.LaunchPitchDegrees > 0.f && Arc.LaunchPitchDegrees < 90.f);
		NearPitch = Distance == 250.f ? Arc.LaunchPitchDegrees : NearPitch;
	}
	// Mid range under the reference gravity peaks well above the minimum (the earlier 600 uu lob at 1.5 s).
	const FRRLobArc Mid = ARREliteShell::ComputeLobArc(FVector::ZeroVector, FVector(800.f, 0.f, 0.f), Speed, Gravity, MinApex);
	TestTrue(TEXT("800 uu between equal heights: apex about 600"), FMath::IsNearlyEqual(Mid.ApexHeight, 600.f, 5.f));
	// Same flight, higher arc: steeper launch.
	const FRRLobArc Low = ARREliteShell::ComputeLobArcForTime(Origin, FVector(500.f, 0.f, 0.f), 1.f, Gravity, 200.f);
	const FRRLobArc High = ARREliteShell::ComputeLobArcForTime(Origin, FVector(500.f, 0.f, 0.f), 1.f, Gravity, 600.f);
	TestTrue(TEXT("higher arc, higher launch angle"), High.LaunchPitchDegrees > Low.LaunchPitchDegrees);
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FRRShooterEliteGroundShotTest, "RogueRigs.Shooter.EliteGroundShot",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FRRShooterEliteGroundShotTest::RunTest(const FString& Parameters)
{
	using namespace RRShooterTests;

	// task-556 rules (zone 250 uu, fill 1.5 s, every 2.5 s, miner only) with the task-565 always-lob timing.
	const FRREnemyStatsRow Row = RRTestStats::EnemyRow(*this, RRTestStats::ShooterRow);
	const double FrameTolerance = FrameSeconds + 1e-3;
	const float FullProgress = 1.f - FrameSeconds / 1.5f - 1e-3f;
	{
		FTestWorld TestWorld(TEXT("RRShooterEliteMid"));
		ARRArenaGrid* Grid = nullptr;
		ARRMiner* Miner = nullptr;
		if (!MakeArena(*this, TestWorld, OpenMinerCell, Grid, Miner))
		{
			return false;
		}
		const FVector MinerFloor = Grid->GetCellCenter(OpenMinerCell.X, OpenMinerCell.Y);
		ARRShooter* Shooter = SpawnEliteShooter(*this, TestWorld, MinerFloor, 800.f, 960.f);
		// A regular shooter kept off screen (never fires) standing inside the zone: the impact must spare it.
		ARRShooter* Bystander = SpawnRobot<ARRShooter>(*this, TestWorld, MinerFloor + FVector(-150.f, 0.f, 0.f));
		if (!Shooter || !Bystander)
		{
			return false;
		}
		Bystander->SetViewRectangleOverride(FBox2D(FVector2D(-2.f, -2.f), FVector2D(-1.f, -1.f)));
		const float BystanderHealth = Health(Bystander);

		// Terrain around the zone, to compare after the impacts.
		TArray<TPair<FIntPoint, float>> Cells;
		for (int32 X = OpenMinerCell.X - 3; X <= OpenMinerCell.X + 5; ++X)
		{
			for (int32 Y = OpenMinerCell.Y - 3; Y <= OpenMinerCell.Y + 3; ++Y)
			{
				Cells.Emplace(FIntPoint(X, Y), static_cast<float>(static_cast<int32>(Grid->GetCellType(FIntPoint(X, Y)))) * 100000.f + Grid->GetCellHealth(FIntPoint(X, Y)));
			}
		}

		const FVector MinerAtShot = Miner->GetActorLocation();
		const FGroundShotTrace First = FollowGroundShot(TestWorld, Shooter, Miner, 30, [] {});
		AddInfo(FString::Printf(TEXT("shot with sight: t=%.3f, launch %.3f, impact %.3f, flight %.3f, apex %.0f (seen %.0f), pitch %.1f, miner %.0f -> %.0f"),
			First.ShotTime, First.LaunchTime, First.ImpactTime, First.Arc.FlightTime, First.Arc.ApexHeight, First.MaxHeight, First.ArmPitchAtShot,
			First.HealthBefore, First.HealthAfter));
		if (!TestTrue(TEXT("first ground shot at once"), First.bFound))
		{
			return false;
		}
		TestTrue(TEXT("lobbed with sight: apex >= 200"), First.MaxHeight >= 198.f);
		TestTrue(TEXT("short flight: the shell leaves late"), First.LaunchDelay > 0.f && !First.bLaunchedAtShot);
		TestTrue(TEXT("shell leaves at 1.5 s - flight (one frame)"), FMath::Abs(First.LaunchTime - First.ShotTime - (1.5 - First.Arc.FlightTime)) <= FrameTolerance);
		TestTrue(TEXT("arm raised to the launch angle at the shot"), First.ArmPitchAtShot > 10.f);
		TestEqual(TEXT("zone radius 250"), First.Radius, 250.f);
		TestTrue(TEXT("zone at the miner's position at the shot"), FVector::Dist2D(First.Center, MinerAtShot) < 1.f);
		TestTrue(TEXT("danger zone shown at the shot"), First.bTelegraphShownAtShot);
		TestTrue(TEXT("progress circle grows"), First.bProgressMonotonic);
		TestTrue(TEXT("circle full at the impact"), First.ProgressBeforeImpact >= FullProgress);
		TestTrue(TEXT("impact 1.5 s after the shot (one frame)"), FMath::Abs(First.ImpactTime - First.ShotTime - 1.5) <= FrameTolerance);
		TestEqual(TEXT("miner inside: hurt for the CSV Damage"), First.HealthAfter, First.HealthBefore - Row.Damage);
		TestEqual(TEXT("no laser shot from the elite"), CountEnemyShots(TestWorld.Get()), 0);

		// Second shot 2.5 s after the first; the miner leaves the zone right away: no damage.
		const FGroundShotTrace Second = FollowGroundShot(TestWorld, Shooter, Miner, 60 * 3, [Miner]
		{
			Miner->SetActorLocation(Miner->GetActorLocation() + FVector(400.f, 0.f, 0.f), false, nullptr, ETeleportType::TeleportPhysics);
		});
		AddInfo(FString::Printf(TEXT("second shot: t=%.3f, impact %.3f, miner %.0f -> %.0f"), Second.ShotTime, Second.ImpactTime, Second.HealthBefore, Second.HealthAfter));
		TestTrue(TEXT("second shot 2.5 s after the first (one frame)"), Second.bFound && FMath::Abs(Second.ShotTime - First.ShotTime - 2.5) <= FrameTolerance);
		TestEqual(TEXT("miner out of the zone: unhurt"), Second.HealthAfter, Second.HealthBefore);
		TestEqual(TEXT("robot in the zone unhurt"), Health(Bystander), BystanderHealth);
		for (int32 Frame = 0; Frame < 30; ++Frame)
		{
			TestWorld.Tick();
		}
		TestEqual(TEXT("arm back down after the fire clip"), Shooter->GetArmPitchDegrees(), 0.f);
		bool bTerrainSame = true;
		for (const TPair<FIntPoint, float>& Cell : Cells)
		{
			bTerrainSame &= FMath::IsNearlyEqual(static_cast<float>(static_cast<int32>(Grid->GetCellType(Cell.Key))) * 100000.f + Grid->GetCellHealth(Cell.Key), Cell.Value);
		}
		TestTrue(TEXT("terrain around the zones unchanged"), bTerrainSame);
	}

	// Near, mid and far: same horizontal speed, impact = circle full, minimum apex; far flights leave before the circle.
	TArray<FGroundShotTrace> Shots;
	for (const float Offset : {300.f, 700.f, 1300.f})
	{
		FTestWorld TestWorld(TEXT("RRShooterEliteRange"));
		ARRArenaGrid* Grid = nullptr;
		ARRMiner* Miner = nullptr;
		if (!MakeArena(*this, TestWorld, OpenMinerCell, Grid, Miner))
		{
			return false;
		}
		const FVector MinerFloor = Grid->GetCellCenter(OpenMinerCell.X, OpenMinerCell.Y);
		ARRShooter* Shooter = SpawnEliteShooter(*this, TestWorld, MinerFloor, Offset, 1500.f);
		if (!Shooter)
		{
			return false;
		}
		const FGroundShotTrace Shot = FollowGroundShot(TestWorld, Shooter, Miner, 30, [] {});
		const float Speed = Shot.Arc.FlightTime > 0.f ? static_cast<float>(FVector::Dist2D(Shot.LaunchOrigin, Shot.Center) / Shot.Arc.FlightTime) : 0.f;
		AddInfo(FString::Printf(TEXT("offset %.0f: flight %.3f s, speed %.1f, apex %.0f (seen %.0f), pitch %.1f, shot %.3f, zone %.3f, launch %.3f, impact %.3f"),
			Offset, Shot.Arc.FlightTime, Speed, Shot.Arc.ApexHeight, Shot.MaxHeight, Shot.ArmPitchAtShot, Shot.ShotTime, Shot.ZoneShownTime, Shot.LaunchTime, Shot.ImpactTime));
		if (!TestTrue(FString::Printf(TEXT("offset %.0f: shot fired"), Offset), Shot.bFound))
		{
			return false;
		}
		TestTrue(FString::Printf(TEXT("offset %.0f: horizontal speed 533"), Offset), FMath::IsNearlyEqual(Speed, 533.f, 1.f));
		TestTrue(FString::Printf(TEXT("offset %.0f: apex >= 200 above the launch point"), Offset), Shot.MaxHeight >= 198.f && Shot.Arc.ApexHeight >= 200.f - 1e-3f);
		TestTrue(FString::Printf(TEXT("offset %.0f: impact = launch + flight (one frame)"), Offset), FMath::Abs(Shot.ImpactTime - Shot.LaunchTime - Shot.Arc.FlightTime) <= FrameTolerance);
		TestTrue(FString::Printf(TEXT("offset %.0f: impact = circle full (one frame)"), Offset), FMath::Abs(Shot.ImpactTime - Shot.ZoneShownTime - 1.5) <= FrameTolerance);
		TestTrue(FString::Printf(TEXT("offset %.0f: circle full at the impact"), Offset), Shot.ProgressBeforeImpact >= FullProgress);
		TestTrue(FString::Printf(TEXT("offset %.0f: arm pitch = launch angle"), Offset), FMath::IsNearlyEqual(Shot.ArmPitchAtShot, Shot.Arc.LaunchPitchDegrees, 0.5f));
		const bool bLong = Shot.Arc.FlightTime > 1.5f;
		TestEqual(FString::Printf(TEXT("offset %.0f: leaves before the circle iff the flight is over 1.5 s"), Offset), Shot.bLaunchedAtShot && !Shot.bTelegraphShownAtShot, bLong);
		TestEqual(FString::Printf(TEXT("offset %.0f: miner inside: hurt"), Offset), Shot.HealthAfter, Shot.HealthBefore - Row.Damage);
		Shots.Add(Shot);
	}
	if (Shots.Num() == 3)
	{
		TestTrue(TEXT("far flight over 1.5 s"), Shots[2].Arc.FlightTime > 1.5f);
		TestTrue(TEXT("near flight under 1.5 s"), Shots[0].Arc.FlightTime < 1.5f);
		TestTrue(TEXT("far shot leaves earlier before its impact than the near one"),
			Shots[2].ImpactTime - Shots[2].LaunchTime > Shots[0].ImpactTime - Shots[0].LaunchTime);
	}

	{
		// Behind the rock mass: no sight, the shell is lobbed over it to the same zone with the same timing.
		FTestWorld TestWorld(TEXT("RRShooterEliteLob"));
		ARRArenaGrid* Grid = nullptr;
		ARRMiner* Miner = nullptr;
		if (!MakeArena(*this, TestWorld, CoverMinerCell, Grid, Miner))
		{
			return false;
		}
		ARRShooter* Shooter = SpawnRobot<ARRShooter>(*this, TestWorld, Grid->GetCellCenter(CoverShooterCell.X, CoverShooterCell.Y));
		if (!Shooter)
		{
			return false;
		}
		Shooter->MakeElite(6000.f, 1.75f, 1.f, 1.f);
		// The cover cells are 1000 uu apart: the range is widened so the first step is a shot from behind the rock.
		FEnemyAccess::StatsOf(Shooter).AttackRange = 1200.f;
		Shooter->SetViewRectangleOverride(ViewAround(Miner->GetActorLocation(), 4000.f));
		TestFalse(TEXT("no sight through the rock"), Grid->HasLineOfSight(Shooter->GetActorLocation(), Miner->GetActorLocation()));
		const FGroundShotTrace Lob = FollowGroundShot(TestWorld, Shooter, Miner, 30, [] {});
		AddInfo(FString::Printf(TEXT("lob over rock: t=%.3f, zone %.3f, impact %.3f, apex %.0f uu, miner %.0f -> %.0f"), Lob.ShotTime, Lob.ZoneShownTime, Lob.ImpactTime,
			Lob.MaxHeight, Lob.HealthBefore, Lob.HealthAfter));
		if (!TestTrue(TEXT("lobbed shot fired without sight"), Lob.bFound))
		{
			return false;
		}
		TestTrue(TEXT("arc above the rock (over 500 uu)"), Lob.MaxHeight > 500.f);
		TestTrue(TEXT("impact = circle full (one frame)"), FMath::Abs(Lob.ImpactTime - Lob.ZoneShownTime - 1.5) <= FrameTolerance);
		TestEqual(TEXT("miner inside: hurt"), Lob.HealthAfter, Lob.HealthBefore - Row.Damage);
	}
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FRRShooterEliteAimArcTest, "RogueRigs.Shooter.EliteAimArc",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FRRShooterEliteAimArcTest::RunTest(const FString& Parameters)
{
	using namespace RRShooterTests;

	// task-566: a dotted arc from the cannon to the zone centre, shown with the zone, marching, gone at the impact or with the robot.
	for (const float Offset : {300.f, 1300.f})
	{
		FTestWorld TestWorld(TEXT("RRShooterEliteAimArc"));
		ARRArenaGrid* Grid = nullptr;
		ARRMiner* Miner = nullptr;
		if (!MakeArena(*this, TestWorld, OpenMinerCell, Grid, Miner))
		{
			return false;
		}
		const FVector MinerFloor = Grid->GetCellCenter(OpenMinerCell.X, OpenMinerCell.Y);
		ARRShooter* Shooter = SpawnEliteShooter(*this, TestWorld, MinerFloor, Offset, 1500.f);
		if (!Shooter)
		{
			return false;
		}
		TWeakObjectPtr<ARREliteShell> Shell;
		for (int32 Frame = 0; Frame < 30 && !Shell.IsValid(); ++Frame)
		{
			TestWorld.Tick();
			Shell = Shooter->GetLastGroundShot();
		}
		if (!TestTrue(FString::Printf(TEXT("offset %.0f: shot fired"), Offset), Shell.IsValid()))
		{
			return false;
		}
		bool bVisibleMatchesZone = true;
		bool bEndsAtCentre = true;
		bool bStartsAtCannon = true;
		bool bArched = true;
		bool bMarches = false;
		bool bSeen = false;
		FVector PreviousFirst = FVector::ZeroVector;
		int32 Frames = 0;
		while (Shell.IsValid() && !Shell->IsActorBeingDestroyed() && Frames++ < 60 * 4)
		{
			const bool bZone = Shell->GetGroundTelegraph()->IsShown();
			bVisibleMatchesZone &= Shell->IsAimArcVisible() == bZone;
			if (bZone && Shell->GetAimArcDotCount() >= 3)
			{
				const int32 Count = Shell->GetAimArcDotCount();
				const FVector First = Shell->GetAimArcDotLocation(0);
				bEndsAtCentre &= FVector::Dist(Shell->GetAimArcDotLocation(Count - 1), Shell->GetZoneCenter()) < 1.f;
				bStartsAtCannon &= FVector::Dist(First, Shell->GetLaunchOrigin()) < 100.f;
				// Not a straight line: the middle dot stands above the chord between the launch point and the centre.
				const FVector Mid = Shell->GetAimArcDotLocation(Count / 2);
				const float Alpha = static_cast<float>(FVector::Dist2D(Shell->GetLaunchOrigin(), Mid) / FMath::Max(FVector::Dist2D(Shell->GetLaunchOrigin(), Shell->GetZoneCenter()), 1.0));
				const float ChordZ = FMath::Lerp(Shell->GetLaunchOrigin().Z, Shell->GetZoneCenter().Z, Alpha);
				bArched &= Mid.Z > ChordZ + 50.f;
				bMarches |= bSeen && !First.Equals(PreviousFirst, 0.5f);
				PreviousFirst = First;
				bSeen = true;
			}
			TestWorld.Tick();
		}
		TestTrue(FString::Printf(TEXT("offset %.0f: arc seen"), Offset), bSeen);
		TestTrue(FString::Printf(TEXT("offset %.0f: arc shown exactly with the zone"), Offset), bVisibleMatchesZone);
		TestTrue(FString::Printf(TEXT("offset %.0f: arc ends on the zone centre"), Offset), bEndsAtCentre);
		TestTrue(FString::Printf(TEXT("offset %.0f: arc starts at the cannon"), Offset), bStartsAtCannon);
		TestTrue(FString::Printf(TEXT("offset %.0f: arc, not a straight line"), Offset), bArched);
		TestTrue(FString::Printf(TEXT("offset %.0f: dots march"), Offset), bMarches);
		TestTrue(FString::Printf(TEXT("offset %.0f: arc gone at the impact"), Offset), !Shell.IsValid() || Shell->IsActorBeingDestroyed());
		TestEqual(FString::Printf(TEXT("offset %.0f: no laser beam shot"), Offset), CountEnemyShots(TestWorld.Get()), 0);
	}

	{
		// The robot goes: its shell, zone and arc go with it.
		FTestWorld TestWorld(TEXT("RRShooterEliteAimArcDeath"));
		ARRArenaGrid* Grid = nullptr;
		ARRMiner* Miner = nullptr;
		if (!MakeArena(*this, TestWorld, OpenMinerCell, Grid, Miner))
		{
			return false;
		}
		const FVector MinerFloor = Grid->GetCellCenter(OpenMinerCell.X, OpenMinerCell.Y);
		ARRShooter* Shooter = SpawnEliteShooter(*this, TestWorld, MinerFloor, 700.f, 1500.f);
		if (!Shooter)
		{
			return false;
		}
		TWeakObjectPtr<ARREliteShell> Shell;
		for (int32 Frame = 0; Frame < 30 && !Shell.IsValid(); ++Frame)
		{
			TestWorld.Tick();
			Shell = Shooter->GetLastGroundShot();
		}
		if (!TestTrue(TEXT("death case: shot fired"), Shell.IsValid()))
		{
			return false;
		}
		TestWorld.Tick();
		TestTrue(TEXT("death case: arc shown"), Shell.IsValid() && Shell->IsAimArcVisible());
		Shooter->Destroy();
		TestWorld.Tick();
		TestTrue(TEXT("arc gone with the robot"), !Shell.IsValid() || Shell->IsActorBeingDestroyed());
	}
	return true;
}

#endif // WITH_DEV_AUTOMATION_TESTS
