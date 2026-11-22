// Rogue Rigs - point-blank automation test (RogueRigs.Weapons.PointBlank, task-576): burst rifle shots of BP_Miner at a still BP_ChaserV2 or BP_Heavy in contact with the miner or up to 100 uu away, on the aim line and offset to each side by up to the robot half-width, with the aim assist off, on, and on with a far decoy robot; then with the mouse cursor on the robot body all around the miner (mouse aim on a robot, task-576-02), and on bare floor.

#include "CoreMinimal.h"
#include "Misc/AutomationTest.h"

#if WITH_DEV_AUTOMATION_TESTS

#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Enemies/RREnemy.h"
#include "EngineUtils.h"
#include "GAS/RRHealthAttributeSet.h"
#include "Projectiles/RRProjectile.h"
#include "Tests/RRTestAccess.h"
#include "Tests/RRTestHarness.h"
#include "Weapons/RRAimAssist.h"
#include "Weapons/RRAutoFireComponent.h"
#include "Weapons/RRWeapon.h"

namespace RRPointBlankTests
{
	using namespace RRTestHarness;
	using namespace RRTestAccess;

	/** The chaser the spawner sends (BP_EnemySpawner) and the heavy. */
	const TCHAR* const ChaserV2ClassPath = TEXT("/Game/RogueRigs/Blueprints/Enemies/BP_ChaserV2.BP_ChaserV2_C");
	const TCHAR* const HeavyClassPath = TEXT("/Game/RogueRigs/Blueprints/Enemies/BP_Heavy.BP_Heavy_C");

	/** Open column of arena_m1 (x = 38, y = 39..44 floor, neighbours open): the miner stands on MinerCell and aims north (-Y). */
	const FIntPoint MinerCell(38, 43);
	const FVector2D AimNorthStick(-1.f, 0.f);

	/** Gaps between the robot and miner capsules (task-576 Q2: contact to 100 uu) and side offsets in robot half-widths. */
	const float Gaps[] = { 0.f, 25.f, 50.f, 100.f };
	const float SideFractions[] = { -1.f, -0.5f, 0.f, 0.5f, 1.f };

	/**
	 * Shots per case: ManualShots fired one by one between world ticks (each hit timed: in the spawn sweep or in flight), then one
	 * burst of TickShots fired by the running auto-fire inside the world tick, as in play. Frames of flight after a shot: 50 uu per
	 * frame at 3000 uu/s.
	 */
	constexpr int32 ManualShots = 3;
	constexpr int32 TickShots = 3;
	constexpr int32 ShotsPerCase = ManualShots + TickShots;
	constexpr int32 FlightFrames = 6;

	/** Decoy robot of the third mode: this far along the aim and this many degrees off it (inside the assist cone, 8 degrees since task-576). */
	constexpr float DecoyDistance = 600.f;
	constexpr float DecoyAngleDeg = 3.f;

	/** Health of the still robots: never killed by the test shots. */
	constexpr float RobotHealth = 1.0e6f;

	enum class EMode : uint8 { AssistOff, Assist, AssistDecoy };

	const TCHAR* ModeName(EMode Mode)
	{
		switch (Mode)
		{
		case EMode::AssistOff: return TEXT("assist off");
		case EMode::Assist: return TEXT("assist on");
		default: return TEXT("assist on + decoy");
		}
	}

	/** A Blueprint robot with its feet on the floor, frozen (no tick, no movement), at RobotHealth. */
	ARREnemy* SpawnStillRobot(FAutomationTestBase& Test, const FTestWorld& TestWorld, const TCHAR* ClassPath, const FVector& FloorLocation)
	{
		UClass* Class = LoadTestClass<ARREnemy>(Test, ClassPath);
		ARREnemy* Robot = Class ? SpawnRobot<ARREnemy>(Test, TestWorld, Class, FloorLocation) : nullptr;
		if (Robot == nullptr)
		{
			return nullptr;
		}
		Robot->SetActorTickEnabled(false);
		Robot->GetCharacterMovement()->SetComponentTickEnabled(false);
		if (Robot->GetEnemyMovement())
		{
			Robot->GetEnemyMovement()->SetMovementEnabled(false);
			Robot->GetEnemyMovement()->SetComponentTickEnabled(false);
		}
		UAbilitySystemComponent* ASC = Robot->GetAbilitySystemComponent();
		ASC->SetNumericAttributeBase(URRHealthAttributeSet::GetMaxHealthAttribute(), RobotHealth);
		ASC->SetNumericAttributeBase(URRHealthAttributeSet::GetHealthAttribute(), RobotHealth);
		return Robot;
	}

	/** Puts Robot's feet on FloorZ at Location (2D), no sweep. */
	void PlaceRobot(ARREnemy* Robot, const FVector& Location, double FloorZ)
	{
		const double HalfHeight = Robot->GetCapsuleComponent()->GetScaledCapsuleHalfHeight();
		Robot->SetActorLocation(FVector(Location.X, Location.Y, FloorZ + HalfHeight), /*bSweep*/ false, nullptr, ETeleportType::TeleportPhysics);
	}

	/** Destroys every live projectile (between shots, so a stray one never counts for the next case). */
	void DestroyProjectiles(UWorld* World)
	{
		for (TActorIterator<ARRProjectile> It(World); It; ++It)
		{
			if (IsValid(*It))
			{
				It->Destroy();
			}
		}
	}

	/** Fires exactly one rifle bullet now (magazine refilled, auto-fire re-configured, advanced by 1 ms, stopped); false when no bullet left. */
	bool FireOneBullet(ARRWeapon* Rifle)
	{
		URRAutoFireComponent* AutoFire = Rifle->GetAutoFireComponent();
		AutoFire->Configure(Rifle->GetAbilitySystemComponent(), Rifle->GetBurstCount(), Rifle->GetBurstDuty(), Rifle->GetReloadTime());
		AutoFire->RefillAmmo();
		const int32 Before = AutoFire->GetTotalShotsFired();
		AutoFire->StartFiring();
		AutoFire->AdvanceTime(0.001f);
		AutoFire->StopFiring();
		return AutoFire->GetTotalShotsFired() == Before + 1;
	}

	/** Result of one case. */
	struct FCaseResult
	{
		int32 Hits = 0;
		int32 SpawnHits = 0;
		int32 DecoyHits = 0;
	};
}

using namespace RRPointBlankTests;

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FRRWeaponPointBlankTest, "RogueRigs.Weapons.PointBlank",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FRRWeaponPointBlankTest::RunTest(const FString& Parameters)
{
	FMath::RandInit(576);
	FTestWorld TestWorld(TEXT("RRPointBlankTestWorld"));
	ARRArenaGrid* Grid = SpawnGrid(*this, TestWorld);
	if (!Grid)
	{
		return false;
	}
	for (int32 Y = MinerCell.Y - 4; Y <= MinerCell.Y; ++Y)
	{
		TestFalse(FString::Printf(TEXT("(%d, %d) is open floor"), MinerCell.X, Y), Grid->IsBlockCell(FIntPoint(MinerCell.X, Y)));
	}
	// The cursor cases put robots all around the miner: its eight neighbour cells must be open too.
	for (int32 X = MinerCell.X - 1; X <= MinerCell.X + 1; ++X)
	{
		for (int32 Y = MinerCell.Y - 1; Y <= MinerCell.Y + 1; ++Y)
		{
			TestFalse(FString::Printf(TEXT("(%d, %d) is open floor"), X, Y), Grid->IsBlockCell(FIntPoint(X, Y)));
		}
	}
	const double FloorZ = Grid->GetCellCenter(MinerCell.X, MinerCell.Y).Z;

	// Final BP_Miner with the burst rifle only (no shotgun pellets), weapons stopped: every bullet is fired by the test.
	ARRMiner* Miner = SpawnMiner(*this, TestWorld, Grid, MinerCell, KeepRifleOnly);
	ARRWeapon* Rifle = Miner ? FindRifle(Miner) : nullptr;
	if (!Rifle)
	{
		AddError(TEXT("miner or burst rifle missing"));
		return false;
	}
	StopMinerWeapons(Miner);
	Miner->GetCharacterMovement()->bRunPhysicsWithNoController = true;
	Miner->GetCharacterMovement()->SetDefaultMovementMode();
	Miner->ApplyStickAimInput(AimNorthStick);
	for (int32 Frame = 0; Frame < 30; ++Frame)
	{
		TestWorld.Tick();
	}
	TestTrue(TEXT("rifle held on the hand socket (shots from its Muzzle)"), Rifle->IsHeldOnHandSocket());

	const FVector Aim = Miner->GetAimDirection().GetSafeNormal2D();
	// Side axis: Up x Aim (with the aim north, -Y, it is +X).
	const FVector Side = FVector::CrossProduct(FVector::UpVector, Aim).GetSafeNormal2D();
	const FVector MinerAxis(Miner->GetActorLocation().X, Miner->GetActorLocation().Y, FloorZ);
	const double MinerRadius = Miner->GetCapsuleComponent()->GetScaledCapsuleRadius();
	const float ProjectileRadius = ARRProjectile::GetDefaultCollisionRadius(Rifle->GetProjectileClass());
	const float CsvAssistDeg = Rifle->GetAimAssistDeg();

	const FRRShotPlacement Placement0 = Rifle->GetShotPlacement();
	const FVector MuzzleOffset = Placement0.Origin - Miner->GetActorLocation();
	AddInfo(FString::Printf(TEXT("miner radius %.1f, aim %s, side axis %s; Muzzle %.1f uu along the aim, %.1f uu on the side axis, %.1f uu above the floor; shot radius %.1f, capsule half height %.1f; spread %.1f deg, assist %.1f deg"),
		MinerRadius, *Aim.ToCompactString(), *Side.ToCompactString(), FVector::DotProduct(MuzzleOffset, Aim), FVector::DotProduct(MuzzleOffset, Side),
		Placement0.Origin.Z - FloorZ, ProjectileRadius, Placement0.CapsuleHalfHeight, Rifle->GetSpreadDeg(), CsvAssistDeg));

	// Decoy for the third mode, parked far above the arena otherwise (out of the assist sphere).
	ARREnemy* Decoy = SpawnStillRobot(*this, TestWorld, ChaserV2ClassPath, MinerAxis + FVector(0.f, 0.f, 20000.f));
	if (!Decoy)
	{
		return false;
	}
	const FVector DecoyParked = Decoy->GetActorLocation();
	const FVector DecoyDirection = Aim.RotateAngleAxis(DecoyAngleDeg, FVector::UpVector);

	struct FRobotType { const TCHAR* Name; const TCHAR* Path; };
	const FRobotType RobotTypes[] = { { TEXT("chaser"), ChaserV2ClassPath }, { TEXT("heavy"), HeavyClassPath } };

	int32 TotalShots = 0;
	int32 TotalHits = 0;
	TMap<FString, FIntPoint> Summary;  // key: robot + mode, value: (hits, shots)
	for (const FRobotType& Type : RobotTypes)
	{
		ARREnemy* Robot = SpawnStillRobot(*this, TestWorld, Type.Path, MinerAxis + FVector(0.f, 0.f, 20000.f));
		if (!Robot)
		{
			continue;
		}
		const double RootRadius = Robot->GetCapsuleComponent()->GetScaledCapsuleRadius();
		const double HitRadius = Robot->GetHitCapsule()->GetScaledCapsuleRadius();
		AddInfo(FString::Printf(TEXT("%s: root capsule radius %.1f (touches the miner), hit capsule radius %.1f (half-width)"), Type.Name, RootRadius, HitRadius));

		int32 RobotHitCount = 0;
		int32 DecoyHitCount = 0;
		bool bInSpawn = false;
		int32 SpawnHitCount = 0;
		const FDelegateHandle RobotHandle = Robot->GetHealthSet()->OnDamageReceived.AddLambda([&RobotHitCount, &SpawnHitCount, &bInSpawn](float, bool, float)
		{
			++RobotHitCount;
			SpawnHitCount += bInSpawn ? 1 : 0;
		});
		const FDelegateHandle DecoyHandle = Decoy->GetHealthSet()->OnDamageReceived.AddLambda([&DecoyHitCount](float, bool, float) { ++DecoyHitCount; });

		// Fires one case: ManualShots one by one between ticks (spawn-sweep hits counted), then one burst inside the world tick.
		auto FireCaseShots = [&]() -> bool
		{
			RobotHitCount = 0;
			SpawnHitCount = 0;
			DecoyHitCount = 0;
			for (int32 Shot = 0; Shot < ManualShots; ++Shot)
			{
				const int32 Before = RobotHitCount;
				bInSpawn = true;
				const bool bFired = FireOneBullet(Rifle);
				bInSpawn = false;
				if (!bFired)
				{
					AddError(TEXT("the rifle did not fire one bullet"));
					return false;
				}
				for (int32 Frame = 0; Frame < FlightFrames && RobotHitCount == Before; ++Frame)
				{
					TestWorld.Tick();
				}
				DestroyProjectiles(TestWorld.Get());
			}
			// One burst fired by the running auto-fire inside the world tick, as in play (each bullet held one frame at the Muzzle).
			URRAutoFireComponent* AutoFire = Rifle->GetAutoFireComponent();
			AutoFire->Configure(Rifle->GetAbilitySystemComponent(), Rifle->GetBurstCount(), Rifle->GetBurstDuty(), Rifle->GetReloadTime());
			AutoFire->RefillAmmo();
			const int32 TickShotsBefore = AutoFire->GetTotalShotsFired();
			AutoFire->StartFiring();
			for (int32 Frame = 0; Frame < 120 && AutoFire->GetTotalShotsFired() - TickShotsBefore < TickShots; ++Frame)
			{
				TestWorld.Tick();
			}
			AutoFire->StopFiring();
			for (int32 Frame = 0; Frame < FlightFrames; ++Frame)
			{
				TestWorld.Tick();
			}
			DestroyProjectiles(TestWorld.Get());
			return TestEqual(TEXT("one burst fired in the world tick"), AutoFire->GetTotalShotsFired() - TickShotsBefore, TickShots);
		};

		for (const EMode Mode : { EMode::AssistOff, EMode::Assist, EMode::AssistDecoy })
		{
			FWeaponAccess::AimAssistDegOf(Rifle) = Mode == EMode::AssistOff ? 0.f : CsvAssistDeg;
			if (Mode == EMode::AssistDecoy)
			{
				PlaceRobot(Decoy, MinerAxis + DecoyDirection * DecoyDistance, FloorZ);
			}
			else
			{
				Decoy->SetActorLocation(DecoyParked, false, nullptr, ETeleportType::TeleportPhysics);
			}

			for (const float Gap : Gaps)
			{
				for (const float Fraction : SideFractions)
				{
					// Robot root capsule Gap uu from the miner capsule, its centre Fraction half-widths off the aim line.
					const double Lateral = Fraction * HitRadius;
					const double CentreDistance = MinerRadius + RootRadius + Gap;
					const double Along = FMath::Sqrt(FMath::Max(CentreDistance * CentreDistance - Lateral * Lateral, 0.0));
					PlaceRobot(Robot, MinerAxis + Aim * Along + Side * Lateral, FloorZ);
					TestWorld.Tick();

					// Geometry of the shot as placed now (no spread): sweep start inside the robot, straight flight crossing it,
					// first hit predicted for the straight shot, and the aim assist turn.
					const FRRShotPlacement Placement = Rifle->GetShotPlacement();
					const FVector RobotCentre = Robot->GetHitCapsule()->GetComponentLocation();
					const double Reach = HitRadius + ProjectileRadius;
					const bool bStartInside = FVector::Dist2D(Placement.SweepStart, RobotCentre) < Reach;
					const FVector FromMuzzle = (RobotCentre - Placement.Origin) * FVector(1.0, 1.0, 0.0);
					const double AheadOfMuzzle = FVector::DotProduct(FromMuzzle, Aim);
					const double OffLine = FVector::DotProduct(FromMuzzle, Side);
					const bool bLineCrosses = AheadOfMuzzle > -Reach && FMath::Abs(OffLine) < Reach;
					const ARREnemy* AssistTarget = nullptr;
					const FRotator Assisted = Rifle->GetAimAssistedRotation(Placement, Aim.Rotation(), &AssistTarget);
					const float AssistTurn = FMath::Abs(FRotator::NormalizeAxis(Assisted.Yaw - Aim.Rotation().Yaw));

					if (!FireCaseShots())
					{
						return false;
					}
					TotalShots += ShotsPerCase;
					TotalHits += RobotHitCount;
					FIntPoint& Entry = Summary.FindOrAdd(FString::Printf(TEXT("%s, %s"), Type.Name, ModeName(Mode)));
					Entry.X += RobotHitCount;
					Entry.Y += ShotsPerCase;

					const FString Line = FString::Printf(TEXT("%s, %s, gap %3.0f, side %+.1f (%+.0f uu): %d/%d hits (%d of the %d one-by-one shots in the spawn sweep), decoy hits %d | sweep start inside: %s, robot %+.0f uu ahead of the Muzzle and %+.0f uu off its line (reach %.0f): line %s; assist %s (turn %.1f deg)"),
						Type.Name, ModeName(Mode), Gap, Fraction, Lateral, RobotHitCount, ShotsPerCase, SpawnHitCount, ManualShots, DecoyHitCount,
						bStartInside ? TEXT("yes") : TEXT("no"), AheadOfMuzzle, OffLine, Reach, bLineCrosses ? TEXT("crosses") : TEXT("misses"),
						AssistTarget == nullptr ? TEXT("none") : (AssistTarget == Robot ? TEXT("to the robot") : TEXT("to the decoy")), AssistTurn);
					if (RobotHitCount < ShotsPerCase)
					{
						AddError(FString::Printf(TEXT("MISS %s"), *Line));
					}
					else
					{
						AddInfo(Line);
					}
				}
			}
		}

		// Cursor on the robot (task-576-02, A3, option A): the camera ray through a point of the robot body (its hit capsule centre, and
		// half its radius to each side on screen) goes through ARRMiner::ApplyMouseAimRay, as UpdateMouseAim does in play; the aim stays
		// the raw aim at the floor point under the cursor (task-588) and every shot, turned to the robot point, hits. Robots all around the miner (bearings from the camera's up-screen direction,
		// 180 = below the miner on screen), contact to 100 uu. The floor point stays the mouse aim point (turret placement, Q8).
		{
			FWeaponAccess::AimAssistDegOf(Rifle) = CsvAssistDeg;
			Decoy->SetActorLocation(DecoyParked, false, nullptr, ETeleportType::TeleportPhysics);
			const UCameraComponent* Camera = Miner->FindComponentByClass<UCameraComponent>();
			if (!TestNotNull(TEXT("miner camera"), Camera))
			{
				return false;
			}
			const FVector ScreenUp = Camera->GetForwardVector().GetSafeNormal2D();
			const FVector ScreenRight = Camera->GetRightVector().GetSafeNormal2D();
			const float CursorSideFractions[] = { -0.5f, 0.f, 0.5f };
			const double MinerFeetZ = Miner->GetActorLocation().Z - Miner->GetCapsuleComponent()->GetScaledCapsuleHalfHeight();
			Miner->UseMouseAim();
			int32 CursorHits = 0;
			int32 CursorShots = 0;
			for (const float Gap : Gaps)
			{
				for (int32 Bearing = 0; Bearing < 360; Bearing += 45)
				{
					const FVector Direction = ScreenUp.RotateAngleAxis(Bearing, FVector::UpVector);
					PlaceRobot(Robot, MinerAxis + Direction * (MinerRadius + RootRadius + Gap), FloorZ);
					TestWorld.Tick();
					// Cursor points: the hit capsule centre and half a half-width to each side on screen, then the lower body (legs: the
					// visible mesh bounds at 15% of their height above their bottom, robot axis), below the hit capsule for a heavy.
					FBox MeshBox(ForceInit);
					Robot->ForEachComponent<UStaticMeshComponent>(false, [&MeshBox](const UStaticMeshComponent* Mesh)
					{
						if (Mesh->IsVisible() && Mesh->GetStaticMesh())
						{
							MeshBox += Mesh->Bounds.GetBox();
						}
					});
					TArray<TPair<FString, FVector>, TInlineAllocator<4>> CursorPoints;
					for (const float Fraction : CursorSideFractions)
					{
						CursorPoints.Emplace(FString::Printf(TEXT("%+.1f half-width on screen"), Fraction), Robot->GetHitCapsule()->GetComponentLocation() + ScreenRight * (Fraction * HitRadius));
					}
					if (MeshBox.IsValid)
					{
						CursorPoints.Emplace(TEXT("legs"), FVector(Robot->GetActorLocation().X, Robot->GetActorLocation().Y, MeshBox.Min.Z + 0.15 * (MeshBox.Max.Z - MeshBox.Min.Z)));
					}
					for (const TPair<FString, FVector>& Point : CursorPoints)
					{
						const FVector CursorPoint = Point.Value;
						const FVector CameraLocation = Camera->GetComponentLocation();
						const FString Case = FString::Printf(TEXT("cursor on the %s (%s), bearing %3d deg from screen up, gap %3.0f"), Type.Name, *Point.Key, Bearing, Gap);
						if (!TestTrue(Case + TEXT(": cursor ray meets the aim plane"), Miner->ApplyMouseAimRay(CameraLocation, (CursorPoint - CameraLocation).GetSafeNormal())))
						{
							continue;
						}
						TestTrue(Case + TEXT(": the robot under the cursor is the bullets' target"), Miner->GetMouseAimRobot() == Robot);
						FVector RobotPoint;
						TestTrue(Case + TEXT(": a point of the robot under the cursor"), Miner->GetMouseAimRobotPoint(RobotPoint));
						const float AimError = FMath::RadiansToDegrees(FMath::Acos(FMath::Clamp(FVector::DotProduct(Miner->GetAimDirection(), Direction), -1.0, 1.0)));
						// The floor point under the cursor (feet plane, MouseAimPlaneHeight 0 on BP_Miner) stays the mouse aim point.
						const FVector RayFloor = FMath::RayPlaneIntersection(CameraLocation, CursorPoint - CameraLocation, FPlane(FVector(0.0, 0.0, MinerFeetZ), FVector::UpVector));
						FVector FloorPoint;
						TestTrue(Case + TEXT(": the mouse aim point stays the floor point under the cursor"),
							Miner->GetMouseAimPoint(FloorPoint) && FVector::Dist(FloorPoint, RayFloor) < 2.0);
						// task-588: the aim (and the laser) stays the raw aim at the floor point under the cursor, never turned to the robot.
						TestTrue(Case + TEXT(": raw aim at the floor point under the cursor"),
							FVector::DotProduct(Miner->GetAimDirection(), (RayFloor - Miner->GetActorLocation()).GetSafeNormal2D()) > 0.9999);
						TestWorld.Tick();
						if (!FireCaseShots())
						{
							return false;
						}
						CursorHits += RobotHitCount;
						CursorShots += ShotsPerCase;
						const FString Line = FString::Printf(TEXT("%s: %d/%d hits, raw aim %.1f deg off the robot centre"), *Case, RobotHitCount, ShotsPerCase, AimError);
						if (RobotHitCount < ShotsPerCase)
						{
							AddError(TEXT("CURSOR MISS ") + Line);
						}
						else
						{
							AddInfo(Line);
						}
					}
				}
			}
			AddInfo(FString::Printf(TEXT("summary cursor on the %s: %d/%d hits"), Type.Name, CursorHits, CursorShots));

			// task-588 A2: the cursor swept across the robot (300 uu up screen) in 10 uu steps on the floor: the aim follows the floor
			// point under the cursor at every step and its yaw changes by small steps only (no snap to the robot).
			{
				PlaceRobot(Robot, MinerAxis + ScreenUp * 300.0, FloorZ);
				TestWorld.Tick();
				float PreviousYaw = 0.f;
				float LargestStep = 0.f;
				bool bRawEverywhere = true;
				bool bRobotSeen = false;
				for (int32 Step = -15; Step <= 15; ++Step)
				{
					const FVector FloorTarget = FVector(MinerAxis.X, MinerAxis.Y, MinerFeetZ) + ScreenUp * 300.0 + ScreenRight * (10.0 * Step);
					const FVector CameraLocation = Camera->GetComponentLocation();
					Miner->ApplyMouseAimRay(CameraLocation, (FloorTarget - CameraLocation).GetSafeNormal());
					bRobotSeen |= Miner->GetMouseAimRobot() == Robot;
					bRawEverywhere &= FVector::DotProduct(Miner->GetAimDirection(), (FloorTarget - Miner->GetActorLocation()).GetSafeNormal2D()) > 0.9999;
					const float Yaw = Miner->GetAimDirection().Rotation().Yaw;
					if (Step > -15)
					{
						LargestStep = FMath::Max(LargestStep, FMath::Abs(FMath::FindDeltaAngleDegrees(PreviousYaw, Yaw)));
					}
					PreviousYaw = Yaw;
				}
				AddInfo(FString::Printf(TEXT("cursor swept across the %s: largest aim step %.2f deg per 10 uu"), Type.Name, LargestStep));
				TestTrue(FString::Printf(TEXT("%s sweep: the robot is under the cursor on part of the sweep"), Type.Name), bRobotSeen);
				TestTrue(FString::Printf(TEXT("%s sweep: the aim stays on the floor point under the cursor"), Type.Name), bRawEverywhere);
				TestTrue(FString::Printf(TEXT("%s sweep: no aim jump (step under 3 deg)"), Type.Name), LargestStep < 3.f);
			}

			// Cursor on bare floor (robot parked away): the aim points at the floor point under the cursor, unchanged.
			Robot->SetActorLocation(MinerAxis + FVector(0.f, 0.f, 20000.f), false, nullptr, ETeleportType::TeleportPhysics);
			TestWorld.Tick();
			for (int32 Bearing = 0; Bearing < 360; Bearing += 90)
			{
				const FVector FloorTarget = FVector(MinerAxis.X, MinerAxis.Y, MinerFeetZ) + ScreenUp.RotateAngleAxis(Bearing, FVector::UpVector) * 300.f;
				const FVector CameraLocation = Camera->GetComponentLocation();
				Miner->ApplyMouseAimRay(CameraLocation, (FloorTarget - CameraLocation).GetSafeNormal());
				FVector FloorPoint;
				const bool bPoint = Miner->GetMouseAimPoint(FloorPoint);
				const FString Case = FString::Printf(TEXT("cursor on the floor, bearing %d"), Bearing);
				TestNull(Case + TEXT(": no robot aimed at"), Miner->GetMouseAimRobot());
				TestTrue(Case + TEXT(": aim point at the floor point"), bPoint && FVector::Dist2D(FloorPoint, FloorTarget) < 1.0);
				TestTrue(Case + TEXT(": aim toward the floor point"), FVector::DotProduct(Miner->GetAimDirection(), (FloorTarget - Miner->GetActorLocation()).GetSafeNormal2D()) > 0.9999);
			}

			// Stick aim (Q6): back to the stick, no robot under the cursor kept.
			Miner->ApplyStickAimInput(AimNorthStick);
			TestTrue(TEXT("stick aim: no mouse aim robot"), Miner->GetMouseAimRobot() == nullptr);
			TestTrue(TEXT("stick aim: aim along the stick"), FVector::DotProduct(Miner->GetAimDirection(), Aim) > 0.9999);
		}
		Robot->GetHealthSet()->OnDamageReceived.Remove(RobotHandle);
		Decoy->GetHealthSet()->OnDamageReceived.Remove(DecoyHandle);
		Robot->SetActorLocation(MinerAxis + FVector(0.f, 0.f, 20000.f), false, nullptr, ETeleportType::TeleportPhysics);
	}
	FWeaponAccess::AimAssistDegOf(Rifle) = CsvAssistDeg;

	for (const TPair<FString, FIntPoint>& Pair : Summary)
	{
		AddInfo(FString::Printf(TEXT("summary %s: %d/%d hits"), *Pair.Key, Pair.Value.X, Pair.Value.Y));
	}
	AddInfo(FString::Printf(TEXT("total %d/%d hits"), TotalHits, TotalShots));
	TestTrue(TEXT("miner did not move during the test"), FVector::Dist2D(Miner->GetActorLocation(), MinerAxis) < 5.0);
	return true;
}

#endif // WITH_DEV_AUTOMATION_TESTS
