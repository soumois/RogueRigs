// Rogue Rigs - one save slot card of the saves screen (main-menu gdd, task-593-05, look of 2026-12-23): the save with its figures,
// Create Save, or the message of a file that cannot be read; hold-to-delete button under a used or unreadable slot.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Save/RRSaveSubsystem.h"
#include "RRSaveCardWidget.generated.h"

class UButton;
class UProgressBar;
class UTextBlock;
class URRSavesScreenWidget;

/**
 * Card of one slot, placed in WBP_Saves (SlotsRow, slot 1 first). ShowSlot shows the parts of the slot state: SaveButton (framed
 * block with the three figures), CreateButton (empty slot), or UnreadableText (damaged file: neither loaded nor overwritten).
 * SaveButton and CreateButton choose the slot (URRSavesScreenWidget::ChooseSlot). Holding DeleteButton fills DeleteFill over
 * URRMenuSettings::TrashHoldSeconds; an early release empties it; a full bar opens the confirmation (URRSavesScreenWidget::AskDelete).
 */
UCLASS(Abstract)
class ROGUERIGS_API URRSaveCardWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	/** Screen that owns this card and the slot (1-based) it shows. */
	void Setup(URRSavesScreenWidget* InScreen, int32 InSlotIndex);

	/** Shows Summary and empties the delete bar. */
	void ShowSlot(const FRRSaveSlotSummary& Summary);

	/** Slot number of this card (1-based). */
	int32 GetSlotIndex() const { return SlotIndex; }

	/** Main button of the card: the save, Create Save, or the delete button of an unreadable save. */
	UButton* GetMainButton() const;

	/** Delete button, null on an empty slot. */
	UButton* GetDeleteButton() const;

	/** Debug and captures: forces the delete bar to Fraction (0..1) as if held, without the confirmation (rr.Menu.Saves hold). */
	void SetDeleteHoldForCapture(float Fraction);

protected:
	/** Binds the buttons and their hover. */
	virtual void NativeOnInitialized() override;

	/** Fills the delete bar while its button is held (real time). */
	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;

	/** SaveButton or CreateButton click. */
	UFUNCTION()
	void HandleChosen();

	/** Card of a readable save. */
	UPROPERTY(BlueprintReadOnly, Category = "Save Card", meta = (BindWidget))
	TObjectPtr<UButton> SaveButton;

	/** "Create Save" of an empty slot. */
	UPROPERTY(BlueprintReadOnly, Category = "Save Card", meta = (BindWidget))
	TObjectPtr<UButton> CreateButton;

	/** "Hold to delete". */
	UPROPERTY(BlueprintReadOnly, Category = "Save Card", meta = (BindWidget))
	TObjectPtr<UButton> DeleteButton;

	/** Bar filled while DeleteButton is held. */
	UPROPERTY(BlueprintReadOnly, Category = "Save Card", meta = (BindWidget))
	TObjectPtr<UProgressBar> DeleteFill;

	/** Delete button with its bar and label: hidden on an empty slot. */
	UPROPERTY(BlueprintReadOnly, Category = "Save Card", meta = (BindWidget))
	TObjectPtr<UWidget> DeleteGroup;

	/** Message of a file that cannot be read. */
	UPROPERTY(BlueprintReadOnly, Category = "Save Card", meta = (BindWidget))
	TObjectPtr<UWidget> UnreadableText;

	/** "1" to "3". */
	UPROPERTY(BlueprintReadOnly, Category = "Save Card", meta = (BindWidget))
	TObjectPtr<UTextBlock> NumberText;

	/** Play time, h:mm:ss. */
	UPROPERTY(BlueprintReadOnly, Category = "Save Card", meta = (BindWidget))
	TObjectPtr<UTextBlock> PlayTimeValue;

	/** Runs started. */
	UPROPERTY(BlueprintReadOnly, Category = "Save Card", meta = (BindWidget))
	TObjectPtr<UTextBlock> RunsValue;

	/** Date of the last save, "23 Dec 2026". */
	UPROPERTY(BlueprintReadOnly, Category = "Save Card", meta = (BindWidget))
	TObjectPtr<UTextBlock> LastSavedDate;

	/** Time of the last save, "06:00". */
	UPROPERTY(BlueprintReadOnly, Category = "Save Card", meta = (BindWidget))
	TObjectPtr<UTextBlock> LastSavedTime;

	/** Owner screen. */
	TWeakObjectPtr<URRSavesScreenWidget> SavesScreen;

	/** Slot shown, 1-based. */
	int32 SlotIndex = 1;

	/** Seconds the delete button has been held; negative = confirmation asked, waiting for the release. */
	float HeldSeconds = 0.f;

	/** True while a capture forces the bar (no tick update). */
	bool bHoldForced = false;
};
