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
#include "Misc/EngineVersion.h"
#include "Misc/Paths.h"
#include "RogueRigs.h"
#include "Save/RRSaveSlotData.h"
#include "Serialization/CustomVersion.h"
#include "Serialization/MemoryReader.h"
#include "Serialization/ObjectAndNameAsStringProxyArchive.h"
#include "UObject/PropertyTypeName.h"
#include "UObject/UnrealType.h"

namespace RRSaveFile
{
	/** First bytes of a save game file (UE_SAVEGAME_FILE_TYPE_TAG of GameplayStatics.cpp, "SAVG") and the oldest file version read (the one of UE 5.8). */
	constexpr int32 FileTypeTag = 0x53415647;
	constexpr int32 FileVersion = 3;

	/** Reader that refuses any string longer than the file, so damaged lengths raise an error instead of an allocation. */
	class FSlotReader : public FMemoryReader
	{
	public:
		explicit FSlotReader(const TArray<uint8>& InBytes)
			: FMemoryReader(InBytes, /*bIsPersistent*/ true)
		{
			ArMaxSerializeSize = InBytes.Num();
		}
	};

	/** Names as strings, like the engine's save game archive, but a name that no FName can hold is an error, not a crash. */
	struct FSlotProxy : public FObjectAndNameAsStringProxyArchive
	{
		explicit FSlotProxy(FArchive& InInner)
			: FObjectAndNameAsStringProxyArchive(InInner, /*bInLoadIfFindFails*/ false)
		{
		}

		using FObjectAndNameAsStringProxyArchive::operator<<;

		virtual FArchive& operator<<(FName& Name) override
		{
			FString Text;
			InnerArchive << Text;
			if (InnerArchive.IsError() || Text.Len() >= NAME_SIZE)
			{
				InnerArchive.SetError();
				SetError();
				Name = NAME_None;
				return *this;
			}
			Name = FName(*Text);
			return *this;
		}
	};

	/** Reads a string that fits in an FName; false when its length or the bytes left do not allow it. */
	bool ReadName(FArchive& Ar, FString& Out)
	{
		const int64 Start = Ar.Tell();
		int32 Length = 0;
		Ar << Length;
		const int64 Chars = FMath::Abs(static_cast<int64>(Length));
		if (Ar.IsError() || Chars < 1 || Chars > NAME_SIZE || Chars * (Length < 0 ? 2 : 1) > Ar.TotalSize() - Ar.Tell())
		{
			return false;
		}
		Ar.Seek(Start);
		Ar << Out;
		return !Ar.IsError() && Out.Len() == Chars - 1;
	}

	/** Reads a property type into Out as FPropertyTypeName prints it: "MapProperty(NameProperty,IntProperty)". */
	bool ReadType(FArchive& Ar, FString& Out, int32 Depth = 0)
	{
		FString Name;
		int32 InnerCount = 0;
		if (Depth > 3 || !ReadName(Ar, Name))
		{
			return false;
		}
		Ar << InnerCount;
		if (Ar.IsError() || InnerCount < 0 || InnerCount > 2)
		{
			return false;
		}
		Out += Name;
		for (int32 Index = 0; Index < InnerCount; ++Index)
		{
			Out += Index == 0 ? TEXT("(") : TEXT(",");
			if (!ReadType(Ar, Out, Depth + 1))
			{
				return false;
			}
		}
		Out += InnerCount > 0 ? TEXT(")") : TEXT("");
		return true;
	}

	/** True when the value of Property, from the position of Ar to End, has the size and the content its type must have. */
	bool CheckValue(FArchive& Ar, const FProperty* Property, int64 End)
	{
		if (Property->IsA<FNumericProperty>() || Property->IsA<FStructProperty>())
		{
			return End - Ar.Tell() == Property->GetElementSize();
		}
		const FMapProperty* Map = CastField<FMapProperty>(Property);
		if (!Map || !Map->KeyProp->IsA<FNameProperty>() || !Map->ValueProp->IsA<FIntProperty>())
		{
			return false;
		}
		int32 Removed = 0;
		int32 Count = 0;
		Ar << Removed << Count;
		if (Ar.IsError() || Removed != 0 || Count < 0)
		{
			return false;
		}
		for (int32 Index = 0; Index < Count; ++Index)
		{
			FString Key;
			int32 Value = 0;
			if (!ReadName(Ar, Key))
			{
				return false;
			}
			Ar << Value;
			if (Ar.IsError() || Ar.Tell() > End)
			{
				return false;
			}
		}
		return Ar.Tell() == End;
	}

	/**
	 * Walks the saved properties of URRSaveSlotData from the position of Ar and returns true when they are whole and end with the file.
	 * Needed before UObject::Serialize, which stops the game (checkf) on a property cut short. A name or a type the class does not have
	 * counts as damage: skipping it would reset that value without a word. So a property removed from URRSaveSlotData must stay
	 * declared, and a property of a new kind needs its case in CheckValue.
	 */
	bool CheckProperties(FArchive& Ar)
	{
		// Flags of FPropertyTag a slot can have: value written natively (0x08), bool value (0x10).
		constexpr uint8 KnownFlags = 0x18;
		// Extension byte of UStruct::SerializeVersionedTaggedProperties, no extension in a slot.
		uint8 Extension = 0;
		Ar << Extension;
		if (Ar.IsError() || Extension != 0)
		{
			return false;
		}
		for (;;)
		{
			FString Name;
			if (!ReadName(Ar, Name))
			{
				return false;
			}
			if (Name == TEXT("None"))
			{
				// UObject::Serialize ends with "has a guid", always false here.
				int32 HasGuid = 0;
				Ar << HasGuid;
				return !Ar.IsError() && HasGuid == 0 && Ar.AtEnd();
			}
			const FProperty* Property = URRSaveSlotData::StaticClass()->FindPropertyByName(FName(*Name));
			FString Type;
			int32 Size = 0;
			uint8 Flags = 0;
			if (!Property || !ReadType(Ar, Type))
			{
				return false;
			}
			UE::FPropertyTypeNameBuilder Expected;
			Property->SaveTypeName(Expected);
			Ar << Size << Flags;
			const int64 End = Ar.Tell() + Size;
			if (Ar.IsError() || Type != WriteToString<128>(Expected.Build()).ToView() || (Flags & ~KnownFlags) != 0 || Size < 0 || End > Ar.TotalSize()
				|| !CheckValue(Ar, Property, End))
			{
				return false;
			}
			Ar.Seek(End);
		}
	}
}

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
	Out.AureliteBalance = Data->RiftstoneBalance;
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
	FRRSaveSlotSummary Out = MakeSummary(SlotIndex, ReadSlotFile(SlotIndex), 0.0);
	Out.bUnreadable = !Out.bUsed && IsSlotUsed(SlotIndex);
	return Out;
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
	URRSaveSlotData* Data = DeserializeSlot(Bytes);
	if (!Data)
	{
		UE_LOG(LogRogueRigs, Warning, TEXT("URRSaveSubsystem: slot %d is damaged or not a slot file (%s)."), SlotIndex, *Path);
	}
	return Data;
}

URRSaveSlotData* URRSaveSubsystem::DeserializeSlot(const TArray<uint8>& Bytes)
{
	// Header, as FSaveGameHeader::Read of GameplayStatics.cpp (private to the engine), each step checked before the next.
	RRSaveFile::FSlotReader Reader(Bytes);
	int32 Tag = 0;
	int32 FileVersion = 0;
	Reader << Tag << FileVersion;
	if (Reader.IsError() || Tag != RRSaveFile::FileTypeTag || FileVersion < RRSaveFile::FileVersion)
	{
		return nullptr;
	}
	FPackageFileVersion PackageVersion;
	FEngineVersion EngineVersion;
	int32 CustomVersionFormat = 0;
	Reader << PackageVersion;
	// The version picks the property layout the engine reads: only the ones CheckProperties knows, up to the running engine.
	if (Reader.IsError() || PackageVersion.FileVersionUE4 != GPackageFileUEVersion.FileVersionUE4
		|| PackageVersion.FileVersionUE5 < static_cast<int32>(EUnrealEngineObjectUE5Version::PROPERTY_TAG_COMPLETE_TYPE_NAME)
		|| PackageVersion.FileVersionUE5 > GPackageFileUEVersion.FileVersionUE5)
	{
		return nullptr;
	}
	// Three version numbers and the changelist, then the branch name, checked first: a damaged length is an engine error line.
	const int64 EngineVersionOffset = Reader.Tell();
	FString Branch;
	Reader.Seek(FMath::Min<int64>(EngineVersionOffset + 3 * sizeof(uint16) + sizeof(uint32), Reader.TotalSize()));
	if (!RRSaveFile::ReadName(Reader, Branch))
	{
		return nullptr;
	}
	Reader.Seek(EngineVersionOffset);
	Reader << EngineVersion;
	Reader << CustomVersionFormat;
	if (Reader.IsError() || CustomVersionFormat != static_cast<int32>(ECustomVersionSerializationFormat::Latest))
	{
		return nullptr;
	}
	// Number of custom versions, a guid and a number each: checked against the bytes left before the engine allocates them.
	const int64 VersionsOffset = Reader.Tell();
	int32 VersionCount = 0;
	Reader << VersionCount;
	constexpr int64 BytesPerVersion = sizeof(FGuid) + sizeof(int32);
	if (Reader.IsError() || VersionCount < 0 || VersionCount * BytesPerVersion > Reader.TotalSize() - Reader.Tell())
	{
		return nullptr;
	}
	Reader.Seek(VersionsOffset);
	FCustomVersionContainer CustomVersions;
	CustomVersions.Serialize(Reader, ECustomVersionSerializationFormat::Latest);
	Reader.SetUEVer(PackageVersion);
	Reader.SetEngineVer(EngineVersion);
	Reader.SetCustomVersions(CustomVersions);
	FString ClassName;
	if (!RRSaveFile::ReadName(Reader, ClassName) || ClassName != URRSaveSlotData::StaticClass()->GetPathName())
	{
		return nullptr;
	}

	const int64 PropertiesOffset = Reader.Tell();
	if (!RRSaveFile::CheckProperties(Reader))
	{
		return nullptr;
	}
	Reader.Seek(PropertiesOffset);

	URRSaveSlotData* Data = NewObject<URRSaveSlotData>(GetTransientPackage());
	RRSaveFile::FSlotProxy Proxy(Reader);
	Data->Serialize(Proxy);
	// Values no save can hold mean damaged bytes.
	const bool bWhole = !Reader.IsError() && !Proxy.IsError() && Reader.AtEnd();
	const bool bSane = Data->Version >= 1 && Data->RiftstoneBalance >= 0 && Data->RiftstoneSpent >= 0 && Data->RunsStarted >= 0
		&& FMath::IsFinite(Data->PlayTimeSeconds) && Data->PlayTimeSeconds >= 0.0
		&& Data->LastSaveAt > FDateTime::MinValue() && Data->LastSaveAt <= FDateTime::MaxValue();
	return bWhole && bSane ? Data : nullptr;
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
	UE_LOG(LogRogueRigs, Log, TEXT("URRSaveSubsystem: slot %d %s (%s): Aurelite %d, runs started %d, play time %s, last save %s."),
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
		UE_LOG(LogRogueRigs, Warning, TEXT("URRSaveSubsystem: load slot %d refused (%s)."), SlotIndex, IsSlotUsed(SlotIndex) ? TEXT("unreadable") : TEXT("empty"));
		return false;
	}
	UnloadActiveSlot();
	ActiveSlot = Data;
	ActiveSlotIndex = SlotIndex;
	PlayTimeFoldSeconds = FPlatformTime::Seconds();
	bRunEndRecorded = false;
	UE_LOG(LogRogueRigs, Log, TEXT("URRSaveSubsystem: slot %d loaded: Aurelite %d, runs started %d, play time %s, last save %s."),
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

bool URRSaveSubsystem::RecordRunEnd(bool bRunWon, int32 AureliteCredit, const TCHAR* Reason)
{
	if (bRunEndRecorded || !ActiveSlot)
	{
		return false;
	}
	bRunEndRecorded = true;
	ActiveSlot->RiftstoneBalance += FMath::Max(0, AureliteCredit);
	UE_LOG(LogRogueRigs, Log, TEXT("URRSaveSubsystem: run end recorded (%s, %s): Aurelite credited %d."), bRunWon ? TEXT("run won") : TEXT("run lost"),
		Reason, FMath::Max(0, AureliteCredit));
	WriteActiveSlot(TEXT("run end"));
	return true;
}
