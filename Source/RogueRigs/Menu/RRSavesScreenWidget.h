// Rogue Rigs - saves screen (main-menu gdd, task-593-05, look of 2026-12-23): the save slot cards, Back, and the delete confirmation,
// over the blurred title screen or main menu.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "RRSavesScreenWidget.generated.h"

class UButton;
class UPanelWidget;
class URRSaveCardWidget;
class UTextBlock;

/**
 * Saves screen, created by ARRMainMenuPlayerController::ShowSaves. Layout in WBP_Saves: SlotsRow holds the URRSaveCardWidget cards, slot 1
 * first. ChooseSlot loads or creates the slot, then OnSaveSelected; a held delete button opens ConfirmDialog, whose Delete is
 * final. Every figure comes from URRSaveSubsystem.
 */
UCLASS(Abstract)
class ROGUERIGS_API URRSavesScreenWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	/** A save is loaded: go on to the main menu. */
	FSimpleDelegate OnSaveSelected;

	/** Back button, or Escape without the confirmation. */
	FSimpleDelegate OnBack;

	/** Loads the save of SlotIndex, or creates it in an empty slot. False when refused (unreadable file, confirmation open). */
	UFUNCTION(BlueprintCallable, Category = "Saves")
	bool ChooseSlot(int32 SlotIndex);

	/** Opens the delete confirmation of SlotIndex (a used or unreadable slot). False when refused. */
	bool AskDelete(int32 SlotIndex);

	/** Delete button of the confirmation: deletes the slot file, closes. False without an open confirmation. */
	bool ConfirmDelete();

	/** Cancel button or Escape: closes the confirmation, the slot is kept. False without an open confirmation. */
	bool CancelDelete();

	/** Reads every slot again. */
	UFUNCTION(BlueprintCallable, Category = "Saves")
	void Refresh();

	/** Card of SlotIndex (1-based), null when missing. */
	URRSaveCardWidget* GetCard(int32 SlotIndex) const;

protected:
	/** Focusable; binds the cards and the buttons, first refresh. */
	virtual void NativeOnInitialized() override;

	/** Navigation rules need the Slate widgets, which exist from here on. */
	virtual void NativeConstruct() override;

	/** The focus goes to the card of the loaded slot (else slot 1), or to Cancel. */
	virtual FReply NativeOnFocusReceived(const FGeometry& InGeometry, const FFocusEvent& InFocusEvent) override;

	/**
	 * Swallows the repeats of a held accept key before any button gets them: a key held on the title, or to the end of a delete
	 * button, must not press the button focused next. The first press and the release still reach the buttons.
	 */
	virtual FReply NativeOnPreviewKeyDown(const FGeometry& InGeometry, const FKeyEvent& InKeyEvent) override;

	/** Escape or gamepad back: closes the confirmation, else OnBack. */
	virtual FReply NativeOnKeyDown(const FGeometry& InGeometry, const FKeyEvent& InKeyEvent) override;

	/** Closes the confirmation and focuses the card it was about. */
	void CloseDialog();

	/** Keyboard and gamepad path between the buttons as shown: cards side by side, each delete button under its card, Back under all. */
	void SetNavigation();

	/** BackButton click. */
	UFUNCTION()
	void HandleBackClicked();

	/** ConfirmDeleteButton click. */
	UFUNCTION()
	void HandleDeleteConfirmed();

	/** ConfirmCancelButton click. */
	UFUNCTION()
	void HandleDeleteCancelled();

	/** Panel of the cards. */
	UPROPERTY(BlueprintReadOnly, Category = "Saves", meta = (BindWidget))
	TObjectPtr<UPanelWidget> SlotsRow;

	/** Back to the previous screen. */
	UPROPERTY(BlueprintReadOnly, Category = "Saves", meta = (BindWidget))
	TObjectPtr<UButton> BackButton;

	/** Full-screen confirmation, collapsed until a delete button is held to the end. */
	UPROPERTY(BlueprintReadOnly, Category = "Saves", meta = (BindWidget))
	TObjectPtr<UWidget> ConfirmDialog;

	/** "Delete save 2?". */
	UPROPERTY(BlueprintReadOnly, Category = "Saves", meta = (BindWidget))
	TObjectPtr<UTextBlock> ConfirmQuestion;

	/** Deletes the save for good. */
	UPROPERTY(BlueprintReadOnly, Category = "Saves", meta = (BindWidget))
	TObjectPtr<UButton> ConfirmDeleteButton;

	/** Closes the confirmation; focused when it opens. */
	UPROPERTY(BlueprintReadOnly, Category = "Saves", meta = (BindWidget))
	TObjectPtr<UButton> ConfirmCancelButton;

	/** Cards in slot order. */
	UPROPERTY(Transient)
	TArray<TObjectPtr<URRSaveCardWidget>> Cards;

	/** Slot the confirmation is about; 0 when closed. */
	int32 PendingDelete = 0;
};
