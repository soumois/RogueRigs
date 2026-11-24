// Rogue Rigs - run flow of a level: alert bar from time and kills, console drop and pause, extraction shuttle and run end.

#include "Objectives/RRRunFlowSubsystem.h"

#include "Player/RRInputModes.h"
#include "Run/RRRunLostSubsystem.h"
#include "Run/RRRunSettings.h"
#include "Run/RRRunSubsystem.h"
#include "Run/RRRunTransitionSubsystem.h"
#include "Save/RRSaveSubsystem.h"
#include "RunLog/RRRunLogSubsystem.h"

#include "Debug/RRCheatSettings.h"
#include "Engine/World.h"
#include "EngineUtils.h"
#include "FlowField/RRFlowFieldSubsystem.h"
#include "Enemies/RRWaveDirector.h"
#include "Kismet/GameplayStatics.h"
#include "GameFramework/PlayerController.h"
#include "Objectives/RRBonusChest.h"
#include "Objectives/RRLandingFootprint.h"
#include "Objectives/RROreBankSubsystem.h"
#include "Objectives/RRShuttle.h"
#include "Player/RRGameMode.h"
#include "Player/RRMiner.h"
#include "Progression/RRLevelUpComponent.h"
#include "RogueRigs.h"
#include "Text/RRSubtitleSubsystem.h"
#include "Text/RRTextContentSubsystem.h"
#include "Weapons/RRWeapon.h"
#include "World/RRWorld.h"
#include "AbilitySystemComponent.h"
#include "Components/CapsuleComponent.h"
#include "Enemies/RREnemy.h"
#include "Enemies/RRHeavy.h"
#include "Enemies/RRShooter.h"
#include "GAS/RRHealthAttributeSet.h"
#include "HAL/IConsoleManager.h"

#define LOCTEXT_NAMESPACE "RRRunFlow"

namespace RRRunFlowElite
{
	/** rr.Elite.Force (cheat): -1 = the config decides (EliteLevels), 1 = every level is an elite level, 0 = none. */
	static TAutoConsoleVariable<int32> CVarEliteForce(TEXT("rr.Elite.Force"), -1,
		TEXT("Elite levels (task-555): -1 = config EliteLevels (2 and 4), 1 = every level has an elite instead of the console, 0 = never. Read when the objective triggers."),
		ECVF_Cheat);

	/** rr.Elite.Kind (cheat): -1 = random draw, else the index in EliteKinds (0 heavy, 1 shooter), clamped. */
	static TAutoConsoleVariable<int32> CVarEliteKind(TEXT("rr.Elite.Kind"), -1,
		TEXT("Elite kind (task-556): -1 = random draw among the config EliteKinds, 0 = heavy, 1 = shooter. Read when the elite is drawn."),
		ECVF_Cheat);

	/** A living elite moving less than this (uu) since the last locator broadcast does not re-send it (the elite moves every frame). */
	static constexpr float LocatorMoveTolerance = 10.f;

	/** Cells searched around the elite's death cell for a free chest footprint. */
	static constexpr int32 ChestSearchRadiusCells = 12;
}

FRRRunFlowConfig::FRRRunFlowConfig()
{
	// Elite levels and the elite heavy (objective-variants, owner 2026-11-14, provisional; task-555).
	EliteLevels = { 2, 4 };
	FRREliteKind& Heavy = EliteKinds.AddDefaulted_GetRef();
	Heavy.EnemyClass = ARRHeavy::StaticClass();
	Heavy.DisplayName = LOCTEXT("EliteHeavyName", "ELITE HEAVY");
	// The elite shooter (task-556, owner 2026-11-14, provisional): same health, scale and knockback rule; its attack is the ground
	// shot of ARRShooter (zone radius 250 uu), so its firing range stays the CSV AttackRange.
	FRREliteKind& Shooter = EliteKinds.AddDefaulted_GetRef();
	Shooter.EnemyClass = ARRShooter::StaticClass();
	Shooter.DisplayName = LOCTEXT("EliteShooterName", "ELITE SHOOTER");
	Shooter.AttackRangeScale = 1.f;
	// Owner 2026-11-20 (task-564, "agrandit encore un peu le tireur"): a bit bigger than the 1.5 of the heavy, provisional.
	Shooter.VisualScale = 1.75f;
}

void URRRunFlowSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);
	RandomStream.Initialize(FMath::Rand());
}

void URRRunFlowSubsystem::Deinitialize()
{
	StopWaitingForArrivalFade();
	Super::Deinitialize();
}

bool URRRunFlowSubsystem::DoesSupportWorldType(const EWorldType::Type WorldType) const
{
	return WorldType == EWorldType::Game || WorldType == EWorldType::PIE;
}

TStatId URRRunFlowSubsystem::GetStatId() const
{
	RETURN_QUICK_DECLARE_CYCLE_STAT(URRRunFlowSubsystem, STATGROUP_Tickables);
}

void URRRunFlowSubsystem::SetConfig(const FRRRunFlowConfig& InConfig)
{
	Config = InConfig;
	bConfigResolved = true;
}

float URRRunFlowSubsystem::GetAlert() const
{
	return FMath::Clamp(AlertSeconds / FMath::Max(Config.AlertFillSeconds, 1.f), 0.f, 1.f);
}

ERRRunPhase URRRunFlowSubsystem::GetPhase() const
{
	if (bRunEnded)
	{
		return ERRRunPhase::Ended;
	}
	if (bExtractionReady)
	{
		return ERRRunPhase::ExtractionReady;
	}
	return HasPendingObjective() ? ERRRunPhase::ObjectivePending : ERRRunPhase::Filling;
}

void URRRunFlowSubsystem::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	TickArrival();
	TickRunFlow(DeltaTime);
	if (bRunFlowEnabled && !bRunEnded)
	{
		// A pending horde's estimate moves with time while the bar is paused: recomputed here, sent only on change.
		RefreshAlertBarEvents();
	}
}

void URRRunFlowSubsystem::TickRunFlow(float DeltaTime)
{

	if (!bRunFlowEnabled || bRunEnded)
	{
		return;
	}
	ResolveConfig();
	if (!ResolveRunActors())
	{
		return;
	}
	if (bExtractionReady)
	{
		// Landing retried until a reachable cell exists; the shuttle then owns the countdown.
		if (!Shuttle)
		{
			LandShuttle();
		}
		return;
	}

	const float FillSeconds = FMath::Max(Config.AlertFillSeconds, 1.f);
	if (!HasPendingObjective())
	{
		AlertSeconds = FMath::Min(AlertSeconds + DeltaTime * GetAlertGainMultiplier(), FillSeconds);
	}

	// Mandatory objective threshold (console, or elite on an elite level): clamp the bar there and drop (retried every tick until a
	// cell qualifies).
	const float ObjectiveThreshold = GetMandatoryAlertThreshold();
	if (!bConsoleDone && GetAlert() >= ObjectiveThreshold)
	{
		if (!bConsoleTriggered)
		{
			bObjectiveIsElite = IsEliteLevel();
			bConsoleTriggered = true;
			AlertSeconds = ObjectiveThreshold * FillSeconds;
		}
		if (bObjectiveIsElite)
		{
			if (EliteState == ERREliteState::None || EliteState == ERREliteState::Arriving)
			{
				DropElite();
			}
		}
		else if (!Console)
		{
			DropConsole();
		}
	}
	TickElite();

	CheckExtraction();

	// Bonus chest: once per level at its threshold, optional (nothing pauses); retried every tick until a cell qualifies.
	if (!bExtractionReady && !BonusChest && Config.BonusChestAlertThreshold > 0.f && GetAlert() >= Config.BonusChestAlertThreshold)
	{
		DropBonusChest();
	}
	BroadcastAlertIfChanged();
}

void URRRunFlowSubsystem::NotifyEnemyKilled(AActor* Enemy, AActor* DeathInstigator)
{
	if (!bRunFlowEnabled || (Enemy && DeathInstigator == Enemy))
	{
		return;
	}
	// Horde kill gauge (task-544): every kill counts, also while the bar is paused by the console.
	if (ARREnemySpawner* RunSpawner = Spawner.Get())
	{
		RunSpawner->NotifyRobotKilled();
	}
	++KillCount;
	if (HasPendingObjective() || bExtractionReady)
	{
		return;
	}
	ResolveConfig();
	if (!DoKillsAddAlert())
	{
		return;
	}
	const float FillSeconds = FMath::Max(Config.AlertFillSeconds, 1.f);
	AlertSeconds = FMath::Min(AlertSeconds + Config.KillAlertSeconds * GetAlertGainMultiplier(), FillSeconds);
	// A kill never jumps over the mandatory objective threshold: the drop happens on the next tick.
	if (!bConsoleTriggered && !bConsoleDone)
	{
		AlertSeconds = FMath::Min(AlertSeconds, GetMandatoryAlertThreshold() * FillSeconds);
	}
	BroadcastAlertIfChanged();
}

bool URRRunFlowSubsystem::DoKillsAddAlert() const
{
	if (!Config.bKillsWaitForFirstHorde)
	{
		return true;
	}
	const ARREnemySpawner* RunSpawner = Spawner.Get();
	if (!RunSpawner || !RunSpawner->IsDirectorEnabled() || RunSpawner->GetHordeCount() <= 0)
	{
		return true;
	}
	return RunSpawner->GetHordeState(0) == ERRHordeState::Done;
}

//~ Begin cheats: bodies compiled out of shipping builds.

void URRRunFlowSubsystem::SetAlert(float NewAlert)
{
#if !UE_BUILD_SHIPPING
	ResolveConfig();
	AlertSeconds = FMath::Clamp(NewAlert, 0.f, 1.f) * FMath::Max(Config.AlertFillSeconds, 1.f);
	BroadcastAlertIfChanged();
#endif
}

ARRConsole* URRRunFlowSubsystem::SkipToConsole()
{
#if UE_BUILD_SHIPPING
	return nullptr;
#else
	if (Console || bConsoleDone)
	{
		return Console;
	}
	ResolveConfig();
	if (IsEliteObjective() || !ResolveRunActors())
	{
		// An elite level has no console (SkipToElite).
		return nullptr;
	}
	AlertSeconds = Config.ConsoleAlertThreshold * FMath::Max(Config.AlertFillSeconds, 1.f);
	bConsoleTriggered = true;
	bObjectiveIsElite = false;
	ARRConsole* Dropped = DropConsole();
	BroadcastAlertIfChanged();
	return Dropped;
#endif
}

bool URRRunFlowSubsystem::CompleteConsoleHack()
{
#if UE_BUILD_SHIPPING
	return false;
#else
	if (!Console || Console->IsComplete())
	{
		return false;
	}
	Console->ForceComplete();
	return true;
#endif
}

bool URRRunFlowSubsystem::SkipToExtraction()
{
#if UE_BUILD_SHIPPING
	return false;
#else
	ResolveConfig();
	if (!ResolveRunActors())
	{
		return false;
	}
	if (Console && !Console->IsComplete())
	{
		Console->ForceComplete();
	}
	// A living elite is removed without its reward.
	if (EliteState == ERREliteState::Alive || EliteState == ERREliteState::Arriving)
	{
		if (IsValid(Elite))
		{
			Elite->Destroy();
		}
		HandleEliteGone(/*bDropChest*/ false);
	}
	bConsoleTriggered = true;
	bConsoleDone = true;
	AlertSeconds = FMath::Max(Config.AlertFillSeconds, 1.f);
	CheckExtraction();
	BroadcastAlertIfChanged();
	return bExtractionReady;
#endif
}

ARREnemy* URRRunFlowSubsystem::SkipToElite()
{
#if UE_BUILD_SHIPPING
	return nullptr;
#else
	if (EliteState == ERREliteState::Alive || bConsoleDone)
	{
		return GetElite();
	}
	ResolveConfig();
	if (!IsEliteObjective() || !ResolveRunActors())
	{
		return nullptr;
	}
	if (!bConsoleTriggered)
	{
		bConsoleTriggered = true;
		bObjectiveIsElite = true;
	}
	AlertSeconds = Config.EliteAlertThreshold * FMath::Max(Config.AlertFillSeconds, 1.f);
	ARREnemy* Dropped = DropElite();
	BroadcastAlertIfChanged();
	RefreshAlertBarEvents();
	return Dropped;
#endif
}

bool URRRunFlowSubsystem::SetEliteHealthFraction(float Fraction)
{
#if UE_BUILD_SHIPPING
	return false;
#else
	ARREnemy* LivingElite = GetElite();
	UAbilitySystemComponent* ASC = LivingElite && !LivingElite->IsDead() ? LivingElite->GetAbilitySystemComponent() : nullptr;
	if (!ASC)
	{
		return false;
	}
	const float Health = FMath::Max(FMath::Clamp(Fraction, 0.f, 1.f) * LivingElite->GetMaxHealth(), 1.f);
	ASC->SetNumericAttributeBase(URRHealthAttributeSet::GetHealthAttribute(), Health);
	UE_LOG(LogRogueRigs, Log, TEXT("URRRunFlowSubsystem: elite %s health set to %.0f / %.0f (cheat)."), *LivingElite->GetName(), Health, LivingElite->GetMaxHealth());
	return true;
#endif
}

bool URRRunFlowSubsystem::IsEliteLevel() const
{
	const int32 Forced = RRRunFlowElite::CVarEliteForce.GetValueOnGameThread();
	if (Forced >= 0)
	{
		return Forced > 0 && !Config.EliteKinds.IsEmpty();
	}
	const URRRunSubsystem* Run = URRRunSubsystem::Get(this);
	return Run && !Config.EliteKinds.IsEmpty() && Config.EliteLevels.Contains(Run->GetLevelIndex());
}

float URRRunFlowSubsystem::GetMandatoryAlertThreshold() const
{
	return IsEliteObjective() ? Config.EliteAlertThreshold : Config.ConsoleAlertThreshold;
}

ARREnemy* URRRunFlowSubsystem::GetElite() const
{
	return EliteState == ERREliteState::Alive && IsValid(Elite) ? Elite.Get() : nullptr;
}

bool URRRunFlowSubsystem::GetEliteHealth(float& OutHealth, float& OutMaxHealth) const
{
	const ARREnemy* LivingElite = GetElite();
	OutHealth = LivingElite ? LivingElite->GetHealth() : 0.f;
	OutMaxHealth = LivingElite ? LivingElite->GetMaxHealth() : 0.f;
	return LivingElite != nullptr;
}

bool URRRunFlowSubsystem::FindEliteCell(FIntPoint& OutCell)
{
	// Off screen like a robot wave: the spawner's band around the view (reachable, free of pawns).
	if (ARREnemySpawner* RunSpawner = Spawner.Get())
	{
		TArray<FIntPoint> Candidates;
		RunSpawner->GetSpawnCandidates(Candidates);
		if (!Candidates.IsEmpty())
		{
			OutCell = Candidates[RandomStream.RandRange(0, Candidates.Num() - 1)];
			return true;
		}
	}
	// No spawner (test maps) or no candidate: the console ring (36 to 60 cells from the miner), open 3 x 3 floor preferred.
	return FindObjectiveCell(GetDefault<ARRConsole>(), Config.ConsoleMinDistanceCells, Config.ConsoleMaxDistanceCells, /*bApplyMarkedRange*/ false, TEXT("elite"), OutCell);
}

ARREnemy* URRRunFlowSubsystem::DropElite()
{
	if (Config.EliteKinds.IsEmpty())
	{
		return nullptr;
	}
	if (EliteKindIndex == INDEX_NONE)
	{
		const int32 ForcedKind = RRRunFlowElite::CVarEliteKind.GetValueOnGameThread();
		EliteKindIndex = ForcedKind >= 0 ? FMath::Min(ForcedKind, Config.EliteKinds.Num() - 1) : RandomStream.RandRange(0, Config.EliteKinds.Num() - 1);
		EliteState = ERREliteState::Arriving;
	}
	const FRREliteKind& Kind = Config.EliteKinds[FMath::Clamp(EliteKindIndex, 0, Config.EliteKinds.Num() - 1)];
	const ARREnemySpawner* RunSpawner = Spawner.Get();
	UClass* EliteClass = RunSpawner ? RunSpawner->ResolveRobotClass(Kind.EnemyClass).Get() : Kind.EnemyClass.Get();
	if (!EliteClass || EliteClass->HasAnyClassFlags(CLASS_Abstract))
	{
		if (!bEliteDropFailureLogged)
		{
			bEliteDropFailureLogged = true;
			UE_LOG(LogRogueRigs, Error, TEXT("URRRunFlowSubsystem: elite kind %d has no spawnable class (%s)."), EliteKindIndex, *GetNameSafe(EliteClass));
		}
		return nullptr;
	}
	FIntPoint Cell;
	if (!FindEliteCell(Cell))
	{
		if (!bEliteDropFailureLogged)
		{
			bEliteDropFailureLogged = true;
			UE_LOG(LogRogueRigs, Warning, TEXT("URRRunFlowSubsystem: no cell for the elite; its spawn is retried every tick."));
		}
		return nullptr;
	}

	const float HalfHeight = EliteClass->GetDefaultObject<ARREnemy>()->GetCapsuleComponent()->GetScaledCapsuleHalfHeight();
	const FVector Location = Grid->GetCellCenter(Cell.X, Cell.Y) + FVector(0.f, 0.f, HalfHeight + 5.f);
	FActorSpawnParameters Params;
	Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;
	ARREnemy* NewElite = GetWorld()->SpawnActor<ARREnemy>(EliteClass, Location, FRotator::ZeroRotator, Params);
	if (!NewElite)
	{
		UE_LOG(LogRogueRigs, Error, TEXT("URRRunFlowSubsystem: could not spawn the elite %s."), *GetNameSafe(EliteClass));
		return nullptr;
	}
	NewElite->MakeElite(Kind.MaxHealth, Kind.VisualScale, Kind.AttackRangeScale, Kind.KnockbackResistance);
	Elite = NewElite;
	EliteState = ERREliteState::Alive;
	EliteDisplayName = Kind.DisplayName;
	LastEliteLocation = NewElite->GetActorLocation();
	LastEliteHealth = NewElite->GetHealth();
	LastEliteMaxHealth = NewElite->GetMaxHealth();

	const float MinerDistance = Miner ? FVector::Dist2D(Miner->GetActorLocation(), LastEliteLocation) : -1.f;
	UE_LOG(LogRogueRigs, Log, TEXT("URRRunFlowSubsystem: alert %.2f, elite %s (%s) arrived on (%d, %d), %.0f uu from the miner, health %.0f."), GetAlert(),
		*NewElite->GetName(), *EliteDisplayName.ToString(), Cell.X, Cell.Y, MinerDistance, LastEliteMaxHealth);
	OnEliteChanged.Broadcast(NewElite, EliteDisplayName);
	OnEliteHealthChanged.Broadcast(LastEliteHealth, LastEliteMaxHealth);
	UpdateLocatorTarget();
	RefreshAlertBarEvents();
	return NewElite;
}

void URRRunFlowSubsystem::TickElite()
{
	if (EliteState != ERREliteState::Alive)
	{
		return;
	}
	ARREnemy* LivingElite = Elite.Get();
	if (!IsValid(LivingElite) || LivingElite->IsDead())
	{
		if (IsValid(LivingElite))
		{
			LastEliteLocation = LivingElite->GetActorLocation();
		}
		HandleEliteGone(/*bDropChest*/ true);
		return;
	}
	LastEliteLocation = LivingElite->GetActorLocation();
	const float Health = LivingElite->GetHealth();
	const float MaxHealth = LivingElite->GetMaxHealth();
	if (Health != LastEliteHealth || MaxHealth != LastEliteMaxHealth)
	{
		LastEliteHealth = Health;
		LastEliteMaxHealth = MaxHealth;
		OnEliteHealthChanged.Broadcast(Health, MaxHealth);
	}
	UpdateLocatorTarget();
}

void URRRunFlowSubsystem::HandleEliteGone(bool bDropChest)
{
	if (EliteState == ERREliteState::Killed)
	{
		return;
	}
	EliteState = ERREliteState::Killed;
	bConsoleDone = true;
	Elite = nullptr;
	UE_LOG(LogRogueRigs, Log, TEXT("URRRunFlowSubsystem: elite %s gone at %s%s, alert resumes at %.2f."), *EliteDisplayName.ToString(), *LastEliteLocation.ToCompactString(),
		bDropChest ? TEXT(", open chest dropped") : TEXT(" (skipped, no reward)"), GetAlert());
	if (bDropChest)
	{
		DropEliteChest(LastEliteLocation);
	}
	OnEliteHealthChanged.Broadcast(0.f, LastEliteMaxHealth > 0.f ? LastEliteMaxHealth : 0.f);
	OnEliteChanged.Broadcast(nullptr, EliteDisplayName);
	BroadcastAlertIfChanged();
	UpdateLocatorTarget();
	RefreshAlertBarEvents();
}

ARRBonusChest* URRRunFlowSubsystem::DropEliteChest(const FVector& Location)
{
	UClass* ChestClass = Config.EliteChestClass ? Config.EliteChestClass.Get()
		: (Config.BonusChestClass ? Config.BonusChestClass.Get() : ARRBonusChest::StaticClass());
	if (!Grid || !ChestClass)
	{
		return nullptr;
	}
	const FIntPoint Footprint = ChestClass->GetDefaultObject<ARRBonusChest>()->GetFootprintCells();
	const FIntPoint DeathCell = Grid->GetCellAtWorld(Location);
	FIntPoint Cell = DeathCell;
	if (URRFlowFieldSubsystem* FlowField = GetWorld()->GetSubsystem<URRFlowFieldSubsystem>())
	{
		// Nearest cell (straight line) to the death cell whose whole footprint is reachable floor; none = the death cell itself.
		TSet<FIntPoint> ReachableFloor;
		GatherReachableFloor(*FlowField, ReachableFloor);
		int32 BestSquared = MAX_int32;
		const int32 Radius = RRRunFlowElite::ChestSearchRadiusCells;
		for (int32 DX = -Radius; DX <= Radius; ++DX)
		{
			for (int32 DY = -Radius; DY <= Radius; ++DY)
			{
				const int32 Squared = DX * DX + DY * DY;
				const FIntPoint Candidate(DeathCell.X + DX, DeathCell.Y + DY);
				if (Squared < BestSquared && FootprintFits(ReachableFloor, Candidate, Footprint))
				{
					BestSquared = Squared;
					Cell = Candidate;
				}
			}
		}
		if (BestSquared == MAX_int32)
		{
			UE_LOG(LogRogueRigs, Warning, TEXT("URRRunFlowSubsystem: no free %d x %d floor spot within %d cells of the elite's death; its chest lands on (%d, %d)."),
				Footprint.X, Footprint.Y, Radius, DeathCell.X, DeathCell.Y);
		}
	}

	FActorSpawnParameters Params;
	Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
	ARRBonusChest* NewChest = GetWorld()->SpawnActor<ARRBonusChest>(ChestClass, Grid->GetCellCenter(Cell.X, Cell.Y), FRotator::ZeroRotator, Params);
	if (!NewChest)
	{
		UE_LOG(LogRogueRigs, Error, TEXT("URRRunFlowSubsystem: could not spawn the elite chest %s."), *GetNameSafe(ChestClass));
		return nullptr;
	}
	EliteChest = NewChest;
	NewChest->InitializeConsole(Grid, Miner, Cell);
	NewChest->OpenAsReward(ERRUpgradeSource::Elite);
	UE_LOG(LogRogueRigs, Log, TEXT("URRRunFlowSubsystem: elite chest %s dropped open on (%d, %d) (death cell (%d, %d))."), *NewChest->GetName(), Cell.X, Cell.Y,
		DeathCell.X, DeathCell.Y);
	return NewChest;
}

//~ End cheats

bool URRRunFlowSubsystem::ResolveRunActors()
{
	UWorld* World = GetWorld();
	if (!World)
	{
		return false;
	}
	if (!IsValid(Grid))
	{
		Grid = RRWorld::FindArenaGrid(World);
	}
	if (!IsValid(Miner) || Miner->IsActorBeingDestroyed())
	{
		Miner = Cast<ARRMiner>(UGameplayStatics::GetPlayerPawn(World, 0));
		if (!Miner)
		{
			Miner = RRWorld::FindLivingMiner(World);
		}
	}
	return Grid != nullptr && Miner != nullptr;
}

void URRRunFlowSubsystem::ResolveConfig()
{
	if (bConfigResolved)
	{
		return;
	}
	bConfigResolved = true;
	if (const ARRGameMode* GameMode = GetWorld() ? GetWorld()->GetAuthGameMode<ARRGameMode>() : nullptr)
	{
		Config = GameMode->GetRunFlowConfig();
	}
}

bool URRRunFlowSubsystem::FindConsoleCell(FIntPoint& OutCell)
{
	const UClass* ConsoleClass = Config.ConsoleClass ? Config.ConsoleClass.Get() : ARRConsole::StaticClass();
	return FindObjectiveCell(ConsoleClass->GetDefaultObject<ARRConsole>(), Config.ConsoleMinDistanceCells, Config.ConsoleMaxDistanceCells,
		Config.bPreferCellsWithMarkedRocks, TEXT("console"), OutCell);
}

bool URRRunFlowSubsystem::FindObjectiveCell(const ARRConsole* Defaults, float MinCells, float MaxCells, bool bApplyMarkedRange, const TCHAR* What, FIntPoint& OutCell)
{
	if (!Grid || !Miner || !Defaults)
	{
		return false;
	}
	URRFlowFieldSubsystem* FlowField = GetWorld()->GetSubsystem<URRFlowFieldSubsystem>();
	if (!FlowField)
	{
		return false;
	}
	const FIntPoint MinerCell = Grid->GetCellAtWorld(Miner->GetActorLocation());
	const float MinSquared = FMath::Square(MinCells);
	const float MaxSquared = FMath::Square(MaxCells);
	const FIntPoint Footprint = Defaults->GetFootprintCells();

	// Reachable floor cells in the distance ring around the miner whose whole footprint is reachable floor.
	TSet<FIntPoint> ReachableFloor;
	GatherReachableFloor(*FlowField, ReachableFloor);
	TArray<FIntPoint> Ring;
	FlowField->GatherReachableCells(Ring, [MinerCell, MinSquared, MaxSquared](FIntPoint Cell, int32 Steps)
	{
		const float DistanceSquared = static_cast<float>(FMath::Square(Cell.X - MinerCell.X) + FMath::Square(Cell.Y - MinerCell.Y));
		return DistanceSquared >= MinSquared && DistanceSquared <= MaxSquared;
	}, /*bFloorOnly*/ true);
	if (Ring.IsEmpty())
	{
		return false;
	}
	TArray<FIntPoint> Candidates = Ring.FilterByPredicate([&ReachableFloor, Footprint](const FIntPoint& Cell)
	{
		return FootprintFits(ReachableFloor, Cell, Footprint);
	});
	if (Candidates.IsEmpty())
	{
		// Fallback: no spot of the ring fits the footprint; land on a ring cell anyway (the mesh may overlap blocks).
		UE_LOG(LogRogueRigs, Warning, TEXT("URRRunFlowSubsystem: no %d x %d cell spot of reachable floor %.0f to %.0f cells from the miner; %s lands on a single reachable floor cell (mesh may overlap blocks)."),
			Footprint.X, Footprint.Y, MinCells, MaxCells, What);
		Candidates = MoveTemp(Ring);
	}

	// Marked-block range: keep spots whose zone holds [MinMarkedCells, MaxMarkedCells] markable blocks; none = the nearest to the range.
	if (bApplyMarkedRange && Defaults->UsesMarkedCellRange())
	{
		const int32 MinMarked = Defaults->GetMinMarkedCells();
		const int32 MaxMarked = FMath::Max(MinMarked, Defaults->GetMaxMarkedCells());
		TArray<FIntPoint> InRange;
		TArray<FIntPoint> Nearest;
		int32 NearestGap = MAX_int32;
		int32 NearestCount = 0;
		for (const FIntPoint& Cell : Candidates)
		{
			const int32 Count = Defaults->FindMarkableCells(Grid, Cell).Num();
			const int32 Gap = Count < MinMarked ? MinMarked - Count : (Count > MaxMarked ? Count - MaxMarked : 0);
			if (Gap == 0)
			{
				InRange.Add(Cell);
			}
			else if (InRange.IsEmpty())
			{
				if (Gap < NearestGap)
				{
					NearestGap = Gap;
					NearestCount = Count;
					Nearest.Reset();
				}
				if (Gap == NearestGap)
				{
					Nearest.Add(Cell);
				}
			}
		}
		if (!InRange.IsEmpty())
		{
			Candidates = MoveTemp(InRange);
		}
		else
		{
			UE_LOG(LogRogueRigs, Warning, TEXT("URRRunFlowSubsystem: no %s spot holds %d to %d markable blocks; landing on the nearest (%d blocks)."),
				What, MinMarked, MaxMarked, NearestCount);
			Candidates = MoveTemp(Nearest);
		}
	}
	OutCell = Candidates[RandomStream.RandRange(0, Candidates.Num() - 1)];
	return true;
}

void URRRunFlowSubsystem::GatherReachableFloor(URRFlowFieldSubsystem& FlowField, TSet<FIntPoint>& OutCells)
{
	TArray<FIntPoint> Cells;
	FlowField.GatherReachableCells(Cells, [](FIntPoint Cell, int32 Steps) { return true; }, /*bFloorOnly*/ true);
	OutCells.Reset();
	OutCells.Append(Cells);
}

void URRRunFlowSubsystem::GetClearRect(FIntPoint MinCell, FIntPoint Size, int32 Margin, FIntPoint& OutMinCell, FIntPoint& OutSize) const
{
	const int32 SafeMargin = FMath::Max(Margin, 0);
	const FIntPoint GridSize = Grid ? Grid->GetGridSize() : FIntPoint(INT32_MAX, INT32_MAX);
	const FIntPoint Low(FMath::Max(MinCell.X - SafeMargin, 0), FMath::Max(MinCell.Y - SafeMargin, 0));
	const FIntPoint High(FMath::Min(MinCell.X + Size.X - 1 + SafeMargin, GridSize.X - 1), FMath::Min(MinCell.Y + Size.Y - 1 + SafeMargin, GridSize.Y - 1));
	OutMinCell = Low;
	OutSize = FIntPoint(FMath::Max(High.X - Low.X + 1, 1), FMath::Max(High.Y - Low.Y + 1, 1));
}

bool URRRunFlowSubsystem::FootprintFits(const TSet<FIntPoint>& ReachableFloor, FIntPoint Anchor, FIntPoint Footprint)
{
	return RRLandingFootprint::Fits(Anchor, Footprint, [&ReachableFloor](FIntPoint Cell) { return ReachableFloor.Contains(Cell); });
}

ARRConsole* URRRunFlowSubsystem::DropConsole()
{
	FIntPoint Cell;
	if (!FindConsoleCell(Cell))
	{
		if (!bDropFailureLogged)
		{
			bDropFailureLogged = true;
			UE_LOG(LogRogueRigs, Warning, TEXT("URRRunFlowSubsystem: no reachable floor cell %.0f to %.0f cells from the miner; console drop retried every tick."),
				Config.ConsoleMinDistanceCells, Config.ConsoleMaxDistanceCells);
		}
		return nullptr;
	}

	UClass* ConsoleClass = Config.ConsoleClass ? Config.ConsoleClass.Get() : ARRConsole::StaticClass();
	FActorSpawnParameters Params;
	Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
	ARRConsole* NewConsole = GetWorld()->SpawnActor<ARRConsole>(ConsoleClass, Grid->GetCellCenter(Cell.X, Cell.Y), FRotator::ZeroRotator, Params);
	if (!NewConsole)
	{
		UE_LOG(LogRogueRigs, Error, TEXT("URRRunFlowSubsystem: could not spawn console %s."), *GetNameSafe(ConsoleClass));
		return nullptr;
	}
	Console = NewConsole;
	NewConsole->OnConsoleStateChanged.AddUniqueDynamic(this, &URRRunFlowSubsystem::HandleConsoleStateChanged);
	NewConsole->OnConsoleProgressChanged.AddUniqueDynamic(this, &URRRunFlowSubsystem::HandleConsoleProgressChanged);
	NewConsole->OnConsoleMarkedRocksChanged.AddUniqueDynamic(this, &URRRunFlowSubsystem::HandleConsoleMarkedRocksChanged);
	NewConsole->InitializeConsole(Grid, Miner, Cell);

	UE_LOG(LogRogueRigs, Log, TEXT("URRRunFlowSubsystem: alert %.2f, console dropped on (%d, %d)."), GetAlert(), Cell.X, Cell.Y);
	PickAlertLine(FRRTextContentLibrary::AlertConsoleDropped);
	OnConsoleDropped.Broadcast(NewConsole);
	ShowBark(TEXT("console_dropped"));
	UpdateLocatorTarget();
	return NewConsole;
}

ARRBonusChest* URRRunFlowSubsystem::DropBonusChest()
{
	UClass* ChestClass = Config.BonusChestClass ? Config.BonusChestClass.Get() : ARRBonusChest::StaticClass();
	FIntPoint Cell;
	if (!FindObjectiveCell(ChestClass->GetDefaultObject<ARRBonusChest>(), Config.BonusChestMinDistanceCells, Config.BonusChestMaxDistanceCells,
		/*bApplyMarkedRange*/ false, TEXT("bonus chest"), Cell))
	{
		if (!bBonusChestFailureLogged)
		{
			bBonusChestFailureLogged = true;
			UE_LOG(LogRogueRigs, Warning, TEXT("URRRunFlowSubsystem: no reachable floor cell %.0f to %.0f cells from the miner; bonus chest drop retried every tick."),
				Config.BonusChestMinDistanceCells, Config.BonusChestMaxDistanceCells);
		}
		return nullptr;
	}

	FActorSpawnParameters Params;
	Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
	ARRBonusChest* NewChest = GetWorld()->SpawnActor<ARRBonusChest>(ChestClass, Grid->GetCellCenter(Cell.X, Cell.Y), FRotator::ZeroRotator, Params);
	if (!NewChest)
	{
		UE_LOG(LogRogueRigs, Error, TEXT("URRRunFlowSubsystem: could not spawn bonus chest %s."), *GetNameSafe(ChestClass));
		return nullptr;
	}
	BonusChest = NewChest;
	NewChest->InitializeConsole(Grid, Miner, Cell);

	UE_LOG(LogRogueRigs, Log, TEXT("URRRunFlowSubsystem: alert %.2f, bonus chest dropped on (%d, %d)."), GetAlert(), Cell.X, Cell.Y);
	PickAlertLine(FRRTextContentLibrary::AlertBonusChestDropped);
	OnBonusChestDropped.Broadcast(NewChest);
	return NewChest;
}

void URRRunFlowSubsystem::CheckExtraction()
{
	if (bExtractionReady || HasPendingObjective() || GetAlert() < 1.f)
	{
		return;
	}
	bExtractionReady = true;
	UE_LOG(LogRogueRigs, Log, TEXT("URRRunFlowSubsystem: alert full, no objective pending: extraction ready."));
	PickAlertLine(FRRTextContentLibrary::AlertExtractionReady);
	OnExtractionReady.Broadcast();
	RefreshAlertBarEvents();
	LandShuttle();
}

bool URRRunFlowSubsystem::FindShuttleCell(FIntPoint& OutCell)
{
	if (!Grid || !Miner)
	{
		return false;
	}
	URRFlowFieldSubsystem* FlowField = GetWorld()->GetSubsystem<URRFlowFieldSubsystem>();
	if (!FlowField)
	{
		return false;
	}
	const FIntPoint MinerCell = Grid->GetCellAtWorld(Miner->GetActorLocation());
	const float MinCells = FMath::Max(0.f, Config.ShuttleMinDistanceCells);
	const float MaxCells = FMath::Max(MinCells, Config.ShuttleMaxDistanceCells);
	const int32 MinSquared = FMath::CeilToInt(FMath::Square(MinCells));
	const int32 MaxSquared = FMath::FloorToInt(FMath::Square(MaxCells));

	const UClass* ShuttleClass = Config.ShuttleClass ? Config.ShuttleClass.Get() : ARRShuttle::StaticClass();
	const FIntPoint Footprint = ShuttleClass->GetDefaultObject<ARRShuttle>()->GetFootprintCells();

	// Distance, in cells, from a squared cell distance to the [Min, Max] band (0 inside it).
	auto BandGap = [MinCells, MaxCells](int32 DistanceSquared)
	{
		const float Distance = FMath::Sqrt(static_cast<float>(DistanceSquared));
		return Distance < MinCells ? MinCells - Distance : (Distance > MaxCells ? Distance - MaxCells : 0.f);
	};

	// Reachable floor cells within the band whose whole footprint is reachable floor. Fallbacks: the fitting spot nearest to the
	// band, then the reachable floor cell nearest to it (footprint ignored).
	TArray<FIntPoint> ReachableCells;
	FlowField->GatherReachableCells(ReachableCells, [](FIntPoint Cell, int32 Steps) { return true; }, /*bFloorOnly*/ true);
	TSet<FIntPoint> ReachableFloor(ReachableCells);
	TArray<FIntPoint> Candidates;
	TArray<FIntPoint> BandCells;
	FIntPoint Nearest(INDEX_NONE, INDEX_NONE);
	float NearestGap = TNumericLimits<float>::Max();
	int32 NearestSquared = -1;
	FIntPoint NearestFitting(INDEX_NONE, INDEX_NONE);
	float NearestFittingGap = TNumericLimits<float>::Max();
	int32 NearestFittingSquared = -1;
	for (const FIntPoint& Cell : ReachableCells)
	{
		const int32 DistanceSquared = FMath::Square(Cell.X - MinerCell.X) + FMath::Square(Cell.Y - MinerCell.Y);
		const float Gap = BandGap(DistanceSquared);
		if (Gap < NearestGap)
		{
			NearestGap = Gap;
			NearestSquared = DistanceSquared;
			Nearest = Cell;
		}
		const bool bInBand = DistanceSquared >= MinSquared && DistanceSquared <= MaxSquared;
		if (bInBand)
		{
			BandCells.Add(Cell);
		}
		if (!FootprintFits(ReachableFloor, Cell, Footprint))
		{
			continue;
		}
		if (Gap < NearestFittingGap)
		{
			NearestFittingGap = Gap;
			NearestFittingSquared = DistanceSquared;
			NearestFitting = Cell;
		}
		if (bInBand)
		{
			Candidates.Add(Cell);
		}
	}
	if (!Candidates.IsEmpty())
	{
		UE_LOG(LogRogueRigs, Log, TEXT("URRRunFlowSubsystem: shuttle cell: %d open %d x %d spot(s) in the %.0f to %.0f cell band (%d reachable cell(s) in it)."),
			Candidates.Num(), Footprint.X, Footprint.Y, MinCells, MaxCells, BandCells.Num());
		OutCell = Candidates[RandomStream.RandRange(0, Candidates.Num() - 1)];
		return true;
	}
	// task-376: no open footprint in the band: any reachable floor cell of the band (its rock is destroyed at landing); the out-of-band
	// fallbacks below only apply when the band has no reachable cell at all.
	if (!BandCells.IsEmpty())
	{
		UE_LOG(LogRogueRigs, Log, TEXT("URRRunFlowSubsystem: shuttle cell: no open %d x %d spot in the %.0f to %.0f cell band; one of %d reachable cell(s) of the band is picked, its blocks are destroyed at landing."),
			Footprint.X, Footprint.Y, MinCells, MaxCells, BandCells.Num());
		OutCell = BandCells[RandomStream.RandRange(0, BandCells.Num() - 1)];
		return true;
	}
	if (NearestFittingSquared >= 0)
	{
		UE_LOG(LogRogueRigs, Warning, TEXT("URRRunFlowSubsystem: no %d x %d cell spot of reachable floor %.0f to %.0f cells from the miner; shuttle lands on the nearest one outside that band (%d, %d), %.1f cells."),
			Footprint.X, Footprint.Y, MinCells, MaxCells, NearestFitting.X, NearestFitting.Y, FMath::Sqrt(static_cast<float>(NearestFittingSquared)));
		OutCell = NearestFitting;
		return true;
	}
	if (NearestSquared < 0)
	{
		return false;
	}
	UE_LOG(LogRogueRigs, Warning, TEXT("URRRunFlowSubsystem: no %d x %d cell spot of reachable floor; shuttle lands on the reachable floor cell nearest to %.0f to %.0f cells (%d, %d), %.1f cells (mesh may overlap blocks)."),
		Footprint.X, Footprint.Y, MinCells, MaxCells, Nearest.X, Nearest.Y, FMath::Sqrt(static_cast<float>(NearestSquared)));
	OutCell = Nearest;
	return true;
}

ARRShuttle* URRRunFlowSubsystem::LandShuttle()
{
	if (Shuttle || bRunEnded)
	{
		return Shuttle;
	}
	FIntPoint Cell;
	if (!FindShuttleCell(Cell))
	{
		if (!bShuttleFailureLogged)
		{
			bShuttleFailureLogged = true;
			UE_LOG(LogRogueRigs, Warning, TEXT("URRRunFlowSubsystem: no reachable floor cell for the shuttle; landing retried every tick."));
		}
		return nullptr;
	}

	UClass* ShuttleClass = Config.ShuttleClass ? Config.ShuttleClass.Get() : ARRShuttle::StaticClass();
	// task-372-01: the blocks under the landing footprint are destroyed before the extractor is spawned (FindShuttleCell picks
	// an open footprint when one exists, so this usually finds nothing; the fallback cell may overlap blocks).
	const FIntPoint Size = RRLandingFootprint::ClampSize(ShuttleClass->GetDefaultObject<ARRShuttle>()->GetFootprintCells());
	const URRRunSubsystem* Run = URRRunSubsystem::Get(this);
	// task-376: the clear rectangle is the footprint plus the ARRShuttle margin, clamped to the grid.
	FIntPoint ClearMin, ClearSize;
	GetClearRect(RRLandingFootprint::GetMinCell(Cell, Size), Size, ShuttleClass->GetDefaultObject<ARRShuttle>()->GetClearMarginCells(), ClearMin, ClearSize);
	Grid->ClearExtractorFootprint(ClearMin, ClearSize,
		FString::Printf(TEXT("extraction landing on (%d, %d), run level %d"), Cell.X, Cell.Y, Run ? Run->GetLevelIndex() : 0));

	FActorSpawnParameters Params;
	Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
	ARRShuttle* NewShuttle = GetWorld()->SpawnActor<ARRShuttle>(ShuttleClass, Grid->GetCellCenter(Cell.X, Cell.Y), FRotator::ZeroRotator, Params);
	if (!NewShuttle)
	{
		UE_LOG(LogRogueRigs, Error, TEXT("URRRunFlowSubsystem: could not spawn shuttle %s."), *GetNameSafe(ShuttleClass));
		return nullptr;
	}
	Shuttle = NewShuttle;
	NewShuttle->OnShuttleCountdownChanged.AddUniqueDynamic(this, &URRRunFlowSubsystem::HandleShuttleCountdownChanged);
	NewShuttle->OnShuttleFinished.AddUniqueDynamic(this, &URRRunFlowSubsystem::HandleShuttleFinished);

	const float CheatCountdown = GetDefault<URRCheatSettings>()->ShuttleCountdownOverride;
	const float Countdown = CheatCountdown > 0.f ? CheatCountdown : Config.ShuttleCountdownSeconds;
	// One countdown subtitle per countdown start (OnShuttleCountdown fires every frame): shown before the first countdown event.
	PickAlertLine(FRRTextContentLibrary::AlertShuttleCountdown);
	NewShuttle->InitializeShuttle(Grid, Miner, Cell, Countdown);
	OnShuttleLanded.Broadcast(NewShuttle);
	ShowBark(TEXT("shuttle_landed"));
	UpdateLocatorTarget();
	RefreshAlertBarEvents();
	return NewShuttle;
}

ARRShuttle* URRRunFlowSubsystem::GetArrivalShuttle() const
{
	return IsValid(ArrivalShuttle) ? ArrivalShuttle.Get() : nullptr;
}

void URRRunFlowSubsystem::TickArrival()
{
	if (!bArrivalEnabled)
	{
		return;
	}
	if (!bArrivalPlaced)
	{
		ResolveConfig();
		if (!ResolveRunActors())
		{
			return;
		}
		PlaceArrivalShuttle();
	}
	// No fade awaited: the level plays (this subsystem does not tick while paused), the arrival takes off now.
	if (bArrivalPlaced && !bArrivalWaitsForFade && !bArrivalTakeoffStarted)
	{
		StartArrivalTakeoff(TEXT("level start"));
	}
}

ARRShuttle* URRRunFlowSubsystem::PlaceArrivalShuttle()
{
	if (bArrivalPlaced || !bArrivalEnabled)
	{
		return GetArrivalShuttle();
	}
	ResolveConfig();
	if (!ResolveRunActors())
	{
		return nullptr;
	}
	bArrivalPlaced = true;

	UClass* ShuttleClass = Config.ShuttleClass ? Config.ShuttleClass.Get() : ARRShuttle::StaticClass();
	const FIntPoint Size = RRLandingFootprint::ClampSize(ShuttleClass->GetDefaultObject<ARRShuttle>()->GetFootprintCells());
	const FIntPoint StartCell = Grid->GetCellAtWorld(Miner->GetActorLocation());

	// Screen up (camera yaw) in grid space, snapped to the nearest grid axis.
	const FVector Up = Grid->GetActorTransform().InverseTransformVectorNoScale(Miner->GetScreenUpDirection());
	const FIntPoint Step = FMath::Abs(Up.X) >= FMath::Abs(Up.Y) ? FIntPoint(Up.X >= 0.f ? 1 : -1, 0) : FIntPoint(0, Up.Y >= 0.f ? 1 : -1);

	// Footprint: its nearest row ArrivalDistanceCells from the start cell along Step, centred on the start cell across it.
	const int32 Distance = FMath::Max(1, Config.ArrivalDistanceCells);
	auto MinAlong = [Distance](int32 Start, int32 Dir, int32 Extent)
	{
		return Dir > 0 ? Start + Distance : (Dir < 0 ? Start - Distance - (Extent - 1) : Start - (Extent - 1) / 2);
	};
	const FIntPoint MinCell(MinAlong(StartCell.X, Step.X, Size.X), MinAlong(StartCell.Y, Step.Y, Size.Y));
	const FIntPoint Anchor = MinCell + FIntPoint((Size.X - 1) / 2, (Size.Y - 1) / 2);

	TArray<FIntPoint> FootprintCells;
	RRLandingFootprint::GetCells(Anchor, Size, FootprintCells);
	int32 BlockCells = 0;
	for (const FIntPoint& Cell : FootprintCells)
	{
		BlockCells += Grid->IsBlockCell(Cell) ? 1 : 0;
	}
	// task-372-01: the blocks under the footprint are destroyed before the extractor is spawned (drops at rest, no barrel blast).
	if (bArrivalClearsFootprint)
	{
		const URRRunSubsystem* Run = URRRunSubsystem::Get(this);
		FIntPoint ClearMin, ClearSize;
		GetClearRect(MinCell, Size, ShuttleClass->GetDefaultObject<ARRShuttle>()->GetClearMarginCells(), ClearMin, ClearSize);
		Grid->ClearExtractorFootprint(ClearMin, ClearSize, FString::Printf(TEXT("arrival, run level %d"), Run ? Run->GetLevelIndex() : 0));
	}

	FActorSpawnParameters Params;
	Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
	ARRShuttle* NewArrival = GetWorld()->SpawnActor<ARRShuttle>(ShuttleClass, RRLandingFootprint::GetCenter(Grid, Anchor, Size), FRotator::ZeroRotator, Params);
	if (!NewArrival)
	{
		UE_LOG(LogRogueRigs, Error, TEXT("URRRunFlowSubsystem: could not spawn the arrival extractor %s."), *GetNameSafe(ShuttleClass));
		return nullptr;
	}
	ArrivalShuttle = NewArrival;
	NewArrival->InitializeArrival(Grid, Anchor);

	// A level transition running or fading in: the takeoff waits for the end of the fade in; otherwise it starts when the level plays.
	URRRunTransitionSubsystem* Transition = URRRunTransitionSubsystem::Get(this);
	bArrivalWaitsForFade = Transition && (Transition->GetPhase() != ERRRunTransitionPhase::None || Transition->GetScreenFade() == ERRTransitionFade::FadingIn);
	if (bArrivalWaitsForFade)
	{
		ArrivalFadeSource = Transition;
		Transition->OnScreenFadeFinished.AddUniqueDynamic(this, &URRRunFlowSubsystem::HandleScreenFadeFinished);
	}
	UE_LOG(LogRogueRigs, Log, TEXT("URRRunFlowSubsystem: arrival extractor %s placed on (%d, %d), footprint %d x %d from (%d, %d), start cell (%d, %d), screen up (%d, %d), %d block cells under it, frame %llu; takeoff %s."),
		*NewArrival->GetName(), Anchor.X, Anchor.Y, Size.X, Size.Y, MinCell.X, MinCell.Y, StartCell.X, StartCell.Y, Step.X, Step.Y, BlockCells, GFrameCounter,
		bArrivalWaitsForFade ? TEXT("waits for the fade in") : TEXT("when the level plays"));
	return NewArrival;
}

bool URRRunFlowSubsystem::SetArrivalShuttleHidden(bool bHidden, const TCHAR* Reason)
{
	ARRShuttle* Arrival = GetArrivalShuttle();
	if (!Arrival)
	{
		return false;
	}
	Arrival->SetActorHiddenInGame(bHidden);
	UE_LOG(LogRogueRigs, Log, TEXT("URRRunFlowSubsystem: arrival extractor %s %s at %s (%s), frame %llu."), *Arrival->GetName(), bHidden ? TEXT("hidden") : TEXT("shown"),
		*Arrival->GetActorLocation().ToCompactString(), Reason, GFrameCounter);
	return true;
}

void URRRunFlowSubsystem::StartArrivalTakeoff(const TCHAR* Trigger)
{
	StopWaitingForArrivalFade();
	if (bArrivalTakeoffStarted)
	{
		return;
	}
	bArrivalTakeoffStarted = true;
	ARRShuttle* Arrival = GetArrivalShuttle();
	if (!Arrival)
	{
		return;
	}
	// Controls: the controller ignores gameplay input only while a level is loading (ARRPlayerController::IsGameplayInputHeld).
	const URRRunTransitionSubsystem* Transition = URRRunTransitionSubsystem::Get(this);
	const UWorld* World = GetWorld();
	UE_LOG(LogRogueRigs, Log, TEXT("URRRunFlowSubsystem: arrival extractor %s takeoff started on (%d, %d) (trigger: %s), frame %llu; world %s, controls %s, miner %s."),
		*Arrival->GetName(), Arrival->GetCell().X, Arrival->GetCell().Y, Trigger, GFrameCounter, World && World->IsPaused() ? TEXT("paused") : TEXT("playing"),
		Transition && Transition->IsLevelLoading() ? TEXT("held") : TEXT("free"), Miner ? *Miner->GetActorLocation().ToCompactString() : TEXT("none"));
	Arrival->StartTakeoff();
}

void URRRunFlowSubsystem::StopWaitingForArrivalFade()
{
	bArrivalWaitsForFade = false;
	if (URRRunTransitionSubsystem* Transition = ArrivalFadeSource.Get())
	{
		Transition->OnScreenFadeFinished.RemoveDynamic(this, &URRRunFlowSubsystem::HandleScreenFadeFinished);
	}
	ArrivalFadeSource.Reset();
}

void URRRunFlowSubsystem::HandleScreenFadeFinished(ERRTransitionFade Fade)
{
	if (Fade == ERRTransitionFade::FadingIn && bArrivalWaitsForFade)
	{
		StartArrivalTakeoff(TEXT("fade in finished"));
	}
}

bool URRRunFlowSubsystem::EndRun(bool bSuccess)
{
	if (bRunEnded)
	{
		return false;
	}
	ResolveRunActors();
	if (Miner && Miner->IsDead())
	{
		return false;
	}
	bRunEnded = true;
	bRunSucceeded = bSuccess;
	// Run log (sys-run-log): the level entry is captured before the ore moves and before the intermission advances the run level.
	if (URRRunLogSubsystem* RunLog = URRRunLogSubsystem::Get(this))
	{
		RunLog->HandleLevelEnded(GetWorld(), bSuccess ? ERRRunLevelOutcome::Extracted : ERRRunLevelOutcome::MissedShuttle);
	}
	// Run-lost recap (death-screen gdd): the Duskite held when the shuttle left, read before the loss empties the carried ore.
	const int32 DuskiteHeld = CarriedOre + GetSecuredOre();
	// Ore before the end event, so an end screen bound to OnRunEnded reads the final counts.
	if (bSuccess)
	{
		SecureCarriedOre();
	}
	else
	{
		LoseCarriedOre(TEXT("shuttle missed"));
	}

	// The end screen wins over a pending or open level-up offer: close it (it unpauses) before pausing for the end.
	if (URRLevelUpComponent* LevelUp = Miner ? Miner->FindComponentByClass<URRLevelUpComponent>() : nullptr)
	{
		LevelUp->CancelChoices();
	}
	EnterEndPause();

	// Success: the miner and his drone disappear and the extractor takes off behind the end screen (it ticks while paused, task-370-01).
	if (bSuccess)
	{
		if (Miner)
		{
			Miner->HideForExtraction();
		}
		if (IsValid(Shuttle))
		{
			Shuttle->StartTakeoff();
		}
	}

	// A success during a run (task-206-03, task-317-01) opens the stats screen instead of the success end screen; on the last level
	// the stats screen's button calls ShowRunWonEndScreen.
	URRRunTransitionSubsystem* Transition = bSuccess ? URRRunTransitionSubsystem::Get(this) : nullptr;
	if (Transition && Transition->HandleLevelExtracted(Miner))
	{
		UE_LOG(LogRogueRigs, Log, TEXT("URRRunFlowSubsystem: level ended, miner extracted: stats screen (no end screen yet)%s."), Transition->IsRunWon() ? TEXT(", run won") : TEXT(""));
		UpdateLocatorTarget();
		return true;
	}

	UE_LOG(LogRogueRigs, Log, TEXT("URRRunFlowSubsystem: run ended, %s."), bSuccess ? (Transition && Transition->IsRunWon() ? TEXT("miner extracted, run won") : TEXT("miner extracted"))
		: TEXT("shuttle missed, run lost"));
	OnRunEnded.Broadcast(bSuccess);
	// Missed shuttle (death-screen gdd Q9): the run-lost screen, with its own title and subtitle.
	if (!bSuccess)
	{
		if (URRRunLostSubsystem* RunLost = URRRunLostSubsystem::Get(this))
		{
			RunLost->ShowShuttleMissed(DuskiteHeld);
		}
	}
	UpdateLocatorTarget();
	return true;
}

bool URRRunFlowSubsystem::ShowRunWonEndScreen()
{
	if (!bRunEnded || !bRunSucceeded)
	{
		return false;
	}
	// The end screen ore line reads GetSecuredOre, the balance held, the same figure as the stats screen Total Ore (task-391-04).
	UE_LOG(LogRogueRigs, Log, TEXT("URRRunFlowSubsystem: run ended, miner extracted, run won (after the stats screen): secured ore balance %d (ore secured by this extraction %d), console marked rocks %d/%d."),
		GetSecuredOre(), ExtractionSecuredOre, Console ? Console->GetMarkedRockCount() : -1, Console ? Console->GetInitialMarkedRockCount() : -1);
	// Run end of a won run: Riftstone credit x 1.2, save slot written (task-593-01, task-593-03).
	CreditRiftstoneAtRunEnd(/*bRunWon*/ true, TEXT("run won"));
	OnRunEnded.Broadcast(true);
	return true;
}

void URRRunFlowSubsystem::RestartLevel()
{
	UWorld* World = GetWorld();
	if (!World)
	{
		return;
	}
	// Run lost or won (task-206-03): the restart begins a new run at level 1.
	if (URRRunSubsystem* Run = URRRunSubsystem::Get(this))
	{
		Run->ResetRun();
	}
	const FString LevelName = UGameplayStatics::GetCurrentLevelName(World, true);
	UE_LOG(LogRogueRigs, Log, TEXT("URRRunFlowSubsystem: restarting level %s."), *LevelName);
	UGameplayStatics::OpenLevel(World, FName(*LevelName));
}

bool URRRunFlowSubsystem::ReturnToMainMenu()
{
	UWorld* World = GetWorld();
	if (!World)
	{
		UE_LOG(LogRogueRigs, Warning, TEXT("URRRunFlowSubsystem: back to the main menu refused (no world)."));
		return false;
	}
	const FString& MapName = GetDefault<URRRunSettings>()->MainMenuMapName;
	if (MapName.IsEmpty())
	{
		UE_LOG(LogRogueRigs, Warning, TEXT("URRRunFlowSubsystem: back to the main menu refused (URRRunSettings::MainMenuMapName is empty)."));
		return false;
	}
	// Run won (task-390-01), run lost (task-484) or pause menu Exit: the run ends here, so the next New Run begins level 1 with no secured ore.
	if (URRRunSubsystem* Run = URRRunSubsystem::Get(this))
	{
		// Pause menu Exit ends a run still in progress as a lost run; after the run-lost or run-won screen the end is already recorded.
		URRSaveSubsystem* Save = URRSaveSubsystem::Get(this);
		if (Save && Run->IsRunInProgress() && !Save->IsRunEndRecorded())
		{
			CreditRiftstoneAtRunEnd(/*bRunWon*/ false, TEXT("pause menu Exit"));
		}
		Run->ResetRun();
	}
	UE_LOG(LogRogueRigs, Log, TEXT("URRRunFlowSubsystem: run ended: back to the main menu, opening %s."), *MapName);
	UGameplayStatics::OpenLevel(World, FName(*MapName));
	return true;
}

void URRRunFlowSubsystem::ResetForNextLevel()
{
	// task-388-01: the opening effects are spawned into the world by BP_BonusChest, not owned by the chest; the world is paused
	// behind the cards screen, so they would resume in the next level. Remove them (and the inner light) before the chest goes.
	const int32 ChestEffectsCleared = IsValid(BonusChest) ? BonusChest->ClearOpeningEffects() : 0;
	UE_LOG(LogRogueRigs, Log, TEXT("URRRunFlowSubsystem: chest effects cleared for the next level: %d (chest %s)."), ChestEffectsCleared,
		IsValid(BonusChest) ? (BonusChest->IsComplete() ? TEXT("opened") : TEXT("not opened")) : TEXT("none"));
	if (IsValid(EliteChest))
	{
		EliteChest->ClearOpeningEffects();
	}
	for (AActor* Objective : TArray<AActor*>{ Console.Get(), BonusChest.Get(), Shuttle.Get(), ArrivalShuttle.Get(), Elite.Get(), EliteChest.Get() })
	{
		if (IsValid(Objective))
		{
			Objective->Destroy();
		}
	}
	Console = nullptr;
	BonusChest = nullptr;
	Elite = nullptr;
	EliteChest = nullptr;
	EliteState = ERREliteState::None;
	EliteKindIndex = INDEX_NONE;
	EliteDisplayName = FText::GetEmpty();
	LastEliteHealth = -1.f;
	LastEliteMaxHealth = -1.f;
	bObjectiveIsElite = false;
	bEliteDropFailureLogged = false;
	Shuttle = nullptr;
	// The next level places its own arrival (URRRunTransitionSubsystem::PlaceMinerAtStart).
	StopWaitingForArrivalFade();
	ArrivalShuttle = nullptr;
	bArrivalPlaced = false;
	bArrivalTakeoffStarted = false;
	AlertSeconds = 0.f;
	KillCount = 0;
	LastBroadcastAlert = -1.f;
	bLastBroadcastPaused = false;
	bConsoleTriggered = false;
	bConsoleDone = false;
	bExtractionReady = false;
	bBonusChestFailureLogged = false;
	bRunEnded = false;
	bRunSucceeded = false;
	bShuttleFailureLogged = false;
	bDropFailureLogged = false;
	CarriedOre = 0;
	ExtractionSecuredOre = 0;
	bCarriedOreClosed = false;
	DoneHordePositions.Reset();
	AlertBarEvents.Reset();
	bAlertBarEventsSent = false;
	LastLocatorTarget = ERRLocatorTarget::None;
	UE_LOG(LogRogueRigs, Log, TEXT("URRRunFlowSubsystem: reset for the next level in the same world (objectives removed, alert 0)."));
}

void URRRunFlowSubsystem::EnterEndPause()
{
	APlayerController* Controller = UGameplayStatics::GetPlayerController(GetWorld(), 0);
	if (!Controller)
	{
		return;
	}
	// Standard pause: actors, timers and this subsystem stop (robots, auto-fire); the controller and UMG keep running.
	RRInputModes::PauseWithUICursor(*Controller);
}

void URRRunFlowSubsystem::HandleShuttleCountdownChanged(ARRShuttle* InShuttle, float RemainingSeconds)
{
	if (InShuttle == Shuttle)
	{
		OnShuttleCountdown.Broadcast(RemainingSeconds, InShuttle->GetActorLocation());
	}
}

void URRRunFlowSubsystem::HandleShuttleFinished(ARRShuttle* InShuttle, bool bExtracted)
{
	if (InShuttle == Shuttle)
	{
		EndRun(bExtracted);
	}
}

void URRRunFlowSubsystem::BroadcastAlertIfChanged()
{
	const float Alert = GetAlert();
	const bool bPaused = HasPendingObjective();
	if (Alert == LastBroadcastAlert && bPaused == bLastBroadcastPaused)
	{
		return;
	}
	LastBroadcastAlert = Alert;
	bLastBroadcastPaused = bPaused;
	OnAlertChanged.Broadcast(Alert, bPaused);
}

float URRRunFlowSubsystem::GetAlertGainMultiplier() const
{
	const float Multiplier = GetDefault<URRCheatSettings>()->AlertSpeedMultiplier;
	return Multiplier > 0.f ? Multiplier : 1.f;
}

void URRRunFlowSubsystem::HandleConsoleStateChanged(ARRConsole* InConsole, ERRConsoleState NewState)
{
	if (InConsole != Console)
	{
		return;
	}
	const bool bJustHacked = NewState == ERRConsoleState::Complete && !bConsoleDone;
	if (bJustHacked)
	{
		bConsoleDone = true;
		UE_LOG(LogRogueRigs, Log, TEXT("URRRunFlowSubsystem: console hacked, alert resumes at %.2f."), GetAlert());
		ShowBark(TEXT("console_hacked"));
	}
	OnObjectiveChanged.Broadcast(InConsole, NewState, InConsole->GetMarkedRockCount(), InConsole->GetInitialMarkedRockCount());
	BroadcastAlertIfChanged();
	UpdateLocatorTarget();
	RefreshAlertBarEvents();
}

void URRRunFlowSubsystem::HandleConsoleProgressChanged(ARRConsole* InConsole, float Progress, bool bHacking)
{
	if (InConsole == Console)
	{
		OnObjectiveProgressChanged.Broadcast(Progress, bHacking);
	}
}

void URRRunFlowSubsystem::HandleConsoleMarkedRocksChanged(ARRConsole* InConsole, int32 Remaining, int32 Total)
{
	if (InConsole == Console)
	{
		OnObjectiveChanged.Broadcast(InConsole, InConsole->GetConsoleState(), Remaining, Total);
	}
}

void URRRunFlowSubsystem::ShowBark(const TCHAR* TriggerId)
{
	if (URRSubtitleSubsystem* Subtitles = URRSubtitleSubsystem::Get(this))
	{
		Subtitles->ShowBark(FName(TriggerId));
	}
}

void URRRunFlowSubsystem::PickAlertLine(const TCHAR* EventId)
{
	if (URRSubtitleSubsystem* Subtitles = URRSubtitleSubsystem::Get(this))
	{
		Subtitles->ShowAlertLine(FName(EventId));
	}
	else if (URRTextContentSubsystem* TextContent = URRTextContentSubsystem::Get(this))
	{
		FText Unused;
		TextContent->GetAlertLine(FName(EventId), Unused);
	}
}

void URRRunFlowSubsystem::RegisterMiner(ARRMiner* InMiner)
{
	if (!IsValid(InMiner))
	{
		return;
	}
	if (!IsValid(Miner) || Miner->IsActorBeingDestroyed())
	{
		Miner = InMiner;
	}
	InMiner->OnDeath.AddUniqueDynamic(this, &URRRunFlowSubsystem::HandleMinerDeath);
	OnMinerRegistered.Broadcast(InMiner);
}

int32 URRRunFlowSubsystem::GetSecuredOre() const
{
	const URROreBankSubsystem* Bank = URROreBankSubsystem::Get(this);
	return Bank ? Bank->GetSecuredOre() : LocalSecuredOre;
}

bool URRRunFlowSubsystem::AddCarriedOre(int32 Amount)
{
	if (Amount <= 0 || bCarriedOreClosed)
	{
		UE_LOG(LogRogueRigs, Verbose, TEXT("URRRunFlowSubsystem: %d ore refused (%s)."), Amount, bCarriedOreClosed ? TEXT("run ended or miner dead") : TEXT("not positive"));
		return false;
	}
	CarriedOre += Amount;
	UE_LOG(LogRogueRigs, Verbose, TEXT("URRRunFlowSubsystem: +%d ore, carried %d."), Amount, CarriedOre);
	OnOreChanged.Broadcast(CarriedOre, GetSecuredOre());
	return true;
}

bool URRRunFlowSubsystem::SpendOre(int32 Amount)
{
	if (Amount <= 0 || !CanSpendOre(Amount))
	{
		UE_LOG(LogRogueRigs, Verbose, TEXT("URRRunFlowSubsystem: spending %d ore refused (spendable %d)."), Amount, GetSpendableOre());
		return false;
	}
	const int32 FromCarried = FMath::Min(Amount, CarriedOre);
	const int32 FromSecured = Amount - FromCarried;
	CarriedOre -= FromCarried;
	int32 Secured = GetSecuredOre();
	if (FromSecured > 0)
	{
		if (URROreBankSubsystem* Bank = URROreBankSubsystem::Get(this))
		{
			Secured = Bank->RemoveSecuredOre(FromSecured);
		}
		else
		{
			LocalSecuredOre -= FromSecured;
			Secured = LocalSecuredOre;
		}
	}
	UE_LOG(LogRogueRigs, Log, TEXT("URRRunFlowSubsystem: %d ore spent (%d carried, %d secured), carried %d, secured %d."), Amount, FromCarried, FromSecured, CarriedOre, Secured);
	OnOreChanged.Broadcast(CarriedOre, Secured);
	return true;
}

void URRRunFlowSubsystem::GrantStartingOre(int32 Amount)
{
	if (Amount <= 0)
	{
		return;
	}
	int32 Secured = 0;
	if (URROreBankSubsystem* Bank = URROreBankSubsystem::Get(this))
	{
		Secured = Bank->AddSecuredOre(Amount);
	}
	else
	{
		LocalSecuredOre += Amount;
		Secured = LocalSecuredOre;
	}
	UE_LOG(LogRogueRigs, Log, TEXT("URRRunFlowSubsystem: starting Duskite %d granted, secured %d."), Amount, Secured);
	OnOreChanged.Broadcast(CarriedOre, Secured);
}

int32 URRRunFlowSubsystem::GetRiftstoneRunStock() const
{
	const URROreBankSubsystem* Bank = URROreBankSubsystem::Get(this);
	return Bank ? Bank->GetRiftstoneRunStock() : LocalRiftstone;
}

void URRRunFlowSubsystem::AddRiftstone(int32 Amount)
{
	if (Amount <= 0)
	{
		return;
	}
	int32 Stock = 0;
	if (URROreBankSubsystem* Bank = URROreBankSubsystem::Get(this))
	{
		Stock = Bank->AddRiftstone(Amount);
	}
	else
	{
		LocalRiftstone += Amount;
		Stock = LocalRiftstone;
	}
	UE_LOG(LogRogueRigs, Verbose, TEXT("URRRunFlowSubsystem: +%d Riftstone, run stock %d."), Amount, Stock);
	OnRiftstoneChanged.Broadcast(Stock);
}

int32 URRRunFlowSubsystem::ComputeRiftstoneCredit(int32 Stock, bool bRunWon)
{
	const URRRunSettings* Settings = GetDefault<URRRunSettings>();
	const double Factor = bRunWon ? Settings->RiftstoneWonMultiplier : Settings->RiftstoneKeptOnLoss;
	return FMath::Max(0, FMath::FloorToInt32(static_cast<double>(FMath::Max(0, Stock)) * Factor + 1e-6));
}

int32 URRRunFlowSubsystem::CreditRiftstoneAtRunEnd(bool bRunWon, const TCHAR* Reason)
{
	URRSaveSubsystem* Save = URRSaveSubsystem::Get(this);
	if (LastRiftstoneCredit != INDEX_NONE && (!Save || Save->IsRunEndRecorded()))
	{
		return LastRiftstoneCredit;
	}
	const int32 Stock = GetRiftstoneRunStock();
	const int32 Credit = ComputeRiftstoneCredit(Stock, bRunWon);
	const bool bRecorded = Save && Save->RecordRunEnd(bRunWon, Credit, Reason);
	LastRiftstoneCredit = Credit;
	UE_LOG(LogRogueRigs, Log, TEXT("URRRunFlowSubsystem: run end (%s, %s): Riftstone run stock %d, credit %d (%s)."), bRunWon ? TEXT("won") : TEXT("lost"),
		Reason, Stock, Credit, bRecorded ? TEXT("added to the save slot") : TEXT("no save slot loaded or already recorded"));
	return Credit;
}

void URRRunFlowSubsystem::SecureCarriedOre()
{
	bCarriedOreClosed = true;
	const int32 Amount = CarriedOre;
	if (Amount <= 0)
	{
		return;
	}
	CarriedOre = 0;
	ExtractionSecuredOre += Amount;
	int32 Secured = 0;
	if (URROreBankSubsystem* Bank = URROreBankSubsystem::Get(this))
	{
		Secured = Bank->AddSecuredOre(Amount);
	}
	else
	{
		LocalSecuredOre += Amount;
		Secured = LocalSecuredOre;
	}
	UE_LOG(LogRogueRigs, Log, TEXT("URRRunFlowSubsystem: extraction secured %d ore, secured %d."), Amount, Secured);
	OnOreChanged.Broadcast(CarriedOre, Secured);
}

void URRRunFlowSubsystem::LoseCarriedOre(const TCHAR* Reason)
{
	bCarriedOreClosed = true;
	const int32 Lost = CarriedOre;
	if (Lost <= 0)
	{
		return;
	}
	CarriedOre = 0;
	UE_LOG(LogRogueRigs, Log, TEXT("URRRunFlowSubsystem: %s, %d carried ore lost."), Reason, Lost);
	OnOreChanged.Broadcast(CarriedOre, GetSecuredOre());
}

void URRRunFlowSubsystem::HandleMinerDeath(AActor* DeathInstigator)
{
	// Run-lost recap (death-screen gdd): the Duskite held at death, read before the death empties the carried ore.
	const int32 DuskiteHeld = CarriedOre + GetSecuredOre();
	LoseCarriedOre(TEXT("miner died"));
	if (URRRunLostSubsystem* RunLost = URRRunLostSubsystem::Get(this))
	{
		RunLost->BeginDeathSequence(DuskiteHeld);
	}
}

void URRRunFlowSubsystem::RegisterSpawner(ARREnemySpawner* InSpawner)
{
	if (!IsValid(InSpawner) || Spawner.IsValid())
	{
		return;
	}
	Spawner = InSpawner;
	DoneHordePositions.Reset();
	InSpawner->OnHordeIncoming.AddUniqueDynamic(this, &URRRunFlowSubsystem::HandleHordeIncoming);
	InSpawner->OnHordeLull.AddUniqueDynamic(this, &URRRunFlowSubsystem::HandleHordeLull);
	InSpawner->OnHordeStarted.AddUniqueDynamic(this, &URRRunFlowSubsystem::HandleHordeStarted);
	InSpawner->OnHordeFinished.AddUniqueDynamic(this, &URRRunFlowSubsystem::HandleHordeFinished);
	InSpawner->OnHordeGaugeChanged.AddUniqueDynamic(this, &URRRunFlowSubsystem::HandleHordeGaugeChanged);
	OnSpawnerRegistered.Broadcast(InSpawner);
	RefreshAlertBarEvents();
}

const TArray<FRRAlertBarEvent>& URRRunFlowSubsystem::GetAlertBarEvents()
{
	if (!bAlertBarEventsSent)
	{
		RefreshAlertBarEvents();
	}
	return AlertBarEvents;
}

void URRRunFlowSubsystem::RefreshAlertBarEvents()
{
	TArray<FRRAlertBarEvent> Events;
	ComputeAlertBarEvents(this, Spawner.Get(), DoneHordePositions, Events);
	if (bAlertBarEventsSent && !FRRAlertBarEvent::ListsDiffer(Events, AlertBarEvents, Config.AlertEventPositionTolerance))
	{
		return;
	}
	AlertBarEvents = MoveTemp(Events);
	bAlertBarEventsSent = true;
	OnAlertBarEventsChanged.Broadcast(AlertBarEvents);
}

float URRRunFlowSubsystem::EstimateBarPosition(float Alert, float SecondsUntil, float AlertFillSeconds)
{
	const float Current = FMath::Clamp(Alert, 0.f, 1.f);
	return FMath::Clamp(Current + FMath::Max(SecondsUntil, 0.f) / FMath::Max(AlertFillSeconds, 1.f), Current, 1.f);
}

void URRRunFlowSubsystem::ComputeAlertBarEvents(const URRRunFlowSubsystem* RunFlow, const ARREnemySpawner* InSpawner, TMap<int32, float>& InOutDoneHordePositions, TArray<FRRAlertBarEvent>& OutEvents)
{
	OutEvents.Reset();
	static const FRRRunFlowConfig DefaultConfig;
	const FRRRunFlowConfig& RunConfig = RunFlow ? RunFlow->GetConfig() : DefaultConfig;
	const float Alert = RunFlow ? RunFlow->GetAlert() : 0.f;

	FRRAlertBarEvent& ConsoleIcon = OutEvents.AddDefaulted_GetRef();
	if (RunFlow && RunFlow->IsEliteObjective())
	{
		// Elite level (task-555): the letter E at the elite threshold replaces the console C; done once the elite is gone.
		ConsoleIcon.Type = ERRAlertBarEventType::Elite;
		ConsoleIcon.Position = FMath::Clamp(RunConfig.EliteAlertThreshold, 0.f, 1.f);
		ConsoleIcon.bDone = RunFlow->GetEliteState() == ERREliteState::Killed || RunFlow->IsExtractionReady();
	}
	else
	{
		ConsoleIcon.Type = ERRAlertBarEventType::Console;
		ConsoleIcon.Position = FMath::Clamp(RunConfig.ConsoleAlertThreshold, 0.f, 1.f);
		const ARRConsole* RunConsole = RunFlow ? RunFlow->GetConsole() : nullptr;
		ConsoleIcon.bDone = (RunConsole && RunConsole->GetConsoleState() == ERRConsoleState::Complete) || (RunFlow && RunFlow->IsExtractionReady());
	}

	// Bonus chest (optional): at its threshold, done once hacked; no icon when the chest is disabled (threshold 0).
	if (RunConfig.BonusChestAlertThreshold > 0.f)
	{
		FRRAlertBarEvent& ChestIcon = OutEvents.AddDefaulted_GetRef();
		ChestIcon.Type = ERRAlertBarEventType::BonusChest;
		ChestIcon.Position = FMath::Clamp(RunConfig.BonusChestAlertThreshold, 0.f, 1.f);
		const ARRBonusChest* Chest = RunFlow ? RunFlow->GetBonusChest() : nullptr;
		ChestIcon.bDone = Chest && Chest->IsComplete();
	}

	if (InSpawner && InSpawner->UsesHordeGauge())
	{
		// Kill gauge (task-544): one single "!" at half of the console mark until the bar reaches it; then the gauge under the bar
		// replaces it (no horde mark on the bar any more).
		if (InSpawner->GetHordeGaugeState() == ERRHordeGaugeState::Hidden)
		{
			FRRAlertBarEvent& HordeIcon = OutEvents.AddDefaulted_GetRef();
			HordeIcon.Type = ERRAlertBarEventType::Horde;
			HordeIcon.Index = 0;
			HordeIcon.bDone = false;
			HordeIcon.Position = InSpawner->GetHordeGaugeStartAlert();
		}
	}
	else if (InSpawner && InSpawner->IsDirectorEnabled())
	{
		const bool bAlertTrigger = InSpawner->GetHordeTrigger() == ERRHordeTrigger::Alert;
		const int32 ActiveHorde = InSpawner->GetActiveHorde();
		for (int32 Index = 0; Index < InSpawner->GetHordeCount(); ++Index)
		{
			// One horde mark at a time (task-525): the first horde whose front is not over (state Done, the same moment kills start
			// adding alert); its mark goes when the front ends and the next horde's appears; none after the last.
			const ERRHordeState State = InSpawner->GetHordeState(Index);
			if (State == ERRHordeState::Done)
			{
				continue;
			}
			FRRAlertBarEvent& HordeIcon = OutEvents.AddDefaulted_GetRef();
			HordeIcon.Type = ERRAlertBarEventType::Horde;
			HordeIcon.Index = Index;
			HordeIcon.bDone = State == ERRHordeState::Spawning || State == ERRHordeState::Done;
			const float ConsoleDelay = InSpawner->GetHordeConsoleDelay(Index);
			if (ConsoleDelay >= 0.f && RunFlow && RunFlow->IsRunFlowEnabled())
			{
				// Timed from the console landing (task-524): its delay of base fill after the console mark, pending or done, so the
				// mark never sits on the console letter (the bar is paused while the console is pending, so the fill never passes it first).
				HordeIcon.Position = EstimateBarPosition(RunConfig.ConsoleAlertThreshold, ConsoleDelay, RunConfig.AlertFillSeconds);
			}
			else if (bAlertTrigger)
			{
				// Alert trigger: the lull starts at a fixed alert.
				HordeIcon.Position = FMath::Clamp(InSpawner->GetHordeTriggerAlert(Index), 0.f, 1.f);
			}
			else if (HordeIcon.bDone)
			{
				// Frozen where the fill was when the front started (first seen now when bound after it).
				HordeIcon.Position = InOutDoneHordePositions.FindOrAdd(Index, Alert);
			}
			else
			{
				const float SecondsUntil = Index == ActiveHorde
					? InSpawner->GetSecondsUntilHordeFront()
					: InSpawner->GetHordeTriggerTime(Index) - InSpawner->GetDirector().GetRunTime();
				HordeIcon.Position = EstimateBarPosition(Alert, SecondsUntil, RunConfig.AlertFillSeconds);
			}
			break;
		}
	}

	FRRAlertBarEvent& ShuttleIcon = OutEvents.AddDefaulted_GetRef();
	ShuttleIcon.Type = ERRAlertBarEventType::Extraction;
	ShuttleIcon.Position = 1.f;
	ShuttleIcon.bDone = RunFlow && RunFlow->IsExtractionReady();
}

bool URRRunFlowSubsystem::GetLocatorTarget(ERRLocatorTarget& OutTarget, FVector& OutWorldLocation) const
{
	OutTarget = ERRLocatorTarget::None;
	OutWorldLocation = FVector::ZeroVector;
	if (bRunEnded)
	{
		return false;
	}
	if (const ARREnemy* LivingElite = GetElite(); LivingElite && !LivingElite->IsDead())
	{
		OutTarget = ERRLocatorTarget::Elite;
		OutWorldLocation = LivingElite->GetActorLocation();
		return true;
	}
	if (IsValid(Console) && Console->GetConsoleState() != ERRConsoleState::Complete)
	{
		OutTarget = ERRLocatorTarget::Console;
		OutWorldLocation = Console->GetActorLocation();
		return true;
	}
	if (IsValid(Shuttle))
	{
		OutTarget = ERRLocatorTarget::Shuttle;
		OutWorldLocation = Shuttle->GetActorLocation();
		return true;
	}
	return false;
}

void URRRunFlowSubsystem::UpdateLocatorTarget()
{
	ERRLocatorTarget Target;
	FVector Location;
	GetLocatorTarget(Target, Location);
	// The elite moves every frame: small moves wait (the HUD also re-projects on every camera move).
	const float Tolerance = Target == ERRLocatorTarget::Elite ? RRRunFlowElite::LocatorMoveTolerance : UE_KINDA_SMALL_NUMBER;
	if (Target == LastLocatorTarget && Location.Equals(LastLocatorLocation, Tolerance))
	{
		return;
	}
	LastLocatorTarget = Target;
	LastLocatorLocation = Location;
	OnLocatorTargetChanged.Broadcast(Target, Location);
}

void URRRunFlowSubsystem::HandleHordeIncoming(int32 HordeIndex, float SecondsUntil)
{
	OnHordeIncoming.Broadcast(HordeIndex, SecondsUntil);
	RefreshAlertBarEvents();
}

void URRRunFlowSubsystem::HandleHordeLull(int32 HordeIndex)
{
	RefreshAlertBarEvents();
}

void URRRunFlowSubsystem::HandleHordeStarted(int32 HordeIndex, ERRSpawnSide Side)
{
	DoneHordePositions.FindOrAdd(HordeIndex, GetAlert());
	RefreshAlertBarEvents();
}

void URRRunFlowSubsystem::HandleHordeFinished(int32 HordeIndex, int32 Spawned)
{
	RefreshAlertBarEvents();
}

void URRRunFlowSubsystem::HandleHordeGaugeChanged(ERRHordeGaugeState State, float Fill)
{
	OnHordeGaugeChanged.Broadcast(State, Fill);
	RefreshAlertBarEvents();
}

ERRHordeGaugeState URRRunFlowSubsystem::GetHordeGaugeState() const
{
	const ARREnemySpawner* RunSpawner = Spawner.Get();
	return RunSpawner && RunSpawner->UsesHordeGauge() ? RunSpawner->GetHordeGaugeState() : ERRHordeGaugeState::Hidden;
}

float URRRunFlowSubsystem::GetHordeGaugeFill() const
{
	const ARREnemySpawner* RunSpawner = Spawner.Get();
	return RunSpawner && RunSpawner->UsesHordeGauge() ? RunSpawner->GetHordeGaugeFill() : 0.f;
}

#undef LOCTEXT_NAMESPACE
