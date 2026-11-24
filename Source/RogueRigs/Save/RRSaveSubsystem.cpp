// Rogue Rigs - save slots (task-593-01). See RRSaveSubsystem.h.

#include "Save/RRSaveSubsystem.h"

#include "Engine/GameInstance.h"
#include "Engine/World.h"
#include "HAL/FileManager.h"
#include "HAL/PlatformProcess.h"
#include "Kismet/GameplayStatics.h"
#include "Misc/CommandLine.h"
#include "Misc/FileHelper.h"
#include "Misc/Parse.h"
#include "Misc/Paths.h"
#include "RogueRigs.h"
#include "Save/RRSaveSlotData.h"

void URRSaveSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);
	FString Directory;
	if (FParse::Value(FCommandLine::Get(), TEXT("RRSaveDir="), Directory) && !Directory.IsEmpty())
	{
		SetSaveDirectoryOverride(Directory);
	}
	int32 SlotIndex = 0;
	if (FParse::Value(FCommandLine::Get(), TEXT("RRSaveSlot="), SlotIndex))
	{
		const bool bLoaded = LoadOrCreateSlot(SlotIndex);
		UE_LOG(LogRogueRigs, Log, TEXT("URRSaveSubsystem: -RRSaveSlot=%d %s."), SlotIndex, bLoaded ? TEXT("loaded") : TEXT("refused"));
	}
	UE_LOG(LogRogueRigs, Log, TEXT("URRSaveSubsystem: save folder %s."), *GetSaveDirectory());
}

void URRSaveSubsystem::Deinitialize()
{
	if (ActiveSlot)
	{
		WriteActiveSlot(TEXT("game quit"));
	}
	Super::Deinitialize();
}

URRSaveSubsystem* URRSaveSubsystem::Get(const UObject* WorldContext)
{
	const UWorld* World = WorldContext ? WorldContext->GetWorld() : nullptr;
	const UGameInstance* GameInstance = World ? World->GetGameInstance() : nullptr;
	return GameInstance ? GameInstance->GetSubsystem<URRSaveSubsystem>() : nullptr;
}

FString URRSaveSubsystem::GetSaveDirectory() const
{
	if (!SaveDirectoryOverride.IsEmpty())
	{
		return SaveDirectoryOverride;
	}
	return FPaths::Combine(FString(FPlatformProcess::UserSettingsDir()), TEXT("RogueRigs"), TEXT("SaveSlots"));
}

FString URRSaveSubsystem::GetSlotFilePath(int32 SlotIndex) const
{
	return FPaths::Combine(GetSaveDirectory(), FString::Printf(TEXT("Slot%d.sav"), SlotIndex));
}

FText URRSaveSubsystem::FormatLastSave(const FDateTime& DateTime)
{
	return FText::FromString(FString::Printf(TEXT("%02d-%02d-%04d %02d:%02d:%02d"), DateTime.GetDay(), DateTime.GetMonth(),
		DateTime.GetYear(), DateTime.GetHour(), DateTime.GetMinute(), DateTime.GetSecond()));
}

FText URRSaveSubsystem::FormatPlayTime(double Seconds)
{
	const int64 TotalMinutes = FMath::Max<int64>(0, static_cast<int64>(FMath::FloorToDouble(Seconds / 60.0)));
	return FText::FromString(FString::Printf(TEXT("%lld:%02lld"), TotalMinutes / 60, TotalMinutes % 60));
}

FRRSaveSlotSummary URRSaveSubsystem::MakeSummary(int32 SlotIndex, const URRSaveSlotData* Data, double ExtraPlaySeconds)
{
	FRRSaveSlotSummary Out;
	Out.SlotIndex = SlotIndex;
	if (!Data)
	{
		return Out;
	}
	Out.bUsed = true;
	Out.LastSaveAt = Data->LastSaveAt;
	Out.PlayTimeSeconds = Data->PlayTimeSeconds + ExtraPlaySeconds;
	Out.RunsStarted = Data->RunsStarted;
	Out.RiftstoneBalance = Data->RiftstoneBalance;
	Out.LastSaveText = FormatLastSave(Out.LastSaveAt);
	Out.PlayTimeText = FormatPlayTime(Out.PlayTimeSeconds);
	Out.RunsStartedText = FText::AsNumber(Out.RunsStarted, &FNumberFormattingOptions::DefaultNoGrouping());
	return Out;
}

FRRSaveSlotSummary URRSaveSubsystem::GetSlotSummary(int32 SlotIndex) const
{
	if (!IsValidSlotIndex(SlotIndex))
	{
		return FRRSaveSlotSummary();
	}
	if (ActiveSlot && ActiveSlotIndex == SlotIndex)
	{
		return MakeSummary(SlotIndex, ActiveSlot, FPlatformTime::Seconds() - PlayTimeFoldSeconds);
	}
	return MakeSummary(SlotIndex, ReadSlotFile(SlotIndex), 0.0);
}

TArray<FRRSaveSlotSummary> URRSaveSubsystem::ListSlots() const
{
	TArray<FRRSaveSlotSummary> Out;
	for (int32 SlotIndex = 1; SlotIndex <= GetSlotCount(); ++SlotIndex)
	{
		Out.Add(GetSlotSummary(SlotIndex));
	}
	return Out;
}

bool URRSaveSubsystem::IsSlotUsed(int32 SlotIndex) const
{
	return IsValidSlotIndex(SlotIndex) && IFileManager::Get().FileExists(*GetSlotFilePath(SlotIndex));
}

URRSaveSlotData* URRSaveSubsystem::ReadSlotFile(int32 SlotIndex) const
{
	const FString Path = GetSlotFilePath(SlotIndex);
	if (!IFileManager::Get().FileExists(*Path))
	{
		return nullptr;
	}
	TArray<uint8> Bytes;
	if (!FFileHelper::LoadFileToArray(Bytes, *Path))
	{
		UE_LOG(LogRogueRigs, Warning, TEXT("URRSaveSubsystem: slot %d unreadable (%s)."), SlotIndex, *Path);
		return nullptr;
	}
	URRSaveSlotData* Data = Cast<URRSaveSlotData>(UGameplayStatics::LoadGameFromMemory(Bytes));
	if (!Data)
	{
		UE_LOG(LogRogueRigs, Warning, TEXT("URRSaveSubsystem: slot %d is not a slot file (%s)."), SlotIndex, *Path);
	}
	return Data;
}

bool URRSaveSubsystem::WriteSlotFile(int32 SlotIndex, URRSaveSlotData* Data) const
{
	TArray<uint8> Bytes;
	if (!Data || !UGameplayStatics::SaveGameToMemory(Data, Bytes))
	{
		return false;
	}
	const FString Path = GetSlotFilePath(SlotIndex);
	const FString TempPath = Path + TEXT(".tmp");
	IFileManager::Get().MakeDirectory(*GetSaveDirectory(), /*Tree*/ true);
	if (!FFileHelper::SaveArrayToFile(Bytes, *TempPath))
	{
		UE_LOG(LogRogueRigs, Error, TEXT("URRSaveSubsystem: slot %d write failed (%s)."), SlotIndex, *TempPath);
		return false;
	}
	if (!IFileManager::Get().Move(*Path, *TempPath, /*bReplace*/ true))
	{
		UE_LOG(LogRogueRigs, Error, TEXT("URRSaveSubsystem: slot %d move failed (%s)."), SlotIndex, *Path);
		return false;
	}
	return true;
}

void URRSaveSubsystem::FoldPlayTime()
{
	const double Now = FPlatformTime::Seconds();
	if (ActiveSlot)
	{
		ActiveSlot->PlayTimeSeconds += FMath::Max(0.0, Now - PlayTimeFoldSeconds);
	}
	PlayTimeFoldSeconds = Now;
}

double URRSaveSubsystem::GetActivePlayTimeSeconds() const
{
	return ActiveSlot ? ActiveSlot->PlayTimeSeconds + FMath::Max(0.0, FPlatformTime::Seconds() - PlayTimeFoldSeconds) : 0.0;
}

bool URRSaveSubsystem::WriteActiveSlot(const TCHAR* Reason)
{
	if (!ActiveSlot)
	{
		return false;
	}
	FoldPlayTime();
	ActiveSlot->LastSaveAt = FDateTime::Now();
	const bool bWritten = WriteSlotFile(ActiveSlotIndex, ActiveSlot);
	UE_LOG(LogRogueRigs, Log, TEXT("URRSaveSubsystem: slot %d %s (%s): Riftstone %d, runs started %d, play time %s, last save %s."),
		ActiveSlotIndex, bWritten ? TEXT("written") : TEXT("NOT written"), Reason, ActiveSlot->RiftstoneBalance, ActiveSlot->RunsStarted,
		*FormatPlayTime(ActiveSlot->PlayTimeSeconds).ToString(), *FormatLastSave(ActiveSlot->LastSaveAt).ToString());
	OnSlotChanged.Broadcast(ActiveSlotIndex);
	return bWritten;
}

void URRSaveSubsystem::UnloadActiveSlot()
{
	if (!ActiveSlot)
	{
		return;
	}
	WriteActiveSlot(TEXT("slot unloaded"));
	const int32 Previous = ActiveSlotIndex;
	ActiveSlot = nullptr;
	ActiveSlotIndex = 0;
	OnSlotChanged.Broadcast(Previous);
}

bool URRSaveSubsystem::CreateSlot(int32 SlotIndex)
{
	if (!IsValidSlotIndex(SlotIndex) || IsSlotUsed(SlotIndex))
	{
		UE_LOG(LogRogueRigs, Warning, TEXT("URRSaveSubsystem: create slot %d refused (%s)."), SlotIndex,
			IsValidSlotIndex(SlotIndex) ? TEXT("slot used") : TEXT("invalid slot"));
		return false;
	}
	UnloadActiveSlot();
	URRSaveSlotData* Data = NewObject<URRSaveSlotData>(this);
	Data->CreatedAt = FDateTime::Now();
	ActiveSlot = Data;
	ActiveSlotIndex = SlotIndex;
	PlayTimeFoldSeconds = FPlatformTime::Seconds();
	bRunEndRecorded = false;
	if (!WriteActiveSlot(TEXT("slot created")))
	{
		ActiveSlot = nullptr;
		ActiveSlotIndex = 0;
		return false;
	}
	return true;
}

bool URRSaveSubsystem::LoadSlot(int32 SlotIndex)
{
	if (!IsValidSlotIndex(SlotIndex))
	{
		UE_LOG(LogRogueRigs, Warning, TEXT("URRSaveSubsystem: load slot %d refused (invalid slot)."), SlotIndex);
		return false;
	}
	if (ActiveSlot && ActiveSlotIndex == SlotIndex)
	{
		return true;
	}
	URRSaveSlotData* Data = ReadSlotFile(SlotIndex);
	if (!Data)
	{
		UE_LOG(LogRogueRigs, Warning, TEXT("URRSaveSubsystem: load slot %d refused (empty or unreadable)."), SlotIndex);
		return false;
	}
	UnloadActiveSlot();
	ActiveSlot = Data;
	ActiveSlotIndex = SlotIndex;
	PlayTimeFoldSeconds = FPlatformTime::Seconds();
	bRunEndRecorded = false;
	UE_LOG(LogRogueRigs, Log, TEXT("URRSaveSubsystem: slot %d loaded: Riftstone %d, runs started %d, play time %s, last save %s."),
		SlotIndex, Data->RiftstoneBalance, Data->RunsStarted, *FormatPlayTime(Data->PlayTimeSeconds).ToString(),
		*FormatLastSave(Data->LastSaveAt).ToString());
	OnSlotChanged.Broadcast(SlotIndex);
	return true;
}

bool URRSaveSubsystem::LoadOrCreateSlot(int32 SlotIndex)
{
	return IsSlotUsed(SlotIndex) ? LoadSlot(SlotIndex) : CreateSlot(SlotIndex);
}

bool URRSaveSubsystem::DeleteSlot(int32 SlotIndex)
{
	if (!IsValidSlotIndex(SlotIndex))
	{
		return false;
	}
	if (ActiveSlot && ActiveSlotIndex == SlotIndex)
	{
		ActiveSlot = nullptr;
		ActiveSlotIndex = 0;
	}
	const FString Path = GetSlotFilePath(SlotIndex);
	const bool bDeleted = !IFileManager::Get().FileExists(*Path) || IFileManager::Get().Delete(*Path, /*RequireExists*/ false, /*EvenReadOnly*/ true);
	UE_LOG(LogRogueRigs, Log, TEXT("URRSaveSubsystem: slot %d %s."), SlotIndex, bDeleted ? TEXT("deleted") : TEXT("NOT deleted"));
	OnSlotChanged.Broadcast(SlotIndex);
	return bDeleted;
}

void URRSaveSubsystem::NotifyRunStarted()
{
	bRunEndRecorded = false;
	if (!ActiveSlot)
	{
		return;
	}
	++ActiveSlot->RunsStarted;
	WriteActiveSlot(TEXT("run started"));
}

bool URRSaveSubsystem::RecordRunEnd(bool bRunWon, int32 RiftstoneCredit, const TCHAR* Reason)
{
	if (bRunEndRecorded || !ActiveSlot)
	{
		return false;
	}
	bRunEndRecorded = true;
	ActiveSlot->RiftstoneBalance += FMath::Max(0, RiftstoneCredit);
	UE_LOG(LogRogueRigs, Log, TEXT("URRSaveSubsystem: run end recorded (%s, %s): Riftstone credited %d."), bRunWon ? TEXT("run won") : TEXT("run lost"),
		Reason, FMath::Max(0, RiftstoneCredit));
	WriteActiveSlot(TEXT("run end"));
	return true;
}
