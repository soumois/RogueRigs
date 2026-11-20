// Rogue Rigs - elite shooter shell (task-556, task-565): an orange danger zone on the ground at the aimed point and a shell always lobbed to it at a constant horizontal speed, landing as the zone circle fills.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "RREliteShell.generated.h"

class ARRShooter;
class UInstancedStaticMeshComponent;
class UStaticMeshComponent;
class URRGroundTelegraphComponent;

/** One lob arc (task-565): parabola from a launch point to a floor point, horizontal speed constant over the flight. */
USTRUCT(BlueprintType)
struct ROGUERIGS_API FRRLobArc
{
	GENERATED_BODY()

	/** Seconds from the launch to the impact. */
	UPROPERTY(BlueprintReadOnly, Category = "Lob")
	float FlightTime = 0.f;

	/** Horizontal speed (uu/s), the same at every distance. */
	UPROPERTY(BlueprintReadOnly, Category = "Lob")
	float HorizontalSpeed = 0.f;

	/** Vertical speed at the launch (uu/s, up). */
	UPROPERTY(BlueprintReadOnly, Category = "Lob")
	float VerticalSpeed = 0.f;

	/** Downward acceleration of this arc (uu/s^2): the reference gravity, or more when the minimum apex raises a short arc. */
	UPROPERTY(BlueprintReadOnly, Category = "Lob")
	float Gravity = 0.f;

	/** Apex of the arc above the launch point (uu), at least the minimum apex. */
	UPROPERTY(BlueprintReadOnly, Category = "Lob")
	float ApexHeight = 0.f;

	/** Launch angle above the horizontal (degrees): atan(VerticalSpeed / HorizontalSpeed); higher for a higher arc. */
	UPROPERTY(BlueprintReadOnly, Category = "Lob")
	float LaunchPitchDegrees = 0.f;
};

/**
 * Ground shot of the elite shooter (objective-variants, task-556; always lobbed since task-565). Spawned by
 * ARRShooter::FireGroundShot at the zone centre (floor level) at the shot commit. Its flight time F = horizontal distance /
 * HorizontalSpeed (constant speed). Timing: impact at max(F, ZoneDelay) after the commit; the GroundTelegraph (Danger mode,
 * radius ZoneRadius) shows at max(0, F - ZoneDelay) and its progress circle reaches the edge over ZoneDelay, at the impact
 * (ground-telegraph); the ShellMesh leaves the muzzle at max(0, ZoneDelay - F) (LaunchDelay). So a short flight waits for the
 * circle and a flight over ZoneDelay leaves before the circle appears. The arc (ComputeLobArc) peaks at least MinApexHeight above
 * the launch point. No collision: it never stops on rock and never touches robots. At the impact the shooter resolves it
 * (ARRShooter::ResolveGroundShotImpact: the miner is hurt only if still inside; no terrain, no robot), then OnImpact and the
 * actor is destroyed. A dead, pending-death or destroyed shooter takes its shells with it (zone and shell vanish at once,
 * ground-telegraph). Aim (task-566): AimArc, a dotted arc along the flight path from the launch point to the zone centre,
 * its dots marching from the cannon toward the impact, shows with the zone and goes at the impact (or with the actor);
 * it follows the launch point read at the launch.
 * Subclass in Blueprint for the shell mesh, the arc dot mesh, the trail and the impact effect.
 */
UCLASS(Blueprintable)
class ROGUERIGS_API ARREliteShell : public AActor
{
	GENERATED_BODY()

public:
	/** Root at the zone centre, the hidden danger telegraph, the hidden shell mesh without collision; ticks every frame. */
	ARREliteShell(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());

	/**
	 * Lob arc from Origin to Center flown in FlightTime seconds. Natural arc under ReferenceGravity; when its apex above Origin is
	 * below MinApexHeight, the apex is MinApexHeight and the gravity grows so the arc still lands at FlightTime. FlightTime is
	 * kept at 0.05 s at least (a target under the muzzle).
	 */
	static FRRLobArc ComputeLobArcForTime(const FVector& Origin, const FVector& Center, float FlightTime, float ReferenceGravity, float MinApexHeight);

	/** Lob arc at HorizontalSpeed: FlightTime = 2D distance / HorizontalSpeed, then ComputeLobArcForTime. */
	static FRRLobArc ComputeLobArc(const FVector& Origin, const FVector& Center, float HorizontalSpeed, float ReferenceGravity, float MinApexHeight);

	/**
	 * Starts the shot at the world time of the call (the commit). Center = zone centre on the floor (the actor is moved there);
	 * Origin = launch point used when the shooter is gone at launch. Flight time from ComputeLobArc(Origin, Center, ...); the
	 * launch reads the shooter's launch origin again and keeps that flight time. Shows the telegraph now (progress 0) unless the
	 * flight is longer than ZoneDelay.
	 */
	void InitShot(ARRShooter* InShooter, const FVector& Origin, const FVector& Center, float InZoneRadius, float InZoneDelay,
		float InHorizontalSpeed, float InReferenceGravity, float InMinApexHeight);

	/** Zone centre on the floor. */
	UFUNCTION(BlueprintPure, Category = "Elite Shell")
	FVector GetZoneCenter() const { return ZoneCenter; }

	/** Zone radius (uu). */
	UFUNCTION(BlueprintPure, Category = "Elite Shell")
	float GetZoneRadius() const { return ZoneRadius; }

	/** Seconds from the commit to the shell leaving the muzzle (0 when the flight is at least ZoneDelay). */
	UFUNCTION(BlueprintPure, Category = "Elite Shell")
	float GetLaunchDelay() const { return LaunchDelay; }

	/** Seconds from the commit to the zone appearing (0 when the flight is at most ZoneDelay). */
	UFUNCTION(BlueprintPure, Category = "Elite Shell")
	float GetZoneShowDelay() const { return ZoneShowDelay; }

	/** Seconds from the commit to the impact = LaunchDelay + flight = ZoneShowDelay + ZoneDelay. */
	UFUNCTION(BlueprintPure, Category = "Elite Shell")
	float GetImpactDelay() const { return LaunchDelay + Arc.FlightTime; }

	/** Arc of the flight (the launch arc once launched). */
	UFUNCTION(BlueprintPure, Category = "Elite Shell")
	FRRLobArc GetArc() const { return Arc; }

	/** True once the shell left the muzzle. */
	UFUNCTION(BlueprintPure, Category = "Elite Shell")
	bool IsLaunched() const { return bLaunched; }

	/** Zone progress in [0, 1]: 0 until the zone shows, 1 at the impact. */
	UFUNCTION(BlueprintPure, Category = "Elite Shell")
	float GetZoneProgress() const;

	/** World time (s) of the commit (InitShot). */
	double GetShotTime() const { return ShotTime; }

	/** Highest shell Z reached so far above the launch point (uu; tests check the arc). */
	float GetMaxShellHeight() const { return MaxShellHeight; }

	/** Launch point (the shooter's launch origin read at launch; the InitShot origin before). */
	FVector GetLaunchOrigin() const { return LaunchOrigin; }

	/** Shell position at Elapsed seconds after the commit (on the arc once launched). */
	FVector GetShellLocationAt(double Elapsed) const;

	/** Point of the current arc FlightElapsed seconds after the launch (clamped to the flight): the launch point at 0, the zone centre at the end. */
	FVector GetArcPointAt(double FlightElapsed) const;

	/** Number of dots of the aim arc (task-566). */
	int32 GetAimArcDotCount() const;

	/** World location of one aim arc dot (zero for a bad index). */
	FVector GetAimArcDotLocation(int32 Index) const;

	/** True while the aim arc is shown (with the zone, until the impact). */
	bool IsAimArcVisible() const;

	/** The danger zone signal. */
	URRGroundTelegraphComponent* GetGroundTelegraph() const { return GroundTelegraph; }

	/** Advances the zone, the launch, the flight and the impact. */
	virtual void Tick(float DeltaSeconds) override;

protected:
	/** Called when the shell leaves the muzzle (Origin = launch point; bIsLobbed is always true since task-565). */
	UFUNCTION(BlueprintImplementableEvent, Category = "Elite Shell")
	void OnLaunch(FVector Origin, bool bIsLobbed);

	/** Called on the impact, just before the actor is destroyed (spawn the impact effect at Center; bHitMiner = the miner was hurt). */
	UFUNCTION(BlueprintImplementableEvent, Category = "Elite Shell")
	void OnImpact(FVector Center, float Radius, bool bHitMiner);

	/** Root at the zone centre (floor). */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<USceneComponent> Root;

	/** Orange danger zone at the centre, progress growing to the edge over ZoneDelay, full at the impact. */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<URRGroundTelegraphComponent> GroundTelegraph;

	/** Visible shell (mesh and material set in the Blueprint); placed in world space each frame of the flight; no collision. */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UStaticMeshComponent> ShellMesh;

	/**
	 * Aim of the shot (task-566): one instance of the dot mesh (set in the Blueprint, red like the robot shots) every
	 * AimArcDotSpacing uu of arc length, the row moving from the launch point toward the zone at AimArcMarchSpeed (owner
	 * 2026-11-20 "Points qui avancent": a robot shot is a moving line, the miner's aim laser a static one), plus a fixed dot on
	 * the zone centre. Dots inside the zone radius are AimArcZoneDotScale times larger (readable on the lit circle).
	 * Hidden until the zone shows, hidden at the impact; no collision, no shadow.
	 */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UInstancedStaticMeshComponent> AimArc;

	/** Aim arc: distance (uu) between two dots along the arc (provisional, task-566 preview). */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Elite Shell|Aim", meta = (ClampMin = 10, Units = "cm"))
	float AimArcDotSpacing = 60.f;

	/** Aim arc: dot diameter (uu) (provisional, task-566 preview). */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Elite Shell|Aim", meta = (ClampMin = 1, Units = "cm"))
	float AimArcDotSize = 16.f;

	/** Aim arc: speed (uu/s) of the dots along the arc, from the cannon to the impact: one spacing step about every 0.25 s (owner 2026-11-20, provisional). */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Elite Shell|Aim", meta = (ClampMin = 0))
	float AimArcMarchSpeed = 240.f;

	/** Aim arc: size factor of the dots inside the zone radius and of the centre dot (provisional, task-566). */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Elite Shell|Aim", meta = (ClampMin = 1))
	float AimArcZoneDotScale = 1.6f;

	/** Aim arc: size (uu) of the dot mesh at scale 1 (engine Sphere: 100). */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Elite Shell|Aim", meta = (ClampMin = 1, Units = "cm"))
	float AimArcMeshSize = 100.f;

	/** Places the aim arc dots along the current arc (from LaunchOrigin with Arc), the row shifted by the march at the current time. */
	void UpdateAimArc();

	/** Shooter that fired it. */
	TWeakObjectPtr<ARRShooter> Shooter;

	/** Fallback launch point and the launch point once launched. */
	FVector LaunchOrigin = FVector::ZeroVector;

	/** Zone centre on the floor. */
	FVector ZoneCenter = FVector::ZeroVector;

	/** Flight arc (recomputed at launch from the launch point, same flight time). */
	FRRLobArc Arc;

	float ZoneRadius = 0.f;
	float ZoneDelay = 0.f;
	float LaunchDelay = 0.f;
	float ZoneShowDelay = 0.f;
	float ReferenceGravity = 0.f;
	float MinApexHeight = 0.f;
	bool bLaunched = false;
	bool bZoneShown = false;
	bool bImpacted = false;
	double ShotTime = -1.0;
	float MaxShellHeight = 0.f;
};
