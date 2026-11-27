// Rogue Rigs - homing bullet: the homing SMG bullet, turning in flight toward the robot it was fired at.

#include "Projectiles/RRHomingBullet.h"

#include "Enemies/RREnemy.h"
#include "Pool/RRActorPoolSubsystem.h"
#include "Weapons/RRHomingSmg.h"

#include UE_INLINE_GENERATED_CPP_BY_NAME(RRHomingBullet)

FVector URRHomingMovementComponent::ComputeVelocity(FVector InitialVelocity, float DeltaTime) const
{
	const FVector Base = Super::ComputeVelocity(InitialVelocity, DeltaTime);
	FVector Flat(Base.X, Base.Y, 0.0);
	const double Speed = Flat.Size();
	const ARRHomingBullet* Bullet = Cast<ARRHomingBullet>(GetOwner());
	FVector SteerPoint;
	if (Speed <= UE_KINDA_SMALL_NUMBER || Bullet == nullptr || UpdatedComponent == nullptr || !Bullet->GetSteerPoint(SteerPoint))
	{
		return Flat;
	}
	FVector ToTarget = SteerPoint - UpdatedComponent->GetComponentLocation();
	ToTarget.Z = 0.0;
	if (ToTarget.SizeSquared() < 1.0)
	{
		return Flat;
	}
	// Yaw turn toward the target, capped at TurnRateDeg x step; the speed is kept.
	const double CurrentYaw = Flat.Rotation().Yaw;
	const double WantedDelta = FRotator::NormalizeAxis(ToTarget.Rotation().Yaw - CurrentYaw);
	const double MaxTurn = static_cast<double>(TurnRateDeg) * DeltaTime;
	const double Turn = FMath::Clamp(WantedDelta, -MaxTurn, MaxTurn);
	return FRotator(0.0, CurrentYaw + Turn, 0.0).Vector() * Speed;
}

ARRHomingBullet::ARRHomingBullet(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer.SetDefaultSubobjectClass<URRHomingMovementComponent>(TEXT("ProjectileMovement")))
{
}

void ARRHomingBullet::SetHomingTarget(ARRHomingSmg* Weapon, int32 Slot, ARREnemy* Robot)
{
	HomingWeapon = Weapon;
	HomingSlot = Slot;
	HomingTarget = Robot;
	HomingTargetLife = Robot ? Robot->GetPoolLifeCount() : 0;
	bStraight = Robot == nullptr;
}

ARREnemy* ARRHomingBullet::GetHomingTarget() const
{
	return HomingTarget.Get();
}

ARREnemy* ARRHomingBullet::GetCommittedTarget() const
{
	if (bSpent || bStraight || IsActorBeingDestroyed())
	{
		return nullptr;
	}
	ARREnemy* Robot = HomingTarget.Get();
	if (!IsValid(Robot) || Robot->IsActorBeingDestroyed() || Robot->IsDead() || URRActorPoolSubsystem::IsPooledIdle(Robot)
		|| Robot->GetPoolLifeCount() != HomingTargetLife)
	{
		return nullptr;
	}
	const int32* HitLife = HitActors.Find(TWeakObjectPtr<AActor>(Robot));
	return HitLife && *HitLife == HomingTargetLife ? nullptr : Robot;
}

bool ARRHomingBullet::GetSteerPoint(FVector& OutPoint) const
{
	const ARREnemy* Robot = HomingTarget.Get();
	const bool bAlive = IsValid(Robot) && !Robot->IsActorBeingDestroyed() && !Robot->IsDead() && !URRActorPoolSubsystem::IsPooledIdle(Robot)
		&& Robot->GetPoolLifeCount() == HomingTargetLife;
	if (!bAlive)
	{
		if (bStraight)
		{
			return false;
		}
		// A3: the target died (or there was none for this slot): the slot's new robot, through the weapon; none = straight on for good.
		ARRHomingSmg* Weapon = HomingWeapon.Get();
		ARREnemy* Replacement = Weapon ? Weapon->ResolveSlotTarget(HomingSlot) : nullptr;
		HomingTarget = Replacement;
		HomingTargetLife = Replacement ? Replacement->GetPoolLifeCount() : 0;
		if (Replacement == nullptr)
		{
			bStraight = true;
			return false;
		}
		Robot = Replacement;
	}
	OutPoint = Robot->GetActorLocation();
	return true;
}
