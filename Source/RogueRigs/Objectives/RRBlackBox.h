// Rogue Rigs - black box wreck display actor (task-558, rules of task-577, x2 in task-590): the Rig wreck mesh over the grid black box
// cells, its hit feedback (white flash, small health bar) and its break-apart when destroyed.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "RRBlackBox.generated.h"

class UMaterialInstanceDynamic;
class UStaticMeshComponent;
class UWidgetComponent;

/**
 * Display of one black box (objective-variants, task-577): a Rig wreck the player destroys with shots and explosions. The black
 * box itself is a square of BlackBox cells of ARRArenaGrid (BlackBoxCells on a side, 4 x 4 since task-590: collision, health,
 * destruction); the grid spawns one of these per black box at build, on the floor top at the centre of its cells, the pod drawn at
 * BodyScale, calls NotifyDamaged on every hit (the grid shows the damage number) and
 * Break when its health reaches 0 (the grid plays the debris, pops the data chip and counts). No collision of its own, no blob shadow.
 * Hit flash: every Body material slot gets a dynamic instance at the first hit; for FlashSeconds the vector parameter
 * FlashColorParameter is set to FlashColor and the scalar FlashStrengthParameter to FlashStrength (M_ArmoredCrate EmissiveColor /
 * EmissiveStrength), then each slot's own values come back. A slot material without those parameters does not flash.
 * Health bar: HealthBar, a screen-space widget component (URRWorldHealthBarWidget, no asset) HealthBarHeight above the floor top,
 * hidden until the first hit, then showing health / max health.
 * Look in the Blueprint subclass (BP_BlackBox): mesh materials, the blinking white beacon of secondary objective items.
 */
UCLASS(Blueprintable)
class ROGUERIGS_API ARRBlackBox : public AActor
{
	GENERATED_BODY()

public:
	ARRBlackBox();

	/** Grid black box id (index of ARRArenaGrid black boxes). */
	UFUNCTION(BlueprintPure, Category = "Black Box")
	int32 GetBlackBoxId() const { return BlackBoxId; }

	void SetBlackBoxId(int32 InBlackBoxId) { BlackBoxId = InBlackBoxId; }

	/** True once Break ran. */
	UFUNCTION(BlueprintPure, Category = "Black Box")
	bool IsBroken() const { return bBroken; }

	/**
	 * Called by the grid on every hit (task-577) with the health left after it. Native: starts the white flash, shows the health
	 * bar and sets its fraction. A Blueprint override may add an effect and must call the parent.
	 */
	UFUNCTION(BlueprintNativeEvent, Category = "Black Box")
	void NotifyDamaged(float Damage, float HealthLeft, float MaxHealth);

	/**
	 * Called by the grid when the black box is destroyed (health 0, or the extractor; the grid plays the debris and pops the data
	 * chip). Native: hides the actor and its bar and destroys it after DestroyDelay. A Blueprint override may play an effect first
	 * and must call the parent.
	 */
	UFUNCTION(BlueprintNativeEvent, Category = "Black Box")
	void Break();

	/** True while the hit flash shows. */
	bool IsFlashing() const { return bFlashing; }

	/** Health bar fraction shown (1 before any hit). */
	float GetHealthBarFraction() const { return HealthBarFraction; }

	/** True once the health bar was shown (after the first hit, until Break). */
	bool IsHealthBarShown() const { return bHealthBarShown && !bBroken; }

	/** Ends the hit flash now (the timer does it after FlashSeconds; tests). */
	void EndFlash();

	UStaticMeshComponent* GetBody() const { return Body; }
	UWidgetComponent* GetHealthBar() const { return HealthBar; }

protected:
	virtual void NotifyDamaged_Implementation(float Damage, float HealthLeft, float MaxHealth);
	virtual void Break_Implementation();
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

	/** Pod mesh (SM_BlackBoxPod, the owner's Meshy mesh, task-577; bottom-centre pivot, 130 x 121 x 71 cm), no collision. */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Black Box")
	TObjectPtr<UStaticMeshComponent> Body;

	/** Small health bar above the wreck (screen space), hidden until the first hit. */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Black Box")
	TObjectPtr<UWidgetComponent> HealthBar;

	/** Seconds the hidden actor lives after Break (lets a Blueprint effect finish). */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Black Box", meta = (ClampMin = "0"))
	float DestroyDelay = 2.f;

	/** Seconds the white hit flash lasts after each hit. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Black Box|Hit Flash", meta = (ClampMin = "0.01", Units = "s"))
	float FlashSeconds = 0.06f;

	/** Emissive colour of the flash. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Black Box|Hit Flash")
	FLinearColor FlashColor = FLinearColor::White;

	/** Emissive strength of the flash. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Black Box|Hit Flash", meta = (ClampMin = "0"))
	float FlashStrength = 1.5f;

	/** Vector parameter of the slot materials set to FlashColor during the flash. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Black Box|Hit Flash")
	FName FlashColorParameter = TEXT("EmissiveColor");

	/** Scalar parameter of the slot materials set to FlashStrength during the flash. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Black Box|Hit Flash")
	FName FlashStrengthParameter = TEXT("EmissiveStrength");

	/**
	 * Uniform scale of the pod mesh (task-590, owner Q4 2026-11-22: twice the task-577 size, 260 x 242 x 142 cm over the grid's
	 * 4 x 4 cells; keep it at ARRArenaGrid BlackBoxCells / 2). Applied to Body at BeginPlay.
	 */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Black Box", meta = (ClampMin = "0.01"))
	float BodyScale = 2.f;

	/** Height of the health bar above the floor top (above the wreck top, 142 cm at BodyScale 2). */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Black Box|Health Bar", meta = (ClampMin = "0", Units = "cm"))
	float HealthBarHeight = 175.f;

	/** Size of the health bar on screen, in slate units. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Black Box|Health Bar")
	FVector2D HealthBarSize = FVector2D(72.0, 10.0);

	int32 BlackBoxId = INDEX_NONE;
	bool bBroken = false;

private:
	/** Creates the per-slot dynamic instances and records their own flash parameter values (once). */
	void EnsureFlashMaterials();
	void SetFlash(bool bOn);

	struct FFlashSlot
	{
		TWeakObjectPtr<UMaterialInstanceDynamic> Material;
		FLinearColor Color = FLinearColor::Black;
		float Strength = 0.f;
		bool bHasColor = false;
		bool bHasStrength = false;
	};
	TArray<FFlashSlot> FlashSlots;
	bool bFlashMaterialsReady = false;
	bool bFlashing = false;
	float HealthBarFraction = 1.f;
	bool bHealthBarShown = false;
	FTimerHandle FlashTimer;
};
