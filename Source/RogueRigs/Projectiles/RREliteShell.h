// Rogue Rigs - elite shooter shell (task-556): an orange danger zone on the ground at the aimed point, a shell flying to it (straight and fast with sight, lobbed over rock without), impact at the end of the zone delay.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "RREliteShell.generated.h"

class ARRShooter;
class UStaticMeshComponent;
class URRGroundTelegraphComponent;

/**
 * Ground shot of the elite shooter (objective-variants, task-556). Spawned by ARRShooter::FireGroundShot at the zone centre (floor
 * level), it lives for ZoneDelay seconds: the GroundTelegraph (Danger mode, radius ZoneRadius) shows at once and its progress
 * circle grows to the edge over ZoneDelay (ground-telegraph). The ShellMesh is hidden until LaunchDelay, then flies from the
 * shooter's muzzle (read at launch; the stored origin if the shooter is gone) to the centre and lands exactly at ZoneDelay:
 * straight (constant speed, the launch is delayed so the flight ends on time) or lobbed (parabola of apex LobApexHeight over the
 * higher end, the whole delay). No collision: it never stops on rock and never touches robots. At ZoneDelay the shooter resolves
 * the impact (ARRShooter::ResolveGroundShotImpact: the miner is hurt only if still inside; no terrain, no robot), then OnImpact
 * and the actor is destroyed. A dead, pending-death or destroyed shooter takes its shells with it (zone and shell vanish at once,
 * ground-telegraph). Subclass in Blueprint for the shell mesh, trail and impact effect.
 */
UCLASS(Blueprintable)
class ROGUERIGS_API ARREliteShell : public AActor
{
	GENERATED_BODY()

public:
	/** Root at the zone centre, the hidden danger telegraph, the hidden shell mesh without collision; ticks every frame. */
	ARREliteShell(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());

	/**
	 * Starts the shot at the world time of the call. Center = zone centre on the floor (the actor is moved there); Origin = launch
	 * point used when the shooter is gone at launch. Straight: LaunchDelay = ZoneDelay - |Center - Origin| / StraightSpeed (>= 0).
	 * Lobbed: LaunchDelay 0, flight = ZoneDelay. Shows the telegraph (progress 0).
	 */
	void InitShot(ARRShooter* InShooter, const FVector& Origin, const FVector& Center, float InZoneRadius, float InZoneDelay, bool bInLobbed,
		float StraightSpeed, float InLobApexHeight);

	/** Shooter that fired it (null once gone). */
	ARRShooter* GetShooter() const { return Shooter.Get(); }

	/** Zone centre on the floor. */
	UFUNCTION(BlueprintPure, Category = "Elite Shell")
	FVector GetZoneCenter() const { return ZoneCenter; }

	/** Zone radius (uu). */
	UFUNCTION(BlueprintPure, Category = "Elite Shell")
	float GetZoneRadius() const { return ZoneRadius; }

	/** Seconds from the shot to the impact. */
	UFUNCTION(BlueprintPure, Category = "Elite Shell")
	float GetZoneDelay() const { return ZoneDelay; }

	/** Seconds from the shot to the shell leaving the muzzle (0 when lobbed). */
	UFUNCTION(BlueprintPure, Category = "Elite Shell")
	float GetLaunchDelay() const { return LaunchDelay; }

	/** True for the arc over the rock (no line of sight at the shot). */
	UFUNCTION(BlueprintPure, Category = "Elite Shell")
	bool IsLobbed() const { return bLobbed; }

	/** True once the shell left the muzzle. */
	UFUNCTION(BlueprintPure, Category = "Elite Shell")
	bool IsLaunched() const { return bLaunched; }

	/** Zone progress in [0, 1]: 0 at the shot, 1 at the impact. */
	UFUNCTION(BlueprintPure, Category = "Elite Shell")
	float GetZoneProgress() const;

	/** World time (s) of the shot (InitShot). */
	double GetShotTime() const { return ShotTime; }

	/** Highest shell Z reached so far above the zone centre (uu; tests check the arc). */
	float GetMaxShellHeight() const { return MaxShellHeight; }

	/** The danger zone signal. */
	URRGroundTelegraphComponent* GetGroundTelegraph() const { return GroundTelegraph; }

	/** The flying shell. */
	UStaticMeshComponent* GetShellMesh() const { return ShellMesh; }

	/** Advances the zone, the launch, the flight and the impact. */
	virtual void Tick(float DeltaSeconds) override;

protected:
	/** Called when the shell leaves the muzzle (Origin = muzzle). */
	UFUNCTION(BlueprintImplementableEvent, Category = "Elite Shell")
	void OnLaunch(FVector Origin, bool bIsLobbed);

	/** Called on the impact, just before the actor is destroyed (spawn the impact effect at Center; bHitMiner = the miner was hurt). */
	UFUNCTION(BlueprintImplementableEvent, Category = "Elite Shell")
	void OnImpact(FVector Center, float Radius, bool bHitMiner);

	/** Shell position at Elapsed seconds after the shot (launched). */
	FVector GetShellLocationAt(double Elapsed) const;

	/** Root at the zone centre (floor). */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<USceneComponent> Root;

	/** Orange danger zone at the centre, progress growing to the edge over ZoneDelay. */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<URRGroundTelegraphComponent> GroundTelegraph;

	/** Visible shell (mesh and material set in the Blueprint); placed in world space each frame of the flight; no collision. */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UStaticMeshComponent> ShellMesh;

	/** Shooter that fired it. */
	TWeakObjectPtr<ARRShooter> Shooter;

	/** Fallback launch point and the launch point once launched. */
	FVector LaunchOrigin = FVector::ZeroVector;

	/** Zone centre on the floor. */
	FVector ZoneCenter = FVector::ZeroVector;

	float ZoneRadius = 0.f;
	float ZoneDelay = 0.f;
	float LaunchDelay = 0.f;
	float LobApexHeight = 0.f;
	bool bLobbed = false;
	bool bLaunched = false;
	bool bImpacted = false;
	double ShotTime = -1.0;
	float MaxShellHeight = 0.f;
};
