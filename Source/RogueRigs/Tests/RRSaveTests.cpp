// Rogue Rigs - automation tests of the save slots (task-593-01): create, list, load, delete, data kept by a new subsystem (relaunch),
// runs started, play time, last save, run end recorded once, card texts; damaged and cut files (never loaded, overwritten or fatal);
// a key held on the saves screen.

#include "Misc/AutomationTest.h"

#if WITH_DEV_AUTOMATION_TESTS

#include "Blueprint/UserWidget.h"
#include "Engine/Engine.h"
#include "Engine/GameInstance.h"
#include "HAL/FileManager.h"
#include "InputCoreTypes.h"
#include "Menu/RRSavesScreenWidget.h"
#include "Misc/FileHelper.h"
#include "Misc/Paths.h"
#include "Save/RRSaveSlotData.h"
#include "Save/RRSaveSubsystem.h"
#include "Tests/RRTestHarness.h"
#include "UObject/StrongObjectPtr.h"

namespace RRSaveTests
{
	/** A save subsystem on its own game instance, writing to a fresh temporary folder (never the user's slots). */
	struct FTestSave
	{
		FTestSave(const FString& InDirectory)
			: Directory(InDirectory)
		{
			GameInstance.Reset(NewObject<UGameInstance>(GEngine));
			Save.Reset(NewObject<URRSaveSubsystem>(GameInstance.Get()));
			Save->SetSaveDirectoryOverride(Directory);
		}

		FString Directory;
		TStrongObjectPtr<UGameInstance> GameInstance;
		TStrongObjectPtr<URRSaveSubsystem> Save;
	};

	/** Gives the tests the protected slot file reader. */
	struct FSlotReadAccess : public URRSaveSubsystem
	{
		static URRSaveSlotData* Read(const TArray<uint8>& Bytes) { return DeserializeSlot(Bytes); }
	};

	/** Gives the tests the protected key filter of the saves screen: true when the buttons never see the key. */
	struct FSavesKeyAccess : public URRSavesScreenWidget
	{
		static bool Swallows(URRSavesScreenWidget* Screen, const FKey& Key, bool bRepeat)
		{
			return (Screen->*(&FSavesKeyAccess::NativeOnPreviewKeyDown))(FGeometry(), FKeyEvent(Key, FModifierKeysState(), 0, bRepeat, 0, 0)).IsEventHandled();
		}
	};

	FString MakeTestDirectory()
	{
		const FString Directory = FPaths::Combine(FPaths::ProjectSavedDir(), TEXT("Automation"), TEXT("SaveSlots"), FGuid::NewGuid().ToString());
		IFileManager::Get().DeleteDirectory(*Directory, false, true);
		return Directory;
	}
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FRRSaveSlotsTest, "RogueRigs.Save.Slots",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FRRSaveSlotsTest::RunTest(const FString& Parameters)
{
	using namespace RRSaveTests;
	const FString Directory = MakeTestDirectory();
	{
		FTestSave Test(Directory);
		URRSaveSubsystem* Save = Test.Save.Get();
		TestEqual(TEXT("3 slots"), URRSaveSubsystem::GetSlotCount(), 3);
		TArray<FRRSaveSlotSummary> Slots = Save->ListSlots();
		TestEqual(TEXT("list holds 3 slots"), Slots.Num(), 3);
		for (const FRRSaveSlotSummary& Slot : Slots)
		{
			TestFalse(FString::Printf(TEXT("slot %d empty at first"), Slot.SlotIndex), Slot.bUsed);
			TestTrue(TEXT("empty slot has no Last Save text"), Slot.LastSaveText.IsEmpty());
		}
		TestFalse(TEXT("load of an empty slot refused"), Save->LoadSlot(2));
		TestFalse(TEXT("slot 0 refused"), Save->CreateSlot(0));
		TestFalse(TEXT("slot 4 refused"), Save->CreateSlot(4));

		const FDateTime Before = FDateTime::Now() - FTimespan::FromSeconds(1.0);
		TestTrue(TEXT("create slot 2"), Save->CreateSlot(2));
		TestTrue(TEXT("slot 2 file written"), IFileManager::Get().FileExists(*Save->GetSlotFilePath(2)));
		TestEqual(TEXT("slot 2 loaded after creation"), Save->GetActiveSlotIndex(), 2);
		TestFalse(TEXT("second create on a used slot refused"), Save->CreateSlot(2));
		const FRRSaveSlotSummary Created = Save->GetSlotSummary(2);
		TestTrue(TEXT("slot 2 used"), Created.bUsed);
		TestTrue(TEXT("last save set at creation"), Created.LastSaveAt >= Before);
		TestEqual(TEXT("runs started 0 at creation"), Created.RunsStarted, 0);
		TestFalse(TEXT("slot 1 still empty"), Save->GetSlotSummary(1).bUsed);

		// Run start: runs started + 1 and written; run end recorded once per run.
		Save->NotifyRunStarted();
		Save->NotifyRunStarted();
		TestTrue(TEXT("run end recorded"), Save->RecordRunEnd(false, 7, TEXT("test")));
		TestFalse(TEXT("second run end of the same run ignored"), Save->RecordRunEnd(true, 100, TEXT("test")));
		Save->GetActiveSlotData()->PlayTimeSeconds = 3.0 * 3600.0 + 5.0 * 60.0 + 20.0;
		TestTrue(TEXT("write"), Save->WriteActiveSlot(TEXT("test")));
	}
	{
		// A new subsystem on the same folder = a relaunch.
		FTestSave Test(Directory);
		URRSaveSubsystem* Save = Test.Save.Get();
		TestEqual(TEXT("nothing loaded after a relaunch"), Save->GetActiveSlotIndex(), 0);
		const FRRSaveSlotSummary Slot = Save->GetSlotSummary(2);
		TestTrue(TEXT("slot 2 kept after a relaunch"), Slot.bUsed);
		TestEqual(TEXT("runs started kept"), Slot.RunsStarted, 2);
		TestEqual(TEXT("Aurelite credit kept"), Slot.AureliteBalance, 7);
		TestEqual(TEXT("play time text h:mm"), Slot.PlayTimeText.ToString(), FString(TEXT("3:05")));
		TestEqual(TEXT("runs started text"), Slot.RunsStartedText.ToString(), FString(TEXT("2")));
		TestEqual(TEXT("last save text length dd-mm-yyyy HH:MM:SS"), Slot.LastSaveText.ToString().Len(), 19);

		TestTrue(TEXT("load slot 2"), Save->LoadSlot(2));
		const double PlayBefore = Save->GetActivePlayTimeSeconds();
		FPlatformProcess::Sleep(0.05f);
		TestTrue(TEXT("play time grows while loaded"), Save->GetActivePlayTimeSeconds() > PlayBefore);

		TestTrue(TEXT("create slot 3 (slot 2 written and unloaded)"), Save->CreateSlot(3));
		TestEqual(TEXT("slot 3 loaded"), Save->GetActiveSlotIndex(), 3);
		TestTrue(TEXT("delete slot 2"), Save->DeleteSlot(2));
		TestFalse(TEXT("slot 2 empty after delete"), Save->IsSlotUsed(2));
		TestTrue(TEXT("delete the loaded slot 3"), Save->DeleteSlot(3));
		TestEqual(TEXT("nothing loaded after deleting the loaded slot"), Save->GetActiveSlotIndex(), 0);
		TestFalse(TEXT("no write without a slot"), Save->WriteActiveSlot(TEXT("test")));
		TestFalse(TEXT("no run end without a slot"), Save->RecordRunEnd(false, 5, TEXT("test")));
	}
	{
		FTestSave Test(Directory);
		TestFalse(TEXT("deleted slot stays empty after a relaunch"), Test.Save->GetSlotSummary(2).bUsed);
	}
	TestEqual(TEXT("FormatLastSave"), URRSaveSubsystem::FormatLastSave(FDateTime(2026, 11, 4, 9, 7, 3)).ToString(), FString(TEXT("04-11-2026 09:07:03")));
	TestEqual(TEXT("FormatPlayTime under an hour"), URRSaveSubsystem::FormatPlayTime(59.0 * 60.0 + 59.0).ToString(), FString(TEXT("0:59")));
	IFileManager::Get().DeleteDirectory(*Directory, false, true);
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FRRSaveUnreadableTest, "RogueRigs.Save.Unreadable",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FRRSaveUnreadableTest::RunTest(const FString& Parameters)
{
	using namespace RRSaveTests;
	const FString Directory = MakeTestDirectory();
	TArray<uint8> Good;
	FString Path;
	{
		FTestSave Test(Directory);
		TestTrue(TEXT("create slot 1"), Test.Save->CreateSlot(1));
		URRSaveSlotData* Data = Test.Save->GetActiveSlotData();
		Data->RiftstoneBalance = 191;
		Data->RiftstoneSpent = 9;
		Data->UpgradeLevels.Add(FName(TEXT("Luck")), 2);
		Data->UpgradeLevels.Add(FName(TEXT("Damage")), 1);
		TestTrue(TEXT("write"), Test.Save->WriteActiveSlot(TEXT("test")));
		Path = Test.Save->GetSlotFilePath(1);
		TestTrue(TEXT("file read"), FFileHelper::LoadFileToArray(Good, *Path));
	}
	FTestSave Test(Directory);
	URRSaveSubsystem* Save = Test.Save.Get();
	AddExpectedMessagePlain(TEXT("is damaged or not a slot file"), ELogVerbosity::Warning, EAutomationExpectedMessageFlags::Contains, 0);
	AddExpectedMessagePlain(TEXT("refused ("), ELogVerbosity::Warning, EAutomationExpectedMessageFlags::Contains, 0);

	// A fixed pseudo-random file, an empty one, and the good file cut at a few places.
	TArray<TPair<FString, TArray<uint8>>> Damaged;
	FRandomStream Random(20261223);
	TArray<uint8> Noise;
	for (int32 Index = 0; Index < Good.Num(); ++Index)
	{
		Noise.Add(static_cast<uint8>(Random.RandRange(0, 255)));
	}
	Damaged.Emplace(TEXT("random bytes"), Noise);
	Damaged.Emplace(TEXT("empty file"), TArray<uint8>());
	for (const int32 Length : { 3, 600, Good.Num() / 2, Good.Num() - 200, Good.Num() - 1 })
	{
		Damaged.Emplace(FString::Printf(TEXT("cut at %d of %d bytes"), Length, Good.Num()), TArray<uint8>(Good.GetData(), Length));
	}
	for (const TPair<FString, TArray<uint8>>& Case : Damaged)
	{
		const TCHAR* What = *Case.Key;
		TestTrue(FString::Printf(TEXT("%s: written"), What), FFileHelper::SaveArrayToFile(Case.Value, *Path));
		const FRRSaveSlotSummary Slot = Save->GetSlotSummary(1);
		TestFalse(FString::Printf(TEXT("%s: not a used slot"), What), Slot.bUsed);
		TestTrue(FString::Printf(TEXT("%s: shown as unreadable"), What), Slot.bUnreadable);
		TestFalse(FString::Printf(TEXT("%s: not loaded"), What), Save->LoadSlot(1));
		TestFalse(FString::Printf(TEXT("%s: not created over"), What), Save->CreateSlot(1));
		TestFalse(FString::Printf(TEXT("%s: refused by the saves screen action"), What), Save->LoadOrCreateSlot(1));
		TestFalse(FString::Printf(TEXT("%s: nothing loaded"), What), Save->HasActiveSlot());
		TArray<uint8> After;
		FFileHelper::LoadFileToArray(After, *Path);
		TestTrue(FString::Printf(TEXT("%s: file untouched"), What), After == Case.Value);
		TestTrue(FString::Printf(TEXT("%s: deleted"), What), Save->DeleteSlot(1));
		const FRRSaveSlotSummary Emptied = Save->GetSlotSummary(1);
		TestFalse(FString::Printf(TEXT("%s: empty after the delete"), What), Emptied.bUsed || Emptied.bUnreadable);
	}

	// Every possible cut is refused, and no damaged byte crashes the game (a changed figure alone cannot be told from a good one).
	int32 CutsRead = 0;
	for (int32 Length = 0; Length < Good.Num(); ++Length)
	{
		CutsRead += FSlotReadAccess::Read(TArray<uint8>(Good.GetData(), Length)) ? 1 : 0;
	}
	TestEqual(TEXT("no cut file read"), CutsRead, 0);
	for (const uint8 Value : { uint8(0x00), uint8(0x7F), uint8(0xFF) })
	{
		for (int32 Index = 0; Index < Good.Num(); ++Index)
		{
			TArray<uint8> Bytes = Good;
			Bytes[Index] = Value;
			FSlotReadAccess::Read(Bytes);
		}
	}

	// The undamaged file still loads with everything in it, and a save can be created once the damaged one is deleted.
	TestTrue(TEXT("good file written back"), FFileHelper::SaveArrayToFile(Good, *Path));
	TestTrue(TEXT("good file loaded"), Save->LoadSlot(1));
	if (const URRSaveSlotData* Data = Save->GetActiveSlotData())
	{
		TestEqual(TEXT("balance kept"), Data->RiftstoneBalance, 191);
		TestEqual(TEXT("spent kept"), Data->RiftstoneSpent, 9);
		TestEqual(TEXT("Luck level kept"), Data->UpgradeLevels.FindRef(FName(TEXT("Luck"))), 2);
	}
	TestTrue(TEXT("deleted"), Save->DeleteSlot(1));
	TestTrue(TEXT("created again"), Save->CreateSlot(1));
	Save->DeleteSlot(1);
	IFileManager::Get().DeleteDirectory(*Directory, false, true);
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FRRSavesHeldKeyTest, "RogueRigs.Save.HeldKey",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FRRSavesHeldKeyTest::RunTest(const FString& Parameters)
{
	using namespace RRSaveTests;
	// The key held to the end of a delete button, or on the title, repeats once the next button has the focus.
	RRTestHarness::FTestWorld TestWorld;
	UClass* Class = RRTestHarness::LoadTestClass<URRSavesScreenWidget>(*this, TEXT("/Game/RogueRigs/UI/WBP_Saves.WBP_Saves_C"));
	URRSavesScreenWidget* Screen = Class ? CreateWidget<URRSavesScreenWidget>(TestWorld.Get(), Class) : nullptr;
	if (!TestNotNull(TEXT("saves screen created"), Screen))
	{
		return false;
	}
	for (const FKey& Key : { EKeys::Enter, EKeys::SpaceBar, EKeys::Virtual_Accept })
	{
		TestTrue(FString::Printf(TEXT("%s held is swallowed"), *Key.ToString()), FSavesKeyAccess::Swallows(Screen, Key, true));
		TestFalse(FString::Printf(TEXT("%s pressed reaches the button"), *Key.ToString()), FSavesKeyAccess::Swallows(Screen, Key, false));
	}
	TestFalse(TEXT("a held arrow still moves"), FSavesKeyAccess::Swallows(Screen, EKeys::Down, true));
	return true;
}

#endif
