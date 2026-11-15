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

	/** Spawns a native robot of class T with its feet on the floor at FloorLocation (XP drop: ARRTestPickupXP). */
	template <typename T>
	T* SpawnRobot(FAutomationTestBase& Test, const FTestWorld& TestWorld, const FVector& FloorLocation)
	{
		const float HalfHeight = GetDefault<T>()->GetCapsuleComponent()->GetScaledCapsuleHalfHeight();
		const FTransform SpawnTransform(FloorLocation + FVector(0.f, 0.f, HalfHeight + 2.f));
		T* Robot = TestWorld.Get()->SpawnActorDeferred<T>(T::StaticClass(), SpawnTransform, nullptr, nullptr,
			ESpawnActorCollisionHandlingMethod::AlwaysSpawn);
		if (Test.TestNotNull(TEXT("robot spawned"), Robot))
		{
			FEnemyAccess::XPPickupClassOf(Robot) = ARRTestPickupXP::StaticClass();
			Robot->FinishSpawning(SpawnTransform);
		}
		return Robot;
	}

	/** Health of Actor (health set on its ASC). */
	float Health(const IAbilitySystemInterface* Actor)
	{
		return Actor->GetAbilitySystemComponent()->GetNumericAttribute(URRHealthAttributeSet::GetHealthAttribute());
	}

	/** Stops every weapon of Miner (robots must not die). */
	void StopWeapons(const ARRMiner* Miner)
	{
		for (ARRWeapon* Weapon : Miner->GetWeapons())
		{
			if (IsValid(Weapon) && Weapon->GetAutoFireComponent())
			{
				Weapon->GetAutoFireComponent()->StopFiring();
			}
		}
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
	/** Result of following one elite ground shot from its spawn to its impact. */
	struct FGroundShotTrace
	{
		bool bFound = false;
		bool bLobbed = false;
		bool bTelegraphShown = false;
		bool bProgressMonotonic = true;
		float Radius = 0.f;
		float LaunchDelay = 0.f;
		float MaxHeight = 0.f;
		FVector Center = FVector::ZeroVector;
		double ShotTime = -1.0;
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
		Trace.bLobbed = Shell->IsLobbed();
		Trace.Radius = Shell->GetZoneRadius();
		Trace.LaunchDelay = Shell->GetLaunchDelay();
		Trace.Center = Shell->GetZoneCenter();
		Trace.ShotTime = Shell->GetShotTime();
		Trace.bTelegraphShown = Shell->GetGroundTelegraph()->IsShown();
		OnShot();
		Trace.HealthBefore = Health(Miner);
		float LastProgress = -1.f;
		for (int32 Frame = 0; Frame < 60 * 3 && Shell.IsValid() && !Shell->IsActorBeingDestroyed(); ++Frame)
		{
			const float Progress = Shell->GetGroundTelegraph()->GetProgress();
			Trace.bProgressMonotonic &= Progress >= LastProgress;
			LastProgress = Progress;
			Trace.MaxHeight = Shell->GetMaxShellHeight();
			TestWorld.Tick();
			Trace.ImpactTime = TestWorld.Get()->GetTimeSeconds();
		}
		Trace.HealthAfter = Health(Miner);
		return Trace;
	}
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FRRShooterEliteGroundShotTest, "RogueRigs.Shooter.EliteGroundShot",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FRRShooterEliteGroundShotTest::RunTest(const FString& Parameters)
{
	using namespace RRShooterTests;

	// task-556: the elite shooter's ground shots (zone 250 uu, impact 1.5 s, every 2.5 s, straight with sight, lobbed without).
	const FRREnemyStatsRow Row = RRTestStats::EnemyRow(*this, RRTestStats::ShooterRow);
	{
		FTestWorld TestWorld(TEXT("RRShooterEliteStraight"));
		ARRArenaGrid* Grid = nullptr;
		ARRMiner* Miner = nullptr;
		if (!MakeArena(*this, TestWorld, OpenMinerCell, Grid, Miner))
		{
			return false;
		}
		const FVector MinerFloor = Grid->GetCellCenter(OpenMinerCell.X, OpenMinerCell.Y);
		ARRShooter* Shooter = SpawnRobot<ARRShooter>(*this, TestWorld, MinerFloor + FVector(800.f, 0.f, 0.f));
		// A regular shooter kept off screen (never fires) standing inside the zone: the impact must spare it.
		ARRShooter* Bystander = SpawnRobot<ARRShooter>(*this, TestWorld, MinerFloor + FVector(-150.f, 0.f, 0.f));
		if (!Shooter || !Bystander)
		{
			return false;
		}
		Bystander->SetViewRectangleOverride(FBox2D(FVector2D(-2.f, -2.f), FVector2D(-1.f, -1.f)));
		Shooter->MakeElite(6000.f, 1.5f, 1.f, 1.f);
		Shooter->SetViewRectangleOverride(ViewAround(MinerFloor, 4000.f));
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
		AddInfo(FString::Printf(TEXT("straight shot: t=%.3f, impact %.3f, launch delay %.3f, radius %.0f, miner %.0f -> %.0f"), First.ShotTime, First.ImpactTime,
			First.LaunchDelay, First.Radius, First.HealthBefore, First.HealthAfter));
		if (!TestTrue(TEXT("first ground shot at once"), First.bFound))
		{
			return false;
		}
		TestFalse(TEXT("straight with sight"), First.bLobbed);
		TestTrue(TEXT("straight shell leaves late (fast flight)"), First.LaunchDelay > 0.5f);
		TestEqual(TEXT("zone radius 250"), First.Radius, 250.f);
		TestTrue(TEXT("zone at the miner's position at the shot"), FVector::Dist2D(First.Center, MinerAtShot) < 1.f);
		TestTrue(TEXT("danger zone shown at the shot"), First.bTelegraphShown);
		TestTrue(TEXT("progress circle grows"), First.bProgressMonotonic);
		TestTrue(TEXT("impact 1.5 s after the shot (one frame)"), FMath::Abs(First.ImpactTime - First.ShotTime - 1.5) <= FrameSeconds + 1e-3);
		TestEqual(TEXT("miner inside: hurt for the CSV Damage"), First.HealthAfter, First.HealthBefore - Row.Damage);
		TestEqual(TEXT("no laser shot from the elite"), CountEnemyShots(TestWorld.Get()), 0);

		// Second shot 2.5 s after the first; the miner leaves the zone right away: no damage.
		const FGroundShotTrace Second = FollowGroundShot(TestWorld, Shooter, Miner, 60 * 3, [Miner]
		{
			Miner->SetActorLocation(Miner->GetActorLocation() + FVector(400.f, 0.f, 0.f), false, nullptr, ETeleportType::TeleportPhysics);
		});
		AddInfo(FString::Printf(TEXT("second shot: t=%.3f, impact %.3f, miner %.0f -> %.0f"), Second.ShotTime, Second.ImpactTime, Second.HealthBefore, Second.HealthAfter));
		TestTrue(TEXT("second shot 2.5 s after the first (one frame)"), Second.bFound && FMath::Abs(Second.ShotTime - First.ShotTime - 2.5) <= FrameSeconds + 1e-3);
		TestEqual(TEXT("miner out of the zone: unhurt"), Second.HealthAfter, Second.HealthBefore);
		TestEqual(TEXT("robot in the zone unhurt"), Health(Bystander), BystanderHealth);
		bool bTerrainSame = true;
		for (const TPair<FIntPoint, float>& Cell : Cells)
		{
			bTerrainSame &= FMath::IsNearlyEqual(static_cast<float>(static_cast<int32>(Grid->GetCellType(Cell.Key))) * 100000.f + Grid->GetCellHealth(Cell.Key), Cell.Value);
		}
		TestTrue(TEXT("terrain around the zones unchanged"), bTerrainSame);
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
		Shooter->MakeElite(6000.f, 1.5f, 1.f, 1.f);
		// The cover cells are 1000 uu apart: the range is widened so the first step is a shot from behind the rock.
		FEnemyAccess::StatsOf(Shooter).AttackRange = 1200.f;
		Shooter->SetViewRectangleOverride(ViewAround(Miner->GetActorLocation(), 4000.f));
		TestFalse(TEXT("no sight through the rock"), Grid->HasLineOfSight(Shooter->GetActorLocation(), Miner->GetActorLocation()));
		const FGroundShotTrace Lob = FollowGroundShot(TestWorld, Shooter, Miner, 30, [] {});
		AddInfo(FString::Printf(TEXT("lobbed shot: t=%.3f, impact %.3f, apex %.0f uu, miner %.0f -> %.0f"), Lob.ShotTime, Lob.ImpactTime, Lob.MaxHeight,
			Lob.HealthBefore, Lob.HealthAfter));
		if (!TestTrue(TEXT("lobbed shot fired without sight"), Lob.bFound))
		{
			return false;
		}
		TestTrue(TEXT("lobbed"), Lob.bLobbed);
		TestEqual(TEXT("lobbed shell leaves at once"), Lob.LaunchDelay, 0.f);
		TestTrue(TEXT("arc above the rock (over 500 uu)"), Lob.MaxHeight > 500.f);
		TestTrue(TEXT("impact 1.5 s after the shot (one frame)"), FMath::Abs(Lob.ImpactTime - Lob.ShotTime - 1.5) <= FrameSeconds + 1e-3);
		TestEqual(TEXT("miner inside: hurt"), Lob.HealthAfter, Lob.HealthBefore - Row.Damage);
	}
	return true;
}

#endif // WITH_DEV_AUTOMATION_TESTS
