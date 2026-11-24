// Rogue Rigs - meta upgrades (task-593-02). See RRMetaUpgradeSubsystem.h.

#include "Upgrades/RRMetaUpgradeSubsystem.h"

#include "Engine/DataTable.h"
#include "Engine/GameInstance.h"
#include "Engine/Texture2D.h"
#include "Engine/World.h"
#include "GAS/RRBaseStatsLoader.h"
#include "Objectives/RRRunFlowSubsystem.h"
#include "Player/RRMiner.h"
#include "RogueRigs.h"
#include "Save/RRSaveSlotData.h"
#include "Save/RRSaveSubsystem.h"
#include "Upgrades/RRUpgradeComponent.h"

const TCHAR* URRMetaUpgradeSubsystem::MetaUpgradesPath = TEXT("RogueRigs/Data/Tables/MetaUpgrades.csv");
const FName URRMetaUpgradeSubsystem::StartingDuskiteStat(TEXT("StartingDuskite"));

URRMetaUpgradeSubsystem* URRMetaUpgradeSubsystem::Get(const UObject* WorldContext)
{
	const UWorld* World = WorldContext ? WorldContext->GetWorld() : nullptr;
	const UGameInstance* GameInstance = World ? World->GetGameInstance() : nullptr;
	return GameInstance ? GameInstance->GetSubsystem<URRMetaUpgradeSubsystem>() : nullptr;
}

const UDataTable* URRMetaUpgradeSubsystem::GetTable()
{
	return FRRBaseStatsLoader::GetCachedTable(MetaUpgradesPath, FRRMetaUpgradeRow::StaticStruct());
}

void URRMetaUpgradeSubsystem::SetSaveOverride(URRSaveSubsystem* Save)
{
	SaveOverride = Save;
}

URRSaveSubsystem* URRMetaUpgradeSubsystem::GetSave() const
{
	if (URRSaveSubsystem* Override = SaveOverride.Get())
	{
		return Override;
	}
	const UGameInstance* GameInstance = GetGameInstance();
	return GameInstance ? GameInstance->GetSubsystem<URRSaveSubsystem>() : nullptr;
}

TArray<FName> URRMetaUpgradeSubsystem::GetUpgradeIds() const
{
	const UDataTable* Table = GetTable();
	return Table ? Table->GetRowNames() : TArray<FName>();
}

bool URRMetaUpgradeSubsystem::GetRow(FName Id, FRRMetaUpgradeRow& OutRow) const
{
	const UDataTable* Table = GetTable();
	const FRRMetaUpgradeRow* Row = Table ? Table->FindRow<FRRMetaUpgradeRow>(Id, TEXT("meta upgrade"), /*bWarnIfRowMissing*/ false) : nullptr;
	if (!Row)
	{
		return false;
	}
	OutRow = *Row;
	return true;
}

int32 URRMetaUpgradeSubsystem::GetLevelCost(const FRRMetaUpgradeRow& Row, int32 Level)
{
	if (Level <= 0)
	{
		return 0;
	}
	return Level == 1 ? Row.FirstLevelCost : Row.CostStep * (Level - 1);
}

int32 URRMetaUpgradeSubsystem::GetLevel(FName Id) const
{
	const URRSaveSubsystem* Save = GetSave();
	const URRSaveSlotData* Data = Save ? Save->GetActiveSlotData() : nullptr;
	const int32* Level = Data ? Data->UpgradeLevels.Find(Id) : nullptr;
	return Level ? FMath::Max(0, *Level) : 0;
}

int32 URRMetaUpgradeSubsystem::GetBalance() const
{
	const URRSaveSubsystem* Save = GetSave();
	const URRSaveSlotData* Data = Save ? Save->GetActiveSlotData() : nullptr;
	return Data ? Data->RiftstoneBalance : 0;
}

int32 URRMetaUpgradeSubsystem::GetSpent() const
{
	const URRSaveSubsystem* Save = GetSave();
	const URRSaveSlotData* Data = Save ? Save->GetActiveSlotData() : nullptr;
	return Data ? Data->RiftstoneSpent : 0;
}

FText URRMetaUpgradeSubsystem::FormatValue(const FRRMetaUpgradeRow& Row, int32 Level)
{
	FNumberFormattingOptions Options;
	Options.MinimumFractionalDigits = 0;
	Options.MaximumFractionalDigits = 1;
	Options.UseGrouping = false;
	const float Value = Row.DisplayStep * FMath::Max(0, Level);
	return FText::FromString(TEXT("+") + FText::AsNumber(Value, &Options, FInternationalization::Get().GetInvariantCulture()).ToString() + Row.DisplaySuffix);
}

FRRMetaUpgradeInfo URRMetaUpgradeSubsystem::GetUpgradeInfo(FName Id) const
{
	FRRMetaUpgradeInfo Info;
	Info.Id = Id;
	FRRMetaUpgradeRow Row;
	if (!GetRow(Id, Row))
	{
		return Info;
	}
	Info.DisplayName = Row.DisplayName;
	Info.Description = Row.Description;
	Info.Icon = Row.Icon.IsValid() ? Cast<UTexture2D>(Row.Icon.TryLoad()) : nullptr;
	Info.MaxLevel = FMath::Max(0, Row.MaxLevel);
	Info.Level = FMath::Min(GetLevel(Id), Info.MaxLevel);
	Info.bMaxed = Info.Level >= Info.MaxLevel;
	Info.NextCost = Info.bMaxed ? 0 : GetLevelCost(Row, Info.Level + 1);
	const URRSaveSubsystem* Save = GetSave();
	Info.bCanBuy = Save && Save->HasActiveSlot() && !Info.bMaxed && GetBalance() >= Info.NextCost;
	Info.LevelText = FText::FromString(FString::Printf(TEXT("%d/%d"), Info.Level, Info.MaxLevel));
	Info.CurrentValueText = FormatValue(Row, Info.Level);
	Info.NextValueText = Info.bMaxed ? FText::GetEmpty() : FormatValue(Row, Info.Level + 1);
	Info.CostText = Info.bMaxed ? FText::GetEmpty() : FText::AsNumber(Info.NextCost, &FNumberFormattingOptions::DefaultNoGrouping());
	return Info;
}

bool URRMetaUpgradeSubsystem::Buy(FName Id)
{
	URRSaveSubsystem* Save = GetSave();
	URRSaveSlotData* Data = Save ? Save->GetActiveSlotData() : nullptr;
	const FRRMetaUpgradeInfo Info = GetUpgradeInfo(Id);
	if (!Data || Info.MaxLevel <= 0 || !Info.bCanBuy)
	{
		UE_LOG(LogRogueRigs, Log, TEXT("URRMetaUpgradeSubsystem: %s level %d refused (%s)."), *Id.ToString(), Info.Level + 1,
			!Data ? TEXT("no save slot loaded") : (Info.MaxLevel <= 0 ? TEXT("unknown upgrade") : (Info.bMaxed ? TEXT("max level") : TEXT("balance short"))));
		return false;
	}
	Data->RiftstoneBalance -= Info.NextCost;
	Data->RiftstoneSpent += Info.NextCost;
	Data->UpgradeLevels.FindOrAdd(Id) = Info.Level + 1;
	UE_LOG(LogRogueRigs, Log, TEXT("URRMetaUpgradeSubsystem: %s bought level %d/%d for %d Riftstone, balance %d."), *Id.ToString(), Info.Level + 1,
		Info.MaxLevel, Info.NextCost, Data->RiftstoneBalance);
	Save->WriteActiveSlot(TEXT("upgrade bought"));
	OnMetaUpgradesChanged.Broadcast(Data->RiftstoneBalance);
	return true;
}

int32 URRMetaUpgradeSubsystem::RefundAll()
{
	URRSaveSubsystem* Save = GetSave();
	URRSaveSlotData* Data = Save ? Save->GetActiveSlotData() : nullptr;
	if (!Data)
	{
		return 0;
	}
	const int32 Refunded = FMath::Max(0, Data->RiftstoneSpent);
	Data->RiftstoneBalance += Refunded;
	Data->RiftstoneSpent = 0;
	Data->UpgradeLevels.Reset();
	UE_LOG(LogRogueRigs, Log, TEXT("URRMetaUpgradeSubsystem: Refund All gave back %d Riftstone, balance %d."), Refunded, Data->RiftstoneBalance);
	Save->WriteActiveSlot(TEXT("upgrades refunded"));
	OnMetaUpgradesChanged.Broadcast(Data->RiftstoneBalance);
	return Refunded;
}

TArray<FRRUpgradeCard> URRMetaUpgradeSubsystem::BuildMetaCards() const
{
	TArray<FRRUpgradeCard> Cards;
	const UEnum* StatEnum = StaticEnum<ERRUpgradeStat>();
	for (const FName& Id : GetUpgradeIds())
	{
		FRRMetaUpgradeRow Row;
		const int32 Level = GetLevel(Id);
		if (Level <= 0 || !GetRow(Id, Row) || Row.Stat == StartingDuskiteStat)
		{
			continue;
		}
		const int64 StatValue = StatEnum->GetValueByNameString(Row.Stat.ToString());
		if (StatValue == INDEX_NONE)
		{
			UE_LOG(LogRogueRigs, Warning, TEXT("URRMetaUpgradeSubsystem: row %s has an unknown stat %s."), *Id.ToString(), *Row.Stat.ToString());
			continue;
		}
		FRRUpgradeCard& Card = Cards.AddDefaulted_GetRef();
		Card.CardType = ERRUpgradeCardType::StatUpgrade;
		Card.Stat = static_cast<ERRUpgradeStat>(StatValue);
		Card.Target = Row.Target;
		Card.Operation = Row.Operation;
		Card.Value = Row.StepValue * FMath::Min(Level, FMath::Max(0, Row.MaxLevel));
		Card.DisplayName = Row.DisplayName;
		Card.ValueText = FormatValue(Row, Level);
	}
	return Cards;
}

int32 URRMetaUpgradeSubsystem::GetStartingDuskite() const
{
	for (const FName& Id : GetUpgradeIds())
	{
		FRRMetaUpgradeRow Row;
		if (GetRow(Id, Row) && Row.Stat == StartingDuskiteStat)
		{
			return FMath::Max(0, FMath::RoundToInt32(Row.StepValue * FMath::Min(GetLevel(Id), FMath::Max(0, Row.MaxLevel))));
		}
	}
	return 0;
}

void URRMetaUpgradeSubsystem::ApplyToMiner(ARRMiner& Miner, bool bRunStart)
{
	const URRSaveSubsystem* Save = GetSave();
	if (!Save || !Save->HasActiveSlot())
	{
		return;
	}
	const TArray<FRRUpgradeCard> Cards = BuildMetaCards();
	URRUpgradeComponent* Upgrades = Miner.GetUpgrades();
	const int32 Applied = Upgrades ? Upgrades->ApplyMetaCards(Cards) : 0;
	int32 Duskite = 0;
	if (bRunStart)
	{
		Duskite = GetStartingDuskite();
		URRRunFlowSubsystem* RunFlow = Miner.GetWorld() ? Miner.GetWorld()->GetSubsystem<URRRunFlowSubsystem>() : nullptr;
		if (Duskite > 0 && RunFlow)
		{
			RunFlow->GrantStartingOre(Duskite);
		}
	}
	UE_LOG(LogRogueRigs, Log, TEXT("URRMetaUpgradeSubsystem: slot %d bonuses on %s: %d stat cards applied%s, starting Duskite %d."),
		Save->GetActiveSlotIndex(), *GetNameSafe(&Miner), Applied, bRunStart ? TEXT(" (run start)") : TEXT(" (next level)"), Duskite);
}
