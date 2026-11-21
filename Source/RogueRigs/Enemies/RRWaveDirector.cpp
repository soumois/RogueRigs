// Rogue Rigs - wave director of the enemy spawner: data (phases, pack types, hordes) and the world-free scheduler that turns run time and alert into spawn orders.

#include "Enemies/RRWaveDirector.h"

#include "Enemies/RRChaser.h"
#include "Enemies/RRHeavy.h"
#include "Enemies/RRKamikaze.h"
#include "Enemies/RRShieldChaser.h"
#include "Enemies/RRShooter.h"

namespace RRWaveDirectorDefaults
{
	FRRDirectorPackMember Member(TSubclassOf<ARREnemy> RobotClass, int32 CountMin, int32 CountMax, bool bFront = false)
	{
		FRRDirectorPackMember Result;
		Result.RobotClass = RobotClass;
		Result.CountMin = CountMin;
		Result.CountMax = CountMax;
		Result.bFront = bFront;
		return Result;
	}

	FRRDirectorPackMember Behind(TSubclassOf<ARREnemy> RobotClass, int32 CountMin, int32 CountMax)
	{
		FRRDirectorPackMember Result = Member(RobotClass, CountMin, CountMax);
		Result.bBehind = true;
		return Result;
	}

	FRRDirectorPackWeight Weight(FName PackType, float Value)
	{
		FRRDirectorPackWeight Result;
		Result.PackType = PackType;
		Result.Weight = Value;
		return Result;
	}
}

int32 FRRWaveDirectorConfig::FindPackType(FName Name) const
{
	return PackTypes.IndexOfByPredicate([Name](const FRRDirectorPackType& Type) { return Type.Name == Name; });
}

const FRRDirectorHorde* FRRWaveDirectorConfig::FindHorde(int32 Index) const
{
	if (Hordes.IsValidIndex(Index))
	{
		return &Hordes[Index];
	}
	if (UsesKillGauge())
	{
		return Index >= 0 && !Hordes.IsEmpty() ? &Hordes.Last() : nullptr;
	}
	return Index >= 0 && IsOvertimeHorde(Index) ? &Overtime.Horde : nullptr;
}

float FRRWaveDirectorConfig::GetHordeFrontTime(int32 Index) const
{
	const FRRDirectorHorde* Horde = FindHorde(Index);
	if (!Horde || UsesKillGauge())
	{
		return -1.f;
	}
	if (IsOvertimeHorde(Index))
	{
		return Overtime.StartTime + (Index - Hordes.Num()) * Overtime.HordeInterval + FMath::Max(Horde->LullSeconds, 0.f);
	}
	return Horde->TriggerTime;
}

FRRWaveDirectorConfig FRRWaveDirectorConfig::MakeDefault()
{
	using namespace RRWaveDirectorDefaults;
	FRRWaveDirectorConfig Config;

	// Pack types (owner 2026-10-07, task-044-01, provisional): 0-1 kamikaze rides with the chasers (one pack out of two on
	// average); one heavy leads a chaser pack (owner 2026-10-23, task-292-01, provisional; was 2-3).
	// Until 1:30 the packs hold 5-10 robots and no shooter. From 1:30 (Wide types) the packs are bigger and carry 0-1 shooter
	// behind their front: at most 1, in one pack out of two on average; never a shooter-only pack.
	FRRDirectorPackType& FirstChasers = Config.PackTypes.AddDefaulted_GetRef();
	FirstChasers.Name = TEXT("FirstChasers");
	FirstChasers.Members = { Member(ARRChaser::StaticClass(), 6, 8) };
	FRRDirectorPackType& Chasers = Config.PackTypes.AddDefaulted_GetRef();
	Chasers.Name = TEXT("Chasers");
	Chasers.Members = { Member(ARRChaser::StaticClass(), 5, 8), Member(ARRKamikaze::StaticClass(), 0, 1) };
	FRRDirectorPackType& Heavies = Config.PackTypes.AddDefaulted_GetRef();
	Heavies.Name = TEXT("Heavies");
	Heavies.Members = { Member(ARRHeavy::StaticClass(), 1, 1, /*bFront*/ true), Member(ARRChaser::StaticClass(), 4, 7) };
	// Chasers after 1:00 (enemy-chaser shield variant): a quarter of the pack chasers carry a shield (1-2 of 5-7 until 1:30).
	FRRDirectorPackType& ShieldChasers = Config.PackTypes.AddDefaulted_GetRef();
	ShieldChasers.Name = TEXT("ShieldChasers");
	ShieldChasers.Members = { Member(ARRChaser::StaticClass(), 4, 5), Member(ARRShieldChaser::StaticClass(), 1, 2), Member(ARRKamikaze::StaticClass(), 0, 1) };
	// From 1:30: bigger packs (2-4 shields of 8-16 chasers) and 0-1 shooter behind.
	FRRDirectorPackType& WideShieldChasers = Config.PackTypes.AddDefaulted_GetRef();
	WideShieldChasers.Name = TEXT("WideShieldChasers");
	WideShieldChasers.Members = { Member(ARRChaser::StaticClass(), 6, 12), Member(ARRShieldChaser::StaticClass(), 2, 4), Member(ARRKamikaze::StaticClass(), 0, 1),
		Behind(ARRShooter::StaticClass(), 0, 1) };
	FRRDirectorPackType& WideHeavies = Config.PackTypes.AddDefaulted_GetRef();
	WideHeavies.Name = TEXT("WideHeavies");
	WideHeavies.Members = { Member(ARRHeavy::StaticClass(), 1, 1, /*bFront*/ true), Member(ARRChaser::StaticClass(), 8, 12), Behind(ARRShooter::StaticClass(), 0, 1) };

	// Phases (no calm; task-045-01 eased the first level by about 15 %): from 1 s a lone chaser every 2.35 s; 15 s first pack
	// from one side; from 21 s waves of 1-2 packs at least 120 degrees apart around the miner (task-046-01), the interval shrinking from 10 s to 7.5 s over 3 min 30 (owner 2026-11-20, task-580, provisional: longer
	// pauses between groups; was 7.1 -> 5.5 s, task-046-01; 4.1 s before), no lone robot after the first pack
	// (heavy packs at weight 4 of 100); from 60 s the chaser packs carry shield chasers; from 90 s waves of 2-3 bigger packs with the shooters. The later phases only change the mix or the sides: they keep the wave timer and the ramp.
	FRRDirectorPhase& Isolated = Config.Phases.AddDefaulted_GetRef();
	Isolated.Name = TEXT("Isolated");
	Isolated.StartTime = 1.f;
	Isolated.SingleInterval = 2.35f;
	Isolated.SingleClass = ARRChaser::StaticClass();
	FRRDirectorPhase& FirstPack = Config.Phases.AddDefaulted_GetRef();
	FirstPack.Name = TEXT("FirstPack");
	FirstPack.StartTime = 15.f;
	FirstPack.bWaveOnStart = true;
	FirstPack.PackWeights = { Weight(TEXT("FirstChasers"), 1.f) };
	FRRDirectorPhase& Flow = Config.Phases.AddDefaulted_GetRef();
	Flow.Name = TEXT("Flow");
	Flow.StartTime = 21.f;
	Flow.bWaveOnStart = true;
	Flow.WaveIntervalStart = 10.f;
	Flow.WaveIntervalEnd = 7.5f;
	Flow.WaveIntervalRampSeconds = 210.f;
	Flow.SidesMin = 1;
	Flow.SidesMax = 2;
	Flow.PackWeights = { Weight(TEXT("Chasers"), 96.f), Weight(TEXT("Heavies"), 4.f) };

	const FRRDirectorPhase FlowCopy = Flow;
	auto ContinueFlow = [&Config, &FlowCopy](FName Name, float StartTime) -> FRRDirectorPhase&
	{
		FRRDirectorPhase& Phase = Config.Phases.Add_GetRef(FlowCopy);
		Phase.Name = Name;
		Phase.StartTime = StartTime;
		Phase.bWaveOnStart = false;
		Phase.bKeepWaveTimer = true;
		const float FlowSeconds = StartTime - FlowCopy.StartTime;
		Phase.WaveIntervalStart = FRRWaveDirector::GetWaveInterval(FlowCopy, FlowSeconds);
		Phase.WaveIntervalRampSeconds = FMath::Max(FlowCopy.WaveIntervalRampSeconds - FlowSeconds, 0.f);
		return Phase;
	};
	FRRDirectorPhase& FlowShields = ContinueFlow(TEXT("FlowShields"), 60.f);
	FlowShields.PackWeights = { Weight(TEXT("ShieldChasers"), 96.f), Weight(TEXT("Heavies"), 4.f) };
	FRRDirectorPhase& FlowWide = ContinueFlow(TEXT("FlowWide"), 90.f);
	FlowWide.SidesMin = 2;
	FlowWide.SidesMax = 3;
	FlowWide.PackWeights = { Weight(TEXT("WideShieldChasers"), 96.f), Weight(TEXT("WideHeavies"), 4.f) };

	// Hordes: fronts at 1:35 and 2:55, 34-51 robots, 2-3 heavies in front (task-045-01) spread along the front row (task-292-01), 1-2 kamikazes among them
	// (task-044-01), a carpet of chasers behind.
	for (const float FrontTime : { 95.f, 175.f })
	{
		FRRDirectorHorde& Horde = Config.Hordes.AddDefaulted_GetRef();
		Horde.TriggerTime = FrontTime;
		Horde.TriggerAlert = FrontTime < 100.f ? 0.4f : 0.75f;
		Horde.Members = { Member(ARRHeavy::StaticClass(), 2, 3, /*bFront*/ true), Member(ARRKamikaze::StaticClass(), 1, 2) };
		Horde.SizeMin = 34;
		Horde.SizeMax = 51;
		Horde.FillClass = ARRChaser::StaticClass();
	}
	// Overtime (owner 2026-10-06 third test, provisional): from 3:30 a horde every 30 s (same front as the timed hordes), the
	// wave interval halved at each overtime minute begun.
	Config.Overtime.Horde = Config.Hordes[0];
	Config.Overtime.Horde.TriggerTime = 0.f;
	Config.Overtime.Horde.TriggerAlert = 1.f;
	// First horde (task-524, owner 2026-11-13, provisional): its front 20 s after the console landed, so it no longer falls on the
	// console drop (40 % of the bar, about 1:36); the second keeps its run time. 95 s stays its time in a run without a console.
	// Kept for the RunTime trigger; the default trigger is the kill gauge below.
	Config.Hordes[0].ConsoleLandedDelaySeconds = 20.f;

	// Kill gauge (task-544, owner 2026-11-13 UI batch, provisional): a single "!" at half of the console mark; then each horde
	// comes when the gauge is full: 70 kills for the first, 150 for each next, every kill source; over when its robots are gone or
	// 30 s after its front; overtime: a kill counts 2 from 3:30 and 3 from 4:30, +20 % base health per overtime horde.
	Config.HordeTrigger = ERRHordeTrigger::KillGauge;
	Config.KillGauge.StartConsoleFraction = 0.5f;
	Config.KillGauge.FirstHordeKills = 70;
	Config.KillGauge.NextHordeKills = 150;
	Config.KillGauge.HordeEndSeconds = 30.f;
	FRRDirectorKillWeightStep Double;
	Double.StartTime = 210.f;
	Double.Weight = 2.f;
	FRRDirectorKillWeightStep Triple;
	Triple.StartTime = 270.f;
	Triple.Weight = 3.f;
	Config.KillGauge.KillWeightSteps = { Double, Triple };
	Config.KillGauge.OvertimeHealthStep = 0.2f;

	// Shooter counter (owner 2026-10-06 fourth test, provisional): at most 4 alive; a pack drawn at the cap gets chasers in place
	// of its shooters.
	Config.ShooterMaxAlive = 4;
	Config.ShooterCapReplacement = ARRChaser::StaticClass();

	// Level 1 (task-046-01, owner 2026-10-07): the packs of one wave come from directions at least 120 degrees apart around the miner.
	Config.PackMinSeparationDegrees = 120.f;

	return Config;
}

// Last-level profile (owner 2026-10-07, difficulty): a frozen copy of the MakeDefault values tuned before 2026-10-07. Not used
// until the game has several levels; keep it unchanged when MakeDefault is softened for level 1.
FRRWaveDirectorConfig FRRWaveDirectorConfig::MakeLastLevel()
{
	using namespace RRWaveDirectorDefaults;
	FRRWaveDirectorConfig Config;

	// Pack types (owner 2026-10-07, task-044-01, provisional): 0-1 kamikaze rides with the chasers (one pack out of two on
	// average); one heavy leads a chaser pack (owner 2026-10-23, task-292-01, provisional; was 2-3).
	// Until 1:30 the packs hold 5-10 robots and no shooter. From 1:30 (Wide types) the packs are bigger and carry 0-1 shooter
	// behind their front: at most 1, in one pack out of two on average; never a shooter-only pack.
	FRRDirectorPackType& FirstChasers = Config.PackTypes.AddDefaulted_GetRef();
	FirstChasers.Name = TEXT("FirstChasers");
	FirstChasers.Members = { Member(ARRChaser::StaticClass(), 6, 8) };
	FRRDirectorPackType& Chasers = Config.PackTypes.AddDefaulted_GetRef();
	Chasers.Name = TEXT("Chasers");
	Chasers.Members = { Member(ARRChaser::StaticClass(), 5, 8), Member(ARRKamikaze::StaticClass(), 0, 1) };
	FRRDirectorPackType& Heavies = Config.PackTypes.AddDefaulted_GetRef();
	Heavies.Name = TEXT("Heavies");
	Heavies.Members = { Member(ARRHeavy::StaticClass(), 1, 1, /*bFront*/ true), Member(ARRChaser::StaticClass(), 4, 7) };
	// Chasers after 1:00 (enemy-chaser shield variant): a quarter of the pack chasers carry a shield (1-2 of 5-7 until 1:30).
	FRRDirectorPackType& ShieldChasers = Config.PackTypes.AddDefaulted_GetRef();
	ShieldChasers.Name = TEXT("ShieldChasers");
	ShieldChasers.Members = { Member(ARRChaser::StaticClass(), 4, 5), Member(ARRShieldChaser::StaticClass(), 1, 2), Member(ARRKamikaze::StaticClass(), 0, 1) };
	// From 1:30: bigger packs (2-4 shields of 8-16 chasers) and 0-1 shooter behind.
	FRRDirectorPackType& WideShieldChasers = Config.PackTypes.AddDefaulted_GetRef();
	WideShieldChasers.Name = TEXT("WideShieldChasers");
	WideShieldChasers.Members = { Member(ARRChaser::StaticClass(), 6, 12), Member(ARRShieldChaser::StaticClass(), 2, 4), Member(ARRKamikaze::StaticClass(), 0, 1),
		Behind(ARRShooter::StaticClass(), 0, 1) };
	FRRDirectorPackType& WideHeavies = Config.PackTypes.AddDefaulted_GetRef();
	WideHeavies.Name = TEXT("WideHeavies");
	WideHeavies.Members = { Member(ARRHeavy::StaticClass(), 1, 1, /*bFront*/ true), Member(ARRChaser::StaticClass(), 8, 12), Behind(ARRShooter::StaticClass(), 0, 1) };

	// Phases (no calm; task-045-01 eased the first level by about 15 %): from 1 s a lone chaser every 2.35 s; 15 s first pack
	// from one side; from 21 s waves of 1-2 packs from distinct sides, the interval shrinking from 7.1 s to 4.1 s over 3 min 30
	// (heavy packs at weight 4 of 100); from 60 s the chaser packs carry shield chasers; from 90 s waves of 2-3 bigger packs with the shooters. The later phases only change the mix or the sides: they keep the wave timer and the ramp.
	FRRDirectorPhase& Isolated = Config.Phases.AddDefaulted_GetRef();
	Isolated.Name = TEXT("Isolated");
	Isolated.StartTime = 1.f;
	Isolated.SingleInterval = 2.35f;
	Isolated.SingleClass = ARRChaser::StaticClass();
	FRRDirectorPhase& FirstPack = Config.Phases.AddDefaulted_GetRef();
	FirstPack.Name = TEXT("FirstPack");
	FirstPack.StartTime = 15.f;
	FirstPack.bWaveOnStart = true;
	FirstPack.PackWeights = { Weight(TEXT("FirstChasers"), 1.f) };
	FRRDirectorPhase& Flow = Config.Phases.AddDefaulted_GetRef();
	Flow.Name = TEXT("Flow");
	Flow.StartTime = 21.f;
	Flow.bWaveOnStart = true;
	Flow.WaveIntervalStart = 7.1f;
	Flow.WaveIntervalEnd = 4.1f;
	Flow.WaveIntervalRampSeconds = 210.f;
	Flow.SidesMin = 1;
	Flow.SidesMax = 2;
	Flow.PackWeights = { Weight(TEXT("Chasers"), 96.f), Weight(TEXT("Heavies"), 4.f) };

	const FRRDirectorPhase FlowCopy = Flow;
	auto ContinueFlow = [&Config, &FlowCopy](FName Name, float StartTime) -> FRRDirectorPhase&
	{
		FRRDirectorPhase& Phase = Config.Phases.Add_GetRef(FlowCopy);
		Phase.Name = Name;
		Phase.StartTime = StartTime;
		Phase.bWaveOnStart = false;
		Phase.bKeepWaveTimer = true;
		const float FlowSeconds = StartTime - FlowCopy.StartTime;
		Phase.WaveIntervalStart = FRRWaveDirector::GetWaveInterval(FlowCopy, FlowSeconds);
		Phase.WaveIntervalRampSeconds = FMath::Max(FlowCopy.WaveIntervalRampSeconds - FlowSeconds, 0.f);
		return Phase;
	};
	FRRDirectorPhase& FlowShields = ContinueFlow(TEXT("FlowShields"), 60.f);
	FlowShields.PackWeights = { Weight(TEXT("ShieldChasers"), 96.f), Weight(TEXT("Heavies"), 4.f) };
	FRRDirectorPhase& FlowWide = ContinueFlow(TEXT("FlowWide"), 90.f);
	FlowWide.SidesMin = 2;
	FlowWide.SidesMax = 3;
	FlowWide.PackWeights = { Weight(TEXT("WideShieldChasers"), 96.f), Weight(TEXT("WideHeavies"), 4.f) };

	// Hordes: fronts at 1:35 and 2:55, 34-51 robots, 2-3 heavies in front (task-045-01) spread along the front row (task-292-01), 1-2 kamikazes among them
	// (task-044-01), a carpet of chasers behind.
	for (const float FrontTime : { 95.f, 175.f })
	{
		FRRDirectorHorde& Horde = Config.Hordes.AddDefaulted_GetRef();
		Horde.TriggerTime = FrontTime;
		Horde.TriggerAlert = FrontTime < 100.f ? 0.4f : 0.75f;
		Horde.Members = { Member(ARRHeavy::StaticClass(), 2, 3, /*bFront*/ true), Member(ARRKamikaze::StaticClass(), 1, 2) };
		Horde.SizeMin = 34;
		Horde.SizeMax = 51;
		Horde.FillClass = ARRChaser::StaticClass();
	}
	// Overtime (owner 2026-10-06 third test, provisional): from 3:30 a horde every 30 s (same front as the timed hordes), the
	// wave interval halved at each overtime minute begun.
	Config.Overtime.Horde = Config.Hordes[0];
	Config.Overtime.Horde.TriggerTime = 0.f;
	Config.Overtime.Horde.TriggerAlert = 1.f;

	// Shooter counter (owner 2026-10-06 fourth test, provisional): at most 4 alive; a pack drawn at the cap gets chasers in place
	// of its shooters.
	Config.ShooterMaxAlive = 4;
	Config.ShooterCapReplacement = ARRChaser::StaticClass();

	return Config;
}

void FRRWaveDirector::Reset()
{
	RunTime = 0.f;
	PhaseIndex = INDEX_NONE;
	SingleTimer = 0.f;
	WaveTimer = 0.f;
	HordeStates.Reset();
	ActiveHorde = INDEX_NONE;
	HordeClock = 0.f;
	bOvertimeAnnounced = false;
	bConsoleExpected = false;
	ConsoleLandedTime = -1.f;
	GaugeState = ERRHordeGaugeState::Hidden;
	GaugeKills = 0.f;
	GaugeHordeCount = 0;
	OvertimeHordeCount = 0;
	GaugeEndClock = 0.f;
	bGaugeHordeCleared = false;
}

float FRRWaveDirector::GetGaugeStartAlert(const FRRWaveDirectorConfig& Config) const
{
	return FMath::Clamp(Config.KillGauge.StartConsoleFraction * ConsoleAlertThreshold, 0.f, 1.f);
}

int32 FRRWaveDirector::GetGaugeTarget(const FRRWaveDirectorConfig& Config) const
{
	// While full, the target of the horde it is full for (the one just triggered).
	return Config.GetGaugeTarget(GaugeState == ERRHordeGaugeState::Full ? GaugeHordeCount - 1 : GaugeHordeCount);
}

float FRRWaveDirector::GetGaugeFill(const FRRWaveDirectorConfig& Config) const
{
	switch (GaugeState)
	{
	case ERRHordeGaugeState::Full:
		return 1.f;
	case ERRHordeGaugeState::Filling:
		return FMath::Clamp(GaugeKills / static_cast<float>(GetGaugeTarget(Config)), 0.f, 1.f);
	default:
		return 0.f;
	}
}

float FRRWaveDirector::GetKillWeight(const FRRWaveDirectorConfig& Config) const
{
	float Weight = 1.f;
	for (const FRRDirectorKillWeightStep& Step : Config.KillGauge.KillWeightSteps)
	{
		if (RunTime >= Step.StartTime)
		{
			Weight = FMath::Max(Weight, Step.Weight);
		}
	}
	return Weight;
}

bool FRRWaveDirector::AddGaugeKill(const FRRWaveDirectorConfig& Config)
{
	if (!Config.UsesKillGauge() || GaugeState != ERRHordeGaugeState::Filling)
	{
		return false;
	}
	GaugeKills += GetKillWeight(Config);
	return true;
}

float FRRWaveDirector::GetSpawnHealthMultiplier(const FRRWaveDirectorConfig& Config) const
{
	return 1.f + FMath::Max(Config.KillGauge.OvertimeHealthStep, 0.f) * OvertimeHordeCount;
}

void FRRWaveDirector::SetGaugeState(ERRHordeGaugeState NewState, TArray<FRRDirectorAction>& OutActions)
{
	GaugeState = NewState;
	FRRDirectorAction& Changed = OutActions.AddDefaulted_GetRef();
	Changed.Type = FRRDirectorAction::EType::GaugeChanged;
	Changed.Index = static_cast<int32>(NewState);
}

void FRRWaveDirector::NotifyConsoleLanded()
{
	if (ConsoleLandedTime < 0.f)
	{
		ConsoleLandedTime = RunTime;
	}
}

bool FRRWaveDirector::IsConsoleTimedHorde(const FRRWaveDirectorConfig& Config, int32 Index) const
{
	return bConsoleExpected && Config.HordeTrigger == ERRHordeTrigger::RunTime && Config.Hordes.IsValidIndex(Index)
		&& Config.Hordes[Index].ConsoleLandedDelaySeconds >= 0.f;
}

float FRRWaveDirector::GetHordeFrontTime(const FRRWaveDirectorConfig& Config, int32 Index) const
{
	if (IsConsoleTimedHorde(Config, Index))
	{
		return ConsoleLandedTime >= 0.f ? ConsoleLandedTime + Config.Hordes[Index].ConsoleLandedDelaySeconds : -1.f;
	}
	return Config.GetHordeFrontTime(Index);
}

bool FRRWaveDirector::IsInOvertime(const FRRWaveDirectorConfig& Config) const
{
	return Config.Overtime.bEnabled && RunTime >= Config.Overtime.StartTime;
}

float FRRWaveDirector::GetOvertimeWaveFactor(const FRRWaveDirectorConfig& Config) const
{
	if (!IsInOvertime(Config))
	{
		return 1.f;
	}
	const int32 Steps = FMath::FloorToInt((RunTime - Config.Overtime.StartTime) / FMath::Max(Config.Overtime.StepSeconds, 1.f)) + 1;
	return FMath::Pow(FMath::Clamp(Config.Overtime.WaveIntervalMultiplier, 0.01f, 1.f), static_cast<float>(Steps));
}

float FRRWaveDirector::GetCurrentWaveInterval(const FRRWaveDirectorConfig& Config) const
{
	if (!Config.Phases.IsValidIndex(PhaseIndex))
	{
		return 0.f;
	}
	const FRRDirectorPhase& Phase = Config.Phases[PhaseIndex];
	const float Interval = GetWaveInterval(Phase, RunTime - Phase.StartTime);
	if (Interval <= 0.f)
	{
		return 0.f;
	}
	return FMath::Max(Interval * GetOvertimeWaveFactor(Config), Config.Overtime.MinWaveInterval);
}

ERRHordeState FRRWaveDirector::GetHordeState(int32 Index) const
{
	return HordeStates.IsValidIndex(Index) ? HordeStates[Index] : ERRHordeState::Pending;
}

float FRRWaveDirector::GetWaveInterval(const FRRDirectorPhase& Phase, float PhaseSeconds)
{
	if (Phase.WaveIntervalStart <= 0.f)
	{
		return 0.f;
	}
	const float Alpha = Phase.WaveIntervalRampSeconds > 0.f ? FMath::Clamp(PhaseSeconds / Phase.WaveIntervalRampSeconds, 0.f, 1.f) : 1.f;
	const float End = Phase.WaveIntervalEnd > 0.f ? Phase.WaveIntervalEnd : Phase.WaveIntervalStart;
	return FMath::Lerp(Phase.WaveIntervalStart, End, Alpha);
}

float FRRWaveDirector::GetHordeSpawnFraction(const FRRWaveDirectorConfig& Config) const
{
	const FRRDirectorHorde* HordePtr = Config.FindHorde(ActiveHorde);
	if (!HordePtr || GetHordeState(ActiveHorde) != ERRHordeState::Spawning)
	{
		return 0.f;
	}
	const FRRDirectorHorde& Horde = *HordePtr;
	const float Lull = FMath::Max(Horde.LullSeconds, 0.f);
	return Horde.SpreadSeconds > 0.f ? FMath::Clamp((HordeClock - Lull) / Horde.SpreadSeconds, 0.f, 1.f) : 1.f;
}

float FRRWaveDirector::GetSecondsUntilHordeFront(const FRRWaveDirectorConfig& Config) const
{
	const FRRDirectorHorde* Horde = Config.FindHorde(ActiveHorde);
	if (!Horde)
	{
		return -1.f;
	}
	return FMath::Max(FMath::Max(Horde->LullSeconds, 0.f) - HordeClock, 0.f);
}

void FRRWaveDirector::Advance(const FRRWaveDirectorConfig& Config, float DeltaSeconds, float Alert, FRandomStream& Stream, TArray<FRRDirectorAction>& OutActions)
{
	// Kill gauge: horde states are added as the gauge triggers them, never listed ahead.
	while (!Config.UsesKillGauge() && HordeStates.Num() < Config.Hordes.Num())
	{
		HordeStates.Add(ERRHordeState::Pending);
	}
	RunTime += DeltaSeconds;
	if (IsInOvertime(Config))
	{
		// One more overtime horde per HordeInterval begun (timed triggers only).
		const int32 OvertimeHordes = FMath::FloorToInt((RunTime - Config.Overtime.StartTime) / FMath::Max(Config.Overtime.HordeInterval, 1.f)) + 1;
		while (!Config.UsesKillGauge() && HordeStates.Num() < Config.Hordes.Num() + OvertimeHordes)
		{
			HordeStates.Add(ERRHordeState::Pending);
		}
		if (!bOvertimeAnnounced)
		{
			bOvertimeAnnounced = true;
			OutActions.AddDefaulted_GetRef().Type = FRRDirectorAction::EType::OvertimeStarted;
		}
	}

	// Phase: the last one whose start time is reached.
	int32 NewPhase = INDEX_NONE;
	for (int32 Index = 0; Index < Config.Phases.Num(); ++Index)
	{
		if (Config.Phases[Index].StartTime <= RunTime)
		{
			NewPhase = Index;
		}
	}
	bool bPhaseStarted = false;
	if (NewPhase != PhaseIndex)
	{
		PhaseIndex = NewPhase;
		bPhaseStarted = PhaseIndex != INDEX_NONE;
		SingleTimer = 0.f;
		if (!Config.Phases.IsValidIndex(PhaseIndex) || !Config.Phases[PhaseIndex].bKeepWaveTimer)
		{
			WaveTimer = 0.f;
		}
		FRRDirectorAction& Changed = OutActions.AddDefaulted_GetRef();
		Changed.Type = FRRDirectorAction::EType::PhaseChanged;
		Changed.Index = PhaseIndex;
	}

	AdvanceHordes(Config, DeltaSeconds, Alert, OutActions);
	if (!Config.Phases.IsValidIndex(PhaseIndex) || IsQuiet())
	{
		return;
	}
	const FRRDirectorPhase& Phase = Config.Phases[PhaseIndex];

	// Lone robots: one as the phase starts, then every SingleInterval.
	if (Phase.SingleInterval > 0.f)
	{
		bool bSingleDue = bPhaseStarted;
		if (!bPhaseStarted)
		{
			SingleTimer += DeltaSeconds;
			if (SingleTimer >= Phase.SingleInterval)
			{
				SingleTimer = FMath::Fmod(SingleTimer, Phase.SingleInterval);
				bSingleDue = true;
			}
		}
		if (bSingleDue)
		{
			FRRDirectorAction& Single = OutActions.AddDefaulted_GetRef();
			Single.Type = FRRDirectorAction::EType::SpawnSingle;
			Single.Index = PhaseIndex;
			Single.SingleClass = Phase.SingleClass;
		}
	}

	// Waves: one as the phase starts (bWaveOnStart), then every (ramping) interval.
	bool bWaveDue = bPhaseStarted && Phase.bWaveOnStart;
	if (!bPhaseStarted)
	{
		const float Interval = GetCurrentWaveInterval(Config);
		if (Interval > 0.f)
		{
			WaveTimer += DeltaSeconds;
			if (WaveTimer >= Interval)
			{
				WaveTimer = FMath::Fmod(WaveTimer, Interval);
				bWaveDue = true;
			}
		}
	}
	if (bWaveDue)
	{
		FRRDirectorAction Wave;
		Wave.Type = FRRDirectorAction::EType::SpawnWave;
		Wave.Index = PhaseIndex;
		DrawWave(Config, Phase, Stream, Wave);
		if (!Wave.PackTypes.IsEmpty())
		{
			OutActions.Add(MoveTemp(Wave));
		}
	}
}

void FRRWaveDirector::AdvanceGauge(const FRRWaveDirectorConfig& Config, float DeltaSeconds, float Alert, TArray<FRRDirectorAction>& OutActions)
{
	// The single "!" of the bar: reaching it shows the gauge and starts no horde.
	if (GaugeState == ERRHordeGaugeState::Hidden && Alert >= GetGaugeStartAlert(Config))
	{
		SetGaugeState(ERRHordeGaugeState::Filling, OutActions);
	}
	if (ActiveHorde != INDEX_NONE)
	{
		HordeClock += DeltaSeconds;
		StepActiveHorde(Config, OutActions);
		return;
	}
	if (GaugeState == ERRHordeGaugeState::Full)
	{
		// Front over: the horde runs until its robots are gone or HordeEndSeconds passed, then the gauge empties.
		GaugeEndClock += DeltaSeconds;
		if (bGaugeHordeCleared || GaugeEndClock >= FMath::Max(Config.KillGauge.HordeEndSeconds, 0.f))
		{
			bGaugeHordeCleared = false;
			GaugeKills = 0.f;
			GaugeEndClock = 0.f;
			SetGaugeState(ERRHordeGaugeState::Filling, OutActions);
		}
		return;
	}
	if (GaugeState != ERRHordeGaugeState::Filling || GaugeKills < static_cast<float>(Config.GetGaugeTarget(GaugeHordeCount)) || !Config.FindHorde(GaugeHordeCount))
	{
		return;
	}
	// Full: the next horde's lull starts now.
	const int32 Next = GaugeHordeCount++;
	if (IsInOvertime(Config))
	{
		++OvertimeHordeCount;
	}
	GaugeEndClock = 0.f;
	bGaugeHordeCleared = false;
	SetGaugeState(ERRHordeGaugeState::Full, OutActions);
	while (HordeStates.Num() <= Next)
	{
		HordeStates.Add(ERRHordeState::Pending);
	}
	ActiveHorde = Next;
	HordeClock = 0.f;
	HordeStates[Next] = ERRHordeState::Lull;
	FRRDirectorAction& Lull = OutActions.AddDefaulted_GetRef();
	Lull.Type = FRRDirectorAction::EType::HordeLull;
	Lull.Index = Next;
	StepActiveHorde(Config, OutActions);
}

void FRRWaveDirector::AdvanceHordes(const FRRWaveDirectorConfig& Config, float DeltaSeconds, float Alert, TArray<FRRDirectorAction>& OutActions)
{
	if (Config.UsesKillGauge())
	{
		AdvanceGauge(Config, DeltaSeconds, Alert, OutActions);
		return;
	}
	if (ActiveHorde == INDEX_NONE)
	{
		// Only the first pending horde of the list may trigger (hordes come in order, one at a time); the first pending overtime
		// horde may trigger too, so an alert horde never reached does not block overtime.
		int32 Next = INDEX_NONE;
		float LullStart = 0.f;
		const int32 FirstPending = HordeStates.IndexOfByKey(ERRHordeState::Pending);
		if (Config.Hordes.IsValidIndex(FirstPending))
		{
			const FRRDirectorHorde& Listed = Config.Hordes[FirstPending];
			// A console-timed horde has no front time (-1) until the console landed: it waits.
			const float FrontTime = GetHordeFrontTime(Config, FirstPending);
			LullStart = FrontTime - FMath::Max(Listed.LullSeconds, 0.f);
			if (Config.HordeTrigger == ERRHordeTrigger::RunTime ? FrontTime >= 0.f && RunTime >= LullStart : Alert >= Listed.TriggerAlert)
			{
				Next = FirstPending;
			}
		}
		if (Next == INDEX_NONE)
		{
			// Overtime hordes exist in HordeStates once their lull start is reached.
			for (int32 Index = Config.Hordes.Num(); Index < HordeStates.Num(); ++Index)
			{
				if (HordeStates[Index] == ERRHordeState::Pending)
				{
					Next = Index;
					LullStart = Config.GetHordeFrontTime(Index) - FMath::Max(Config.Overtime.Horde.LullSeconds, 0.f);
					break;
				}
			}
		}
		if (Next == INDEX_NONE)
		{
			return;
		}
		ActiveHorde = Next;
		const bool bTimed = Config.HordeTrigger == ERRHordeTrigger::RunTime || Config.IsOvertimeHorde(Next);
		HordeClock = bTimed ? FMath::Max(RunTime - LullStart, 0.f) : 0.f;
		HordeStates[Next] = ERRHordeState::Lull;
		FRRDirectorAction& Lull = OutActions.AddDefaulted_GetRef();
		Lull.Type = FRRDirectorAction::EType::HordeLull;
		Lull.Index = Next;
	}
	else
	{
		HordeClock += DeltaSeconds;
	}
	StepActiveHorde(Config, OutActions);
}

void FRRWaveDirector::StepActiveHorde(const FRRWaveDirectorConfig& Config, TArray<FRRDirectorAction>& OutActions)
{
	const FRRDirectorHorde* HordePtr = Config.FindHorde(ActiveHorde);
	if (!HordePtr || !HordeStates.IsValidIndex(ActiveHorde))
	{
		ActiveHorde = INDEX_NONE;
		return;
	}
	const FRRDirectorHorde& Horde = *HordePtr;
	const float Lull = FMath::Max(Horde.LullSeconds, 0.f);
	const float Warning = FMath::Clamp(Horde.WarningSeconds, 0.f, Lull);
	ERRHordeState& State = HordeStates[ActiveHorde];
	if (State == ERRHordeState::Lull && HordeClock >= Lull - Warning)
	{
		State = ERRHordeState::Announced;
		FRRDirectorAction& Announced = OutActions.AddDefaulted_GetRef();
		Announced.Type = FRRDirectorAction::EType::HordeAnnounced;
		Announced.Index = ActiveHorde;
		Announced.Seconds = FMath::Max(Lull - HordeClock, 0.f);
	}
	if (State == ERRHordeState::Announced && HordeClock >= Lull)
	{
		State = ERRHordeState::Spawning;
		FRRDirectorAction& Started = OutActions.AddDefaulted_GetRef();
		Started.Type = FRRDirectorAction::EType::HordeStarted;
		Started.Index = ActiveHorde;
	}
	if (State == ERRHordeState::Spawning && HordeClock >= Lull + FMath::Max(Horde.SpreadSeconds, 0.f))
	{
		State = ERRHordeState::Done;
		FRRDirectorAction& Finished = OutActions.AddDefaulted_GetRef();
		Finished.Type = FRRDirectorAction::EType::HordeFinished;
		Finished.Index = ActiveHorde;
		ActiveHorde = INDEX_NONE;
		HordeClock = 0.f;
		// The flow resumes one full interval after the front.
		WaveTimer = 0.f;
		SingleTimer = 0.f;
	}
}

void FRRWaveDirector::DrawWave(const FRRWaveDirectorConfig& Config, const FRRDirectorPhase& Phase, FRandomStream& Stream, FRRDirectorAction& OutWave)
{
	TArray<TPair<int32, float>, TInlineAllocator<8>> Options;
	float TotalWeight = 0.f;
	for (const FRRDirectorPackWeight& Entry : Phase.PackWeights)
	{
		const int32 TypeIndex = Config.FindPackType(Entry.PackType);
		if (TypeIndex != INDEX_NONE && Entry.Weight > 0.f)
		{
			Options.Emplace(TypeIndex, Entry.Weight);
			TotalWeight += Entry.Weight;
		}
	}
	if (Options.IsEmpty())
	{
		return;
	}
	const int32 SidesMin = FMath::Clamp(Phase.SidesMin, 1, 4);
	const int32 PackCount = Stream.RandRange(SidesMin, FMath::Clamp(Phase.SidesMax, SidesMin, 4));
	for (int32 Pack = 0; Pack < PackCount; ++Pack)
	{
		float Draw = Stream.FRand() * TotalWeight;
		int32 Picked = Options.Last().Key;
		for (const TPair<int32, float>& Option : Options)
		{
			if (Draw < Option.Value)
			{
				Picked = Option.Key;
				break;
			}
			Draw -= Option.Value;
		}
		OutWave.PackTypes.Add(Picked);
	}
}
