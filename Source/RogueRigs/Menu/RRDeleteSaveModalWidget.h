// Rogue Rigs - delete save confirmation modal (main-menu gdd, task-593-06): "Delete save data" empties the slot, "Cancel" or
// Escape keeps it; the focus starts on Cancel.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "RRDeleteSaveModalWidget.generated.h"

class UButton;
class URRSavesScreenWidget;

/**
 * Modal opened by URRSavesScreenWidget::OpenDeleteModal over the saves screen. Layout and texts in WBP_DeleteSave (title "Delete
 * save slot?", trash icon, question, warning line, DeleteButton "Delete save data", CancelButton "Cancel"). Delete calls
 * URRSaveSubsystem::DeleteSlot; both close the modal and tell the saves screen.
 */
UCLASS(Abstract)
class ROGUERIGS_API URRDeleteSaveModalWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	/** Saves screen and slot this modal asks about. */
	void Setup(URRSavesScreenWidget* InScreen, int32 InSlotIndex);

	/** Keyboard focus on CancelButton. */
	void FocusCancel();

	/** "Delete save data": deletes the slot, closes. */
	UFUNCTION(BlueprintCallable, Category = "Delete Save")
	void ConfirmDelete();

	/** "Cancel" or Escape: closes, the slot is kept. */
	UFUNCTION(BlueprintCallable, Category = "Delete Save")
	void Cancel();

	/** Slot this modal asks about. */
	int32 GetSlotIndex() const { return SlotIndex; }

protected:
	/** Binds the buttons and their hover. */
	virtual void NativeOnInitialized() override;

	/** Escape or gamepad back: Cancel. */
	virtual FReply NativeOnKeyDown(const FGeometry& InGeometry, const FKeyEvent& InKeyEvent) override;

	/** Closes and notifies the saves screen. */
	void Close(bool bDeleted);

	/** DeleteButton click. */
	UFUNCTION()
	void HandleDeleteClicked();

	/** CancelButton click. */
	UFUNCTION()
	void HandleCancelClicked();

	/** "Delete save data". */
	UPROPERTY(BlueprintReadOnly, Category = "Delete Save", meta = (BindWidget))
	TObjectPtr<UButton> DeleteButton;

	/** "Cancel". */
	UPROPERTY(BlueprintReadOnly, Category = "Delete Save", meta = (BindWidget))
	TObjectPtr<UButton> CancelButton;

	/** Saves screen under the modal. */
	TWeakObjectPtr<URRSavesScreenWidget> SavesScreen;

	/** Slot asked about. */
	int32 SlotIndex = 0;

	/** True once closed. */
	bool bClosed = false;
};
