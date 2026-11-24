// Rogue Rigs - upgrade offer and application on the miner: CSV values, luck-weighted rarity draw, owned-weapon targets, new-weapon cards, GAS application, replay.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "GameplayEffectTypes.h"
#include "Math/RandomStream.h"
#include "Upgrades/RRUpgradeCard.h"
#include "Upgrades/RRUpgradeValueRow.h"
#include "RRUpgradeComponent.generated.h"

class ARRWeapon;
class UAbilitySystemComponent;
struct FRRWeaponCatalogueEntry;
class UGameplayEffect;

/** Fired after an upgrade was applied, with the card. */
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FRROnUpgradeAppliedSignature, const FRRUpgradeCard&, Card);

/**
 * Upgrade system of the miner (a default subobject of ARRMiner; sys-upgrades). Reads UpgradeValues.csv (FRRUpgradeValueRow)
 * and UpgradeRarities.csv (FRRUpgradeRarityRow) when it initializes.
 * Offer: BuildOffer draws distinct cards; each card picks a stat among the offerable stats (at least one row) by its CSV
 * DrawWeight (damage, fire rate, reload 3, others 1;
 * weapon stats only while the miner owns a weapon), then a target uniformly among that stat's targets (player stats: the
 * player; weapon stats: all weapons or one weapon of ARRMiner::GetWeapons, so a new weapon becomes a target by itself),
 * then a tier by the luck-weighted draw of the offer's source (level-up, shop, bonus chest: own base weights); when the stat has no row at the drawn tier (Pierce below blue) that choice is
 * dropped for this offer and the card is drawn again from the other choices. Two cards of one offer never share stat and target. Reroll replaces the offer
 * (any number of times; the caller pays it) with cards sharing no (stat, target) with it. ApplyUpgrade ends the offer.
 * New-weapon cards (upgrades gdd, owner 2026-10-06 third test): only on offers for a level that is a multiple of
 * WeaponCardLevelInterval (5, 10, 15...): the first slots become "New weapon" cards, one per acquirable catalogue weapon
 * (ARRMiner::GetAcquirableWeapons: not owned, fewer than MaxWeapons owned) up to MaxNewWeaponCardsPerOffer (2), weapons
 * picked uniformly; the other slots get stat cards. Other offers (other levels, OfferLevel 0) hold none and draw nothing for it. Picking a new-weapon card calls ARRMiner::AddWeapon (acquisition
 * replays the global upgrades), and the new weapon becomes a target of later stat cards. A reroll excludes the weapons offered.
 * Weapon offer rarity (owner 2026-11-21, task-581): when a drawn offer (or reroll) holds at least one new-weapon card, its stat
 * cards draw their tier at luck + WeaponOfferLuckBonus (7) with the tiers below WeaponOfferMinTier (Blue) weighted 0, so the
 * upgrade beside a weapon is a real alternative; the miner's Luck stat is not touched and offers without a weapon card draw as before.
 * Application: an infinite runtime GE per (attribute, operation) with SetByCaller Data.UpgradeValue (AddBase: Value;
 * MultiplyAdditive: 1 + Value, so percentages add before multiplying). Player stats go to the owner's ASC (MaxHealth also
 * raises Health by Value), one-weapon cards to that weapon's ASC, all-weapons cards to every owned weapon ASC; picked cards
 * are kept and all-weapons cards are replayed on weapons acquired later (ReplayGlobalUpgrades, from ARRWeapon::Acquire).
 * Upgrades are never removed. The level-up flow (pause, heal, chained screens) is not here.
 */
UCLASS(ClassGroup = (RogueRigs), meta = (BlueprintSpawnableComponent))
class ROGUERIGS_API URRUpgradeComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	/** Path of the upgrade value CSV, relative to FPaths::ProjectContentDir(). */
	static const TCHAR* UpgradeValuesPath;

	/** Path of the rarity draw CSV, relative to FPaths::ProjectContentDir(). */
	static const TCHAR* UpgradeRaritiesPath;

	/** Number of rarity tiers (Grey to Yellow). */
	static constexpr int32 TierCount = 5;

	/** No tick; initializes the component so the tables load before any BeginPlay. */
	URRUpgradeComponent();

	/**
	 * Builds a new offer of up to CardCount distinct cards drawn with Luck and the rarity weights of Source (level-up, shop or
	 * bonus chest), stores it as the current offer and re-arms the reroll (which keeps Luck and Source). Returns the cards
	 * (fewer when the pool is smaller, empty when the tables failed to load).
	 */
	UFUNCTION(BlueprintCallable, Category = "Upgrades")
	TArray<FRRUpgradeCard> BuildOffer(int32 CardCount, float Luck, int32 OfferLevel = 0, ERRUpgradeSource Source = ERRUpgradeSource::LevelUp);

	/** BuildOffer with the owner's current Luck attribute, for OfferLevel (0 = not a level-up) and Source. */
	UFUNCTION(BlueprintCallable, Category = "Upgrades")
	TArray<FRRUpgradeCard> BuildOfferWithOwnerLuck(int32 CardCount = 3, int32 OfferLevel = 0, ERRUpgradeSource Source = ERRUpgradeSource::LevelUp);

	/**
	 * New-weapon cards of an offer for OfferLevel with Acquirable weapons left: min(MaxNewWeaponCardsPerOffer, Acquirable) on a
	 * level multiple of WeaponCardLevelInterval, else 0 (also for OfferLevel 0 or an interval of 0).
	 */
	UFUNCTION(BlueprintPure, Category = "Upgrades")
	int32 GetNewWeaponCardCount(int32 OfferLevel, int32 Acquirable) const;

	/** Relative draw weight of Stat (CSV DrawWeight); 0 when the stat has no row. */
	UFUNCTION(BlueprintPure, Category = "Upgrades")
	float GetStatDrawWeight(ERRUpgradeStat Stat) const;

	/**
	 * Replaces the current offer with the same number of cards drawn with the offer's luck and source, none sharing stat and target with
	 * the replaced cards (if the pool is too small, only identical cards are excluded). No limit per offer: the caller pays
	 * (URRLevelUpComponent::RequestReroll, ore, URRRerollCostLibrary). Returns false (offer unchanged) without a current offer.
	 */
	UFUNCTION(BlueprintCallable, Category = "Upgrades")
	bool Reroll(TArray<FRRUpgradeCard>& OutCards);

	/**
	 * Draws up to CardCount stat cards with the owner's current Luck and the rarity weights of Source, with no new-weapon card
	 * (offer level 0), none sharing stat and target with Excluded (if the pool is too small, only identical cards are excluded).
	 * Does not touch the current offer: for an offer held by its caller (the intermission shop, URRIntermissionShopSubsystem).
	 */
	TArray<FRRUpgradeCard> DrawStatCardsWithOwnerLuck(int32 CardCount, const TArray<FRRUpgradeCard>& Excluded, ERRUpgradeSource Source);

	/** True while a current offer exists (the cost check belongs to the caller). */
	UFUNCTION(BlueprintPure, Category = "Upgrades")
	bool CanReroll() const { return bHasOffer; }

	/** True between BuildOffer and ApplyUpgrade. */
	UFUNCTION(BlueprintPure, Category = "Upgrades")
	bool HasOffer() const { return bHasOffer; }

	/** Cards of the current offer (empty when there is none). */
	UFUNCTION(BlueprintPure, Category = "Upgrades")
	const TArray<FRRUpgradeCard>& GetCurrentOffer() const { return CurrentOffer; }

	/**
	 * Applies Card (see the class comment), adds it to the picked list, ends the current offer and broadcasts OnUpgradeApplied.
	 * Returns false (logged, nothing applied) if the target is missing: no player ASC, or a weapon the miner does not own.
	 */
	UFUNCTION(BlueprintCallable, Category = "Upgrades")
	bool ApplyUpgrade(const FRRUpgradeCard& Card);

	/**
	 * Reward card given outside any offer (secondary objective luck, task-557): applies a player stat Card on the owner ASC, adds
	 * it to the picked list (so the run snapshot replays it) and broadcasts OnUpgradeApplied, without ending the current offer.
	 * False (logged) for a new-weapon or weapon card, or without an owner ASC.
	 */
	bool GrantRewardCard(const FRRUpgradeCard& Card);

	/**
	 * Meta upgrade bonuses of the loaded save slot (ore-economy Meta-progression, task-593-02): applies each player or all-weapons
	 * stat card like a level-up card of the same stat and keeps it in the meta list, which ReplayGlobalUpgrades also replays on
	 * weapons acquired later. Not added to the picked list (the run snapshot does not replay it; each new miner gets it again).
	 * Applied once per component: a second call returns 0. Returns the number of cards applied.
	 */
	int32 ApplyMetaCards(const TArray<FRRUpgradeCard>& Cards);

	/** Meta upgrade cards applied to this miner (stat sheet). */
	const TArray<FRRUpgradeCard>& GetMetaCards() const { return MetaCards; }

	/** Upgrades applied this run, in order (replay, stat sheet, run log). */
	UFUNCTION(BlueprintPure, Category = "Upgrades")
	const TArray<FRRUpgradeCard>& GetPickedUpgrades() const { return PickedUpgrades; }

	/** Applies every picked all-weapons card to Weapon's ASC. Called by ARRWeapon::Acquire after the base values. */
	void ReplayGlobalUpgrades(ARRWeapon& Weapon);

	/**
	 * Value of Stat at Tier from the table: GlobalValue, or TargetedValue when bTargeted. Returns false when
	 * the table has no such row, or when the value read is 0 (no card of that target at that tier: Pierce_Blue global).
	 */
	UFUNCTION(BlueprintPure, Category = "Upgrades")
	bool GetUpgradeValue(ERRUpgradeStat Stat, ERRUpgradeRarity Tier, bool bTargeted, float& OutValue) const;

	/**
	 * Normalized draw weight of each tier at Luck for Source, index = rank; tiers below MinTier weigh 0 (all 0 when the rarity
	 * table failed to load or no tier from MinTier has a weight).
	 */
	UFUNCTION(BlueprintPure, Category = "Upgrades")
	TArray<float> GetTierWeights(float Luck, ERRUpgradeSource Source = ERRUpgradeSource::LevelUp, ERRUpgradeRarity MinTier = ERRUpgradeRarity::Grey) const;

	/** Draws one tier with the luck-weighted odds of Source (tiers below MinTier excluded), from the component's random stream. */
	UFUNCTION(BlueprintCallable, Category = "Upgrades")
	ERRUpgradeRarity DrawTier(float Luck, ERRUpgradeSource Source = ERRUpgradeSource::LevelUp, ERRUpgradeRarity MinTier = ERRUpgradeRarity::Grey);

	/** Lowest tier of the stat cards of an offer holding a new-weapon card (WeaponOfferMinTier, Blue). */
	UFUNCTION(BlueprintPure, Category = "Upgrades")
	ERRUpgradeRarity GetWeaponOfferMinTier() const { return WeaponOfferMinTier; }

	/** Luck added to the miner's luck for the tier draw of those stat cards only (WeaponOfferLuckBonus, 7). */
	UFUNCTION(BlueprintPure, Category = "Upgrades")
	float GetWeaponOfferLuckBonus() const { return WeaponOfferLuckBonus; }

	/** Source of the current offer (reused by Reroll). */
	UFUNCTION(BlueprintPure, Category = "Upgrades")
	ERRUpgradeSource GetOfferSource() const { return OfferSource; }

	/**
	 * Builds a card with its value and UI texts. TargetWeapon is used only for a Weapon target; the target must match the stat
	 * (player stat: Player; weapon stat: AllWeapons or Weapon). Returns false when the table has no row or the target is invalid.
	 */
	UFUNCTION(BlueprintCallable, Category = "Upgrades")
	bool MakeCard(ERRUpgradeStat Stat, ERRUpgradeRarity Tier, ERRUpgradeTarget Target, ARRWeapon* TargetWeapon, FRRUpgradeCard& OutCard) const;

	/**
	 * Builds the "New weapon" card of Entry: CardType NewWeapon, WeaponClass, Target Weapon (no TargetWeapon yet), TargetText
	 * = the weapon's CSV name (ARRWeapon::GetClassDisplayName), DescriptionText = Entry.Description, LoreText = the weapon lore line of weapon_texts.json found through WorldContext's
	 * URRTextContentSubsystem (empty without a context, a file or a line). False when the class is unset.
	 */
	static bool MakeWeaponCard(const FRRWeaponCatalogueEntry& Entry, FRRUpgradeCard& OutCard, const UObject* WorldContext = nullptr);

	/** Levels offering new-weapon cards are multiples of this (WeaponCardLevelInterval, 5); 0 = never. */
	UFUNCTION(BlueprintPure, Category = "Upgrades")
	int32 GetWeaponCardLevelInterval() const { return WeaponCardLevelInterval; }

	/** Most new-weapon cards in one offer (MaxNewWeaponCardsPerOffer). */
	UFUNCTION(BlueprintPure, Category = "Upgrades")
	int32 GetMaxNewWeaponCardsPerOffer() const { return MaxNewWeaponCardsPerOffer; }

	/** Weapons that can be targeted: the owner miner's valid weapons with an ASC (empty when the owner is not a miner). */
	TArray<ARRWeapon*> GetTargetableWeapons() const;

	/** Reseeds the random stream (deterministic offers in tests). */
	void SetRandomSeed(int32 Seed) { RandomStream.Initialize(Seed); }

	/** True for the stats held by the weapons (Damage to MagazineSize, Pierce), false for player stats. */
	static bool IsWeaponStat(ERRUpgradeStat Stat);

	/** Attribute raised by Stat. */
	static FGameplayAttribute GetStatAttribute(ERRUpgradeStat Stat);

	/** French UI name of Stat. */
	static FText GetStatDisplayName(ERRUpgradeStat Stat);

	/** UI text of a value of Stat: percentages and crit stats as "+12 %", flat stats as "+20"; French decimal comma. */
	static FText FormatValueText(ERRUpgradeStat Stat, float Value);

	/** Broadcast after each ApplyUpgrade that succeeded. */
	UPROPERTY(BlueprintAssignable, Category = "Upgrades")
	FRROnUpgradeAppliedSignature OnUpgradeApplied;

protected:
	/** One possible (stat, target) choice of a draw, with its pick weight. */
	struct FChoice
	{
		/** Stat of the choice. */
		ERRUpgradeStat Stat;
		/** Target kind of the choice. */
		ERRUpgradeTarget Target;
		/** Weapon of a Weapon target. */
		ARRWeapon* Weapon;
		/** Pick weight: stat DrawWeight / number of targets of the stat, so a stat's odds do not depend on its target count. */
		float Weight;
	};

	/** Loads the tables (LoadTables) and seeds the random stream. */
	virtual void InitializeComponent() override;

	/** Reads both CSVs into ValueRows and RarityRows. Logs problems; a stat is offered only at the tiers it has rows for. */
	void LoadTables();

	/** Every (stat, target) choice available now, minus those matching a card of Excluded. */
	TArray<FChoice> GatherChoices(const TArray<FRRUpgradeCard>& Excluded) const;

	/**
	 * Draws a full offer of up to CardCount cards (see the class comment): new-weapon slots first, then stat cards from the
	 * choices not matching Excluded (all choices when too few remain). Excluded weapon classes are not offered again.
	 */
	TArray<FRRUpgradeCard> DrawOffer(int32 CardCount, float Luck, ERRUpgradeSource Source, const TArray<FRRUpgradeCard>& Excluded);

	/** Applies a new-weapon card: ARRMiner::AddWeapon if the miner can acquire the class. False (logged) otherwise. */
	bool ApplyNewWeapon(const FRRUpgradeCard& Card);

	/** Records Picked, ends the current offer and broadcasts OnUpgradeApplied. */
	void FinishPick(const FRRUpgradeCard& Picked);

	/** Draws up to CardCount cards from Choices without replacement (each with its own tier drawn at Luck for Source, MinTier or above). */
	TArray<FRRUpgradeCard> DrawCards(TArray<FChoice> Choices, int32 CardCount, float Luck, ERRUpgradeSource Source, ERRUpgradeRarity MinTier = ERRUpgradeRarity::Grey);

	/** Applies one card's GE (and the Health raise for MaxHealth) on ASC. */
	void ApplyCardToASC(const FRRUpgradeCard& Card, UAbilitySystemComponent& ASC);

	/** Applies a runtime GE of Attribute/Op/DurationPolicy with SetByCaller Data.UpgradeValue = Magnitude on ASC. */
	void ApplyModifier(UAbilitySystemComponent& ASC, const FGameplayAttribute& Attribute, EGameplayModOp::Type Op, bool bInstant, float Magnitude);

	/** Returns the cached runtime GE for Attribute/Op/DurationPolicy, creating it on first use. */
	UGameplayEffect* GetOrCreateEffect(const FGameplayAttribute& Attribute, EGameplayModOp::Type Op, bool bInstant);

	/** The owner's ASC (the miner's), or null. */
	UAbilitySystemComponent* GetOwnerASC() const;

	/** The owner's current Luck attribute; 0 when it has no player attribute set. */
	float GetOwnerLuck() const;

	/** Table rows by stat and tier rank (TierCount entries, unset when the tier has no row); a stat is offerable when one is set. */
	TMap<ERRUpgradeStat, TArray<TOptional<FRRUpgradeValueRow>>> ValueRows;

	/** Number of card sources (ERRUpgradeSource). */
	static constexpr int32 SourceCount = 4;

	/** Base weight per source and tier rank (0 when the tier is missing). */
	float BaseWeights[SourceCount][TierCount] = {};

	/** Luck factor k per tier rank. */
	float LuckFactors[TierCount] = {};

	/** Runtime upgrade GEs by "<Attribute>_<Op>_<Instant|Infinite>"; outer this component. */
	UPROPERTY(Transient)
	TMap<FString, TObjectPtr<UGameplayEffect>> EffectCache;

	/** Level-ups to levels that are multiples of this offer new-weapon cards (upgrades gdd: 5, provisional); 0 = never. */
	UPROPERTY(EditDefaultsOnly, Category = "Upgrades|New weapons", meta = (ClampMin = 0))
	int32 WeaponCardLevelInterval = 5;

	/** New-weapon cards of such an offer when enough weapons remain (upgrades gdd: 2 when at least 2 remain, else 1; provisional). */
	UPROPERTY(EditDefaultsOnly, Category = "Upgrades|New weapons", meta = (ClampMin = 0))
	int32 MaxNewWeaponCardsPerOffer = 2;

	/** Stat cards of an offer holding a new-weapon card are this tier or higher (owner 2026-11-21, task-581: Blue, provisional). */
	UPROPERTY(EditDefaultsOnly, Category = "Upgrades|New weapons")
	ERRUpgradeRarity WeaponOfferMinTier = ERRUpgradeRarity::Blue;

	/** Luck added for the tier draw of those stat cards only (owner 2026-11-21, task-581: 7, provisional). */
	UPROPERTY(EditDefaultsOnly, Category = "Upgrades|New weapons")
	float WeaponOfferLuckBonus = 7.f;

	/** Draw weight of each stat (CSV DrawWeight, read by LoadTables). */
	TMap<ERRUpgradeStat, float> StatDrawWeights;

	/** Level the current offer was built for (reused by Reroll; 0 = not a level-up). */
	int32 OfferLevel = 0;

	/** Cards of the current offer. */
	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category = "Upgrades")
	TArray<FRRUpgradeCard> CurrentOffer;

	/** Upgrades applied this run, in order. */
	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category = "Upgrades")
	TArray<FRRUpgradeCard> PickedUpgrades;

	/** Meta upgrade cards applied by ApplyMetaCards (replayed on new weapons with the all-weapons picks). */
	UPROPERTY(VisibleInstanceOnly, Category = "Upgrades")
	TArray<FRRUpgradeCard> MetaCards;

	/** True once ApplyMetaCards ran on this component. */
	bool bMetaApplied = false;

	/** Luck the current offer was drawn with (reused by Reroll). */
	float OfferLuck = 0.f;

	/** Source the current offer was drawn for (reused by Reroll: a reroll draws from the table of its own screen). */
	ERRUpgradeSource OfferSource = ERRUpgradeSource::LevelUp;

	/** True between BuildOffer and ApplyUpgrade. */
	bool bHasOffer = false;


	/** Random stream of the draws; seeded at initialization, reseeded by SetRandomSeed. */
	FRandomStream RandomStream;
};
