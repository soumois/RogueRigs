// Rogue Rigs - click weapon: a miner weapon used by a mouse click (or a gamepad trigger), one charge per press, charges recharge one at a time.

#include "Weapons/RRClickWeapon.h"

#include "GAS/RRAbilitySystemComponent.h"
#include "Weapons/RRAutoFireComponent.h"
#include "Weapons/RRGE_ConsumeAmmo.h"
#include "Weapons/RRWeaponAttributeSet.h"

#include UE_INLINE_GENERATED_CPP_BY_NAME(RRClickWeapon)

ARRClickWeapon::ARRClickWeapon(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	PrimaryActorTick.bCanEverTick = true;
	PrimaryActorTick.bStartWithTickEnabled = true;

	// A click weapon is used by the player's click only (task-596): its auto-fire never runs.
	bStartFiringOnAcquire = false;
	AutoFire->PrimaryComponentTick.bStartWithTickEnabled = false;
}

bool ARRClickWeapon::UseClick()
{
	if (!GetWorld() || !AbilitySystemComponent || GetCharges() < 1)
	{
		return false;
	}
	if (!ActivateClick())
	{
		return false;
	}

	AbilitySystemComponent->ApplyGameplayEffectToSelf(GetDefault<URRGE_ConsumeAmmo>(), 1.f, AbilitySystemComponent->MakeEffectContext());
	++ClickUses;

	RefreshRecharge();
	BroadcastChargesIfChanged();
	HandleClickUsed();
	return true;
}

bool ARRClickWeapon::ActivateClick()
{
	if (!CanFireShot())
	{
		return false;
	}
	FireOnce();
	return true;
}

int32 ARRClickWeapon::GetCharges() const
{
	const float Ammo = AbilitySystemComponent ? AbilitySystemComponent->GetNumericAttribute(URRWeaponAttributeSet::GetAmmoAttribute()) : 0.f;
	return FMath::Max(FMath::FloorToInt32(Ammo + KINDA_SMALL_NUMBER), 0);
}

int32 ARRClickWeapon::GetMaxCharges() const
{
	const float Magazine = AbilitySystemComponent ? AbilitySystemComponent->GetNumericAttribute(URRWeaponAttributeSet::GetMagazineSizeAttribute()) : 0.f;
	return FMath::Max(FMath::FloorToInt32(Magazine + KINDA_SMALL_NUMBER), 0);
}

float ARRClickWeapon::GetRechargeDuration() const
{
	const float ReloadSpeed = AbilitySystemComponent ? AbilitySystemComponent->GetNumericAttribute(URRWeaponAttributeSet::GetReloadSpeedAttribute()) : 0.f;
	return ReloadSpeed > 0.f ? ReloadTime / ReloadSpeed : 0.f;
}

float ARRClickWeapon::GetRechargeProgress() const
{
	const float Duration = GetRechargeDuration();
	if (!bRecharging || Duration <= 0.f)
	{
		return 0.f;
	}
	return FMath::Clamp(1.f - RechargeRemaining / Duration, 0.f, 1.f);
}

void ARRClickWeapon::RefreshRecharge()
{
	const bool bMissing = GetCharges() < GetMaxCharges();
	if (bMissing && !bRecharging)
	{
		bRecharging = true;
		RechargeRemaining = GetRechargeDuration();
	}
	else if (!bMissing)
	{
		bRecharging = false;
		RechargeRemaining = 0.f;
	}
}

void ARRClickWeapon::AdvanceRecharge(float DeltaSeconds)
{
	// Also catches a MagazineSize upgrade (a new empty charge) or a magazine shrink.
	RefreshRecharge();

	float Remaining = FMath::Max(DeltaSeconds, 0.f);
	const int32 MaxChargesPerAdvance = 64;
	for (int32 Count = 0; bRecharging && Count < MaxChargesPerAdvance; ++Count)
	{
		// ReloadSpeed <= 0: the recharge cannot progress.
		if (AbilitySystemComponent->GetNumericAttribute(URRWeaponAttributeSet::GetReloadSpeedAttribute()) <= 0.f)
		{
			break;
		}
		if (RechargeRemaining > Remaining)
		{
			RechargeRemaining -= Remaining;
			break;
		}

		// One charge back; the leftover time goes to the next missing charge.
		Remaining -= RechargeRemaining;
		const float Ammo = AbilitySystemComponent->GetNumericAttributeBase(URRWeaponAttributeSet::GetAmmoAttribute());
		AbilitySystemComponent->SetNumericAttributeBase(URRWeaponAttributeSet::GetAmmoAttribute(), Ammo + 1.f);
		bRecharging = false;
		RechargeRemaining = 0.f;
		RefreshRecharge();
	}

	BroadcastChargesIfChanged();
}

void ARRClickWeapon::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	AdvanceRecharge(DeltaSeconds);
}

void ARRClickWeapon::BroadcastChargesIfChanged(bool bForce)
{
	const int32 Charges = GetCharges();
	const int32 MaxCharges = GetMaxCharges();
	if (!bForce && Charges == LastBroadcastCharges && MaxCharges == LastBroadcastMaxCharges && bRecharging == bLastBroadcastRecharging)
	{
		return;
	}
	LastBroadcastCharges = Charges;
	LastBroadcastMaxCharges = MaxCharges;
	bLastBroadcastRecharging = bRecharging;
	OnClickChargesChanged.Broadcast(Charges, MaxCharges, bRecharging ? GetRechargeDuration() : 0.f);
}
