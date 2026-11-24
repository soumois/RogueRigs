// Rogue Rigs - automation tests of the save slots (task-593-01): create, list, load, delete, data kept by a new subsystem (relaunch),
// runs started, play time, last save, run end recorded once, card texts.

#include "Misc/AutomationTest.h"

#if WITH_DEV_AUTOMATION_TESTS

#include "Engine/Engine.h"
#include "Engine/GameInstance.h"
#include "HAL/FileManager.h"
#include "Misc/Paths.h"
#include "Save/RRSaveSlotData.h"
#include "Save/RRSaveSubsystem.h"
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
		TestEqual(TEXT("Riftstone credit kept"), Slot.RiftstoneBalance, 7);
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

#endif
