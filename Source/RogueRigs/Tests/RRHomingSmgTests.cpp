// Rogue Rigs - automation tests of the homing SMG (RogueRigs.Weapons.HomingSmg.*, task-600): CSV row, lock of the 5 nearest robots frozen at its end, no salvo without a robot, staggered round-robin homing salvo, retarget on death, lock markers.

#include "CoreMinimal.h"
#include "Misc/AutomationTest.h"

#if WITH_DEV_AUTOMATION_TESTS

#include "AbilitySystemComponent.h"
#include "Components/CapsuleComponent.h"
#include "Damage/RRGE_DamageFlat.h"
#include "Enemies/RRChaser.h"
#include "EngineUtils.h"
#include "GAS/RRGameplayTags.h"
#include "GAS/RRHealthAttributeSet.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Grid/RRArenaGrid.h"
#include "Projectiles/RRHomingBullet.h"
#include "Tests/RRTestAccess.h"
#include "Tests/RRTestHarness.h"
#include "Tests/RRTestPickupXP.h"
#include "Tests/RRTestStatsRows.h"
#include "Weapons/RRAutoFireComponent.h"
#include "Weapons/RRHomingSmg.h"
#include "Weapons/RRLockMarker.h"
#include "Weapons/RRWeaponAttributeSet.h"

namespace RRHomingSmgTests
{
	using namespace RRTestHarness;
	using namespace RRTestAccess;

	/** Robot health in the tests: many bullets survive it. */
	constexpr float SturdyHealthFactor = 100.f;

	/** Spawns a native ARRChaser with its feet at FloorLocation, ticking off (neither moves nor attacks), with Health health. */
	ARRChaser* SpawnFrozenChaser(FAutomationTestBase& Test, const FTestWorld& TestWorld, const FVector& FloorLocation, float Health)
	{
		const float HalfHeight = GetDefault<ARRChaser>()->GetCapsuleComponent()->GetScaledCapsuleHalfHeight();
		const FTransform SpawnTransform(FloorLocation + FVector(0.f, 0.f, HalfHeight + 2.f));
		ARRChaser* Chaser = TestWorld.Get()->SpawnActorDeferred<ARRChaser>(ARRChaser::StaticClass(), SpawnTransform, nullptr, nullptr,
			ESpawnActorCollisionHandlingMethod::AlwaysSpawn);
		if (!Test.TestNotNull(TEXT("chaser spawned"), Chaser))
		{
			return nullptr;
		}
		FEnemyAccess::XPPickupClassOf(Chaser) = ARRTestPickupXP::StaticClass();
		Chaser->FinishSpawning(SpawnTransform);
		Chaser->SetActorTickEnabled(false);
		Chaser->GetCharacterMovement()->SetComponentTickEnabled(false);
		UAbilitySystemComponent* ASC = Chaser->GetAbilitySystemComponent();
		ASC->SetNumericAttributeBase(URRHealthAttributeSet::GetMaxHealthAttribute(), Health);
		ASC->SetNumericAttributeBase(URRHealthAttributeSet::GetHealthAttribute(), Health);
		return Chaser;
	}

	/** Current Health of a robot. */
	float RobotHealth(const ARREnemy* Robot)
	{
		return Robot->GetAbilitySystemComponent()->GetNumericAttribute(URRHealthAttributeSet::GetHealthAttribute());
	}

	/** Kills Robot with a flat damage from its own ASC. */
	void Kill(ARREnemy* Robot)
	{
		UAbilitySystemComponent* ASC = Robot->GetAbilitySystemComponent();
		FGameplayEffectSpecHandle Spec = ASC->MakeOutgoingSpec(URRGE_DamageFlat::StaticClass(), 1.f, ASC->MakeEffectContext());
		Spec.Data->SetSetByCallerMagnitude(RRGameplayTags::Data_Damage, 100000.f);
		ASC->ApplyGameplayEffectSpecToTarget(*Spec.Data, ASC);
	}

	/** First cell of the grid whose square of half side Radius cells around it is all open floor; (-1, -1) when none. */
	FIntPoint FindOpenArea(const ARRArenaGrid* Grid, int32 Radius)
	{
		const FIntPoint Size = Grid->GetGridSize();
		for (int32 Y = Radius; Y < Size.Y - Radius; ++Y)
		{
			for (int32 X = Radius; X < Size.X - Radius; ++X)
			{
				bool bOpen = true;
				for (int32 DY = -Radius; DY <= Radius && bOpen; ++DY)
				{
					for (int32 DX = -Radius; DX <= Radius && bOpen; ++DX)
					{
						bOpen = !Grid->IsBlockCell(FIntPoint(X + DX, Y + DY));
					}
				}
				if (bOpen)
				{
					return FIntPoint(X, Y);
				}
			}
		}
		return FIntPoint(-1, -1);
	}

	/** Test scene: grid, native homing SMG (no miner, crit 0) at the centre of an open area, muzzle at half block height. */
	struct FSmgScene
	{
		ARRArenaGrid* Grid = nullptr;
		ARRHomingSmg* Smg = nullptr;
		FVector Floor = FVector::ZeroVector;
		FRRWeaponStatsRow Row;
	};

	bool SetUpScene(FAutomationTestBase& Test, const FTestWorld& TestWorld, FSmgScene& Scene)
	{
		Scene.Row = RRTestStats::WeaponRow(Test, RRTestStats::HomingSmgRow);
		Scene.Grid = SpawnGrid(Test, TestWorld);
		if (!Scene.Grid)
		{
			return false;
		}
		// Open floor up to 600 uu around the weapon: every robot of the tests is in sight.
		const FIntPoint Centre = FindOpenArea(Scene.Grid, FMath::CeilToInt32(600.f / Scene.Grid->GetCellSize()));
		if (!Test.TestTrue(TEXT("an open area exists in the test layout"), Centre.X >= 0))
		{
			return false;
		}
		Scene.Floor = Scene.Grid->GetCellCenter(Centre.X, Centre.Y);
		Scene.Smg = TestWorld.Spawn<ARRHomingSmg>(ARRHomingSmg::StaticClass(), Scene.Floor + FVector(0.f, 0.f, 0.5f * Scene.Grid->GetBlockHeight()));
		if (!Test.TestNotNull(TEXT("homing SMG spawned"), Scene.Smg) || !Test.TestTrue(TEXT("homing SMG acquired"), Scene.Smg->Acquire(nullptr)))
		{
			return false;
		}
		Scene.Smg->GetAbilitySystemComponent()->SetNumericAttributeBase(URRWeaponAttributeSet::GetCritChanceAttribute(), 0.f);
		return true;
	}

	/** Robot floor point Distance uu from the weapon at Angle degrees. */
	FVector RobotSpot(const FSmgScene& Scene, float Distance, float AngleDeg)
	{
		return Scene.Floor + FRotator(0.f, AngleDeg, 0.f).Vector() * Distance;
	}

	/** Homing bullets alive in the world. */
	TArray<ARRHomingBullet*> GetBullets(UWorld* World)
	{
		TArray<ARRHomingBullet*> Result;
		for (TActorIterator<ARRHomingBullet> It(World); It; ++It)
		{
			if (IsValid(*It) && !It->IsActorBeingDestroyed())
			{
				Result.Add(*It);
			}
		}
		return Result;
	}

	/** One bullet seen at its spawn: frame, slot and target then. */
	struct FBulletSample
	{
		TWeakObjectPtr<ARRHomingBullet> Bullet;
		int32 Frame = 0;
		int32 Slot = INDEX_NONE;
		const ARREnemy* Target = nullptr;
	};

	/** Ticks the world MaxFrames frames (stops early when Stop returns true), recording each new bullet at the frame it appears. */
	void TickAndRecord(const FTestWorld& TestWorld, TArray<FBulletSample>& Samples, int32& Frame, int32 MaxFrames, TFunctionRef<bool()> Stop)
	{
		for (int32 Step = 0; Step < MaxFrames && !Stop(); ++Step)
		{
			TestWorld.Tick();
			++Frame;
			for (ARRHomingBullet* Bullet : GetBullets(TestWorld.Get()))
			{
				if (!Samples.ContainsByPredicate([Bullet](const FBulletSample& S) { return S.Bullet.Get() == Bullet; }))
				{
					Samples.Add({ Bullet, Frame, Bullet->GetHomingSlot(), Bullet->GetHomingTarget() });
				}
			}
		}
	}
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FRRHomingSmgStatsTest, "RogueRigs.Weapons.HomingSmg.Stats",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FRRHomingSmgStatsTest::RunTest(const FString& Parameters)
{
	using namespace RRHomingSmgTests;
	FTestWorld TestWorld(TEXT("RRHomingSmgStats"));
	FSmgScene Scene;
	if (!SetUpScene(*this, TestWorld, Scene))
	{
		return false;
	}
	ARRHomingSmg* Smg = Scene.Smg;
	const FRRWeaponStatsRow& Row = Scene.Row;
	UAbilitySystemComponent* ASC = Smg->GetAbilitySystemComponent();
	// Ax1: its own row (Q2 values live there), an auto weapon firing homing bullets.
	TestFalse(TEXT("auto weapon, not a click weapon"), Smg->IsClickWeapon());
	TestEqual(TEXT("display name from the CSV"), Smg->GetDisplayName().ToString(), Row.DisplayName);
	TestTrue(TEXT("fires ARRHomingBullet"), Smg->GetProjectileClass().Get() == ARRHomingBullet::StaticClass());
	TestNearlyEqual(TEXT("Damage from the CSV"), ASC->GetNumericAttribute(URRWeaponAttributeSet::GetDamageAttribute()), Row.Damage);
	TestNearlyEqual(TEXT("FireRate from the CSV"), ASC->GetNumericAttribute(URRWeaponAttributeSet::GetFireRateAttribute()), Row.FireRate);
	TestNearlyEqual(TEXT("MagazineSize from the CSV"), ASC->GetNumericAttribute(URRWeaponAttributeSet::GetMagazineSizeAttribute()), Row.MagazineSize);
	TestNearlyEqual(TEXT("Pierce from the CSV"), ASC->GetNumericAttribute(URRWeaponAttributeSet::GetPierceAttribute()), Row.Pierce);
	TestNearlyEqual(TEXT("Range from the CSV"), Smg->GetRange(), Row.Range);
	TestNearlyEqual(TEXT("ReloadTime (the lock) from the CSV"), Smg->GetReloadTime(), Row.ReloadTime);
	TestEqual(TEXT("locks 5 robots"), Smg->GetMaxLockTargets(), 5);
	// Q1: it starts with a lock (empty magazine), not a salvo.
	TestEqual(TEXT("magazine empty at acquisition"), Smg->GetRounds(), 0);
	TestWorld.Tick();
	TestTrue(TEXT("locking after the first frame"), Smg->IsLocking());
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FRRHomingSmgLockTest, "RogueRigs.Weapons.HomingSmg.Lock",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FRRHomingSmgLockTest::RunTest(const FString& Parameters)
{
	using namespace RRHomingSmgTests;
	FTestWorld TestWorld(TEXT("RRHomingSmgLock"));
	FSmgScene Scene;
	if (!SetUpScene(*this, TestWorld, Scene))
	{
		return false;
	}
	ARRHomingSmg* Smg = Scene.Smg;
	URRAutoFireComponent* AutoFire = Smg->GetAutoFireComponent();
	const float Health = SturdyHealthFactor * Scene.Row.Damage;
	const float LockSeconds = Scene.Row.ReloadTime / Scene.Row.ReloadSpeed;
	const int32 LockFrames = FMath::RoundToInt32(LockSeconds / FrameSeconds);

	// A4: no robot in range for longer than a lock: still locking, no shot, no bullet.
	TArray<FBulletSample> Samples;
	int32 Frame = 0;
	TickAndRecord(TestWorld, Samples, Frame, LockFrames + 60, [] { return false; });
	TestTrue(TEXT("A4: still locking without a robot"), Smg->IsLocking());
	TestEqual(TEXT("A4: no shot without a robot"), AutoFire->GetTotalShotsFired(), 0);
	TestEqual(TEXT("A4: no bullet without a robot"), Samples.Num(), 0);

	// Six robots in range at different angles (300 to 550 uu), one beyond Range: the five nearest are the candidates.
	TArray<ARRChaser*> Robots;
	for (int32 Index = 0; Index < 6; ++Index)
	{
		Robots.Add(SpawnFrozenChaser(*this, TestWorld, RobotSpot(Scene, 300.f + 50.f * Index, 60.f * Index), Health));
	}
	ARRChaser* OutOfRange = SpawnFrozenChaser(*this, TestWorld, RobotSpot(Scene, Scene.Row.Range + 150.f, 30.f), Health);
	if (Robots.Contains(nullptr) || !OutOfRange)
	{
		return false;
	}
	const int32 SpawnFrame = Frame;
	TickAndRecord(TestWorld, Samples, Frame, 30, [] { return false; });
	const TArray<ARREnemy*> Candidates = Smg->GetLockCandidates();
	TestEqual(TEXT("A1: five candidates"), Candidates.Num(), 5);
	for (int32 Index = 0; Index < 5; ++Index)
	{
		TestTrue(FString::Printf(TEXT("A1: candidate %d is robot %d (nearest first)"), Index, Index), Candidates.IsValidIndex(Index) && Candidates[Index] == Robots[Index]);
	}
	// A5: one shown marker on each candidate, at its feet.
	int32 Shown = 0;
	for (const ARRLockMarker* Marker : Smg->GetLockMarkers())
	{
		if (IsValid(Marker) && !Marker->IsHidden())
		{
			++Shown;
			const bool bOnCandidate = Candidates.ContainsByPredicate([Marker](const ARREnemy* Robot)
			{
				return FVector::Dist2D(Robot->GetActorLocation(), Marker->GetActorLocation()) < 1.f;
			});
			TestTrue(TEXT("A5: marker under a candidate"), bOnCandidate);
		}
	}
	TestEqual(TEXT("A5: five markers shown during the lock"), Shown, 5);

	// A1: the lock takes the lock time from the robots' arrival; the first bullet comes then.
	TickAndRecord(TestWorld, Samples, Frame, LockFrames + 30, [&Samples] { return Samples.Num() > 0; });
	if (!TestTrue(TEXT("the salvo started"), Samples.Num() > 0))
	{
		return false;
	}
	const int32 LockedAfter = Samples[0].Frame - SpawnFrame;
	AddInfo(FString::Printf(TEXT("first bullet %d frames after the robots arrived (lock %d frames)"), LockedAfter, LockFrames));
	TestTrue(TEXT("A1: the lock lasted the lock time (within 2 frames)"), FMath::Abs(LockedAfter - LockFrames) <= 2);
	const TArray<ARREnemy*> Locked = Smg->GetLockedTargets();
	TestEqual(TEXT("A1: five slots frozen"), Locked.Num(), 5);
	for (int32 Index = 0; Index < 5; ++Index)
	{
		TestTrue(FString::Printf(TEXT("A1: slot %d is robot %d"), Index, Index), Locked.IsValidIndex(Index) && Locked[Index] == Robots[Index]);
	}

	// A1: the sixth robot comes nearest after the lock: the aim does not change.
	Robots[5]->SetActorLocation(RobotSpot(Scene, 150.f, 300.f) + FVector(0.f, 0.f, Robots[5]->GetActorLocation().Z - Scene.Floor.Z),
		false, nullptr, ETeleportType::TeleportPhysics);
	TestWorld.Tick();
	++Frame;
	TestFalse(TEXT("A1: a robot coming closer after the lock is not locked"), Smg->GetLockedTargets().Contains(Robots[5]));
	TestTrue(TEXT("A1: still five slots, the same robots"), Smg->GetLockedTargets() == Locked);
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FRRHomingSmgSalvoTest, "RogueRigs.Weapons.HomingSmg.Salvo",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FRRHomingSmgSalvoTest::RunTest(const FString& Parameters)
{
	using namespace RRHomingSmgTests;
	FTestWorld TestWorld(TEXT("RRHomingSmgSalvo"));
	FSmgScene Scene;
	if (!SetUpScene(*this, TestWorld, Scene))
	{
		return false;
	}
	ARRHomingSmg* Smg = Scene.Smg;
	const FRRWeaponStatsRow& Row = Scene.Row;
	const float Health = SturdyHealthFactor * Row.Damage;
	const int32 Magazine = FMath::RoundToInt32(Row.MagazineSize);
	TArray<ARRChaser*> Robots;
	for (int32 Index = 0; Index < 5; ++Index)
	{
		// Different angles and distances (300 to 500 uu): no robot stands in the line of another.
		Robots.Add(SpawnFrozenChaser(*this, TestWorld, RobotSpot(Scene, 300.f + 50.f * Index, 72.f * Index + 10.f), Health));
	}
	if (Robots.Contains(nullptr))
	{
		return false;
	}
	TArray<FBulletSample> Samples;
	int32 Frame = 0;
	const int32 LockFrames = FMath::CeilToInt32(Row.ReloadTime / Row.ReloadSpeed / FrameSeconds);
	TickAndRecord(TestWorld, Samples, Frame, LockFrames + 120, [&Samples, Magazine] { return Samples.Num() >= Magazine; });
	if (!TestEqual(TEXT("A2: the salvo fires the whole magazine"), Samples.Num(), Magazine))
	{
		return false;
	}
	// A2: round-robin, 3 bullets each over 5 robots, staggered 1 / FireRate apart.
	TMap<const ARREnemy*, int32> PerRobot;
	for (int32 Index = 0; Index < Samples.Num(); ++Index)
	{
		TestEqual(FString::Printf(TEXT("A2: bullet %d slot"), Index), Samples[Index].Slot, Index % 5);
		TestTrue(FString::Printf(TEXT("A2: bullet %d aims at its slot's robot"), Index), Samples[Index].Target == Robots[Index % 5]);
		PerRobot.FindOrAdd(Samples[Index].Target)++;
	}
	for (int32 Index = 0; Index < 5; ++Index)
	{
		TestEqual(FString::Printf(TEXT("A2: robot %d gets 3 bullets"), Index), PerRobot.FindRef(Robots[Index]), 3);
	}
	const float SalvoSeconds = (Samples.Last().Frame - Samples[0].Frame) * FrameSeconds;
	const float Expected = (Magazine - 1) / Row.FireRate;
	AddInfo(FString::Printf(TEXT("salvo %.3f s for %d bullets (expected %.3f s)"), SalvoSeconds, Magazine, Expected));
	TestTrue(TEXT("A2: bullets staggered over (MagazineSize - 1) / FireRate"), FMath::Abs(SalvoSeconds - Expected) <= 2.f * FrameSeconds);
	TestTrue(TEXT("A2: the lock starts again after the salvo"), Smg->IsLocking());

	// A2: each bullet reaches its robot: every robot loses 3 x Damage once the bullets are spent.
	TickAndRecord(TestWorld, Samples, Frame, 120, [&TestWorld] { return GetBullets(TestWorld.Get()).IsEmpty(); });
	for (int32 Index = 0; Index < 5; ++Index)
	{
		TestNearlyEqual(FString::Printf(TEXT("A2: robot %d hit by its 3 bullets"), Index), RobotHealth(Robots[Index]), Health - 3.f * Row.Damage);
	}
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FRRHomingSmgRetargetTest, "RogueRigs.Weapons.HomingSmg.Retarget",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FRRHomingSmgRetargetTest::RunTest(const FString& Parameters)
{
	using namespace RRHomingSmgTests;
	FTestWorld TestWorld(TEXT("RRHomingSmgRetarget"));
	FSmgScene Scene;
	if (!SetUpScene(*this, TestWorld, Scene))
	{
		return false;
	}
	ARRHomingSmg* Smg = Scene.Smg;
	const FRRWeaponStatsRow& Row = Scene.Row;
	const float Health = SturdyHealthFactor * Row.Damage;
	const int32 Magazine = FMath::RoundToInt32(Row.MagazineSize);
	// Five locked robots and a sixth, farther, not locked.
	TArray<ARRChaser*> Robots;
	for (int32 Index = 0; Index < 6; ++Index)
	{
		Robots.Add(SpawnFrozenChaser(*this, TestWorld, RobotSpot(Scene, 300.f + 50.f * Index, 60.f * Index + 10.f), Health));
	}
	if (Robots.Contains(nullptr))
	{
		return false;
	}
	TArray<FBulletSample> Samples;
	int32 Frame = 0;
	const int32 LockFrames = FMath::CeilToInt32(Row.ReloadTime / Row.ReloadSpeed / FrameSeconds);
	TickAndRecord(TestWorld, Samples, Frame, LockFrames + 60, [&Samples] { return Samples.Num() >= 1; });
	if (!TestTrue(TEXT("first bullet fired"), Samples.Num() >= 1) || !TestTrue(TEXT("first bullet on robot 0"), Samples[0].Target == Robots[0]))
	{
		return false;
	}
	TestFalse(TEXT("robot 5 not locked"), Smg->GetLockedTargets().Contains(Robots[5]));

	// A3: robot 0 dies mid-salvo; its remaining bullets (slot 0) go to the nearest robot not locked, robot 5.
	Kill(Robots[0]);
	TickAndRecord(TestWorld, Samples, Frame, 120, [&Samples, Magazine] { return Samples.Num() >= Magazine; });
	if (!TestEqual(TEXT("whole salvo fired"), Samples.Num(), Magazine))
	{
		return false;
	}
	int32 MovedBullets = 0;
	for (int32 Index = 1; Index < Samples.Num(); ++Index)
	{
		if (Samples[Index].Slot == 0)
		{
			++MovedBullets;
			TestTrue(FString::Printf(TEXT("A3: slot 0 bullet %d goes to robot 5"), Index), Samples[Index].Target == Robots[5]);
		}
		else
		{
			TestTrue(FString::Printf(TEXT("A3: bullet %d keeps its locked robot"), Index), Samples[Index].Target == Robots[Samples[Index].Slot]);
		}
	}
	TestEqual(TEXT("A3: two remaining slot 0 bullets moved"), MovedBullets, 2);
	const ARRHomingBullet* First = Samples[0].Bullet.Get();
	if (First)
	{
		TestTrue(TEXT("A3: the bullet already flying to robot 0 turns to robot 5"), First->GetHomingTarget() == Robots[5]);
	}
	TickAndRecord(TestWorld, Samples, Frame, 120, [&TestWorld] { return GetBullets(TestWorld.Get()).IsEmpty(); });
	TestTrue(TEXT("A3: robot 5 hit by the moved bullets"), RobotHealth(Robots[5]) <= Health - 2.f * Row.Damage + KINDA_SMALL_NUMBER);
	return true;
}

#endif // WITH_DEV_AUTOMATION_TESTS
