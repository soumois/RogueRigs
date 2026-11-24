// Rogue Rigs - saves screen (main-menu gdd, task-593-05): 3 slot cards over the blurred title screen; a card or Create Save loads or
// creates the slot and opens the main menu; Escape goes back to the title; a held trash opens the delete modal.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "RRSavesScreenWidget.generated.h"

class URRDeleteSaveModalWidget;
class URRSaveCardWidget;
class URRTitleScreenWidget;

/**
 * Saves screen, opened by URRTitleScreenWidget::OpenSaves. Layout in WBP_Saves (BackgroundBlur and dark veil over the title, title
 * "SAVES", cards Card1..Card3 of WBP_SaveCard). Refresh reads URRSaveSubsystem::ListSlots into the cards. ChooseSlot loads or creates
 * the slot, closes the title and this screen and asks ARRMainMenuPlayerController for the main menu. OpenDeleteModal shows the
 * delete modal; after a delete the cards refresh.
 */
UCLASS(Abstract)
class ROGUERIGS_API URRSavesScreenWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	/** Title screen under this one (Escape returns to it). */
	void SetTitleScreen(URRTitleScreenWidget* InTitle);

	/** Reads the 3 slots into the cards. */
	UFUNCTION(BlueprintCallable, Category = "Saves")
	void Refresh();

	/** Loads or creates SlotIndex and opens the main menu. False when refused. */
	UFUNCTION(BlueprintCallable, Category = "Saves")
	bool ChooseSlot(int32 SlotIndex);

	/** Opens the delete modal for the used SlotIndex. Returns it, or null when refused. */
	URRDeleteSaveModalWidget* OpenDeleteModal(int32 SlotIndex);

	/** Called by the modal when it closes (deleted or not): cards refreshed, focus back on the card. */
	void HandleDeleteModalClosed(int32 SlotIndex, bool bDeleted);

	/** Escape: closes this screen, focus back on the title. */
	UFUNCTION(BlueprintCallable, Category = "Saves")
	void Back();

	/** Card of SlotIndex (null when missing). */
	URRSaveCardWidget* GetCard(int32 SlotIndex) const;

	/** The open saves screen of World, if any (debug commands). */
	static URRSavesScreenWidget* FindOpen(const UWorld* World);

	/** The open delete modal (null when none). */
	URRDeleteSaveModalWidget* GetDeleteModal() const { return DeleteModal; }

protected:
	/** Focusable, links the cards, first refresh. */
	virtual void NativeOnInitialized() override;

	/** Focus on the first card when shown. */
	virtual void NativeConstruct() override;

	/** Forgets the open screen. */
	virtual void NativeDestruct() override;

	/** Escape or gamepad back: Back (or the modal's Cancel when it is open). */
	virtual FReply NativeOnKeyDown(const FGeometry& InGeometry, const FKeyEvent& InKeyEvent) override;

	/** Card of slot 1. */
	UPROPERTY(BlueprintReadOnly, Category = "Saves", meta = (BindWidget))
	TObjectPtr<URRSaveCardWidget> Card1;

	/** Card of slot 2. */
	UPROPERTY(BlueprintReadOnly, Category = "Saves", meta = (BindWidget))
	TObjectPtr<URRSaveCardWidget> Card2;

	/** Card of slot 3. */
	UPROPERTY(BlueprintReadOnly, Category = "Saves", meta = (BindWidget))
	TObjectPtr<URRSaveCardWidget> Card3;

	/** Delete modal while open. */
	UPROPERTY(Transient)
	TObjectPtr<URRDeleteSaveModalWidget> DeleteModal;

	/** Title screen under this one. */
	TWeakObjectPtr<URRTitleScreenWidget> TitleScreen;

	/** True once a slot was chosen (no second choice). */
	bool bChosen = false;

	/** The open saves screen. */
	static TWeakObjectPtr<URRSavesScreenWidget> OpenScreen;
};
