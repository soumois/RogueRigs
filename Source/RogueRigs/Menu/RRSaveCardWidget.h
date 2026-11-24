// Rogue Rigs - one save slot card of the saves screen (main-menu gdd, task-593-05): used card (Last Save, Play Time, Runs Started,
// hold-to-delete trash with its fill bar) or a Create Save button.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Save/RRSaveSubsystem.h"
#include "RRSaveCardWidget.generated.h"

class UButton;
class UPanelWidget;
class UProgressBar;
class UTextBlock;
class URRSavesScreenWidget;

/**
 * Card of slot SlotIndex (set per instance in WBP_Saves). Shows UsedPanel (CardButton with the three values and TrashButton) for a
 * used slot, else EmptyPanel (CreateButton): never an empty data block. CardButton or CreateButton chooses the slot
 * (URRSavesScreenWidget::ChooseSlot). Holding TrashButton fills TrashFill over URRMenuSettings::TrashHoldSeconds; an early release
 * empties it; a full bar asks the saves screen for the delete modal (URRSavesScreenWidget::OpenDeleteModal).
 */
UCLASS(Abstract)
class ROGUERIGS_API URRSaveCardWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	/** Shows Summary (used or empty) and resets the trash bar. */
	void ShowSlot(const FRRSaveSlotSummary& Summary);

	/** Saves screen that owns this card. */
	void SetSavesScreen(URRSavesScreenWidget* InScreen) { SavesScreen = InScreen; }

	/** Slot number of this card (1-based). */
	int32 GetSlotIndex() const { return SlotIndex; }

	/** Trash bar fill 0..1. */
	float GetTrashHoldProgress() const { return TrashHold; }

	/** Debug and captures: forces the trash bar to Fraction (0..1) as if held, without opening the modal (rr.Menu.Saves.HoldTrash). */
	void SetTrashHoldForCapture(float Fraction);

	/** True when the card shows a used slot. */
	bool IsUsed() const { return bUsed; }

	/** The button of the card a mouse or Enter acts on first (CardButton when used, CreateButton when empty). */
	UWidget* GetMainButton() const;

protected:
	/** Binds the buttons and their hover. */
	virtual void NativeOnInitialized() override;

	/** Trash hold progress. */
	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;

	/** CardButton or CreateButton click. */
	UFUNCTION()
	void HandleChosen();

	/** TrashButton pressed: hold starts. */
	UFUNCTION()
	void HandleTrashPressed();

	/** TrashButton released: an unfinished hold empties. */
	UFUNCTION()
	void HandleTrashReleased();

	/** Writes TrashHold into TrashFill. */
	void UpdateTrashFill();

	/** Slot shown by this card, 1-based (set on each instance in WBP_Saves). */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Save Card", meta = (ClampMin = "1", ClampMax = "3"))
	int32 SlotIndex = 1;

	/** "1" to "3". */
	UPROPERTY(BlueprintReadOnly, Category = "Save Card", meta = (BindWidgetOptional))
	TObjectPtr<UTextBlock> SlotNumberText;

	/** Shown for a used slot. */
	UPROPERTY(BlueprintReadOnly, Category = "Save Card", meta = (BindWidget))
	TObjectPtr<UWidget> UsedPanel;

	/** Shown for an empty slot. */
	UPROPERTY(BlueprintReadOnly, Category = "Save Card", meta = (BindWidget))
	TObjectPtr<UWidget> EmptyPanel;

	/** The used card body: loads the slot. */
	UPROPERTY(BlueprintReadOnly, Category = "Save Card", meta = (BindWidget))
	TObjectPtr<UButton> CardButton;

	/** "Create Save". */
	UPROPERTY(BlueprintReadOnly, Category = "Save Card", meta = (BindWidget))
	TObjectPtr<UButton> CreateButton;

	/** Hold to delete. */
	UPROPERTY(BlueprintReadOnly, Category = "Save Card", meta = (BindWidget))
	TObjectPtr<UButton> TrashButton;

	/** Fill bar of the trash hold. */
	UPROPERTY(BlueprintReadOnly, Category = "Save Card", meta = (BindWidgetOptional))
	TObjectPtr<UProgressBar> TrashFill;

	/** dd-mm-yyyy HH:MM:SS. */
	UPROPERTY(BlueprintReadOnly, Category = "Save Card", meta = (BindWidget))
	TObjectPtr<UTextBlock> LastSaveValue;

	/** h:mm. */
	UPROPERTY(BlueprintReadOnly, Category = "Save Card", meta = (BindWidget))
	TObjectPtr<UTextBlock> PlayTimeValue;

	/** Runs started. */
	UPROPERTY(BlueprintReadOnly, Category = "Save Card", meta = (BindWidget))
	TObjectPtr<UTextBlock> RunsStartedValue;

	/** Owner screen. */
	TWeakObjectPtr<URRSavesScreenWidget> SavesScreen;

	/** True for a used slot. */
	bool bUsed = false;

	/** True while the trash is held. */
	bool bTrashHeld = false;

	/** Trash fill 0..1. */
	float TrashHold = 0.f;

	/** True while a capture forces the bar (no tick update). */
	bool bTrashForced = false;
};
