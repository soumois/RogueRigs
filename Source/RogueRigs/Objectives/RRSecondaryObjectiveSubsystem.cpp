// Rogue Rigs - secondary objective of a level (task-557, objective-variants): drawn type, counter, completion and the luck reward.

#include "Objectives/RRSecondaryObjectiveSubsystem.h"

#include "RogueRigs.h"
#include "Engine/World.h"
#include "GAS/RRBaseStatsLoader.h"
#include "Kismet/GameplayStatics.h"
#include "Player/RRMiner.h"
#include "Upgrades/RRUpgradeCard.h"
#include "Upgrades/RRUpgradeComponent.h"
#include "World/RRWorld.h"

#include UE_INLINE_GENERATED_CPP_BY_NAME(RRSecondaryObjectiveSubsystem)

const TCHAR* URRSecondaryObjectiveSubsystem::TablePath = TEXT("RogueRigs/Data/Tables/SecondaryObjectives.csv");

bool URRSecondaryObjectiveSubsystem::DoesSupportWorldType(const EWorldType::Type WorldType) const
{
	return WorldType == EWorldType::Game || WorldType == EWorldType::PIE;
}

TArray<ERRSecondaryObjectiveType> URRSecondaryObjectiveSubsystem::GetBuiltTypes()
{
	// RareOre is out of the draw until its vein and shard meshes are integrated (owner 2026-11-22, task-583): its code, row,
	// tests and the forced draw (-RRSecondaryObjective=4) stay; task-579 puts it back here.
	return { ERRSecondaryObjectiveType::ArmoredCrates, ERRSecondaryObjectiveType::BlackBoxes, ERRSecondaryObjectiveType::SpecialBarrels };
}

ERRSecondaryObjectiveType URRSecondaryObjectiveSubsystem::DrawType(int32 LevelIndex, int32 Seed)
{
	const TArray<ERRSecondaryObjectiveType> Types = GetBuiltTypes();
	if (Types.IsEmpty())
	{
		return ERRSecondaryObjectiveType::None;
	}
	// lowbias32 of level and seed: the same level of the same seed always draws the same type.
	uint32 Value = static_cast<uint32>(LevelIndex) * 0x9e3779b9u ^ static_cast<uint32>(Seed) * 0x85ebca6bu;
	Value ^= Value >> 16;
	Value *= 0x7feb352du;
	Value ^= Value >> 15;
	Value *= 0x846ca68bu;
	Value ^= Value >> 16;
	return Types[Value % static_cast<uint32>(Types.Num())];
}

FName URRSecondaryObjectiveSubsystem::GetRowName(ERRSecondaryObjectiveType Type)
{
	switch (Type)
	{
	case ERRSecondaryObjectiveType::ArmoredCrates: return FName(TEXT("ArmoredCrates"));
	case ERRSecondaryObjectiveType::BlackBoxes:    return FName(TEXT("BlackBoxes"));
	case ERRSecondaryObjectiveType::SpecialBarrels: return FName(TEXT("SpecialBarrels"));
	case ERRSecondaryObjectiveType::RareOre:       return FName(TEXT("RareOre"));
	default:                                       return NAME_None;
	}
}

bool URRSecondaryObjectiveSubsystem::GetRow(ERRSecondaryObjectiveType Type, FRRSecondaryObjectiveRow& OutRow)
{
	const FName RowName = GetRowName(Type);
	return !RowName.IsNone() && FRRBaseStatsLoader::FindRow(TablePath, RowName, OutRow, TEXT("URRSecondaryObjectiveSubsystem"));
}

void URRSecondaryObjectiveSubsystem::Begin(ERRSecondaryObjectiveType InType, int32 InItemsPlaced)
{
	Type = ERRSecondaryObjectiveType::None;
	Count = 0;
	Target = 0;
	ItemsPlaced = 0;
	LuckReward = 0.f;
	Label = FText::GetEmpty();
	bCompleted = false;
	bRewardGranted = false;

	FRRSecondaryObjectiveRow Row;
	if (InType != ERRSecondaryObjectiveType::None && InItemsPlaced > 0 && GetRow(InType, Row))
	{
		Type = InType;
		ItemsPlaced = InItemsPlaced;
		Target = FMath::Clamp(Row.TargetCount, 1, InItemsPlaced);
		LuckReward = Row.LuckReward;
		Label = FText::FromString(Row.Label);
		if (Target < Row.TargetCount)
		{
			UE_LOG(LogRogueRigs, Warning, TEXT("URRSecondaryObjectiveSubsystem: only %d item(s) placed, target lowered from %d to %d."),
				InItemsPlaced, Row.TargetCount, Target);
		}
	}
	UE_LOG(LogRogueRigs, Log, TEXT("URRSecondaryObjectiveSubsystem: secondary objective %s, %d item(s), target %d, luck reward %.1f."),
		*UEnum::GetValueAsString(Type), ItemsPlaced, Target, LuckReward);
	OnChanged.Broadcast(Type, Count, Target);
}

void URRSecondaryObjectiveSubsystem::ReportItemDone(ERRSecondaryObjectiveType InType)
{
	if (InType != Type || !IsActive())
	{
		return;
	}
	++Count;
	UE_LOG(LogRogueRigs, Log, TEXT("URRSecondaryObjectiveSubsystem: %s %d/%d."), *UEnum::GetValueAsString(Type), Count, Target);
	OnChanged.Broadcast(Type, Count, Target);
	if (!bCompleted && Count >= Target)
	{
		bCompleted = true;
		bRewardGranted = GrantLuckReward();
		UE_LOG(LogRogueRigs, Log, TEXT("URRSecondaryObjectiveSubsystem: %s finished, +%.1f luck (%s)."), *UEnum::GetValueAsString(Type),
			LuckReward, bRewardGranted ? TEXT("given") : TEXT("no miner"));
		OnCompleted.Broadcast(Type, LuckReward);
	}
}

FText URRSecondaryObjectiveSubsystem::GetCounterText() const
{
	if (!IsActive())
	{
		return FText::GetEmpty();
	}
	// Items finished after the target (the fourth crate) still count, the counter stays at its target.
	return FText::Format(NSLOCTEXT("RRSecondaryObjective", "Counter", "{0} {1}/{2}"), Label, FText::AsNumber(FMath::Min(Count, Target)), FText::AsNumber(Target));
}

bool URRSecondaryObjectiveSubsystem::GrantLuckReward()
{
	if (LuckReward <= 0.f)
	{
		return true;
	}
	ARRMiner* Miner = Cast<ARRMiner>(UGameplayStatics::GetPlayerPawn(GetWorld(), 0));
	// Single player: without a possessed pawn (test worlds), the miner of the world.
	if (!Miner)
	{
		Miner = RRWorld::FindMiner(GetWorld(), /*bLivingOnly*/ false);
	}
	URRUpgradeComponent* Upgrades = Miner ? Miner->GetUpgrades() : nullptr;
	if (!Upgrades)
	{
		UE_LOG(LogRogueRigs, Warning, TEXT("URRSecondaryObjectiveSubsystem: no miner to receive the %.1f luck reward."), LuckReward);
		return false;
	}
	// A player Luck card: kept in the picked cards, so the run snapshot replays it on the next levels (rest of the run).
	FRRUpgradeCard Card;
	Card.CardType = ERRUpgradeCardType::StatUpgrade;
	Card.Stat = ERRUpgradeStat::Luck;
	Card.Tier = ERRUpgradeRarity::Blue;
	Card.Target = ERRUpgradeTarget::Player;
	Card.Value = LuckReward;
	Card.Operation = ERRUpgradeOperation::AddBase;
	Card.DisplayName = NSLOCTEXT("RRSecondaryObjective", "LuckName", "Luck");
	Card.ValueText = FText::Format(NSLOCTEXT("RRSecondaryObjective", "LuckValue", "+{0}"), FText::AsNumber(LuckReward));
	Card.DescriptionText = NSLOCTEXT("RRSecondaryObjective", "LuckDescription", "Secondary objective reward");
	return Upgrades->GrantRewardCard(Card);
}
