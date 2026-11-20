// Rogue Rigs - point-blank automation test (RogueRigs.Weapons.PointBlank, task-576): burst rifle shots of BP_Miner at a still BP_ChaserV2 or BP_Heavy in contact with the miner or up to 100 uu away, on the aim line and offset to each side by up to the robot half-width, with the aim assist off, on, and on with a far decoy robot.

#include "CoreMinimal.h"
#include "Misc/AutomationTest.h"

#if WITH_DEV_AUTOMATION_TESTS

#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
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

	/** Decoy robot of the third mode: this far along the aim and this many degrees off it (inside the 5 degree assist cone). */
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

		// Cursor on the robot (measure, not asserted: outside the A2 cases, task-576-01). Mouse aim as in ARRMiner::UpdateMouseAim: the
		// camera ray through the robot body centre (hit capsule centre) meets the aim plane MouseAimPlaneHeight above the miner's feet;
		// the aim is the miner axis to that point. Robots all around the miner (bearings from the camera's up-screen direction).
		{
			FWeaponAccess::AimAssistDegOf(Rifle) = CsvAssistDeg;
			Decoy->SetActorLocation(DecoyParked, false, nullptr, ETeleportType::TeleportPhysics);
			const UCameraComponent* Camera = Miner->FindComponentByClass<UCameraComponent>();
			const FFloatProperty* PlaneProperty = FindFProperty<FFloatProperty>(ARRMiner::StaticClass(), TEXT("MouseAimPlaneHeight"));
			if (!TestNotNull(TEXT("miner camera"), Camera) || !TestNotNull(TEXT("MouseAimPlaneHeight property"), PlaneProperty))
			{
				return false;
			}
			const double PlaneZ = Miner->GetActorLocation().Z - Miner->GetCapsuleComponent()->GetScaledCapsuleHalfHeight() + PlaneProperty->GetPropertyValue_InContainer(Miner);
			const FVector ScreenUp = Camera->GetForwardVector().GetSafeNormal2D();
			int32 CursorHits = 0;
			int32 CursorShots = 0;
			for (const float Gap : Gaps)
			{
				for (int32 Bearing = 0; Bearing < 360; Bearing += 45)
				{
					const FVector Direction = ScreenUp.RotateAngleAxis(Bearing, FVector::UpVector);
					PlaceRobot(Robot, MinerAxis + Direction * (MinerRadius + RootRadius + Gap), FloorZ);
					const FVector BodyCentre = Robot->GetHitCapsule()->GetComponentLocation();
					const FVector CameraLocation = Camera->GetComponentLocation();
					const FVector Ray = BodyCentre - CameraLocation;
					const FVector AimPoint = FMath::RayPlaneIntersection(CameraLocation, Ray, FPlane(FVector(0.0, 0.0, PlaneZ), FVector::UpVector));
					const FVector CursorAim = (AimPoint - Miner->GetActorLocation()).GetSafeNormal2D();
					Miner->SetDebugAimOverride(CursorAim.Rotation().Yaw);
					TestWorld.Tick();
					const float AimError = FMath::RadiansToDegrees(FMath::Acos(FMath::Clamp(FVector::DotProduct(CursorAim, Direction), -1.0, 1.0)));
					if (!FireCaseShots())
					{
						return false;
					}
					CursorHits += RobotHitCount;
					CursorShots += ShotsPerCase;
					AddInfo(FString::Printf(TEXT("%scursor on the %s, bearing %3d deg from screen up, gap %3.0f: %d/%d hits; cursor ground point %.0f uu from the miner, aim %.0f deg off the robot"),
						RobotHitCount < ShotsPerCase ? TEXT("CURSOR MISS ") : TEXT(""), Type.Name, Bearing, Gap, RobotHitCount, ShotsPerCase,
						FVector::Dist2D(AimPoint, Miner->GetActorLocation()), AimError));
				}
			}
			Miner->ClearDebugAimOverride();
			Miner->ApplyStickAimInput(AimNorthStick);
			AddInfo(FString::Printf(TEXT("summary cursor on the %s: %d/%d hits"), Type.Name, CursorHits, CursorShots));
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
